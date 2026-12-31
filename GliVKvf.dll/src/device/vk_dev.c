/* vk_dev.c : the graphics card, the picture the driver draws into and its way into the window */
#include <string.h>
#include "GliVKvf/GliVKvf.h"
#include <SDL3/SDL_vulkan.h>
#include "RM3/Specif/sdl_gameitf.h"

#define C_ulMaxCards 8
#define C_ulMaxFamilies 16
#define C_ulMaxShown 8                          /* pictures of the window */
#define C_ulMaxFormats 64

struct GLI_VK_tdstFunctions_ GLI_VK_g_stFunctions;
VkPhysicalDevice GLI_VK_g_hPhysicalDevice;
VkPhysicalDeviceProperties GLI_VK_g_stProperties;
VkDevice GLI_VK_g_hDevice;
VkQueue GLI_VK_g_hQueue;
uint32_t GLI_VK_g_ulQueueFamily;
VkFormat GLI_VK_g_eDepthFormat;
struct GLI_tdstDriverTexture_ *GLI_VK_g_p_stScreen;
ACP_tdxBool GLI_VK_g_bScreenHasAlpha;

static SDL_Window *gs_p_stWindow;
static PFN_vkGetInstanceProcAddr gs_p_fn_GetInstanceProcAddr;
static VkInstance gs_hInstance;
static VkSurfaceKHR gs_hSurface;
static VkSwapchainKHR gs_hSwapchain;
static VkImage gs_a_hShown[C_ulMaxShown];
static VkSemaphore gs_a_hDrawn[C_ulMaxShown];   /* one for each picture of the window: it can be shown */
static VkSemaphore gs_a_hTaken[C_ulMaxShown + 1];       /* in turn: a picture of the window is free */
static unsigned long gs_ulNbShown, gs_ulTaken;
static int gs_iWidth, gs_iHeight;               /* of the window when gs_hSwapchain was made */

static ACP_tdxBool fn_bSayMissing(const char *szName)
{
    SDL_LogError(SDL_LOG_CATEGORY_RENDER, "Vulkan has no vk%s", szName);
    return FALSE;
}

/* ---- the card ---- */

static ACP_tdxBool fn_bCreateInstance(void)
{
    VkApplicationInfo stGame = { VK_STRUCTURE_TYPE_APPLICATION_INFO };
    VkInstanceCreateInfo stInfo = { VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO };
    uint32_t ulVersion = 0;
    ACP_tdxBool bAll = TRUE;

    gs_p_fn_GetInstanceProcAddr = (PFN_vkGetInstanceProcAddr)SDL_Vulkan_GetVkGetInstanceProcAddr();
    if (gs_p_fn_GetInstanceProcAddr == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER, "no Vulkan: %s", SDL_GetError());
        return FALSE;
    }
