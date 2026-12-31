/* vk_mem.c : memory of the card, and the commands on their way to it.
   A submission has two lists of commands: copies into buffers and textures, done first, and what is drawn. Two submissions may be
   under way; what they need stays until the card has done them. */
#include <stdlib.h>
#include <string.h>
#include "GliVKvf/GliVKvf.h"

#define C_ulNbSlots 2                           /* submissions under way */
#define C_ulSizeOfBlock (16 * 1024 * 1024)
#define C_ulSizeOfUpload (4 * 1024 * 1024)
#define C_ulNbUploadsKept 4                     /* of each slot; loading a level needs more for a moment */
#define C_ulNbSetsOfPool 256
#define C_ulNbKnownSets 1024                    /* a power of 2 */

struct GLI_VK_tdstBlock_
{
    struct GLI_VK_tdstBlock_ *p_stNext;
    VkDeviceMemory hMemory;
    VkDeviceSize ulSize;
    uint32_t ulType;
    unsigned char *p_ucMapped;
    struct GLI_VK_tdstRange_
    {
        VkDeviceSize ulOffset, ulSize;
    } *d_stFree;                                /* in order, never two that touch */
    unsigned long ulNbFree, ulMaxFree;
};

struct GLI_VK_tdstUpload_
{
    struct GLI_VK_tdstBuffer_ stBuffer;
    VkDeviceSize ulSize, ulUsed;
};

struct GLI_VK_tdstGarbage_
{
    VkBuffer hBuffer;
    VkImage hImage;
    VkImageView hView;
    struct GLI_VK_tdstMemory_ stMemory;
};

struct GLI_VK_tdstSetKey_
{
    VkBuffer a2_hBlocks[2];
    VkImageView a_hViews[GLI_SHR_C_ulNbStages];
    VkSampler a_hSamplers[GLI_SHR_C_ulNbStages];
};

struct GLI_VK_tdstSlot_
{
    uint64_t ulSubmission;
    VkCommandPool hPool;
    VkCommandBuffer hUploads, hDraws;
    struct GLI_VK_tdstUpload_ *d_stUploads;
    unsigned long ulNbUploads, ulUpload;
    struct GLI_VK_tdstGarbage_ *d_stGarbage;
    unsigned long ulNbGarbage, ulMaxGarbage;
    VkDescriptorPool *d_hSetPools;
    unsigned long ulNbSetPools, ulNbSets;
    struct
    {
        struct GLI_VK_tdstSetKey_ stKey;
        VkDescriptorSet hSet;
    } a_stKnownSets[C_ulNbKnownSets];
    unsigned long ulNbKnownSets;
};

VkCommandBuffer GLI_VK_g_hCommands;
uint64_t GLI_VK_g_ulSubmission;

static VkPhysicalDeviceMemoryProperties gs_stMemory;
static struct GLI_VK_tdstBlock_ *gs_p_stBlocks;
static struct GLI_VK_tdstSlot_ gs_a_stSlots[C_ulNbSlots], *gs_p_stSlot;
static VkSemaphore gs_hFinished;                /* counts the submissions done */
static uint64_t gs_ulFinished;

/* one more at the end of an array; FALSE: no memory, nothing has changed */
static ACP_tdxBool fn_bGrow(void **p_d_v, unsigned long ulNb, unsigned long ulSize)
{
    void *d_v = SDL_realloc(*p_d_v, (size_t)ulNb * ulSize);

    if (d_v == NULL)
        return FALSE;
    *p_d_v = d_v;
    return TRUE;
}

/* ---- memory ---- */

static VkDeviceSize fn_ulRoundUp(VkDeviceSize ulValue, VkDeviceSize ulStep)
{
    return (ulValue + ulStep - 1) / ulStep * ulStep;
}

static ACP_tdxBool fn_bTakeRange(struct GLI_VK_tdstBlock_ *p_stBlock, VkDeviceSize ulSize, VkDeviceSize ulStep, struct GLI_VK_tdstMemory_ *p_stMemory)
{
    unsigned long i;

    /* taking the middle of a range makes two of it */
    if (p_stBlock->ulNbFree + 1 > p_stBlock->ulMaxFree)
    {
        if (!fn_bGrow((void **)&p_stBlock->d_stFree, p_stBlock->ulMaxFree + 64, sizeof(p_stBlock->d_stFree[0])))
            return FALSE;
        p_stBlock->ulMaxFree += 64;
    }
    for (i = 0; i < p_stBlock->ulNbFree; i++)
    {
        struct GLI_VK_tdstRange_ *p_st = &p_stBlock->d_stFree[i];
        VkDeviceSize ulOffset = fn_ulRoundUp(p_st->ulOffset, ulStep), ulEnd = p_st->ulOffset + p_st->ulSize;

        if (ulOffset + ulSize > ulEnd)
            continue;
        p_stMemory->p_stBlock = p_stBlock;
        p_stMemory->ulOffset = ulOffset;
        p_stMemory->ulSize = ulSize;
        if (ulOffset > p_st->ulOffset)
        {
            p_st->ulSize = ulOffset - p_st->ulOffset;
            if (ulOffset + ulSize == ulEnd)
                return TRUE;
            memmove(p_st + 2, p_st + 1, (p_stBlock->ulNbFree - i - 1) * sizeof(*p_st));
            p_stBlock->ulNbFree++;
            p_st++;
        }
        p_st->ulOffset = ulOffset + ulSize;
        p_st->ulSize = ulEnd - p_st->ulOffset;
        if (p_st->ulSize == 0)
        {
            memmove(p_st, p_st + 1, (p_stBlock->ulNbFree - i - 1) * sizeof(*p_st));
            p_stBlock->ulNbFree--;
        }
        return TRUE;
    }
    return FALSE;
}

