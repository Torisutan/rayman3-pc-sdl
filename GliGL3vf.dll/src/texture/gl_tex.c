/* gl_tex.c : textures, palettes, rendering into a texture, pictures */
#include <string.h>
#include "GliGL3vf/GliGL3vf.h"
#include "GLI/Specif/PC_Surface.h"

#define C_ulNbPalettes 8
#define C_iAllLevels 1000                      /* down to a single pixel; what OpenGL begins with */

static struct GLI_tdstPaletteColor_ gs_a_a_stPalettes[C_ulNbPalettes][GLI_C_ulNbColorsOfPalette];
static unsigned long gs_ulPalette, gs_ulPaletteState = 1;       /* gs_ulPaletteState: another number for every change */

/* how OpenGL reads the formats of the engine */
static ACP_tdxBool fn_bGetFormat(enum GLI_tdeTextureFormat_ eFormat, GLint *p_iKept, GLenum *p_eFormat, GLenum *p_eType, unsigned long *p_ulSize)
{
    *p_iKept = GL_RGBA8;
    *p_eFormat = GL_BGRA;
    switch (eFormat)
    {
    case GLI_E_Format888:
        *p_iKept = GL_RGB8;
        *p_eFormat = GL_BGR;
        *p_eType = GL_UNSIGNED_BYTE;
        *p_ulSize = 3;
        return TRUE;
    case GLI_E_FormatX888:
        *p_iKept = GL_RGB8;
        /* fall through */
    case GLI_E_Format8888:
        *p_eType = GL_UNSIGNED_BYTE;
        *p_ulSize = 4;
        return TRUE;
    case GLI_E_Format565:
        *p_iKept = GL_RGB8;
        *p_eFormat = GL_RGB;
        *p_eType = GL_UNSIGNED_SHORT_5_6_5;
        *p_ulSize = 2;
        return TRUE;
    case GLI_E_Format1555:
        *p_eType = GL_UNSIGNED_SHORT_1_5_5_5_REV;
        *p_ulSize = 2;
        return TRUE;
    case GLI_E_Format4444:
        *p_eType = GL_UNSIGNED_SHORT_4_4_4_4_REV;
        *p_ulSize = 2;
        return TRUE;
    case GLI_E_FormatPalette:                   /* its colours: GLI_GL3_fn_vColorTexture */
        *p_eFormat = GL_RGBA;
        *p_eType = GL_UNSIGNED_BYTE;
        *p_ulSize = 1;
        return TRUE;
    }
    return FALSE;
}

enum GLI_tdeTextureFormat_ GLI_GL3_fn_eGetScreenFormat(void)
{
    return GLI_GL3_g_bScreenHasAlpha ? GLI_E_Format8888 : GLI_E_FormatX888;
}

/* the compressed ones not: the engine then takes the textures as they are, which looks better */
ACP_tdxBool GLI_GL3_fn_bIsTextureFormatSupported(enum GLI_tdeTextureFormat_ eFormat)
{
    GLint iKept;
    GLenum eReadFormat, eType;
    unsigned long ulSize;

    return fn_bGetFormat(eFormat, &iKept, &eReadFormat, &eType, &ulSize);
}

struct GLI_tdstDriverTexture_ *GLI_GL3_fn_p_stCreateTexture(unsigned long ulWidth, unsigned long ulHeight, unsigned long ulNbLevels, enum GLI_tdeTextureFormat_ eFormat)
{
    struct GLI_tdstDriverTexture_ *p_stTexture;
    GLint iKept;
    GLenum eReadFormat, eType;
    unsigned long ulSize, i;

    if (!fn_bGetFormat(eFormat, &iKept, &eReadFormat, &eType, &ulSize))
        return NULL;
    p_stTexture = (struct GLI_tdstDriverTexture_ *)SDL_calloc(1, sizeof(struct GLI_tdstDriverTexture_));
    if (p_stTexture == NULL)
        return NULL;
    p_stTexture->ulWidth = ulWidth;
    p_stTexture->ulHeight = ulHeight;
    p_stTexture->eFormat = eFormat;
    M_GL(GenTextures)(1, &p_stTexture->uiTexture);
    M_GL(ActiveTexture)(GL_TEXTURE0);
    M_GL(BindTexture)(GL_TEXTURE_2D, p_stTexture->uiTexture);
    M_GL(TexParameteri)(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, ulNbLevels - 1);
    for (i = 0; i < ulNbLevels; i++)
        M_GL(TexImage2D)(GL_TEXTURE_2D, i, iKept, SDL_max(ulWidth >> i, 1), SDL_max(ulHeight >> i, 1), 0, eReadFormat, eType, NULL);
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedTextures;
    return p_stTexture;
}

