/* vk_buf.c : buffers of vertices and indices.
   Those the game reads again have a copy of its own here and are in the memory of the card, sent before the next draw from them: loading
   a level, the game locks the whole buffer for every object it adds. The others
   are written directly; whoever writes one anew while the card may still draw from it gets another part of memory. */
#include <string.h>
#include "GliVKvf/GliVKvf.h"

struct GLI_VK_tdstPart_
{
    struct GLI_VK_tdstBuffer_ stBuffer;
    uint64_t ulDrawn;                           /* the last submission whose draws need it */
};

struct GLI_tdstDriverBuffer_
{
    struct GLI_tdstDriverBuffer_ *p_stNext, *p_stPrevious;
    unsigned long ulSize;
    VkBufferUsageFlags ulUsage;
    struct GLI_VK_tdstPart_ *d_stParts;         /* one when there is p_ucCopy */
    unsigned long ulNbParts, ulPart;
    unsigned char *p_ucCopy;
    unsigned long ulChangedBegin, ulChangedEnd; /* of p_ucCopy, not sent yet; end 0: nothing */
};

static struct GLI_tdstDriverBuffer_ *gs_p_stBuffers;

static ACP_tdxBool fn_bAddPart(struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    struct GLI_VK_tdstPart_ *d_st = (struct GLI_VK_tdstPart_ *)SDL_realloc(p_stBuffer->d_stParts, (p_stBuffer->ulNbParts + 1) * sizeof(*d_st));
    ACP_tdxBool bDirect = p_stBuffer->p_ucCopy == NULL;

    if (d_st == NULL)
        return FALSE;
    p_stBuffer->d_stParts = d_st;
    d_st[p_stBuffer->ulNbParts].ulDrawn = 0;
    if (!GLI_VK_fn_bCreateBuffer(&d_st[p_stBuffer->ulNbParts].stBuffer, p_stBuffer->ulSize, p_stBuffer->ulUsage, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                                 bDirect ? VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT : 0))
        return FALSE;
    p_stBuffer->ulPart = p_stBuffer->ulNbParts++;
    return TRUE;
}

static struct GLI_tdstDriverBuffer_ *fn_p_stCreateBuffer(unsigned long ulSize, VkBufferUsageFlags ulUsage, ACP_tdxBool bCanBeRead)
{
    struct GLI_tdstDriverBuffer_ *p_stBuffer = (struct GLI_tdstDriverBuffer_ *)SDL_calloc(1, sizeof(struct GLI_tdstDriverBuffer_));

    if (p_stBuffer == NULL)
        return NULL;
    p_stBuffer->ulSize = ulSize;
    p_stBuffer->ulUsage = ulUsage | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    if ((bCanBeRead && (p_stBuffer->p_ucCopy = (unsigned char *)SDL_calloc(1, ulSize)) == NULL) || !fn_bAddPart(p_stBuffer))
    {
        SDL_free(p_stBuffer->p_ucCopy);
        SDL_free(p_stBuffer->d_stParts);
        SDL_free(p_stBuffer);
        return NULL;
    }
    p_stBuffer->p_stNext = gs_p_stBuffers;
    if (gs_p_stBuffers != NULL)
        gs_p_stBuffers->p_stPrevious = p_stBuffer;
    gs_p_stBuffers = p_stBuffer;
    return p_stBuffer;
}

struct GLI_tdstDriverBuffer_ *GLI_VK_fn_p_stCreateVertexBuffer(unsigned long ulSize, unsigned long ulFormat, ACP_tdxBool bCanBeRead)
{
    return fn_p_stCreateBuffer(ulSize, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, bCanBeRead);
}

struct GLI_tdstDriverBuffer_ *GLI_VK_fn_p_stCreateIndexBuffer(unsigned long ulSize, ACP_tdxBool bCanBeRead)
{
    return fn_p_stCreateBuffer(ulSize, VK_BUFFER_USAGE_INDEX_BUFFER_BIT, bCanBeRead);
}

static void fn_vReleaseParts(struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    unsigned long i;

    for (i = 0; i < p_stBuffer->ulNbParts; i++)
        GLI_VK_fn_vReleaseBuffer(&p_stBuffer->d_stParts[i].stBuffer);
    p_stBuffer->ulNbParts = 0;
}

void GLI_VK_fn_vReleaseDriverBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    GLI_SHR_fn_vForgetBuffer(p_stBuffer);
    fn_vReleaseParts(p_stBuffer);               /* none when the device has gone before */
    if (p_stBuffer->p_stPrevious != NULL)
        p_stBuffer->p_stPrevious->p_stNext = p_stBuffer->p_stNext;
    else
        gs_p_stBuffers = p_stBuffer->p_stNext;
    if (p_stBuffer->p_stNext != NULL)
        p_stBuffer->p_stNext->p_stPrevious = p_stBuffer->p_stPrevious;
    SDL_free(p_stBuffer->d_stParts);
    SDL_free(p_stBuffer->p_ucCopy);
    SDL_free(p_stBuffer);
}

/* the device goes; the game still has them */
void GLI_VK_fn_vReleaseBuffers(void)
{
    struct GLI_tdstDriverBuffer_ *p_st;

    for (p_st = gs_p_stBuffers; p_st != NULL; p_st = p_st->p_stNext)
        fn_vReleaseParts(p_st);
}