static void fn_vFreeBlock(struct GLI_VK_tdstBlock_ *p_stBlock)
{
    struct GLI_VK_tdstBlock_ **p_p_st = &gs_p_stBlocks;

    while (*p_p_st != p_stBlock)
        p_p_st = &(*p_p_st)->p_stNext;
    *p_p_st = p_stBlock->p_stNext;
    M_VK(FreeMemory)(GLI_VK_g_hDevice, p_stBlock->hMemory, NULL);
    SDL_free(p_stBlock->d_stFree);
    SDL_free(p_stBlock);
}

static void fn_vFreeMemory(const struct GLI_VK_tdstMemory_ *p_stMemory)
{
    struct GLI_VK_tdstBlock_ *p_stBlock = p_stMemory->p_stBlock;
    struct GLI_VK_tdstRange_ *d_st;
    unsigned long i;
    ACP_tdxBool bBefore, bBehind;

    if (p_stBlock == NULL)
        return;
    d_st = p_stBlock->d_stFree;
    for (i = 0; i < p_stBlock->ulNbFree && d_st[i].ulOffset < p_stMemory->ulOffset; i++)
        ;
    bBefore = i > 0 && d_st[i - 1].ulOffset + d_st[i - 1].ulSize == p_stMemory->ulOffset;
    bBehind = i < p_stBlock->ulNbFree && p_stMemory->ulOffset + p_stMemory->ulSize == d_st[i].ulOffset;
    if (bBefore && bBehind)
    {
        d_st[i - 1].ulSize += p_stMemory->ulSize + d_st[i].ulSize;
        memmove(&d_st[i], &d_st[i + 1], (p_stBlock->ulNbFree - i - 1) * sizeof(*d_st));
        p_stBlock->ulNbFree--;
    }
    else if (bBefore)
        d_st[i - 1].ulSize += p_stMemory->ulSize;
    else if (bBehind)
    {
        d_st[i].ulOffset = p_stMemory->ulOffset;
        d_st[i].ulSize += p_stMemory->ulSize;
    }
    else
    {
        if (p_stBlock->ulNbFree == p_stBlock->ulMaxFree)
        {
            if (!fn_bGrow((void **)&p_stBlock->d_stFree, p_stBlock->ulMaxFree + 64, sizeof(*d_st)))
                return;                         /* this part is lost until the block goes */
            p_stBlock->ulMaxFree += 64;
            d_st = p_stBlock->d_stFree;
        }
        memmove(&d_st[i + 1], &d_st[i], (p_stBlock->ulNbFree - i) * sizeof(*d_st));
        d_st[i].ulOffset = p_stMemory->ulOffset;
        d_st[i].ulSize = p_stMemory->ulSize;
        p_stBlock->ulNbFree++;
    }
    if (p_stBlock->ulNbFree == 1 && p_stBlock->d_stFree[0].ulSize == p_stBlock->ulSize)
        fn_vFreeBlock(p_stBlock);
}

static struct GLI_VK_tdstBlock_ *fn_p_stCreateBlock(VkDeviceSize ulSize, uint32_t ulType)
{
    VkMemoryAllocateInfo stInfo = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
    struct GLI_VK_tdstBlock_ *p_stBlock = (struct GLI_VK_tdstBlock_ *)SDL_calloc(1, sizeof(*p_stBlock));