struct GLI_tdstDriverTexture_ *GLI_GL3_fn_p_stCreateRenderTexture(unsigned long ulWidth, unsigned long ulHeight)
{
    struct GLI_tdstDriverTexture_ *p_stTexture = GLI_GL3_fn_p_stCreateTexture(ulWidth, ulHeight, 1, GLI_GL3_fn_eGetScreenFormat());
    ACP_tdxBool bDone;

    if (p_stTexture == NULL)
        return NULL;
    bDone = GLI_GL3_fn_bCreateFrame(p_stTexture, TRUE);
    GLI_GL3_fn_vSetTarget(NULL);
    if (bDone)
        return p_stTexture;
    GLI_GL3_fn_vReleaseTexture(p_stTexture);
    return NULL;
}

/* bmp or png */
struct GLI_tdstDriverTexture_ *GLI_GL3_fn_p_stLoadTextureFromFile(const char *p_szFileName, unsigned long *p_ulWidth, unsigned long *p_ulHeight)
{
    struct GLI_tdstDriverTexture_ *p_stTexture = NULL;
    SDL_Surface *p_stFile = SDL_LoadSurface(p_szFileName), *p_stSurface = NULL;

    if (p_stFile != NULL)
        p_stSurface = SDL_ConvertSurface(p_stFile, SDL_PIXELFORMAT_ARGB8888);
    if (p_stSurface != NULL && (p_stTexture = GLI_GL3_fn_p_stCreateTexture(p_stSurface->w, p_stSurface->h, 1, GLI_E_Format8888)) != NULL)
    {
        GLI_GL3_fn_vCopyInTexture(p_stTexture, 0, p_stSurface->pixels, p_stSurface->pitch, GLI_E_Format8888);
        /* the album shows it smaller than it is */
        M_GL(BindTexture)(GL_TEXTURE_2D, p_stTexture->uiTexture);
        M_GL(TexParameteri)(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, C_iAllLevels);
        M_GL(GenerateMipmap)(GL_TEXTURE_2D);
        GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedTextures;
        *p_ulWidth = p_stSurface->w;
        *p_ulHeight = p_stSurface->h;
    }
    SDL_DestroySurface(p_stSurface);
    SDL_DestroySurface(p_stFile);
    return p_stTexture;
}

void GLI_GL3_fn_vReleaseTexture(struct GLI_tdstDriverTexture_ *p_stTexture)
{
    GLI_SHR_fn_vForgetTexture(p_stTexture);
    M_GL(DeleteFramebuffers)(1, &p_stTexture->uiFrame);         /* 0 is left out */
    M_GL(DeleteRenderbuffers)(1, &p_stTexture->uiDepth);
    M_GL(DeleteTextures)(1, &p_stTexture->uiTexture);
    SDL_free(p_stTexture->p_ucLocked);
    SDL_free(p_stTexture);
}

static void fn_vSendPixels(struct GLI_tdstDriverTexture_ *p_stTexture, unsigned long ulLevel, const void *p_vPixels, unsigned long ulPitch, enum GLI_tdeTextureFormat_ eFormat)
{
    GLint iKept;
    GLenum eReadFormat, eType;
    unsigned long ulSize;

    if (!fn_bGetFormat(eFormat, &iKept, &eReadFormat, &eType, &ulSize))
        return;
    M_GL(ActiveTexture)(GL_TEXTURE0);
    M_GL(BindTexture)(GL_TEXTURE_2D, p_stTexture->uiTexture);
    M_GL(PixelStorei)(GL_UNPACK_ALIGNMENT, 1);
    M_GL(PixelStorei)(GL_UNPACK_ROW_LENGTH, ulPitch / ulSize);
    M_GL(TexSubImage2D)(GL_TEXTURE_2D, ulLevel, 0, 0, SDL_max(p_stTexture->ulWidth >> ulLevel, 1), SDL_max(p_stTexture->ulHeight >> ulLevel, 1), eReadFormat, eType, p_vPixels);
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedTextures;
}

void GLI_GL3_fn_vCopyInTexture(struct GLI_tdstDriverTexture_ *p_stTexture, unsigned long ulLevel, const void *p_vPixels, unsigned long ulPitch, enum GLI_tdeTextureFormat_ eFormat)
{
    fn_vSendPixels(p_stTexture, ulLevel, p_vPixels, ulPitch, eFormat);
}

