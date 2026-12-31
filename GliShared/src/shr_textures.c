/* shr_textures.c : palettes, and what both drivers do in the same way with pictures and the window */
#include <string.h>
#include <SDL3/SDL_video.h>
#include "GliShared/GLI_FixedFunction.h"
#include "GLI/Specif/PC_Surface.h"
#include "RM3/Specif/sdl_gameitf.h"

#define C_ulNbPalettes 8

unsigned long GLI_SHR_g_ulPaletteState = 1;

static struct GLI_tdstPaletteColor_ gs_a_a_stPalettes[C_ulNbPalettes][GLI_C_ulNbColorsOfPalette];
static unsigned long gs_ulPalette;

void GLI_SHR_fn_vSetPalette(unsigned long ulPalette, const struct GLI_tdstPaletteColor_ *a_stColors)
{
    if (ulPalette >= C_ulNbPalettes)
        return;
    memcpy(gs_a_a_stPalettes[ulPalette], a_stColors, sizeof(gs_a_a_stPalettes[ulPalette]));
    GLI_SHR_g_ulPaletteState++;
}

void GLI_SHR_fn_vSelectPalette(unsigned long ulPalette)
{
    if (ulPalette >= C_ulNbPalettes || ulPalette == gs_ulPalette)
        return;
    gs_ulPalette = ulPalette;
    GLI_SHR_g_ulPaletteState++;
}

const struct GLI_tdstPaletteColor_ *GLI_SHR_fn_a_stGetPalette(void)
{
    return gs_a_a_stPalettes[gs_ulPalette];
}

void GLI_SHR_fn_vGetCaps(struct GLI_tdstDriverCaps_ *p_stCaps)
{
    const SDL_DisplayMode *p_stMode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(GAM_fn_p_stGetWindow()));

    p_stCaps->ulRefreshRate = p_stMode != NULL ? (unsigned long)(p_stMode->refresh_rate + 0.5f) : 0;
    p_stCaps->ulMaxStreams = GLI_SHR_C_ulNbStreams;
    p_stCaps->bMipMapping = TRUE;
    p_stCaps->bCanEndStages = TRUE;
    p_stCaps->bCanAddSignedAndSubtract = TRUE;
}

void GLI_SHR_fn_vFitPicture(int iPictureWidth, int iPictureHeight, int iWidth, int iHeight, SDL_Rect *p_stPlace)
{
    p_stPlace->w = iWidth;
    p_stPlace->h = iHeight;
    if (iWidth * iPictureHeight > iHeight * iPictureWidth)
        p_stPlace->w = iHeight * iPictureWidth / iPictureHeight;
    else
        p_stPlace->h = iWidth * iPictureHeight / iPictureWidth;
    p_stPlace->x = (iWidth - p_stPlace->w) / 2;
    p_stPlace->y = (iHeight - p_stPlace->h) / 2;
}

SDL_Surface *GLI_SHR_fn_p_stLoadPicture(const char *p_szFileName)
{
    SDL_Surface *p_stFile = SDL_LoadSurface(p_szFileName), *p_stSurface = NULL;

    if (p_stFile != NULL)
        p_stSurface = SDL_ConvertSurface(p_stFile, SDL_PIXELFORMAT_ARGB8888);
    SDL_DestroySurface(p_stFile);
    return p_stSurface;
}

/* the picture shown last is still where it was drawn */
struct GLI_tdstPicture_ *GLI_SHR_fn_p_stReadPicture(unsigned long ulWidth, unsigned long ulHeight)
{
    struct GLI_tdstPicture_ *p_stPicture = GLI_fn_p_stCreatePicture(ulWidth, ulHeight, 32);

    if (p_stPicture != NULL && !GLI_g_p_stDriver->bReadDrawnPicture(p_stPicture, 0, 0, ulWidth, ulHeight))
        GLI_fn_vFreePicture(&p_stPicture);
    return p_stPicture;
}
