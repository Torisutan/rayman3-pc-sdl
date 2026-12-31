/* vk_tex.c : textures, rendering into a texture, pictures */
#include <string.h>
#include "GliVKvf/GliVKvf.h"

#define C_ulPendingMax (64 * 1024 * 1024)       /* bytes of textures in one submission: loading a level shows few pictures */

static struct GLI_tdstDriverTexture_ *gs_p_stTextures;
static unsigned long gs_ulPending;

/* bytes of a pixel, 0: the driver does not know the format */
static unsigned long fn_ulGetPixelSize(enum GLI_tdeTextureFormat_ eFormat)
{
    switch (eFormat)
    {
    case GLI_E_Format8888:
    case GLI_E_FormatX888:
        return 4;
    case GLI_E_Format888:
        return 3;
    case GLI_E_Format565:
    case GLI_E_Format1555:
    case GLI_E_Format4444:
        return 2;
    case GLI_E_FormatPalette:
        return 1;
    }
    return 0;
}

/* a line to 0xAARRGGBB */
static void fn_vConvertLine(uint32_t *d_ulTo, const void *p_vFrom, unsigned long ulNb, enum GLI_tdeTextureFormat_ eFormat)
{
    const unsigned char *d_uc = (const unsigned char *)p_vFrom;
    const uint16_t *d_uw = (const uint16_t *)p_vFrom;
    const struct GLI_tdstPaletteColor_ *a_stColors = GLI_SHR_fn_a_stGetPalette();
    unsigned long i;

#define M_ulFrom4(ul) (((ul) & 15) * 17)
#define M_ulFrom5(ul) ((((ul) & 31) * 255 + 15) / 31)
#define M_ulFrom6(ul) ((((ul) & 63) * 255 + 31) / 63)
    switch (eFormat)
    {
    case GLI_E_Format8888:
    case GLI_E_FormatX888:
        memcpy(d_ulTo, p_vFrom, ulNb * sizeof(uint32_t));
        break;
    case GLI_E_Format888:
        for (i = 0; i < ulNb; i++)
            d_ulTo[i] = GLI_M_ulDriverColor(255, d_uc[i * 3 + 2], d_uc[i * 3 + 1], d_uc[i * 3]);
        break;
    case GLI_E_Format565:
        for (i = 0; i < ulNb; i++)
            d_ulTo[i] = GLI_M_ulDriverColor(255, M_ulFrom5(d_uw[i] >> 11), M_ulFrom6(d_uw[i] >> 5), M_ulFrom5(d_uw[i]));
        break;
    case GLI_E_Format1555:
        for (i = 0; i < ulNb; i++)
            d_ulTo[i] = GLI_M_ulDriverColor(d_uw[i] & 0x8000 ? 255 : 0, M_ulFrom5(d_uw[i] >> 10), M_ulFrom5(d_uw[i] >> 5), M_ulFrom5(d_uw[i]));
        break;
    case GLI_E_Format4444:
        for (i = 0; i < ulNb; i++)
            d_ulTo[i] = GLI_M_ulDriverColor(M_ulFrom4(d_uw[i] >> 12), M_ulFrom4(d_uw[i] >> 8), M_ulFrom4(d_uw[i] >> 4), M_ulFrom4(d_uw[i]));
        break;
    case GLI_E_FormatPalette:
        for (i = 0; i < ulNb; i++)
            d_ulTo[i] = GLI_M_ulDriverColor(a_stColors[d_uc[i]].ucAlpha, a_stColors[d_uc[i]].ucRed, a_stColors[d_uc[i]].ucGreen, a_stColors[d_uc[i]].ucBlue);
        break;
    }
#undef M_ulFrom4
#undef M_ulFrom5
#undef M_ulFrom6
}

static ACP_tdxBool fn_bFormatHasAlpha(enum GLI_tdeTextureFormat_ eFormat)
{
    return eFormat != GLI_E_Format888 && eFormat != GLI_E_FormatX888 && eFormat != GLI_E_Format565;
}

