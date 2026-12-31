/* GliVKvf.h : the Vulkan 1.3 driver (GLI_g_stDriverVK), inside */
#ifndef __GLIVKVF_H__
#define __GLIVKVF_H__

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>
#include <SDL3/SDL.h>
#include "GliShared/GLI_FixedFunction.h"

/* all of Vulkan the driver uses; SDL loads the library */
#define GLI_VK_M_GLOBAL_FUNCTIONS \
    M(CreateInstance) M(EnumerateInstanceVersion)
#define GLI_VK_M_INSTANCE_FUNCTIONS \
    M(CreateDevice) M(DestroyInstance) M(DestroySurfaceKHR) M(EnumerateDeviceExtensionProperties) M(EnumeratePhysicalDevices) \
    M(GetDeviceProcAddr) M(GetPhysicalDeviceFeatures2) M(GetPhysicalDeviceFormatProperties) M(GetPhysicalDeviceMemoryProperties) \
    M(GetPhysicalDeviceProperties) M(GetPhysicalDeviceQueueFamilyProperties) M(GetPhysicalDeviceSurfaceCapabilitiesKHR) \
    M(GetPhysicalDeviceSurfaceFormatsKHR) M(GetPhysicalDeviceSurfacePresentModesKHR) M(GetPhysicalDeviceSurfaceSupportKHR)
#define GLI_VK_M_DEVICE_FUNCTIONS \
    M(AcquireNextImageKHR) M(AllocateCommandBuffers) M(AllocateDescriptorSets) M(AllocateMemory) M(BeginCommandBuffer) M(BindBufferMemory) \
    M(BindImageMemory) M(CmdBeginRendering) M(CmdBindDescriptorSets) M(CmdBindIndexBuffer) M(CmdBindPipeline) M(CmdBindVertexBuffers2) \
    M(CmdBlitImage) M(CmdClearAttachments) M(CmdClearColorImage) M(CmdCopyBuffer) M(CmdCopyBufferToImage) M(CmdCopyImageToBuffer) M(CmdDraw) \
    M(CmdDrawIndexed) M(CmdEndRendering) M(CmdPipelineBarrier2) M(CmdSetCullMode) M(CmdSetDepthCompareOp) M(CmdSetDepthTestEnable) \
    M(CmdSetDepthWriteEnable) M(CmdSetPrimitiveTopology) M(CmdSetScissor) M(CmdSetStencilCompareMask) M(CmdSetStencilOp) \
    M(CmdSetStencilReference) M(CmdSetStencilTestEnable) M(CmdSetStencilWriteMask) M(CmdSetViewport) M(CreateBuffer) M(CreateCommandPool) \
    M(CreateDescriptorPool) M(CreateDescriptorSetLayout) M(CreateGraphicsPipelines) M(CreateImage) M(CreateImageView) M(CreatePipelineCache) M(CreatePipelineLayout) \
    M(CreateSampler) M(CreateSemaphore) M(CreateShaderModule) M(CreateSwapchainKHR) M(DestroyBuffer) M(DestroyCommandPool) \
    M(DestroyDescriptorPool) M(DestroyDescriptorSetLayout) M(DestroyDevice) M(DestroyImage) M(DestroyImageView) M(DestroyPipeline) \
    M(DestroyPipelineCache) M(DestroyPipelineLayout) M(DestroySampler) M(DestroySemaphore) M(DestroyShaderModule) M(DestroySwapchainKHR) M(DeviceWaitIdle) \
    M(EndCommandBuffer) M(FreeMemory) M(GetBufferMemoryRequirements) M(GetDeviceQueue) M(GetImageMemoryRequirements) \
    M(GetSemaphoreCounterValue) M(GetSwapchainImagesKHR) M(MapMemory) M(QueuePresentKHR) M(QueueSubmit2) M(ResetCommandPool) \
    M(ResetDescriptorPool) M(UpdateDescriptorSets) M(WaitSemaphores)

struct GLI_VK_tdstFunctions_
{
#define M(Name) PFN_vk##Name p_fn_##Name;
    GLI_VK_M_GLOBAL_FUNCTIONS
    GLI_VK_M_INSTANCE_FUNCTIONS
    GLI_VK_M_DEVICE_FUNCTIONS
#undef M
};
#define M_VK(Name) GLI_VK_g_stFunctions.p_fn_##Name

/* a part of a block of memory */
struct GLI_VK_tdstMemory_
{
    struct GLI_VK_tdstBlock_ *p_stBlock;        /* NULL: none */
    VkDeviceSize ulOffset, ulSize;
};