static unsigned long fn_ulGetPitch(const struct GLI_tdstDriverTexture_ *p_stTexture)
{
    GLint iKept;
    GLenum eReadFormat, eType;
    unsigned long ulSize = 0;

    fn_bGetFormat(p_stTexture->eFormat, &iKept, &eReadFormat, &eType, &ulSize);
    return p_stTexture->ulWidth * ulSize;
}

void *GLI_GL3_fn_p_vLockTexture(struct GLI_tdstDriverTexture_ *p_stTexture, long *p_lPitch)
{
    *p_lPitch = fn_ulGetPitch(p_stTexture);
    if (p_stTexture->p_ucLocked == NULL)
        p_stTexture->p_ucLocked = (unsigned char *)SDL_calloc(p_stTexture->ulHeight, *p_lPitch);
    return p_stTexture->p_ucLocked;
}

void GLI_GL3_fn_vUnlockTexture(struct GLI_tdstDriverTexture_ *p_stTexture)
{
    if (p_stTexture->eFormat == GLI_E_FormatPalette)
        p_stTexture->ulPalette = 0;
    else
        fn_vSendPixels(p_stTexture, 0, p_stTexture->p_ucLocked, fn_ulGetPitch(p_stTexture), p_stTexture->eFormat);
}

void GLI_GL3_fn_vSetPalette(unsigned long ulPalette, const struct GLI_tdstPaletteColor_ *a_stColors)
{
    if (ulPalette >= C_ulNbPalettes)
        return;
    memcpy(gs_a_a_stPalettes[ulPalette], a_stColors, sizeof(gs_a_a_stPalettes[ulPalette]));
    gs_ulPaletteState++;
}

void GLI_GL3_fn_vSelectPalette(unsigned long ulPalette)
{
    if (ulPalette >= C_ulNbPalettes || ulPalette == gs_ulPalette)
        return;
    gs_ulPalette = ulPalette;
    gs_ulPaletteState++;
}

void GLI_GL3_fn_vColorTexture(struct GLI_tdstDriverTexture_ *p_stTexture)
{
    struct GLI_tdstPaletteColor_ *d_stPixels;
    unsigned long i, ulNb = p_stTexture->ulWidth * p_stTexture->ulHeight;

    if (p_stTexture->eFormat != GLI_E_FormatPalette || p_stTexture->ulPalette == gs_ulPaletteState || p_stTexture->p_ucLocked == NULL)
        return;
    d_stPixels = (struct GLI_tdstPaletteColor_ *)SDL_malloc(ulNb * sizeof(struct GLI_tdstPaletteColor_));
    if (d_stPixels == NULL)
        return;
    for (i = 0; i < ulNb; i++)
        d_stPixels[i] = gs_a_a_stPalettes[gs_ulPalette][p_stTexture->p_ucLocked[i]];
    M_GL(ActiveTexture)(GL_TEXTURE0);
    M_GL(BindTexture)(GL_TEXTURE_2D, p_stTexture->uiTexture);
    M_GL(PixelStorei)(GL_UNPACK_ROW_LENGTH, 0);
    M_GL(TexSubImage2D)(GL_TEXTURE_2D, 0, 0, 0, p_stTexture->ulWidth, p_stTexture->ulHeight, GL_RGBA, GL_UNSIGNED_BYTE, d_stPixels);
    SDL_free(d_stPixels);
    p_stTexture->ulPalette = gs_ulPaletteState;
}

ACP_tdxBool GLI_GL3_fn_bBeginRenderInTexture(struct GLI_tdstDriverTexture_ *p_stTexture)
{
    if (p_stTexture == NULL || p_stTexture->uiFrame == 0)
        return FALSE;
    GLI_GL3_fn_vSetTarget(p_stTexture);
    GLI_SHR_fn_vSetViewport(0, 0, p_stTexture->ulWidth, p_stTexture->ulHeight);         /* so does Direct3D */
    return TRUE;
}

void GLI_GL3_fn_vEndRenderInTexture(void)
{
    GLI_GL3_fn_vSetTarget(NULL);
    GLI_SHR_fn_vSetViewport(0, 0, GLI_GL3_g_stScreen.ulWidth, GLI_GL3_g_stScreen.ulHeight);
}

static struct GLI_tdstDriverTexture_ *fn_p_stCreatePicture(unsigned long ulWidth, unsigned long ulHeight, enum GLI_tdeTextureFormat_ eFormat)
{
    struct GLI_tdstDriverTexture_ *p_stTexture = GLI_GL3_fn_p_stCreateTexture(ulWidth, ulHeight, 1, eFormat);