ACP_tdxBool GLI_VK_fn_bHasAlpha(const struct GLI_tdstDriverTexture_ *p_stTexture)
{
    return fn_bFormatHasAlpha(p_stTexture->eFormat);
}

enum GLI_tdeTextureFormat_ GLI_VK_fn_eGetScreenFormat(void)
{
    return GLI_VK_g_bScreenHasAlpha ? GLI_E_Format8888 : GLI_E_FormatX888;
}

/* the compressed ones not: the engine then takes the textures as they are, which looks better */
ACP_tdxBool GLI_VK_fn_bIsTextureFormatSupported(enum GLI_tdeTextureFormat_ eFormat)
{
    return fn_ulGetPixelSize(eFormat) != 0;
}

/* ---- making and releasing ---- */

static struct GLI_tdstDriverTexture_ *fn_p_stCreate(unsigned long ulWidth, unsigned long ulHeight, unsigned long ulNbLevels, enum GLI_tdeTextureFormat_ eFormat, ACP_tdxBool bCanBeDrawnInto)
{
    VkImageUsageFlags ulUsage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    struct GLI_tdstDriverTexture_ *p_stTexture;

    if (fn_ulGetPixelSize(eFormat) == 0)
        return NULL;
    p_stTexture = (struct GLI_tdstDriverTexture_ *)SDL_calloc(1, sizeof(struct GLI_tdstDriverTexture_));
    if (p_stTexture == NULL)
        return NULL;
    p_stTexture->ulWidth = ulWidth;
    p_stTexture->ulHeight = ulHeight;
    p_stTexture->ulNbLevels = ulNbLevels;
    p_stTexture->eFormat = eFormat;
    p_stTexture->bCanBeDrawnInto = bCanBeDrawnInto;
    p_stTexture->p_stNext = gs_p_stTextures;
    if (gs_p_stTextures != NULL)
        gs_p_stTextures->p_stPrevious = p_stTexture;
    gs_p_stTextures = p_stTexture;
    if (bCanBeDrawnInto)
        ulUsage |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    if (GLI_VK_fn_bCreateImage(&p_stTexture->stImage, ulWidth, ulHeight, ulNbLevels, GLI_VK_C_eColorFormat, ulUsage)
        && (p_stTexture->hReadView = GLI_VK_fn_hCreateView(p_stTexture->stImage.hImage, GLI_VK_C_eColorFormat, ulNbLevels, !fn_bFormatHasAlpha(eFormat))) != VK_NULL_HANDLE
        && (!bCanBeDrawnInto || GLI_VK_fn_bCreateImage(&p_stTexture->stDepth, ulWidth, ulHeight, 1, GLI_VK_g_eDepthFormat, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT)))
        return p_stTexture;
    GLI_VK_fn_vReleaseTexture(p_stTexture);
    return NULL;
}

struct GLI_tdstDriverTexture_ *GLI_VK_fn_p_stCreateTexture(unsigned long ulWidth, unsigned long ulHeight, unsigned long ulNbLevels, enum GLI_tdeTextureFormat_ eFormat)
{
    return fn_p_stCreate(ulWidth, ulHeight, ulNbLevels, eFormat, FALSE);
}

struct GLI_tdstDriverTexture_ *GLI_VK_fn_p_stCreateRenderTexture(unsigned long ulWidth, unsigned long ulHeight)
{
    return fn_p_stCreate(ulWidth, ulHeight, 1, GLI_VK_fn_eGetScreenFormat(), TRUE);
}

static void fn_vReleaseImages(struct GLI_tdstDriverTexture_ *p_stTexture)
{
    GLI_VK_fn_vReleaseView(p_stTexture->hReadView);
    GLI_VK_fn_vReleaseImage(&p_stTexture->stImage);
    GLI_VK_fn_vReleaseImage(&p_stTexture->stDepth);
    p_stTexture->hReadView = VK_NULL_HANDLE;
}