    if (p_stBlock == NULL)
        return NULL;
    stInfo.allocationSize = p_stBlock->ulSize = SDL_max(ulSize, C_ulSizeOfBlock);
    stInfo.memoryTypeIndex = p_stBlock->ulType = ulType;
    p_stBlock->d_stFree = (struct GLI_VK_tdstRange_ *)SDL_malloc(64 * sizeof(p_stBlock->d_stFree[0]));
    if (p_stBlock->d_stFree == NULL || M_VK(AllocateMemory)(GLI_VK_g_hDevice, &stInfo, NULL, &p_stBlock->hMemory) != VK_SUCCESS)
    {
        SDL_free(p_stBlock->d_stFree);
        SDL_free(p_stBlock);
        return NULL;
    }
    p_stBlock->ulMaxFree = 64;
    p_stBlock->ulNbFree = 1;
    p_stBlock->d_stFree[0].ulOffset = 0;
    p_stBlock->d_stFree[0].ulSize = p_stBlock->ulSize;
    p_stBlock->p_stNext = gs_p_stBlocks;
    gs_p_stBlocks = p_stBlock;
    if ((gs_stMemory.memoryTypes[ulType].propertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT)
        && M_VK(MapMemory)(GLI_VK_g_hDevice, p_stBlock->hMemory, 0, VK_WHOLE_SIZE, 0, (void **)&p_stBlock->p_ucMapped) != VK_SUCCESS)
    {
        fn_vFreeBlock(p_stBlock);
        return NULL;
    }
    return p_stBlock;
}

static ACP_tdxBool fn_bGetMemoryOfType(const VkMemoryRequirements *p_stNeeds, VkMemoryPropertyFlags ulFlags, struct GLI_VK_tdstMemory_ *p_stMemory)
{
    /* buffers and textures stand side by side */
    VkDeviceSize ulStep = SDL_max(p_stNeeds->alignment, GLI_VK_g_stProperties.limits.bufferImageGranularity);
    VkDeviceSize ulSize = fn_ulRoundUp(p_stNeeds->size, ulStep);
    struct GLI_VK_tdstBlock_ *p_stBlock;
    uint32_t i;

    for (i = 0; i < gs_stMemory.memoryTypeCount; i++)
    {
        if (!(p_stNeeds->memoryTypeBits & (1u << i)) || (gs_stMemory.memoryTypes[i].propertyFlags & ulFlags) != ulFlags)
            continue;
        for (p_stBlock = gs_p_stBlocks; p_stBlock != NULL; p_stBlock = p_stBlock->p_stNext)
            if (p_stBlock->ulType == i && fn_bTakeRange(p_stBlock, ulSize, ulStep, p_stMemory))
                return TRUE;
        p_stBlock = fn_p_stCreateBlock(ulSize, i);
        if (p_stBlock != NULL && fn_bTakeRange(p_stBlock, ulSize, ulStep, p_stMemory))
            return TRUE;
    }
    return FALSE;
}

static ACP_tdxBool fn_bGetMemory(const VkMemoryRequirements *p_stNeeds, VkMemoryPropertyFlags ulWanted, VkMemoryPropertyFlags ulNeeded, struct GLI_VK_tdstMemory_ *p_stMemory)
{
    if (fn_bGetMemoryOfType(p_stNeeds, ulWanted | ulNeeded, p_stMemory) || fn_bGetMemoryOfType(p_stNeeds, ulNeeded, p_stMemory))
        return TRUE;
    GLI_SHR_fn_vSay("no memory, bytes wanted:", (unsigned long)p_stNeeds->size);
    return FALSE;
}

/* ---- buffers and images ---- */

ACP_tdxBool GLI_VK_fn_bCreateBuffer(struct GLI_VK_tdstBuffer_ *p_stBuffer, VkDeviceSize ulSize, VkBufferUsageFlags ulUsage, VkMemoryPropertyFlags ulWanted, VkMemoryPropertyFlags ulNeeded)
{
    VkBufferCreateInfo stInfo = { VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO };
    VkMemoryRequirements stNeeds;

    memset(p_stBuffer, 0, sizeof(*p_stBuffer));
    stInfo.size = ulSize;
    stInfo.usage = ulUsage;
    if (M_VK(CreateBuffer)(GLI_VK_g_hDevice, &stInfo, NULL, &p_stBuffer->hBuffer) != VK_SUCCESS)
        return FALSE;
    M_VK(GetBufferMemoryRequirements)(GLI_VK_g_hDevice, p_stBuffer->hBuffer, &stNeeds);
    if (!fn_bGetMemory(&stNeeds, ulWanted, ulNeeded, &p_stBuffer->stMemory)
        || M_VK(BindBufferMemory)(GLI_VK_g_hDevice, p_stBuffer->hBuffer, p_stBuffer->stMemory.p_stBlock->hMemory, p_stBuffer->stMemory.ulOffset) != VK_SUCCESS)
    {
        GLI_VK_fn_vReleaseBuffer(p_stBuffer);
        return FALSE;
    }
    if (p_stBuffer->stMemory.p_stBlock->p_ucMapped != NULL)
        p_stBuffer->p_ucMapped = p_stBuffer->stMemory.p_stBlock->p_ucMapped + p_stBuffer->stMemory.ulOffset;
    return TRUE;
}

static VkImageAspectFlags fn_ulGetAspect(VkFormat eFormat)
{
    return eFormat == GLI_VK_g_eDepthFormat ? VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
}