struct GLI_VK_tdstBuffer_
{
    VkBuffer hBuffer;
    struct GLI_VK_tdstMemory_ stMemory;
    unsigned char *p_ucMapped;                  /* NULL when only the card reaches it */
};

struct GLI_VK_tdstImage_
{
    VkImage hImage;
    VkImageView hView;                          /* to draw into it */
    struct GLI_VK_tdstMemory_ stMemory;
    VkImageLayout eLayout;
};

/* everything is kept in 8 bits for each colour */
#define GLI_VK_C_eColorFormat VK_FORMAT_B8G8R8A8_UNORM

struct GLI_tdstDriverTexture_
{
    struct GLI_tdstDriverTexture_ *p_stNext, *p_stPrevious;
    struct GLI_VK_tdstImage_ stImage;
    struct GLI_VK_tdstImage_ stDepth;           /* of textures that are drawn into */
    VkImageView hReadView;                      /* alpha reads as 1 when the format has none */
    unsigned long ulWidth, ulHeight, ulNbLevels;
    enum GLI_tdeTextureFormat_ eFormat;
    ACP_tdxBool bCanBeDrawnInto;
    uint64_t ulDrawn;                           /* the last submission whose draws need it */
    unsigned char *p_ucLocked;                  /* as the game sees it; with a palette the only place of the numbers */
    unsigned long ulPalette;                    /* GLI_SHR_g_ulPaletteState its colours are of */
};

extern struct GLI_VK_tdstFunctions_ GLI_VK_g_stFunctions;
extern VkPhysicalDevice GLI_VK_g_hPhysicalDevice;
extern VkPhysicalDeviceProperties GLI_VK_g_stProperties;
extern VkDevice GLI_VK_g_hDevice;
extern VkQueue GLI_VK_g_hQueue;
extern uint32_t GLI_VK_g_ulQueueFamily;
extern VkFormat GLI_VK_g_eDepthFormat;
extern struct GLI_tdstDriverTexture_ *GLI_VK_g_p_stScreen;     /* what the game draws into; its first line is the top one */
extern ACP_tdxBool GLI_VK_g_bScreenHasAlpha;

/* vk_dev.c */
ACP_tdxBool GLI_VK_fn_bCreateDevice(struct GLI_tdstDriverDevice_ *p_stDevice);
void GLI_VK_fn_vReleaseDevice(void);
void GLI_VK_fn_vShowPicture(void);

/* vk_mem.c: memory, and the commands on their way to the card */
extern VkCommandBuffer GLI_VK_g_hCommands;                      /* what is drawn */
extern uint64_t GLI_VK_g_ulSubmission;                          /* number of the submission being written, from 1 on */
ACP_tdxBool GLI_VK_fn_bInitMemory(void);
void GLI_VK_fn_vReleaseMemory(void);
ACP_tdxBool GLI_VK_fn_bCreateBuffer(struct GLI_VK_tdstBuffer_ *p_stBuffer, VkDeviceSize ulSize, VkBufferUsageFlags ulUsage, VkMemoryPropertyFlags ulWanted, VkMemoryPropertyFlags ulNeeded);
ACP_tdxBool GLI_VK_fn_bCreateImage(struct GLI_VK_tdstImage_ *p_stImage, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulNbLevels, VkFormat eFormat, VkImageUsageFlags ulUsage);
VkImageView GLI_VK_fn_hCreateView(VkImage hImage, VkFormat eFormat, unsigned long ulNbLevels, ACP_tdxBool bAlphaIsOne);
/* they go when the card has done with them */
void GLI_VK_fn_vReleaseBuffer(struct GLI_VK_tdstBuffer_ *p_stBuffer);
void GLI_VK_fn_vReleaseImage(struct GLI_VK_tdstImage_ *p_stImage);
void GLI_VK_fn_vReleaseView(VkImageView hView);
uint64_t GLI_VK_fn_ulGetFinished(void);                         /* the last submission the card has done */
/* memory for data the card reads once, until the submission is done; NULL when there is none */
void *GLI_VK_fn_p_vGetUpload(VkDeviceSize ulSize, VkBuffer *p_hBuffer, VkDeviceSize *p_ulOffset);
VkCommandBuffer GLI_VK_fn_hGetUploadCommands(void);             /* done before everything that is drawn */
void GLI_VK_fn_vSetLayout(VkCommandBuffer hCommands, struct GLI_VK_tdstImage_ *p_stImage, VkImageLayout eLayout);
/* either may be 0; bWait: until the card has done all of it. The next one begins. */
void GLI_VK_fn_vSubmit(VkSemaphore hWaitFor, VkSemaphore hSignal, ACP_tdxBool bWait);
VkDescriptorSet GLI_VK_fn_hGetDescriptorSet(VkDescriptorSetLayout hLayout, const VkBuffer a2_hBlocks[2], const VkImageView a_hViews[GLI_SHR_C_ulNbStages], const VkSampler a_hSamplers[GLI_SHR_C_ulNbStages]);