void GLI_VK_fn_vReleaseTexture(struct GLI_tdstDriverTexture_ *p_stTexture)
{
    GLI_SHR_fn_vForgetTexture(p_stTexture);
    fn_vReleaseImages(p_stTexture);             /* none when the device has gone before */
    if (p_stTexture->p_stPrevious != NULL)
        p_stTexture->p_stPrevious->p_stNext = p_stTexture->p_stNext;
    else
        gs_p_stTextures = p_stTexture->p_stNext;
    if (p_stTexture->p_stNext != NULL)
        p_stTexture->p_stNext->p_stPrevious = p_stTexture->p_stPrevious;
    SDL_free(p_stTexture->p_ucLocked);
    SDL_free(p_stTexture);
}

/* the device goes; the game still has them */
void GLI_VK_fn_vReleaseTextures(void)
{
    struct GLI_tdstDriverTexture_ *p_st;

    for (p_st = gs_p_stTextures; p_st != NULL; p_st = p_st->p_stNext)
        fn_vReleaseImages(p_st);
    gs_ulPending = 0;
}

/* ---- pixels ---- */

/* the draws already asked for want what is there now */
static VkCommandBuffer fn_hGetCommandsFor(const struct GLI_tdstDriverTexture_ *p_stTexture)
{
    if (p_stTexture->ulDrawn != GLI_VK_g_ulSubmission)
        return GLI_VK_fn_hGetUploadCommands();
    GLI_VK_fn_vEndRendering();
    return GLI_VK_g_hCommands;
}