VkImageView GLI_VK_fn_hCreateView(VkImage hImage, VkFormat eFormat, unsigned long ulNbLevels, ACP_tdxBool bAlphaIsOne)
{
    VkImageViewCreateInfo stInfo = { VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO };
    VkImageView hView;

    stInfo.image = hImage;
    stInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
    stInfo.format = eFormat;
    if (bAlphaIsOne)
        stInfo.components.a = VK_COMPONENT_SWIZZLE_ONE;
    stInfo.subresourceRange.aspectMask = fn_ulGetAspect(eFormat);
    stInfo.subresourceRange.levelCount = ulNbLevels;
    stInfo.subresourceRange.layerCount = 1;
    return M_VK(CreateImageView)(GLI_VK_g_hDevice, &stInfo, NULL, &hView) == VK_SUCCESS ? hView : VK_NULL_HANDLE;
}

ACP_tdxBool GLI_VK_fn_bCreateImage(struct GLI_VK_tdstImage_ *p_stImage, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulNbLevels, VkFormat eFormat, VkImageUsageFlags ulUsage)
{
    VkImageCreateInfo stInfo = { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO };
    VkMemoryRequirements stNeeds;

    memset(p_stImage, 0, sizeof(*p_stImage));
    stInfo.imageType = VK_IMAGE_TYPE_2D;
    stInfo.format = eFormat;
    stInfo.extent.width = ulWidth;
    stInfo.extent.height = ulHeight;
    stInfo.extent.depth = 1;
    stInfo.mipLevels = ulNbLevels;
    stInfo.arrayLayers = 1;
    stInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    stInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    stInfo.usage = ulUsage;
    if (M_VK(CreateImage)(GLI_VK_g_hDevice, &stInfo, NULL, &p_stImage->hImage) != VK_SUCCESS)
        return FALSE;
    M_VK(GetImageMemoryRequirements)(GLI_VK_g_hDevice, p_stImage->hImage, &stNeeds);
    if (fn_bGetMemory(&stNeeds, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, 0, &p_stImage->stMemory)
        && M_VK(BindImageMemory)(GLI_VK_g_hDevice, p_stImage->hImage, p_stImage->stMemory.p_stBlock->hMemory, p_stImage->stMemory.ulOffset) == VK_SUCCESS)
    {
        if (!(ulUsage & (VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT)))
            return TRUE;
        p_stImage->hView = GLI_VK_fn_hCreateView(p_stImage->hImage, eFormat, 1, FALSE);
        if (p_stImage->hView != VK_NULL_HANDLE)
            return TRUE;
    }
    GLI_VK_fn_vReleaseImage(p_stImage);
    return FALSE;
}

static void fn_vDestroy(const struct GLI_VK_tdstGarbage_ *p_st)
{
    M_VK(DestroyImageView)(GLI_VK_g_hDevice, p_st->hView, NULL);        /* 0 is left out */
    M_VK(DestroyImage)(GLI_VK_g_hDevice, p_st->hImage, NULL);
    M_VK(DestroyBuffer)(GLI_VK_g_hDevice, p_st->hBuffer, NULL);
    fn_vFreeMemory(&p_st->stMemory);
}

static void fn_vThrowAway(const struct GLI_VK_tdstGarbage_ *p_st)
{
    struct GLI_VK_tdstSlot_ *p_stSlot = gs_p_stSlot;

    if (p_stSlot->ulNbGarbage == p_stSlot->ulMaxGarbage)
    {
        if (!fn_bGrow((void **)&p_stSlot->d_stGarbage, p_stSlot->ulMaxGarbage + 256, sizeof(*p_st)))
        {
            M_VK(DeviceWaitIdle)(GLI_VK_g_hDevice);
            GLI_SHR_fn_vSay("no memory for what is released, kept:", p_stSlot->ulNbGarbage);
            return;
        }
        p_stSlot->ulMaxGarbage += 256;
    }
    p_stSlot->d_stGarbage[p_stSlot->ulNbGarbage++] = *p_st;
}

void GLI_VK_fn_vReleaseBuffer(struct GLI_VK_tdstBuffer_ *p_stBuffer)
{
    struct GLI_VK_tdstGarbage_ st = { 0 };

    st.hBuffer = p_stBuffer->hBuffer;
    st.stMemory = p_stBuffer->stMemory;
    fn_vThrowAway(&st);
    memset(p_stBuffer, 0, sizeof(*p_stBuffer));
}

void GLI_VK_fn_vReleaseImage(struct GLI_VK_tdstImage_ *p_stImage)
{
    struct GLI_VK_tdstGarbage_ st = { 0 };

    if (p_stImage->hImage == VK_NULL_HANDLE)
        return;
    st.hImage = p_stImage->hImage;
    st.hView = p_stImage->hView;
    st.stMemory = p_stImage->stMemory;
    fn_vThrowAway(&st);
    memset(p_stImage, 0, sizeof(*p_stImage));
}

