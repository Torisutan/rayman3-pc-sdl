/* the page Video of the options: the consoles had one, the PC none */
#include <SDL3/SDL.h>
#include "GAM.h"
#include "DPT.h"
#include "FIL.h"
#include "GLI/Specif/DispMode.h"
#include "GLI/Specif/GLI_Drivers.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GAM/GameMenu2D/DefineMenu2D.h"
#include "GAM/GameMenu2D/DisplayMenu2D.h"
#include "GAM/GameMenu2D/ScreenMenu2D.h"
#include "GAM/GameMenu2D/SoundMenu2D.h"
#include "RM3/gameitf.h"

#define C_lMaxNbSizes 20

typedef struct { int lWidth; int lHeight; } tdstScreenSize;

/* the texts of the game have none of these; Latin 1, as its font */
static const struct { const char *szLanguage, *szFullScreen, *szSize, *szRenderer; } gs_a_stTexts[] =
{
    { "English", "Full screen", "Size", "Renderer" },
    { "French", "Plein \351cran", "Taille", "Rendu" },
    { "German", "Vollbild", "Gr\366\337e", "Renderer" },
    { "Spanish", "Pantalla completa", "Tama\361o", "Renderizador" },
    { "Italian", "Schermo intero", "Dimensioni", "Renderer" }
};

static const tdstScreenSize gs_a_stCommonSizes[] =
{
    { 640, 480 }, { 800, 600 }, { 1024, 768 }, { 1280, 720 }, { 1280, 800 }, { 1280, 960 }, { 1600, 900 }, { 1600, 1200 },
    { 1920, 1080 }, { 1920, 1200 }, { 2560, 1080 }, { 2560, 1440 }, { 3440, 1440 }, { 3840, 2160 }
};

static tdstScreenSize gs_a_stSizes[C_lMaxNbSizes];
static int gs_lNbSizes, gs_lSize, gs_lSizeBefore;
static ACP_tdxBool gs_bFullScreen;
static tdstScreenSize gs_stDesktop;
static const GLI_tdstDriver *gs_p_stDriver;
static unsigned int gs_ulText;

static int fn_lAddSize(int lWidth, int lHeight)
{
    int i, j;

    for (i = 0; i < gs_lNbSizes && (gs_a_stSizes[i].lWidth < lWidth || (gs_a_stSizes[i].lWidth == lWidth && gs_a_stSizes[i].lHeight < lHeight)); i++)
        ;
    if (i < gs_lNbSizes && gs_a_stSizes[i].lWidth == lWidth && gs_a_stSizes[i].lHeight == lHeight)
        return i;
    for (j = gs_lNbSizes++; j > i; j--)
        gs_a_stSizes[j] = gs_a_stSizes[j - 1];
    gs_a_stSizes[i].lWidth = lWidth;
    gs_a_stSizes[i].lHeight = lHeight;
    return i;
}

static void fn_vWriteLines(void)
{
    struct tdstMenu2DPages_ *p_stPage = &aMenu2DPages[g_VideoOptionPage];

    SDL_snprintf(p_stPage->aText[eVideoOptionEntry_FullScreen], sizeof(p_stPage->aText[0]), "%s : %s", gs_a_stTexts[gs_ulText].szFullScreen,
        FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[gs_bFullScreen ? eMenuText_Yes : eMenuText_No].hText));
    SDL_snprintf(p_stPage->aText[eVideoOptionEntry_Size], sizeof(p_stPage->aText[0]), "%s : %d x %d", gs_a_stTexts[gs_ulText].szSize, gs_a_stSizes[gs_lSize].lWidth, gs_a_stSizes[gs_lSize].lHeight);
    SDL_snprintf(p_stPage->aText[eVideoOptionEntry_Renderer], sizeof(p_stPage->aText[0]), "%s : %s", gs_a_stTexts[gs_ulText].szRenderer, gs_p_stDriver->szName);
}

void M2D_fn_vStoreScreenOptions(void)
{
    char szLanguage[32];
    unsigned int i;

    FIL_fn_ulGetProfileString("Rayman3", "Language", "English", szLanguage, sizeof(szLanguage), DPT_fn_szGetUbiIniFile());
    for (gs_ulText = SDL_arraysize(gs_a_stTexts) - 1; gs_ulText > 0 && SDL_strcasecmp(gs_a_stTexts[gs_ulText].szLanguage, szLanguage); gs_ulText--)
        ;
    gs_lNbSizes = 0;
    if (!GAM_fn_bGetDesktopSize(&gs_stDesktop.lWidth, &gs_stDesktop.lHeight))
    {
        gs_stDesktop.lWidth = GLI_fn_lDisplayModeWidth();
        gs_stDesktop.lHeight = GLI_fn_lDisplayModeHeight();
    }
    if (gs_stDesktop.lHeight * 4 > gs_stDesktop.lWidth * 3)        /* as GLI_vParseDisplayMode does */
        gs_stDesktop.lHeight = gs_stDesktop.lWidth * 3 / 4;
    for (i = 0; i < SDL_arraysize(gs_a_stCommonSizes); i++)
        if (gs_a_stCommonSizes[i].lWidth <= gs_stDesktop.lWidth && gs_a_stCommonSizes[i].lHeight <= gs_stDesktop.lHeight)
            fn_lAddSize(gs_a_stCommonSizes[i].lWidth, gs_a_stCommonSizes[i].lHeight);
    fn_lAddSize(gs_stDesktop.lWidth, gs_stDesktop.lHeight);
    gs_lSize = gs_lSizeBefore = fn_lAddSize(GLI_fn_lDisplayModeWidth(), GLI_fn_lDisplayModeHeight());
    gs_bFullScreen = GLI_fn_lIsFullScreenMode() != 0;
    gs_p_stDriver = GLI_g_p_stDriver;
    fn_vWriteLines();
}

void M2D_fn_vChangeScreenOption(int lDirection)
{
    switch (g_CurrentSelection)
    {
    case eVideoOptionEntry_FullScreen:
        gs_bFullScreen = !gs_bFullScreen;
        break;
    case eVideoOptionEntry_Size:
        gs_lSize = (gs_lSize + lDirection + gs_lNbSizes) % gs_lNbSizes;
        break;
    case eVideoOptionEntry_Renderer:
        gs_p_stDriver = GLI_fn_p_stGetDriverAfter(gs_p_stDriver);
        break;
    }
    fn_vPlaySoundInGameMenu2D(eSoundMenu2DMove);
    fn_vWriteLines();
}

void M2D_fn_vApplyScreenOptions(void)
{
    const tdstScreenSize *p_stSize = &gs_a_stSizes[gs_lSize];
    ACP_tdxBool bNewMode = gs_lSize != gs_lSizeBefore || gs_bFullScreen != (GLI_fn_lIsFullScreenMode() != 0);
    char szMode[64];

    if (!bNewMode && gs_p_stDriver == GLI_g_p_stDriver)
        return;
    if (gs_bFullScreen && p_stSize->lWidth == gs_stDesktop.lWidth && p_stSize->lHeight == gs_stDesktop.lHeight)
        SDL_strlcpy(szMode, "Desktop", sizeof(szMode));
    else
        SDL_snprintf(szMode, sizeof(szMode), "%d - %d x %d x 32", gs_bFullScreen ? 1 : 0, p_stSize->lWidth, p_stSize->lHeight);
    GAM_fn_vAskForScreen(gs_p_stDriver, bNewMode ? szMode : NULL);
}