static void fn_vSendPixels(struct GLI_tdstDriverTexture_ *p_stTexture, unsigned long ulLevel, const void *p_vPixels, unsigned long ulPitch, enum GLI_tdeTextureFormat_ eFormat)
{
    unsigned long ulWidth = SDL_max(p_stTexture->ulWidth >> ulLevel, 1), ulHeight = SDL_max(p_stTexture->ulHeight >> ulLevel, 1), i;
    VkBufferImageCopy stCopy;
    VkCommandBuffer hCommands;
    VkBuffer hUpload;
    uint32_t *d_ulUpload;

    if (p_stTexture->stImage.hImage == VK_NULL_HANDLE || ulLevel >= p_stTexture->ulNbLevels || fn_ulGetPixelSize(eFormat) == 0)
        return;
    memset(&stCopy, 0, sizeof(stCopy));
    d_ulUpload = (uint32_t *)GLI_VK_fn_p_vGetUpload(ulWidth * ulHeight * sizeof(uint32_t), &hUpload, &stCopy.bufferOffset);
    if (d_ulUpload == NULL)
        return;
    for (i = 0; i < ulHeight; i++)
        fn_vConvertLine(d_ulUpload + i * ulWidth, (const unsigned char *)p_vPixels + i * ulPitch, ulWidth, eFormat);
    hCommands = fn_hGetCommandsFor(p_stTexture);
    stCopy.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    stCopy.imageSubresource.mipLevel = ulLevel;
    stCopy.imageSubresource.layerCount = 1;
    stCopy.imageExtent.width = ulWidth;
    stCopy.imageExtent.height = ulHeight;
    stCopy.imageExtent.depth = 1;
    GLI_VK_fn_vSetLayout(hCommands, &p_stTexture->stImage, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    M_VK(CmdCopyBufferToImage)(hCommands, hUpload, p_stTexture->stImage.hImage, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &stCopy);
    GLI_VK_fn_vSetLayout(hCommands, &p_stTexture->stImage, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
}

void GLI_VK_fn_vCopyInTexture(struct GLI_tdstDriverTexture_ *p_stTexture, unsigned long ulLevel, const void *p_vPixels, unsigned long ulPitch, enum GLI_tdeTextureFormat_ eFormat)
{
    gs_ulPending += SDL_max(p_stTexture->ulWidth >> ulLevel, 1) * SDL_max(p_stTexture->ulHeight >> ulLevel, 1) * sizeof(uint32_t);
    if (gs_ulPending > C_ulPendingMax)
    {
        gs_ulPending = 0;
        GLI_VK_fn_vSubmit(VK_NULL_HANDLE, VK_NULL_HANDLE, FALSE);
    }
    fn_vSendPixels(p_stTexture, ulLevel, p_vPixels, ulPitch, eFormat);
}

void *GLI_VK_fn_p_vLockTexture(struct GLI_tdstDriverTexture_ *p_stTexture, long *p_lPitch)
{
    *p_lPitch = p_stTexture->ulWidth * fn_ulGetPixelSize(p_stTexture->eFormat);
    if (p_stTexture->p_ucLocked == NULL)
        p_stTexture->p_ucLocked = (unsigned char *)SDL_calloc(p_stTexture->ulHeight, *p_lPitch);
    return p_stTexture->p_ucLocked;
}

void GLI_VK_fn_vUnlockTexture(struct GLI_tdstDriverTexture_ *p_stTexture)
{
    if (p_stTexture->eFormat == GLI_E_FormatPalette)
    {
        p_stTexture->ulPalette = 0;
        GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedTextures;
    }
    else
        fn_vSendPixels(p_stTexture, 0, p_stTexture->p_ucLocked, p_stTexture->ulWidth * fn_ulGetPixelSize(p_stTexture->eFormat), p_stTexture->eFormat);
}

void GLI_VK_fn_vUseTexture(struct GLI_tdstDriverTexture_ *p_stTexture)
{
    if (p_stTexture->eFormat == GLI_E_FormatPalette && p_stTexture->ulPalette != GLI_SHR_g_ulPaletteState && p_stTexture->p_ucLocked != NULL)
    {
        fn_vSendPixels(p_stTexture, 0, p_stTexture->p_ucLocked, p_stTexture->ulWidth, GLI_E_FormatPalette);
        p_stTexture->ulPalette = GLI_SHR_g_ulPaletteState;
    }
    if (p_stTexture->stImage.eLayout != VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL)
        GLI_VK_fn_vSetLayout(fn_hGetCommandsFor(p_stTexture), &p_stTexture->stImage, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    p_stTexture->ulDrawn = GLI_VK_g_ulSubmission;
}

static void fn_vBlit(VkCommandBuffer hCommands, struct GLI_VK_tdstImage_ *p_stFrom, unsigned long ulLevelFrom, const SDL_Rect *p_stPartFrom,
                     struct GLI_VK_tdstImage_ *p_stTo, unsigned long ulLevelTo, const SDL_Rect *p_stPartTo)
{
    ACP_tdxBool bSameSize = p_stPartFrom->w == p_stPartTo->w && p_stPartFrom->h == p_stPartTo->h;
    VkImageBlit stBlit;

    memset(&stBlit, 0, sizeof(stBlit));
    stBlit.srcSubresource.aspectMask = stBlit.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    stBlit.srcSubresource.layerCount = stBlit.dstSubresource.layerCount = 1;
    stBlit.srcSubresource.mipLevel = ulLevelFrom;
    stBlit.dstSubresource.mipLevel = ulLevelTo;
    stBlit.srcOffsets[0].x = p_stPartFrom->x;
    stBlit.srcOffsets[0].y = p_stPartFrom->y;
    stBlit.srcOffsets[1].x = p_stPartFrom->x + p_stPartFrom->w;
    stBlit.srcOffsets[1].y = p_stPartFrom->y + p_stPartFrom->h;
    stBlit.dstOffsets[0].x = p_stPartTo->x;
    stBlit.dstOffsets[0].y = p_stPartTo->y;
    stBlit.dstOffsets[1].x = p_stPartTo->x + p_stPartTo->w;
    stBlit.dstOffsets[1].y = p_stPartTo->y + p_stPartTo->h;
    stBlit.srcOffsets[1].z = stBlit.dstOffsets[1].z = 1;
    M_VK(CmdBlitImage)(hCommands, p_stFrom->hImage, p_stFrom->eLayout, p_stTo->hImage, p_stTo->eLayout, 1, &stBlit, bSameSize ? VK_FILTER_NEAREST : VK_FILTER_LINEAR);
}

/* each level from the one before, half as large */
static void fn_vMakeLevels(struct GLI_tdstDriverTexture_ *p_stTexture)
{
    VkCommandBuffer hCommands = fn_hGetCommandsFor(p_stTexture);
    SDL_Rect stFrom = { 0, 0, 0, 0 }, stTo = { 0, 0, 0, 0 };
    unsigned long i;

    stFrom.w = p_stTexture->ulWidth;
    stFrom.h = p_stTexture->ulHeight;
    for (i = 1; i < p_stTexture->ulNbLevels; i++)
    {
        /* read and written: only this layout allows both */
        GLI_VK_fn_vSetLayout(hCommands, &p_stTexture->stImage, VK_IMAGE_LAYOUT_GENERAL);
        stTo.w = SDL_max(stFrom.w / 2, 1);
        stTo.h = SDL_max(stFrom.h / 2, 1);
        fn_vBlit(hCommands, &p_stTexture->stImage, i - 1, &stFrom, &p_stTexture->stImage, i, &stTo);
        stFrom = stTo;
    }
    GLI_VK_fn_vSetLayout(hCommands, &p_stTexture->stImage, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
}

/* bmp or png; the album shows it smaller than it is */
struct GLI_tdstDriverTexture_ *GLI_VK_fn_p_stLoadTextureFromFile(const char *p_szFileName, unsigned long *p_ulWidth, unsigned long *p_ulHeight)
{
    struct GLI_tdstDriverTexture_ *p_stTexture = NULL;
    SDL_Surface *p_stSurface = GLI_SHR_fn_p_stLoadPicture(p_szFileName);
    unsigned long ulNbLevels = 1;

    if (p_stSurface == NULL)
        return NULL;
    while (SDL_max(p_stSurface->w, p_stSurface->h) >> ulNbLevels)
        ulNbLevels++;
    p_stTexture = GLI_VK_fn_p_stCreateTexture(p_stSurface->w, p_stSurface->h, ulNbLevels, GLI_E_Format8888);
    if (p_stTexture != NULL)
    {
        GLI_VK_fn_vCopyInTexture(p_stTexture, 0, p_stSurface->pixels, p_stSurface->pitch, GLI_E_Format8888);
        fn_vMakeLevels(p_stTexture);
        *p_ulWidth = p_stSurface->w;
        *p_ulHeight = p_stSurface->h;
    }
    SDL_DestroySurface(p_stSurface);
    return p_stTexture;
}

ACP_tdxBool GLI_VK_fn_bBeginRenderInTexture(struct GLI_tdstDriverTexture_ *p_stTexture)
{
    if (p_stTexture == NULL || p_stTexture->stDepth.hImage == VK_NULL_HANDLE)
        return FALSE;
    GLI_VK_fn_vSetTarget(p_stTexture);
    GLI_SHR_fn_vSetViewport(0, 0, p_stTexture->ulWidth, p_stTexture->ulHeight);         /* so does Direct3D */
    return TRUE;
}

void GLI_VK_fn_vEndRenderInTexture(void)
{
    GLI_VK_fn_vSetTarget(NULL);
    GLI_SHR_fn_vSetViewport(0, 0, GLI_VK_g_p_stScreen->ulWidth, GLI_VK_g_p_stScreen->ulHeight);
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedTextures;          /* it may be bound already and has another layout */
}

/* ---- pictures ---- */

/* Vulkan wants both parts inside; what is outside goes, on the other side as much of it */
static ACP_tdxBool fn_bClip(SDL_Rect *p_stFrom, SDL_Rect *p_stTo, long lWidth, long lHeight)
{
    SDL_Rect stAll = *p_stTo, stFrom = *p_stFrom;
    long lRight = SDL_min(stAll.x + stAll.w, lWidth), lBottom = SDL_min(stAll.y + stAll.h, lHeight);

    p_stTo->x = SDL_max(stAll.x, 0);
    p_stTo->y = SDL_max(stAll.y, 0);
    p_stTo->w = lRight - p_stTo->x;
    p_stTo->h = lBottom - p_stTo->y;
    if (stAll.w <= 0 || stAll.h <= 0 || p_stTo->w <= 0 || p_stTo->h <= 0)
        return FALSE;
    p_stFrom->x = stFrom.x + (p_stTo->x - stAll.x) * stFrom.w / stAll.w;
    p_stFrom->y = stFrom.y + (p_stTo->y - stAll.y) * stFrom.h / stAll.h;
    p_stFrom->w = SDL_max(p_stTo->w * stFrom.w / stAll.w, 1);
    p_stFrom->h = SDL_max(p_stTo->h * stFrom.h / stAll.h, 1);
    return TRUE;
}

static SDL_Rect fn_stGetRect(long lLeft, long lTop, long lRight, long lBottom)
{
    SDL_Rect st;

    st.x = lLeft;
    st.y = lTop;
    st.w = lRight - lLeft;
    st.h = lBottom - lTop;
    return st;
}

void GLI_VK_fn_vDrawPicture(const struct GLI_tdstPicture_ *p_stPicture, long lLeft, long lTop, long lRight, long lBottom)
{
    struct GLI_tdstDriverTexture_ *p_stScreen = GLI_VK_g_p_stScreen;
    struct GLI_tdstDriverTexture_ *p_stTexture = GLI_VK_fn_p_stCreateTexture(p_stPicture->ulWidth, p_stPicture->ulHeight, 1, p_stPicture->eFormat);
    SDL_Rect stFrom = fn_stGetRect(0, 0, p_stPicture->ulWidth, p_stPicture->ulHeight), stTo = fn_stGetRect(lLeft, lTop, lRight, lBottom);

    if (p_stTexture == NULL)
        return;
    fn_vSendPixels(p_stTexture, 0, p_stPicture->p_ucPixels, p_stPicture->ulWidth * p_stPicture->ucBitsPerPixel / 8, p_stPicture->eFormat);
    if (fn_bClip(&stFrom, &stTo, p_stScreen->ulWidth, p_stScreen->ulHeight))
    {
        GLI_VK_fn_vEndRendering();
        GLI_VK_fn_vSetLayout(GLI_VK_g_hCommands, &p_stTexture->stImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        GLI_VK_fn_vSetLayout(GLI_VK_g_hCommands, &p_stScreen->stImage, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        fn_vBlit(GLI_VK_g_hCommands, &p_stTexture->stImage, 0, &stFrom, &p_stScreen->stImage, 0, &stTo);
        p_stScreen->ulDrawn = GLI_VK_g_ulSubmission;
    }
    GLI_VK_fn_vReleaseTexture(p_stTexture);
}

static void fn_vWritePixels(struct GLI_tdstPicture_ *p_stPicture, const uint32_t *d_ulFrom, ACP_tdxBool bHasAlpha)
{
    unsigned long i, ulNb = p_stPicture->ulWidth * p_stPicture->ulHeight;

    for (i = 0; i < ulNb; i++)
    {
        uint32_t ul = d_ulFrom[i];

        if (p_stPicture->eFormat == GLI_E_Format565)
            ((uint16_t *)p_stPicture->p_ucPixels)[i] = (uint16_t)(((((ul >> 16) & 0xFF) * 31 + 127) / 255 << 11) | ((((ul >> 8) & 0xFF) * 63 + 127) / 255 << 5) | (((ul & 0xFF) * 31 + 127) / 255));
        else
            ((uint32_t *)p_stPicture->p_ucPixels)[i] = bHasAlpha ? ul : ul | 0xFF000000;
    }
}

ACP_tdxBool GLI_VK_fn_bReadDrawnPicture(struct GLI_tdstPicture_ *p_stPicture, long lLeft, long lTop, long lRight, long lBottom)
{
    struct GLI_tdstDriverTexture_ *p_stScreen = GLI_VK_g_p_stScreen, *p_stTexture;
    SDL_Rect stFrom = fn_stGetRect(0, 0, p_stScreen->ulWidth, p_stScreen->ulHeight), stTo = fn_stGetRect(lLeft, lTop, lRight, lBottom);
    VkImageSubresourceRange stAll = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
    VkClearColorValue stBlack = { { 0.0f } };
    VkBufferImageCopy stCopy;
    struct GLI_VK_tdstBuffer_ stRead;
    VkMemoryBarrier2 stBarrier = { VK_STRUCTURE_TYPE_MEMORY_BARRIER_2 };
    VkDependencyInfo stInfo = { VK_STRUCTURE_TYPE_DEPENDENCY_INFO };

    if (p_stPicture->eFormat != GLI_E_Format565 && p_stPicture->eFormat != GLI_E_Format8888)
        return FALSE;
    p_stTexture = GLI_VK_fn_p_stCreateTexture(p_stPicture->ulWidth, p_stPicture->ulHeight, 1, GLI_E_Format8888);
    if (p_stTexture == NULL)
        return FALSE;
    if (!GLI_VK_fn_bCreateBuffer(&stRead, p_stPicture->ulWidth * p_stPicture->ulHeight * sizeof(uint32_t), VK_BUFFER_USAGE_TRANSFER_DST_BIT, VK_MEMORY_PROPERTY_HOST_CACHED_BIT,
                                 VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
    {
        GLI_VK_fn_vReleaseTexture(p_stTexture);
        return FALSE;
    }
    GLI_VK_fn_vEndRendering();
    GLI_VK_fn_vSetLayout(GLI_VK_g_hCommands, &p_stTexture->stImage, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    M_VK(CmdClearColorImage)(GLI_VK_g_hCommands, p_stTexture->stImage.hImage, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &stBlack, 1, &stAll);
    if (fn_bClip(&stFrom, &stTo, p_stPicture->ulWidth, p_stPicture->ulHeight))
    {
        GLI_VK_fn_vSetLayout(GLI_VK_g_hCommands, &p_stTexture->stImage, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        GLI_VK_fn_vSetLayout(GLI_VK_g_hCommands, &p_stScreen->stImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        fn_vBlit(GLI_VK_g_hCommands, &p_stScreen->stImage, 0, &stFrom, &p_stTexture->stImage, 0, &stTo);
    }
    GLI_VK_fn_vSetLayout(GLI_VK_g_hCommands, &p_stTexture->stImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    memset(&stCopy, 0, sizeof(stCopy));
    stCopy.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    stCopy.imageSubresource.layerCount = 1;
    stCopy.imageExtent.width = p_stPicture->ulWidth;
    stCopy.imageExtent.height = p_stPicture->ulHeight;
    stCopy.imageExtent.depth = 1;
    M_VK(CmdCopyImageToBuffer)(GLI_VK_g_hCommands, p_stTexture->stImage.hImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, stRead.hBuffer, 1, &stCopy);
    stBarrier.srcStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
    stBarrier.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    stBarrier.dstStageMask = VK_PIPELINE_STAGE_2_HOST_BIT;
    stBarrier.dstAccessMask = VK_ACCESS_2_HOST_READ_BIT;
    stInfo.memoryBarrierCount = 1;
    stInfo.pMemoryBarriers = &stBarrier;
    M_VK(CmdPipelineBarrier2)(GLI_VK_g_hCommands, &stInfo);
    GLI_VK_fn_vSubmit(VK_NULL_HANDLE, VK_NULL_HANDLE, TRUE);
    fn_vWritePixels(p_stPicture, (const uint32_t *)stRead.p_ucMapped, GLI_VK_g_bScreenHasAlpha);
    GLI_VK_fn_vReleaseBuffer(&stRead);
    GLI_VK_fn_vReleaseTexture(p_stTexture);
    return TRUE;
}

struct GLI_tdstPicture_ *GLI_VK_fn_p_stGetShownPicture(void)
{
    return GLI_SHR_fn_p_stReadPicture(GLI_VK_g_p_stScreen->ulWidth, GLI_VK_g_p_stScreen->ulHeight);
}