void GLI_VK_fn_vReleaseView(VkImageView hView)
{
    struct GLI_VK_tdstGarbage_ st = { 0 };

    st.hView = hView;
    if (hView != VK_NULL_HANDLE)
        fn_vThrowAway(&st);
}

/* waits for everything before; the same layout again: what was written can be seen */
void GLI_VK_fn_vSetLayout(VkCommandBuffer hCommands, struct GLI_VK_tdstImage_ *p_stImage, VkImageLayout eLayout)
{
    VkImageMemoryBarrier2 stBarrier = { VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2 };
    VkDependencyInfo stInfo = { VK_STRUCTURE_TYPE_DEPENDENCY_INFO };

    stBarrier.srcStageMask = stBarrier.dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    stBarrier.srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT;
    stBarrier.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
    stBarrier.oldLayout = p_stImage->eLayout;
    stBarrier.newLayout = eLayout;
    stBarrier.srcQueueFamilyIndex = stBarrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    stBarrier.image = p_stImage->hImage;
    stBarrier.subresourceRange.aspectMask = eLayout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL ? fn_ulGetAspect(GLI_VK_g_eDepthFormat) : VK_IMAGE_ASPECT_COLOR_BIT;
    stBarrier.subresourceRange.levelCount = VK_REMAINING_MIP_LEVELS;
    stBarrier.subresourceRange.layerCount = 1;
    stInfo.imageMemoryBarrierCount = 1;
    stInfo.pImageMemoryBarriers = &stBarrier;
    M_VK(CmdPipelineBarrier2)(hCommands, &stInfo);
    p_stImage->eLayout = eLayout;
}

/* ---- data on its way ---- */