VkBuffer GLI_VK_fn_hUseBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    struct GLI_VK_tdstPart_ *p_stPart;

    if (p_stBuffer == NULL || p_stBuffer->ulNbParts == 0)
        return VK_NULL_HANDLE;
    p_stPart = &p_stBuffer->d_stParts[p_stBuffer->ulPart];
    p_stPart->ulDrawn = GLI_VK_g_ulSubmission;
    return p_stPart->stBuffer.hBuffer;
}

unsigned long GLI_VK_fn_ulGetBufferSize(struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    return p_stBuffer->ulSize;
}

/* a part the card has done with */
static ACP_tdxBool fn_bTakeFreePart(struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    static uint64_t s_ulFinished;
    unsigned long i, ulPart;
    int iTry;

    /* asking the card only when what is known does not do */
    for (iTry = 0; iTry < 2; iTry++)
    {
        if (iTry == 1 || s_ulFinished >= GLI_VK_g_ulSubmission)         /* a new device counts anew */
            s_ulFinished = GLI_VK_fn_ulGetFinished();
        for (i = 0; i < p_stBuffer->ulNbParts; i++)
        {
            ulPart = (p_stBuffer->ulPart + i) % p_stBuffer->ulNbParts;
            if (p_stBuffer->d_stParts[ulPart].ulDrawn <= s_ulFinished)
            {
                p_stBuffer->ulPart = ulPart;
                return TRUE;
            }
        }
    }
    return fn_bAddPart(p_stBuffer);
}

void *GLI_VK_fn_p_vLockBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned long ulOffset, unsigned long ulSize, enum GLI_tdeLock_ eLock)
{
    unsigned long ulPart;

    if (ulOffset >= p_stBuffer->ulSize || p_stBuffer->ulNbParts == 0)
        return NULL;
    if (ulSize == 0 || ulSize > p_stBuffer->ulSize - ulOffset)
        ulSize = p_stBuffer->ulSize - ulOffset;
    if (p_stBuffer->p_ucCopy != NULL)
    {
        if (eLock != GLI_E_LockReadOnly)
        {
            p_stBuffer->ulChangedBegin = p_stBuffer->ulChangedEnd == 0 ? ulOffset : SDL_min(p_stBuffer->ulChangedBegin, ulOffset);
            p_stBuffer->ulChangedEnd = SDL_max(p_stBuffer->ulChangedEnd, ulOffset + ulSize);
        }
        return p_stBuffer->p_ucCopy + ulOffset;
    }
    ulPart = p_stBuffer->ulPart;
    if (eLock == GLI_E_LockDiscard || eLock == GLI_E_LockKeep)
    {
        if (!fn_bTakeFreePart(p_stBuffer))
            return NULL;
        if (p_stBuffer->ulPart != ulPart)
        {
            if (eLock == GLI_E_LockKeep)
                memcpy(p_stBuffer->d_stParts[p_stBuffer->ulPart].stBuffer.p_ucMapped, p_stBuffer->d_stParts[ulPart].stBuffer.p_ucMapped, p_stBuffer->ulSize);
            GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedVertices;
        }
    }
    return p_stBuffer->d_stParts[p_stBuffer->ulPart].stBuffer.p_ucMapped + ulOffset;
}

ACP_tdxBool GLI_VK_fn_bUnlockBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    if (p_stBuffer->ulChangedEnd != 0)
        GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedVertices;
    return TRUE;
}

/* before drawing from it: what has been written since the last time */
void GLI_VK_fn_vSendBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    VkMemoryBarrier2 stBarrier = { VK_STRUCTURE_TYPE_MEMORY_BARRIER_2 };
    VkDependencyInfo stInfo = { VK_STRUCTURE_TYPE_DEPENDENCY_INFO };
    VkCommandBuffer hCommands = GLI_VK_fn_hGetUploadCommands();
    VkBufferCopy stCopy;
    VkBuffer hUpload;
    void *p_vUpload;

    if (p_stBuffer == NULL || p_stBuffer->ulChangedEnd == 0 || p_stBuffer->ulNbParts == 0)
        return;
    stCopy.dstOffset = p_stBuffer->ulChangedBegin;
    stCopy.size = p_stBuffer->ulChangedEnd - p_stBuffer->ulChangedBegin;
    p_vUpload = GLI_VK_fn_p_vGetUpload(stCopy.size, &hUpload, &stCopy.srcOffset);
    if (p_vUpload == NULL)
        return;                                 /* the next draw tries again */
    memcpy(p_vUpload, p_stBuffer->p_ucCopy + p_stBuffer->ulChangedBegin, (size_t)stCopy.size);
    p_stBuffer->ulChangedEnd = 0;
    /* the draws already asked for want what is there now */
    if (p_stBuffer->d_stParts[0].ulDrawn == GLI_VK_g_ulSubmission)
    {
        GLI_VK_fn_vEndRendering();
        hCommands = GLI_VK_g_hCommands;
    }
    stBarrier.srcStageMask = stBarrier.dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    stBarrier.srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT;
    stBarrier.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
    stInfo.memoryBarrierCount = 1;
    stInfo.pMemoryBarriers = &stBarrier;
    M_VK(CmdPipelineBarrier2)(hCommands, &stInfo);
    M_VK(CmdCopyBuffer)(hCommands, hUpload, p_stBuffer->d_stParts[0].stBuffer.hBuffer, 1, &stCopy);
    if (hCommands == GLI_VK_g_hCommands)
        M_VK(CmdPipelineBarrier2)(hCommands, &stInfo);
}