#define M(Name) \
    M_VK(Name) = (PFN_vk##Name)gs_p_fn_GetInstanceProcAddr(NULL, "vk" #Name); \
    if (M_VK(Name) == NULL) \
        bAll = fn_bSayMissing(#Name);
    GLI_VK_M_GLOBAL_FUNCTIONS
#undef M
    if (!bAll || M_VK(EnumerateInstanceVersion)(&ulVersion) != VK_SUCCESS || ulVersion < VK_API_VERSION_1_3)
    {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER, "no Vulkan 1.3");
        return FALSE;
    }
    stGame.pApplicationName = "Rayman 3";
    stGame.apiVersion = VK_API_VERSION_1_3;
    stInfo.pApplicationInfo = &stGame;
    stInfo.ppEnabledExtensionNames = SDL_Vulkan_GetInstanceExtensions(&stInfo.enabledExtensionCount);
    if (M_VK(CreateInstance)(&stInfo, NULL, &gs_hInstance) != VK_SUCCESS)
    {
        gs_hInstance = NULL;
        return FALSE;
    }
#define M(Name) \
    M_VK(Name) = (PFN_vk##Name)gs_p_fn_GetInstanceProcAddr(gs_hInstance, "vk" #Name); \
    if (M_VK(Name) == NULL) \
        bAll = fn_bSayMissing(#Name);
    GLI_VK_M_INSTANCE_FUNCTIONS
#undef M
    return bAll;
}

/* one that draws and shows pictures in the window */
static ACP_tdxBool fn_bFindQueueFamily(VkPhysicalDevice hCard, uint32_t *p_ulFamily)
{
    VkQueueFamilyProperties a_stFamilies[C_ulMaxFamilies];
    uint32_t ulNb = C_ulMaxFamilies, i;

    M_VK(GetPhysicalDeviceQueueFamilyProperties)(hCard, &ulNb, a_stFamilies);
    for (i = 0; i < ulNb; i++)
    {
        VkBool32 bShows = VK_FALSE;

        M_VK(GetPhysicalDeviceSurfaceSupportKHR)(hCard, i, gs_hSurface, &bShows);
        if (bShows && (a_stFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT))
        {
            *p_ulFamily = i;
            return TRUE;
        }
    }
    return FALSE;
}

static ACP_tdxBool fn_bCanShow(VkPhysicalDevice hCard)
{
    VkExtensionProperties *d_st;
    uint32_t ulNb = 0, i;
    ACP_tdxBool bCan = FALSE;

    if (M_VK(EnumerateDeviceExtensionProperties)(hCard, NULL, &ulNb, NULL) != VK_SUCCESS)
        return FALSE;
    d_st = (VkExtensionProperties *)SDL_calloc(ulNb + 1, sizeof(*d_st));
    if (d_st == NULL)
        return FALSE;
    M_VK(EnumerateDeviceExtensionProperties)(hCard, NULL, &ulNb, d_st);
    for (i = 0; i < ulNb; i++)
        if (!strcmp(d_st[i].extensionName, VK_KHR_SWAPCHAIN_EXTENSION_NAME))
            bCan = TRUE;
    SDL_free(d_st);
    return bCan;
}

static ACP_tdxBool fn_bCanBeUsed(VkPhysicalDevice hCard)
{
    VkPhysicalDeviceProperties stProperties;
    VkPhysicalDeviceVulkan12Features st12 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES };
    VkPhysicalDeviceVulkan13Features st13 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES };
    VkPhysicalDeviceFeatures2 stFeatures = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2 };
    uint32_t ulFamily;

    M_VK(GetPhysicalDeviceProperties)(hCard, &stProperties);
    if (stProperties.apiVersion < VK_API_VERSION_1_3)
        return FALSE;
    stFeatures.pNext = &st13;
    st13.pNext = &st12;
    M_VK(GetPhysicalDeviceFeatures2)(hCard, &stFeatures);
    return st13.dynamicRendering && st13.synchronization2 && st12.timelineSemaphore && fn_bCanShow(hCard) && fn_bFindQueueFamily(hCard, &ulFamily);
}