void *GLI_VK_fn_p_vGetUpload(VkDeviceSize ulSize, VkBuffer *p_hBuffer, VkDeviceSize *p_ulOffset)
{
    struct GLI_VK_tdstSlot_ *p_stSlot = gs_p_stSlot;
    VkDeviceSize ulStep = SDL_max(GLI_VK_g_stProperties.limits.minUniformBufferOffsetAlignment, 16);
    struct GLI_VK_tdstUpload_ *p_st;

    ulSize = fn_ulRoundUp(ulSize, ulStep);
    while (p_stSlot->ulUpload < p_stSlot->ulNbUploads)
    {
        p_st = &p_stSlot->d_stUploads[p_stSlot->ulUpload];
        if (p_st->ulUsed + ulSize <= p_st->ulSize)
        {
            *p_hBuffer = p_st->stBuffer.hBuffer;
            *p_ulOffset = p_st->ulUsed;
            p_st->ulUsed += ulSize;
            return p_st->stBuffer.p_ucMapped + *p_ulOffset;
        }
        p_stSlot->ulUpload++;
    }
    if (!fn_bGrow((void **)&p_stSlot->d_stUploads, p_stSlot->ulNbUploads + 1, sizeof(*p_st)))
        return NULL;
    p_st = &p_stSlot->d_stUploads[p_stSlot->ulNbUploads];
    p_st->ulSize = SDL_max(ulSize, C_ulSizeOfUpload);
    if (!GLI_VK_fn_bCreateBuffer(&p_st->stBuffer, p_st->ulSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, 0,
                                 VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
        return NULL;
    p_stSlot->ulNbUploads++;
    p_st->ulUsed = ulSize;
    *p_hBuffer = p_st->stBuffer.hBuffer;
    *p_ulOffset = 0;
    return p_st->stBuffer.p_ucMapped;
}

VkCommandBuffer GLI_VK_fn_hGetUploadCommands(void)
{
    return gs_p_stSlot->hUploads;
}

/* ---- what a draw reads: the two blocks (their places come with the draw) and the textures ---- */

static VkDescriptorSet fn_hCreateSet(VkDescriptorSetLayout hLayout, const struct GLI_VK_tdstSetKey_ *p_stKey)
{
    struct GLI_VK_tdstSlot_ *p_stSlot = gs_p_stSlot;
    unsigned long ulPool = p_stSlot->ulNbSets / C_ulNbSetsOfPool, i;
    VkDescriptorSetAllocateInfo stInfo = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO };
    VkDescriptorBufferInfo a2_stBlocks[2];
    VkDescriptorImageInfo a_stTextures[GLI_SHR_C_ulNbStages];
    VkWriteDescriptorSet a2_stWrites[2];
    VkDescriptorSet hSet;

    if (ulPool == p_stSlot->ulNbSetPools)
    {
        VkDescriptorPoolSize a2_stSizes[2] = { { VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 2 * C_ulNbSetsOfPool },
                                               { VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, GLI_SHR_C_ulNbStages * C_ulNbSetsOfPool } };
        VkDescriptorPoolCreateInfo stPool = { VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO };

        stPool.maxSets = C_ulNbSetsOfPool;
        stPool.poolSizeCount = 2;
        stPool.pPoolSizes = a2_stSizes;
        if (!fn_bGrow((void **)&p_stSlot->d_hSetPools, ulPool + 1, sizeof(VkDescriptorPool))
            || M_VK(CreateDescriptorPool)(GLI_VK_g_hDevice, &stPool, NULL, &p_stSlot->d_hSetPools[ulPool]) != VK_SUCCESS)
            return VK_NULL_HANDLE;
        p_stSlot->ulNbSetPools++;
    }
    stInfo.descriptorPool = p_stSlot->d_hSetPools[ulPool];
    stInfo.descriptorSetCount = 1;
    stInfo.pSetLayouts = &hLayout;
    if (M_VK(AllocateDescriptorSets)(GLI_VK_g_hDevice, &stInfo, &hSet) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    p_stSlot->ulNbSets++;
    memset(a2_stWrites, 0, sizeof(a2_stWrites));
    for (i = 0; i < 2; i++)
    {
        a2_stBlocks[i].buffer = p_stKey->a2_hBlocks[i];
        a2_stBlocks[i].offset = 0;
        a2_stBlocks[i].range = i == 0 ? sizeof(struct GLI_SHR_tdstDrawBlock_) : sizeof(struct GLI_SHR_tdstLightBlock_);
        a2_stWrites[i].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        a2_stWrites[i].dstSet = hSet;
    }
    for (i = 0; i < GLI_SHR_C_ulNbStages; i++)
    {
        a_stTextures[i].sampler = p_stKey->a_hSamplers[i];
        a_stTextures[i].imageView = p_stKey->a_hViews[i];
        a_stTextures[i].imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    }
    a2_stWrites[0].descriptorCount = 2;
    a2_stWrites[0].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
    a2_stWrites[0].pBufferInfo = a2_stBlocks;
    a2_stWrites[1].dstBinding = 2;
    a2_stWrites[1].descriptorCount = 1;
    a2_stWrites[1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    M_VK(UpdateDescriptorSets)(GLI_VK_g_hDevice, 1, a2_stWrites, 0, NULL);
    for (i = 0; i < GLI_SHR_C_ulNbStages; i++)
    {
        a2_stWrites[1].dstBinding = 2 + i;
        a2_stWrites[1].pImageInfo = &a_stTextures[i];
        M_VK(UpdateDescriptorSets)(GLI_VK_g_hDevice, 1, &a2_stWrites[1], 0, NULL);
    }
    return hSet;
}

VkDescriptorSet GLI_VK_fn_hGetDescriptorSet(VkDescriptorSetLayout hLayout, const VkBuffer a2_hBlocks[2], const VkImageView a_hViews[GLI_SHR_C_ulNbStages], const VkSampler a_hSamplers[GLI_SHR_C_ulNbStages])
{
    struct GLI_VK_tdstSlot_ *p_stSlot = gs_p_stSlot;
    struct GLI_VK_tdstSetKey_ stKey;
    const uint32_t *a_ulKey = (const uint32_t *)&stKey;
    uint32_t ulHash = 2166136261u;
    unsigned long i;

    memset(&stKey, 0, sizeof(stKey));
    memcpy(stKey.a2_hBlocks, a2_hBlocks, sizeof(stKey.a2_hBlocks));
    memcpy(stKey.a_hViews, a_hViews, sizeof(stKey.a_hViews));
    memcpy(stKey.a_hSamplers, a_hSamplers, sizeof(stKey.a_hSamplers));
    for (i = 0; i < sizeof(stKey) / sizeof(uint32_t); i++)
        ulHash = (ulHash ^ a_ulKey[i] ^ (a_ulKey[i] >> 15)) * 16777619u;
    for (i = (ulHash ^ (ulHash >> 16)) % C_ulNbKnownSets; p_stSlot->a_stKnownSets[i].hSet != VK_NULL_HANDLE; i = (i + 1) % C_ulNbKnownSets)
        if (!memcmp(&p_stSlot->a_stKnownSets[i].stKey, &stKey, sizeof(stKey)))
            return p_stSlot->a_stKnownSets[i].hSet;
    if (p_stSlot->ulNbKnownSets >= C_ulNbKnownSets * 3 / 4)     /* one place stays empty: the search ends there */
        return fn_hCreateSet(hLayout, &stKey);
    p_stSlot->a_stKnownSets[i].hSet = fn_hCreateSet(hLayout, &stKey);
    p_stSlot->a_stKnownSets[i].stKey = stKey;
    p_stSlot->ulNbKnownSets++;
    return p_stSlot->a_stKnownSets[i].hSet;
}

/* ---- submissions ---- */

uint64_t GLI_VK_fn_ulGetFinished(void)
{
    M_VK(GetSemaphoreCounterValue)(GLI_VK_g_hDevice, gs_hFinished, &gs_ulFinished);
    return gs_ulFinished;
}

static void fn_vWaitFor(uint64_t ulSubmission)
{
    VkSemaphoreWaitInfo stInfo = { VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO };

    stInfo.semaphoreCount = 1;
    stInfo.pSemaphores = &gs_hFinished;
    stInfo.pValues = &ulSubmission;
    M_VK(WaitSemaphores)(GLI_VK_g_hDevice, &stInfo, UINT64_MAX);
}

/* the card has done with everything of the slot */
static void fn_vEmptySlot(struct GLI_VK_tdstSlot_ *p_stSlot)
{
    unsigned long i, ulNb = p_stSlot->ulNbUploads;

    for (i = 0; i < p_stSlot->ulNbGarbage; i++)
        fn_vDestroy(&p_stSlot->d_stGarbage[i]);
    p_stSlot->ulNbGarbage = 0;
    p_stSlot->ulNbUploads = 0;
    for (i = 0; i < ulNb; i++)
    {
        struct GLI_VK_tdstUpload_ *p_st = &p_stSlot->d_stUploads[i];

        if (p_stSlot->ulNbUploads < C_ulNbUploadsKept && p_st->ulSize == C_ulSizeOfUpload)
        {
            p_st->ulUsed = 0;
            p_stSlot->d_stUploads[p_stSlot->ulNbUploads++] = *p_st;
            continue;
        }
        M_VK(DestroyBuffer)(GLI_VK_g_hDevice, p_st->stBuffer.hBuffer, NULL);
        fn_vFreeMemory(&p_st->stBuffer.stMemory);
    }
    p_stSlot->ulUpload = 0;
    for (i = 0; i < p_stSlot->ulNbSetPools; i++)
        M_VK(ResetDescriptorPool)(GLI_VK_g_hDevice, p_stSlot->d_hSetPools[i], 0);
    p_stSlot->ulNbSets = 0;
    if (p_stSlot->ulNbKnownSets != 0)
        memset(p_stSlot->a_stKnownSets, 0, sizeof(p_stSlot->a_stKnownSets));
    p_stSlot->ulNbKnownSets = 0;
    M_VK(ResetCommandPool)(GLI_VK_g_hDevice, p_stSlot->hPool, 0);
}

static void fn_vBeginSubmission(void)
{
    VkCommandBufferBeginInfo stInfo = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };

    GLI_VK_g_ulSubmission++;
    gs_p_stSlot = &gs_a_stSlots[GLI_VK_g_ulSubmission % C_ulNbSlots];
    fn_vWaitFor(gs_p_stSlot->ulSubmission);
    fn_vEmptySlot(gs_p_stSlot);
    gs_p_stSlot->ulSubmission = GLI_VK_g_ulSubmission;
    stInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    M_VK(BeginCommandBuffer)(gs_p_stSlot->hUploads, &stInfo);
    M_VK(BeginCommandBuffer)(gs_p_stSlot->hDraws, &stInfo);
    GLI_VK_g_hCommands = gs_p_stSlot->hDraws;
    GLI_SHR_g_stStates.ulChanged = GLI_SHR_E_ChangedAll;        /* commands know nothing of those before them */
}

void GLI_VK_fn_vSubmit(VkSemaphore hWaitFor, VkSemaphore hSignal, ACP_tdxBool bWait)
{
    VkMemoryBarrier2 stBarrier = { VK_STRUCTURE_TYPE_MEMORY_BARRIER_2 };
    VkDependencyInfo stDependency = { VK_STRUCTURE_TYPE_DEPENDENCY_INFO };
    VkSemaphoreSubmitInfo stWaitFor = { VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO }, a2_stSignals[2] = { { VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO }, { VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO } };
    VkCommandBufferSubmitInfo a2_stCommands[2] = { { VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO }, { VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO } };
    VkSubmitInfo2 stInfo = { VK_STRUCTURE_TYPE_SUBMIT_INFO_2 };
    VkResult eResult;

    GLI_VK_fn_vEndRendering();
    /* the buffers copied; the textures have their layouts */
    stBarrier.srcStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
    stBarrier.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    stBarrier.dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    stBarrier.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
    stDependency.memoryBarrierCount = 1;
    stDependency.pMemoryBarriers = &stBarrier;
    M_VK(CmdPipelineBarrier2)(gs_p_stSlot->hUploads, &stDependency);
    M_VK(EndCommandBuffer)(gs_p_stSlot->hUploads);
    M_VK(EndCommandBuffer)(gs_p_stSlot->hDraws);

    a2_stCommands[0].commandBuffer = gs_p_stSlot->hUploads;
    a2_stCommands[1].commandBuffer = gs_p_stSlot->hDraws;
    stInfo.commandBufferInfoCount = 2;
    stInfo.pCommandBufferInfos = a2_stCommands;
    stWaitFor.semaphore = hWaitFor;
    stWaitFor.stageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
    stInfo.waitSemaphoreInfoCount = hWaitFor != VK_NULL_HANDLE;
    stInfo.pWaitSemaphoreInfos = &stWaitFor;
    a2_stSignals[0].semaphore = gs_hFinished;
    a2_stSignals[0].value = GLI_VK_g_ulSubmission;
    a2_stSignals[0].stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    a2_stSignals[1].semaphore = hSignal;
    a2_stSignals[1].stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    stInfo.signalSemaphoreInfoCount = hSignal != VK_NULL_HANDLE ? 2 : 1;
    stInfo.pSignalSemaphoreInfos = a2_stSignals;
    eResult = M_VK(QueueSubmit2)(GLI_VK_g_hQueue, 1, &stInfo, VK_NULL_HANDLE);
    if (eResult != VK_SUCCESS)
    {
        /* the driver of the card has given up: nothing will ever be finished again */
        SDL_LogCritical(SDL_LOG_CATEGORY_RENDER, "Vulkan submission: error %d", eResult);
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Rayman 3", "The graphics card has stopped (Vulkan).", NULL);
        exit(-1);
    }
    if (bWait)
        fn_vWaitFor(GLI_VK_g_ulSubmission);
    fn_vBeginSubmission();
}

ACP_tdxBool GLI_VK_fn_bInitMemory(void)
{
    VkSemaphoreTypeCreateInfo stType = { VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO };
    VkSemaphoreCreateInfo stSemaphore = { VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };
    VkCommandPoolCreateInfo stPool = { VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO };
    VkCommandBufferAllocateInfo stCommands = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO };
    int i;

    M_VK(GetPhysicalDeviceMemoryProperties)(GLI_VK_g_hPhysicalDevice, &gs_stMemory);
    stType.semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE;
    stSemaphore.pNext = &stType;
    if (M_VK(CreateSemaphore)(GLI_VK_g_hDevice, &stSemaphore, NULL, &gs_hFinished) != VK_SUCCESS)
        return FALSE;
    stPool.queueFamilyIndex = GLI_VK_g_ulQueueFamily;
    stCommands.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    stCommands.commandBufferCount = 1;
    for (i = 0; i < C_ulNbSlots; i++)
    {
        if (M_VK(CreateCommandPool)(GLI_VK_g_hDevice, &stPool, NULL, &gs_a_stSlots[i].hPool) != VK_SUCCESS)
            return FALSE;
        stCommands.commandPool = gs_a_stSlots[i].hPool;
        if (M_VK(AllocateCommandBuffers)(GLI_VK_g_hDevice, &stCommands, &gs_a_stSlots[i].hUploads) != VK_SUCCESS
            || M_VK(AllocateCommandBuffers)(GLI_VK_g_hDevice, &stCommands, &gs_a_stSlots[i].hDraws) != VK_SUCCESS)
            return FALSE;
    }
    fn_vBeginSubmission();
    return TRUE;
}

/* the card is idle and everything else has been thrown away */
void GLI_VK_fn_vReleaseMemory(void)
{
    unsigned long i, j;

    for (i = 0; i < C_ulNbSlots; i++)
    {
        struct GLI_VK_tdstSlot_ *p_stSlot = &gs_a_stSlots[i];

        if (p_stSlot->hPool != VK_NULL_HANDLE)
            fn_vEmptySlot(p_stSlot);
        for (j = 0; j < p_stSlot->ulNbUploads; j++)
        {
            M_VK(DestroyBuffer)(GLI_VK_g_hDevice, p_stSlot->d_stUploads[j].stBuffer.hBuffer, NULL);
            fn_vFreeMemory(&p_stSlot->d_stUploads[j].stBuffer.stMemory);
        }
        for (j = 0; j < p_stSlot->ulNbSetPools; j++)
            M_VK(DestroyDescriptorPool)(GLI_VK_g_hDevice, p_stSlot->d_hSetPools[j], NULL);
        M_VK(DestroyCommandPool)(GLI_VK_g_hDevice, p_stSlot->hPool, NULL);
        SDL_free(p_stSlot->d_stUploads);
        SDL_free(p_stSlot->d_stGarbage);
        SDL_free(p_stSlot->d_hSetPools);
    }
    memset(gs_a_stSlots, 0, sizeof(gs_a_stSlots));
    gs_p_stSlot = NULL;
    GLI_VK_g_hCommands = NULL;
    GLI_VK_g_ulSubmission = gs_ulFinished = 0;
    M_VK(DestroySemaphore)(GLI_VK_g_hDevice, gs_hFinished, NULL);
    gs_hFinished = VK_NULL_HANDLE;
    while (gs_p_stBlocks != NULL)
        fn_vFreeBlock(gs_p_stBlocks);
}