    if (p_stTexture == NULL)
        return NULL;
    if (GLI_GL3_fn_bCreateFrame(p_stTexture, FALSE))
        return p_stTexture;
    GLI_GL3_fn_vSetTarget(NULL);
    GLI_GL3_fn_vReleaseTexture(p_stTexture);
    return NULL;
}

void GLI_GL3_fn_vDrawPicture(const struct GLI_tdstPicture_ *p_stPicture, long lLeft, long lTop, long lRight, long lBottom)
{
    struct GLI_tdstDriverTexture_ *p_stTexture = fn_p_stCreatePicture(p_stPicture->ulWidth, p_stPicture->ulHeight, p_stPicture->eFormat);
    ACP_tdxBool bSameSize = lRight - lLeft == (long)p_stPicture->ulWidth && lBottom - lTop == (long)p_stPicture->ulHeight;

    if (p_stTexture == NULL)
        return;
    fn_vSendPixels(p_stTexture, 0, p_stPicture->p_ucPixels, p_stPicture->ulWidth * p_stPicture->ucBitsPerPixel / 8, p_stPicture->eFormat);
    M_GL(BindFramebuffer)(GL_READ_FRAMEBUFFER, p_stTexture->uiFrame);
    M_GL(BindFramebuffer)(GL_DRAW_FRAMEBUFFER, GLI_GL3_g_stScreen.uiFrame);
    M_GL(BlitFramebuffer)(0, 0, p_stPicture->ulWidth, p_stPicture->ulHeight, lLeft, lTop, lRight, lBottom, GL_COLOR_BUFFER_BIT, bSameSize ? GL_NEAREST : GL_LINEAR);
    GLI_GL3_fn_vSetTarget(NULL);
    GLI_GL3_fn_vReleaseTexture(p_stTexture);
}

ACP_tdxBool GLI_GL3_fn_bReadDrawnPicture(struct GLI_tdstPicture_ *p_stPicture, long lLeft, long lTop, long lRight, long lBottom)
{
    struct GLI_tdstDriverTexture_ *p_stTexture;
    ACP_tdxBool bSameSize = lRight - lLeft == (long)GLI_GL3_g_stScreen.ulWidth && lBottom - lTop == (long)GLI_GL3_g_stScreen.ulHeight;
    GLint iKept;
    GLenum eFormat, eType;
    unsigned long ulSize;

    if (!fn_bGetFormat(p_stPicture->eFormat, &iKept, &eFormat, &eType, &ulSize))
        return FALSE;
    p_stTexture = fn_p_stCreatePicture(p_stPicture->ulWidth, p_stPicture->ulHeight, GLI_E_Format8888);
    if (p_stTexture == NULL)
        return FALSE;
    GLI_GL3_fn_vMakeBlack();
    M_GL(BindFramebuffer)(GL_READ_FRAMEBUFFER, GLI_GL3_g_stScreen.uiFrame);
    M_GL(BlitFramebuffer)(0, 0, GLI_GL3_g_stScreen.ulWidth, GLI_GL3_g_stScreen.ulHeight, lLeft, lTop, lRight, lBottom, GL_COLOR_BUFFER_BIT, bSameSize ? GL_NEAREST : GL_LINEAR);
    M_GL(BindFramebuffer)(GL_READ_FRAMEBUFFER, p_stTexture->uiFrame);
    M_GL(PixelStorei)(GL_PACK_ALIGNMENT, 1);
    M_GL(ReadPixels)(0, 0, p_stPicture->ulWidth, p_stPicture->ulHeight, eFormat, eType, p_stPicture->p_ucPixels);
    GLI_GL3_fn_vSetTarget(NULL);
    GLI_GL3_fn_vReleaseTexture(p_stTexture);
    return TRUE;
}

/* the picture shown last is still where it was drawn */
struct GLI_tdstPicture_ *GLI_GL3_fn_p_stGetShownPicture(void)
{
    struct GLI_tdstPicture_ *p_stPicture = GLI_fn_p_stCreatePicture(GLI_GL3_g_stScreen.ulWidth, GLI_GL3_g_stScreen.ulHeight, 32);

    if (p_stPicture != NULL && !GLI_GL3_fn_bReadDrawnPicture(p_stPicture, 0, 0, p_stPicture->ulWidth, p_stPicture->ulHeight))
        GLI_fn_vFreePicture(&p_stPicture);
    return p_stPicture;
}