/* the first card of its own, else the first that will do */
static ACP_tdxBool fn_bChooseCard(void)
{
    VkPhysicalDevice a_hCards[C_ulMaxCards];
    VkPhysicalDeviceProperties stProperties;
    uint32_t ulNb = C_ulMaxCards, i;

    GLI_VK_g_hPhysicalDevice = NULL;
    if (M_VK(EnumeratePhysicalDevices)(gs_hInstance, &ulNb, a_hCards) < 0)
        return FALSE;
    for (i = 0; i < ulNb; i++)
    {
        if (!fn_bCanBeUsed(a_hCards[i]))
            continue;
        M_VK(GetPhysicalDeviceProperties)(a_hCards[i], &stProperties);
        if (GLI_VK_g_hPhysicalDevice != NULL && stProperties.deviceType != VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
            continue;
        GLI_VK_g_hPhysicalDevice = a_hCards[i];
        GLI_VK_g_stProperties = stProperties;
        if (stProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
            break;
    }
    return GLI_VK_g_hPhysicalDevice != NULL && fn_bFindQueueFamily(GLI_VK_g_hPhysicalDevice, &GLI_VK_g_ulQueueFamily);
}

static ACP_tdxBool fn_bChooseDepthFormat(void)
{
    static const VkFormat a2_eFormats[2] = { VK_FORMAT_D24_UNORM_S8_UINT, VK_FORMAT_D32_SFLOAT_S8_UINT };     /* every card has one of them */
    VkFormatProperties stProperties;
    int i;

    for (i = 0; i < 2; i++)
    {
        M_VK(GetPhysicalDeviceFormatProperties)(GLI_VK_g_hPhysicalDevice, a2_eFormats[i], &stProperties);
        GLI_VK_g_eDepthFormat = a2_eFormats[i];
        if (stProperties.optimalTilingFeatures & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT)
            return TRUE;
    }
    return FALSE;
}

static ACP_tdxBool fn_bOpenCard(void)
{
    static const char *const a1_szExtensions[1] = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };
    VkPhysicalDeviceVulkan12Features st12 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES };
    VkPhysicalDeviceVulkan13Features st13 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES };
    VkDeviceQueueCreateInfo stQueue = { VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO };
    VkDeviceCreateInfo stInfo = { VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO };
    VkPhysicalDeviceFeatures stFeatures = { VK_TRUE };          /* robustBufferAccess, every card has it: indices of the levels may point beyond the vertices */
    float fPriority = 1.0f;
    ACP_tdxBool bAll = TRUE;

    st12.timelineSemaphore = VK_TRUE;
    st13.pNext = &st12;
    st13.dynamicRendering = st13.synchronization2 = VK_TRUE;
    stQueue.queueFamilyIndex = GLI_VK_g_ulQueueFamily;
    stQueue.queueCount = 1;
    stQueue.pQueuePriorities = &fPriority;
    stInfo.pNext = &st13;
    stInfo.queueCreateInfoCount = 1;
    stInfo.pQueueCreateInfos = &stQueue;
    stInfo.enabledExtensionCount = 1;
    stInfo.ppEnabledExtensionNames = a1_szExtensions;
    stInfo.pEnabledFeatures = &stFeatures;
    if (M_VK(CreateDevice)(GLI_VK_g_hPhysicalDevice, &stInfo, NULL, &GLI_VK_g_hDevice) != VK_SUCCESS)
    {
        GLI_VK_g_hDevice = NULL;
        return FALSE;
    }
