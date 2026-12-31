/* gl_dev.c : the context, the picture the driver draws into and its way into the window */
#include <string.h>
#include "GliGL3vf/GliGL3vf.h"
#include "RM3/Specif/sdl_gameitf.h"

struct GLI_GL3_tdstFunctions_ GLI_GL3_g_stFunctions;
struct GLI_tdstDriverTexture_ GLI_GL3_g_stScreen;
unsigned long GLI_GL3_g_ulTargetWidth, GLI_GL3_g_ulTargetHeight;
ACP_tdxBool GLI_GL3_g_bScreenHasAlpha;

static SDL_Window *gs_p_stWindow;
static SDL_GLContext gs_hContext;

static ACP_tdxBool fn_bGetFunctions(void)
{
    ACP_tdxBool bAll = TRUE;

#define M(tdxResult, Name, Args) \
    *(SDL_FunctionPointer *)&GLI_GL3_g_stFunctions.p_fn_##Name = SDL_GL_GetProcAddress("gl" #Name); \
    if (GLI_GL3_g_stFunctions.p_fn_##Name == NULL) \
    { \
        SDL_LogError(SDL_LOG_CATEGORY_RENDER, "OpenGL has no gl" #Name); \
        bAll = FALSE; \
    }
    GLI_GL3_M_FUNCTIONS
#undef M
    return bAll;
}

ACP_tdxBool GLI_GL3_fn_bCreateFrame(struct GLI_tdstDriverTexture_ *p_stTexture, ACP_tdxBool bWithDepth)
{
    M_GL(GenFramebuffers)(1, &p_stTexture->uiFrame);
    M_GL(BindFramebuffer)(GL_FRAMEBUFFER, p_stTexture->uiFrame);
    M_GL(FramebufferTexture2D)(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, p_stTexture->uiTexture, 0);
    if (bWithDepth)
    {
        M_GL(GenRenderbuffers)(1, &p_stTexture->uiDepth);
        M_GL(BindRenderbuffer)(GL_RENDERBUFFER, p_stTexture->uiDepth);
        M_GL(RenderbufferStorage)(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, p_stTexture->ulWidth, p_stTexture->ulHeight);
        M_GL(FramebufferRenderbuffer)(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, p_stTexture->uiDepth);
    }
    return M_GL(CheckFramebufferStatus)(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
}

/* NULL: the screen */
void GLI_GL3_fn_vSetTarget(const struct GLI_tdstDriverTexture_ *p_stTexture)
{
    if (p_stTexture == NULL)
        p_stTexture = &GLI_GL3_g_stScreen;
    M_GL(BindFramebuffer)(GL_FRAMEBUFFER, p_stTexture->uiFrame);
    GLI_GL3_g_ulTargetWidth = p_stTexture->ulWidth;
    GLI_GL3_g_ulTargetHeight = p_stTexture->ulHeight;
}

ACP_tdxBool GLI_GL3_fn_bCreateDevice(struct GLI_tdstDriverDevice_ *p_stDevice)
{
    struct GLI_tdstDriverTexture_ *p_stScreen;

    gs_p_stWindow = GAM_fn_p_stGetWindow();
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    gs_hContext = SDL_GL_CreateContext(gs_p_stWindow);
    if (gs_hContext == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER, "no OpenGL 3.3 core context: %s", SDL_GetError());
        return FALSE;
    }
    if (!fn_bGetFunctions())
        return FALSE;
    SDL_Log("%s, OpenGL %s", (const char *)M_GL(GetString)(GL_RENDERER), (const char *)M_GL(GetString)(GL_VERSION));
    if (p_stDevice->bFullScreen)
        SDL_SetWindowFullscreen(gs_p_stWindow, true);
    /* late pictures at once instead of a whole refresh later, where the driver can do that */
    if (!SDL_GL_SetSwapInterval(-1))
        SDL_GL_SetSwapInterval(1);

    /* in a window retail's picture has no alpha: it reads as 1 */
    GLI_GL3_g_bScreenHasAlpha = p_stDevice->bFullScreen;
    p_stScreen = GLI_GL3_fn_p_stCreateTexture(p_stDevice->ulWidth, p_stDevice->ulHeight, 1, GLI_GL3_fn_eGetScreenFormat());
    if (p_stScreen == NULL)
        return FALSE;
    GLI_GL3_g_stScreen = *p_stScreen;
    SDL_free(p_stScreen);
    if (!GLI_GL3_fn_bCreateFrame(&GLI_GL3_g_stScreen, TRUE) || !GLI_GL3_fn_bInitDraw())
        return FALSE;
    GLI_GL3_fn_vSetTarget(NULL);
    GLI_SHR_fn_vSetViewport(0, 0, p_stDevice->ulWidth, p_stDevice->ulHeight);
    GLI_GL3_fn_vClear(GLI_E_ClearTarget | GLI_E_ClearZBuffer | GLI_E_ClearStencil, 0, 1.0f, 0);
    p_stDevice->lBitsPerPixel = 32;
    p_stDevice->bHasStencil = TRUE;
    return TRUE;
}

/* everything of OpenGL goes with its context */
void GLI_GL3_fn_vReleaseDevice(void)
{
    SDL_GL_DestroyContext(gs_hContext);
    gs_hContext = NULL;
    memset(&GLI_GL3_g_stScreen, 0, sizeof(GLI_GL3_g_stScreen));
}

void GLI_GL3_fn_vGetCaps(struct GLI_tdstDriverCaps_ *p_stCaps)
{
    const SDL_DisplayMode *p_stMode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(gs_p_stWindow));

    p_stCaps->ulRefreshRate = p_stMode != NULL ? (unsigned long)(p_stMode->refresh_rate + 0.5f) : 0;
    p_stCaps->ulMaxStreams = 2;
    p_stCaps->bMipMapping = TRUE;
    p_stCaps->bCanEndStages = TRUE;
    p_stCaps->bCanAddSignedAndSubtract = TRUE;
}

/* turned over, as large as the window allows without another shape */
void GLI_GL3_fn_vShowPicture(void)
{
    int iWidth, iHeight, iLeft, iTop, iShownWidth, iShownHeight;
    int iPictureWidth = GLI_GL3_g_stScreen.ulWidth, iPictureHeight = GLI_GL3_g_stScreen.ulHeight;

    if (!SDL_GetWindowSizeInPixels(gs_p_stWindow, &iWidth, &iHeight) || iWidth <= 0 || iHeight <= 0)
        return;
    iShownWidth = iWidth;
    iShownHeight = iHeight;
    if (iWidth * iPictureHeight > iHeight * iPictureWidth)
        iShownWidth = iHeight * iPictureWidth / iPictureHeight;
    else
        iShownHeight = iWidth * iPictureHeight / iPictureWidth;
    iLeft = (iWidth - iShownWidth) / 2;
    iTop = (iHeight - iShownHeight) / 2;
    M_GL(BindFramebuffer)(GL_DRAW_FRAMEBUFFER, 0);
    M_GL(BindFramebuffer)(GL_READ_FRAMEBUFFER, GLI_GL3_g_stScreen.uiFrame);
    if (iShownWidth != iWidth || iShownHeight != iHeight)
        GLI_GL3_fn_vMakeBlack();
    M_GL(BlitFramebuffer)(0, 0, iPictureWidth, iPictureHeight, iLeft, iTop + iShownHeight, iLeft + iShownWidth, iTop, GL_COLOR_BUFFER_BIT,
                          iShownWidth == iPictureWidth && iShownHeight == iPictureHeight ? GL_NEAREST : GL_LINEAR);
    SDL_GL_SwapWindow(gs_p_stWindow);
    GLI_GL3_fn_vSetTarget(NULL);
}