/* vk_draw.c; the states are in GliShared */
ACP_tdxBool GLI_VK_fn_bInitDraw(void);
void GLI_VK_fn_vReleaseDraw(void);
void GLI_VK_fn_vSetTarget(struct GLI_tdstDriverTexture_ *p_stTexture);
void GLI_VK_fn_vEndRendering(void);                             /* before copying and other layouts */
void GLI_VK_fn_vClear(unsigned long ulClear, unsigned long ulColor, MTH_tdxReal xZ, unsigned long ulStencil);
void GLI_VK_fn_vDrawPrimitives(enum GLI_tdePrimitive_ ePrimitive, unsigned long ulFirstVertex, unsigned long ulNbPrimitives);
void GLI_VK_fn_vDrawIndexedPrimitives(enum GLI_tdePrimitive_ ePrimitive, unsigned long ulNbVertices, unsigned long ulFirstIndex, unsigned long ulNbPrimitives);

/* vk_buf.c */
void GLI_VK_fn_vReleaseBuffers(void);
void GLI_VK_fn_vSendBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer);
VkBuffer GLI_VK_fn_hUseBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer);        /* for drawing now */
struct GLI_tdstDriverBuffer_ *GLI_VK_fn_p_stCreateVertexBuffer(unsigned long ulSize, unsigned long ulFormat, ACP_tdxBool bCanBeRead);
struct GLI_tdstDriverBuffer_ *GLI_VK_fn_p_stCreateIndexBuffer(unsigned long ulSize, ACP_tdxBool bCanBeRead);
void GLI_VK_fn_vReleaseDriverBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer);
unsigned long GLI_VK_fn_ulGetBufferSize(struct GLI_tdstDriverBuffer_ *p_stBuffer);
void *GLI_VK_fn_p_vLockBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned long ulOffset, unsigned long ulSize, enum GLI_tdeLock_ eLock);
ACP_tdxBool GLI_VK_fn_bUnlockBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer);

/* vk_tex.c */
void GLI_VK_fn_vReleaseTextures(void);
ACP_tdxBool GLI_VK_fn_bHasAlpha(const struct GLI_tdstDriverTexture_ *p_stTexture);
void GLI_VK_fn_vUseTexture(struct GLI_tdstDriverTexture_ *p_stTexture);         /* for drawing now */
enum GLI_tdeTextureFormat_ GLI_VK_fn_eGetScreenFormat(void);
ACP_tdxBool GLI_VK_fn_bIsTextureFormatSupported(enum GLI_tdeTextureFormat_ eFormat);
struct GLI_tdstDriverTexture_ *GLI_VK_fn_p_stCreateTexture(unsigned long ulWidth, unsigned long ulHeight, unsigned long ulNbLevels, enum GLI_tdeTextureFormat_ eFormat);
struct GLI_tdstDriverTexture_ *GLI_VK_fn_p_stCreateRenderTexture(unsigned long ulWidth, unsigned long ulHeight);
struct GLI_tdstDriverTexture_ *GLI_VK_fn_p_stLoadTextureFromFile(const char *p_szFileName, unsigned long *p_ulWidth, unsigned long *p_ulHeight);
void GLI_VK_fn_vReleaseTexture(struct GLI_tdstDriverTexture_ *p_stTexture);
void GLI_VK_fn_vCopyInTexture(struct GLI_tdstDriverTexture_ *p_stTexture, unsigned long ulLevel, const void *p_vPixels, unsigned long ulPitch, enum GLI_tdeTextureFormat_ eFormat);
void *GLI_VK_fn_p_vLockTexture(struct GLI_tdstDriverTexture_ *p_stTexture, long *p_lPitch);
void GLI_VK_fn_vUnlockTexture(struct GLI_tdstDriverTexture_ *p_stTexture);
ACP_tdxBool GLI_VK_fn_bBeginRenderInTexture(struct GLI_tdstDriverTexture_ *p_stTexture);
void GLI_VK_fn_vEndRenderInTexture(void);
void GLI_VK_fn_vDrawPicture(const struct GLI_tdstPicture_ *p_stPicture, long lLeft, long lTop, long lRight, long lBottom);
ACP_tdxBool GLI_VK_fn_bReadDrawnPicture(struct GLI_tdstPicture_ *p_stPicture, long lLeft, long lTop, long lRight, long lBottom);
struct GLI_tdstPicture_ *GLI_VK_fn_p_stGetShownPicture(void);

#endif