#define M(Name) \
    M_VK(Name) = (PFN_vk##Name)M_VK(GetDeviceProcAddr)(GLI_VK_g_hDevice, "vk" #Name); \
    if (M_VK(Name) == NULL) \
        bAll = fn_bSayMissing(#Name);
    GLI_VK_M_DEVICE_FUNCTIONS
#undef M
    if (bAll)
        M_VK(GetDeviceQueue)(GLI_VK_g_hDevice, GLI_VK_g_ulQueueFamily, 0, &GLI_VK_g_hQueue);
    return bAll;
}

/* ---- the window ---- */

static void fn_vReleaseSwapchain(void)
{
    unsigned long i;

    M_VK(DeviceWaitIdle)(GLI_VK_g_hDevice);
    for (i = 0; i < C_ulMaxShown; i++)
        M_VK(DestroySemaphore)(GLI_VK_g_hDevice, gs_a_hDrawn[i], NULL);         /* 0 is left out */
    for (i = 0; i < SDL_arraysize(gs_a_hTaken); i++)
        M_VK(DestroySemaphore)(GLI_VK_g_hDevice, gs_a_hTaken[i], NULL);
    M_VK(DestroySwapchainKHR)(GLI_VK_g_hDevice, gs_hSwapchain, NULL);
    memset(gs_a_hDrawn, 0, sizeof(gs_a_hDrawn));
    memset(gs_a_hTaken, 0, sizeof(gs_a_hTaken));
    gs_hSwapchain = VK_NULL_HANDLE;
    gs_ulNbShown = 0;
}

static VkSurfaceFormatKHR fn_stChooseFormat(void)
{
    VkSurfaceFormatKHR a_st[C_ulMaxFormats];
    uint32_t ulNb = C_ulMaxFormats, i;

    a_st[0].format = VK_FORMAT_B8G8R8A8_UNORM;
    a_st[0].colorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
    M_VK(GetPhysicalDeviceSurfaceFormatsKHR)(GLI_VK_g_hPhysicalDevice, gs_hSurface, &ulNb, a_st);
    /* not one of those that change the colours on the way */
    for (i = 0; i < ulNb; i++)
        if ((a_st[i].format == VK_FORMAT_B8G8R8A8_UNORM || a_st[i].format == VK_FORMAT_R8G8B8A8_UNORM) && a_st[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
            return a_st[i];
    return a_st[0];
}

/* late pictures at once instead of a whole refresh later, where the card can do that */
static VkPresentModeKHR fn_eChoosePresentMode(void)
{
    VkPresentModeKHR a_e[16];
    uint32_t ulNb = SDL_arraysize(a_e), i;

    M_VK(GetPhysicalDeviceSurfacePresentModesKHR)(GLI_VK_g_hPhysicalDevice, gs_hSurface, &ulNb, a_e);
    for (i = 0; i < ulNb; i++)
        if (a_e[i] == VK_PRESENT_MODE_FIFO_RELAXED_KHR)
            return a_e[i];
    return VK_PRESENT_MODE_FIFO_KHR;
}

static ACP_tdxBool fn_bCreateSwapchain(int iWidth, int iHeight)
{
    VkSwapchainCreateInfoKHR stInfo = { VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR };
    VkSemaphoreCreateInfo stSemaphore = { VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };
    VkSurfaceCapabilitiesKHR stCaps;
    VkSurfaceFormatKHR stFormat;
    uint32_t ulNb = C_ulMaxShown, i;

    fn_vReleaseSwapchain();
    if (M_VK(GetPhysicalDeviceSurfaceCapabilitiesKHR)(GLI_VK_g_hPhysicalDevice, gs_hSurface, &stCaps) != VK_SUCCESS)
        return FALSE;
    if (stCaps.currentExtent.width == UINT32_MAX)
    {
        stCaps.currentExtent.width = SDL_clamp((uint32_t)iWidth, stCaps.minImageExtent.width, stCaps.maxImageExtent.width);
        stCaps.currentExtent.height = SDL_clamp((uint32_t)iHeight, stCaps.minImageExtent.height, stCaps.maxImageExtent.height);
    }
    if (stCaps.currentExtent.width == 0 || stCaps.currentExtent.height == 0)
        return FALSE;                           /* made small: nothing to show */
    stFormat = fn_stChooseFormat();
    stInfo.surface = gs_hSurface;
    stInfo.minImageCount = SDL_max(stCaps.minImageCount, 3);
    if (stCaps.maxImageCount != 0)
        stInfo.minImageCount = SDL_min(stInfo.minImageCount, stCaps.maxImageCount);
    stInfo.imageFormat = stFormat.format;
    stInfo.imageColorSpace = stFormat.colorSpace;
    stInfo.imageExtent = stCaps.currentExtent;
    stInfo.imageArrayLayers = 1;
    stInfo.imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    stInfo.preTransform = stCaps.currentTransform;
    stInfo.compositeAlpha = stCaps.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR ? VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR : VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR;
    stInfo.presentMode = fn_eChoosePresentMode();
    stInfo.clipped = VK_TRUE;
    if (M_VK(CreateSwapchainKHR)(GLI_VK_g_hDevice, &stInfo, NULL, &gs_hSwapchain) != VK_SUCCESS)
    {
        gs_hSwapchain = VK_NULL_HANDLE;
        return FALSE;
    }
    if (M_VK(GetSwapchainImagesKHR)(GLI_VK_g_hDevice, gs_hSwapchain, &ulNb, gs_a_hShown) != VK_SUCCESS)         /* too many as well */
    {
        fn_vReleaseSwapchain();
        return FALSE;
    }
    for (i = 0; i <= ulNb; i++)
        if ((i < ulNb && M_VK(CreateSemaphore)(GLI_VK_g_hDevice, &stSemaphore, NULL, &gs_a_hDrawn[i]) != VK_SUCCESS)
            || M_VK(CreateSemaphore)(GLI_VK_g_hDevice, &stSemaphore, NULL, &gs_a_hTaken[i]) != VK_SUCCESS)
        {
            fn_vReleaseSwapchain();
            return FALSE;
        }
    gs_ulNbShown = ulNb;
    gs_ulTaken = 0;
    gs_iWidth = stCaps.currentExtent.width;
    gs_iHeight = stCaps.currentExtent.height;
    return TRUE;
}

/* the next picture of the window; FALSE: none, the game goes on without showing this one */
static ACP_tdxBool fn_bTakeShown(uint32_t *p_ulShown)
{
    int iWidth, iHeight, iTry;
    VkResult eResult;

    if (!SDL_GetWindowSizeInPixels(gs_p_stWindow, &iWidth, &iHeight) || iWidth <= 0 || iHeight <= 0 || (SDL_GetWindowFlags(gs_p_stWindow) & SDL_WINDOW_MINIMIZED))
        return FALSE;
    for (iTry = 0; iTry < 2; iTry++)
    {
        if ((gs_hSwapchain == VK_NULL_HANDLE || iWidth != gs_iWidth || iHeight != gs_iHeight) && !fn_bCreateSwapchain(iWidth, iHeight))
            return FALSE;
        gs_ulTaken = (gs_ulTaken + 1) % (gs_ulNbShown + 1);
        eResult = M_VK(AcquireNextImageKHR)(GLI_VK_g_hDevice, gs_hSwapchain, UINT64_MAX, gs_a_hTaken[gs_ulTaken], VK_NULL_HANDLE, p_ulShown);
        if (eResult == VK_SUCCESS || eResult == VK_SUBOPTIMAL_KHR)
            return TRUE;
        fn_vReleaseSwapchain();                 /* the window has changed */
    }
    return FALSE;
}

/* as large as the window allows without another shape */
static void fn_vCopyIntoWindow(VkImage hShown)
{
    struct GLI_VK_tdstImage_ stShown = { 0 };
    VkImageSubresourceRange stAll = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
    VkClearColorValue stBlack = { { 0.0f, 0.0f, 0.0f, 1.0f } };
    VkCommandBuffer hCommands = GLI_VK_g_hCommands;
    ACP_tdxBool bSameSize;
    VkImageBlit stBlit;
    SDL_Rect stPlace;

    GLI_SHR_fn_vFitPicture(GLI_VK_g_p_stScreen->ulWidth, GLI_VK_g_p_stScreen->ulHeight, gs_iWidth, gs_iHeight, &stPlace);
    bSameSize = stPlace.w == (int)GLI_VK_g_p_stScreen->ulWidth && stPlace.h == (int)GLI_VK_g_p_stScreen->ulHeight;
    stShown.hImage = hShown;
    GLI_VK_fn_vSetLayout(hCommands, &GLI_VK_g_p_stScreen->stImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    GLI_VK_fn_vSetLayout(hCommands, &stShown, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    if (stPlace.w != gs_iWidth || stPlace.h != gs_iHeight)
    {
        M_VK(CmdClearColorImage)(hCommands, hShown, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &stBlack, 1, &stAll);
        GLI_VK_fn_vSetLayout(hCommands, &stShown, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    }
    memset(&stBlit, 0, sizeof(stBlit));
    stBlit.srcSubresource.aspectMask = stBlit.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    stBlit.srcSubresource.layerCount = stBlit.dstSubresource.layerCount = 1;
    stBlit.srcOffsets[1].x = GLI_VK_g_p_stScreen->ulWidth;
    stBlit.srcOffsets[1].y = GLI_VK_g_p_stScreen->ulHeight;
    stBlit.dstOffsets[0].x = stPlace.x;
    stBlit.dstOffsets[0].y = stPlace.y;
    stBlit.dstOffsets[1].x = stPlace.x + stPlace.w;
    stBlit.dstOffsets[1].y = stPlace.y + stPlace.h;
    stBlit.srcOffsets[1].z = stBlit.dstOffsets[1].z = 1;
    M_VK(CmdBlitImage)(hCommands, GLI_VK_g_p_stScreen->stImage.hImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, hShown, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &stBlit,
                       bSameSize ? VK_FILTER_NEAREST : VK_FILTER_LINEAR);
    GLI_VK_fn_vSetLayout(hCommands, &stShown, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
}

void GLI_VK_fn_vShowPicture(void)
{
    VkPresentInfoKHR stInfo = { VK_STRUCTURE_TYPE_PRESENT_INFO_KHR };
    uint32_t ulShown;
    VkResult eResult;

    GLI_VK_fn_vEndRendering();
    if (!fn_bTakeShown(&ulShown))
    {
        GLI_VK_fn_vSubmit(VK_NULL_HANDLE, VK_NULL_HANDLE, FALSE);
        return;
    }
    fn_vCopyIntoWindow(gs_a_hShown[ulShown]);
    GLI_VK_fn_vSubmit(gs_a_hTaken[gs_ulTaken], gs_a_hDrawn[ulShown], FALSE);
    stInfo.waitSemaphoreCount = 1;
    stInfo.pWaitSemaphores = &gs_a_hDrawn[ulShown];
    stInfo.swapchainCount = 1;
    stInfo.pSwapchains = &gs_hSwapchain;
    stInfo.pImageIndices = &ulShown;
    eResult = M_VK(QueuePresentKHR)(GLI_VK_g_hQueue, &stInfo);
    if (eResult != VK_SUCCESS)
        fn_vReleaseSwapchain();                 /* the window has changed: made anew for the next picture */
}

/* ---- begin and end ---- */

ACP_tdxBool GLI_VK_fn_bCreateDevice(struct GLI_tdstDriverDevice_ *p_stDevice)
{
    gs_p_stWindow = GAM_fn_p_stGetWindow();
    if (!fn_bCreateInstance())
        return FALSE;
    if (!SDL_Vulkan_CreateSurface(gs_p_stWindow, gs_hInstance, NULL, &gs_hSurface))
    {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER, "Vulkan and the window: %s", SDL_GetError());
        return FALSE;
    }
    if (!fn_bChooseCard() || !fn_bChooseDepthFormat() || !fn_bOpenCard())
    {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER, "no graphics card with Vulkan 1.3 for the window");
        return FALSE;
    }
    SDL_Log("%s, Vulkan %u.%u", GLI_VK_g_stProperties.deviceName, VK_API_VERSION_MAJOR(GLI_VK_g_stProperties.apiVersion), VK_API_VERSION_MINOR(GLI_VK_g_stProperties.apiVersion));
    if (p_stDevice->bFullScreen)
        SDL_SetWindowFullscreen(gs_p_stWindow, true);

    /* in a window retail's picture has no alpha: it reads as 1 */
    GLI_VK_g_bScreenHasAlpha = p_stDevice->bFullScreen;
    if (!GLI_VK_fn_bInitMemory() || !GLI_VK_fn_bInitDraw())
        return FALSE;
    GLI_VK_g_p_stScreen = GLI_VK_fn_p_stCreateRenderTexture(p_stDevice->ulWidth, p_stDevice->ulHeight);
    if (GLI_VK_g_p_stScreen == NULL)
        return FALSE;
    GLI_VK_fn_vSetTarget(NULL);
    GLI_SHR_fn_vSetViewport(0, 0, p_stDevice->ulWidth, p_stDevice->ulHeight);
    GLI_VK_fn_vClear(GLI_E_ClearTarget | GLI_E_ClearZBuffer | GLI_E_ClearStencil, 0, 1.0f, 0);
    p_stDevice->lBitsPerPixel = 32;
    p_stDevice->bHasStencil = TRUE;
    return TRUE;
}

void GLI_VK_fn_vReleaseDevice(void)
{
    if (GLI_VK_g_hDevice != NULL)
    {
        fn_vReleaseSwapchain();                 /* the card is idle after that */
        GLI_VK_fn_vEndRendering();
        if (GLI_VK_g_p_stScreen != NULL)
            GLI_VK_fn_vReleaseTexture(GLI_VK_g_p_stScreen);
        GLI_VK_g_p_stScreen = NULL;
        GLI_VK_fn_vReleaseDraw();
        GLI_VK_fn_vReleaseTextures();
        GLI_VK_fn_vReleaseBuffers();
        GLI_VK_fn_vReleaseMemory();
        M_VK(DestroyDevice)(GLI_VK_g_hDevice, NULL);
        GLI_VK_g_hDevice = NULL;
    }
    if (gs_hInstance != NULL)
    {
        M_VK(DestroySurfaceKHR)(gs_hInstance, gs_hSurface, NULL);
        M_VK(DestroyInstance)(gs_hInstance, NULL);
    }
    gs_hSurface = VK_NULL_HANDLE;
    gs_hInstance = NULL;
}
