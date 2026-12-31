#include "GAM/specif/PC/DrawSem.h"
#include <SDL3/SDL.h>
#include <stdlib.h>
#include <string.h>
#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "GLI/Init_Gli.h"
#include "GLI.h"
#include "GLI/Specif/DispMode.h"
#include "GLI/Specif/GLI_Drivers.h"
#include "GMT.h"
#include "IPT.h"
#include "MMG.h"
#include "MOR.h"
#include "RM3.h"
#include "SND.h"
#include "SPO.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DllInterface.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "VIG/Specif/PC_Vignette.h"
#include "SHW/ShadDraw.h"
#include "SHW/ShwFunct.h"
#include "VID/Specif/VID_Specif.h"
#include "RM3/Specif/sdl_gameitf.h"
#include "GAM/specif/PC/LoadGame.h"
#include "GLI/DevVpt.h"
#include "VID/VID_Pub.h"
#include "DPT.h"
#include "FIL.h"

#define C_szTitle "Rayman III"

short g_h_AllCm_MainDisplayDevice;
short g_h_AllCm_MainDisplayViewPort;
struct GLI_tdstSpecificAttributesFor3D_ g_st_AllCm_Attributes3D;

static SDL_Window    *gs_p_stWindow = NULL;
static SDL_Semaphore *gs_p_stDrawSemaphore = NULL;
static char           gs_szCmdLine[256];
static char           gs_szPauseTitle[256];
static char           gs_szRestoreTitle[256];
static ACP_tdxBool    gs_bClipCursor = 0;

void fn_v_EngMain_EmptyFunction__Fv(void)
{
}

short fn_hGetGLDDevice(unsigned long _ulValue)
{
    return g_h_AllCm_MainDisplayDevice;
}

char *GAM_fn_szGetCmdLine(void)
{
    return gs_szCmdLine;
}

SDL_Window *GAM_fn_p_stGetWindow(void)
{
    return gs_p_stWindow;
}

int GAM_fn_bIsApplicationRunning(void)
{
    if (GAM_PC_g_bApplicationActive && GAM_PC_g_bApplicationRunning)
        return 1;
    return 0;
}

/* the texts of the game are in Latin 1 */
static void fn_vSetTitle(const char *szTitle)
{
    char *szUtf8 = SDL_iconv_string("UTF-8", "ISO-8859-1", szTitle, SDL_strlen(szTitle) + 1);

    SDL_SetWindowTitle(gs_p_stWindow, szUtf8 ? szUtf8 : szTitle);
    SDL_free(szUtf8);
}

void GAM_fn_vActivateClipCursor(void)
{
    gs_bClipCursor = 1;
}

void GAM_fn_vClipCursor(void)
{
    if (gs_bClipCursor)
    {
        SDL_SetWindowRelativeMouseMode(gs_p_stWindow, true);
    }
}

void GAM_fn_vUnclipCursor(void)
{
    SDL_SetWindowRelativeMouseMode(gs_p_stWindow, false);
}

/* one thread draws at a time: the game or, while a level loads, the one of the loading picture */
void *fn_hGetDrawSemaphore(void)
{
    return gs_p_stDrawSemaphore;
}

void GAM_fn_vWaitDrawSemaphore(void *hSemaphore)
{
    SDL_WaitSemaphore((SDL_Semaphore *)hSemaphore);
}

void GAM_fn_vReleaseDrawSemaphore(void *hSemaphore)
{
    SDL_SignalSemaphore((SDL_Semaphore *)hSemaphore);
}

int GAM_fn_iPauseApplication(int _iReason)
{
    if (GAM_PC_g_bApplicationRunning)
    {
        GLI_vResetCurrentCamera();
        p_fn_vDisplayAll = fn_vNoDisplay;
        p_fn_vReadInput = fn_v_EngMain_EmptyFunction__Fv;
        IPT_fn_vResetInputEntry();
        IPT_fn_vDesactivateAllEntryElements();
        g_stEngineStructure.eInputMode = 1;
        fn_vSetTitle(gs_szPauseTitle);
        VID_fn_vReleaseVideoTexture();
        SND_fn_vPauseSound();
        GAM_fn_vUnclipCursor();
    }
    return 0;
}

int GAM_fn_iRestoreApplication(int _iReason)
{
    if (!GAM_PC_g_bApplicationRunning && gs_p_stWindow != NULL)
    {
        fn_vSetTitle(gs_szRestoreTitle);
        if (p_fn_vDisplayAll == fn_vNoDisplay)
            p_fn_vDisplayAll = fn_vDisplayAll;
        if (p_fn_vReadInput == fn_v_EngMain_EmptyFunction__Fv)
        {
            p_fn_vReadInput = fn_vEngineReadInput;
            IPT_fn_vActivateAllEntryElements();
        }
        if (GLI_fn_lIsFullScreenMode())
        {
            if (!SDL_WaitSemaphoreTimeout(gs_p_stDrawSemaphore, 500))
                return 0;
            GLI_vReleaseDynamicBuffers();
            if (!VID_g_bIsPlaying)
                GLI_vFreeVertexBuffersOfAllObjects();
            SHW_fn_vCloseShadow(g_stEngineStructure.hGLDDevice);
            MOR_fn_vRemoveAllMorphedObjects();
            fn_vLastDeinitMorphTaskList();
            VIG_fn_vFreeVignette();
            GLI_vReleaseAllTextures();
            GLI_vCloseGli();
            GAM_fn_vSetEngineInFixMode();
            GLI_xInitGli();
            GAM_fn_vSetEngineInLevelMode();
            SHW_fn_vInitShadow(g_stEngineStructure.hGLDDevice, 0);
            if (!VID_g_bIsPlaying)
            {
                fn_vCreateVertexBuffersOfFamilies(0);
                fn_vCreateVertexBuffersOfSectors(0);
                fn_vCreateVertexBuffersOfFamilies(1);
                fn_vCreateVertexBuffersOfSectors(1);
                GLI_vCreateVertexBuffersOfAllObjects();
            }
            if (VID_g_bIsPlaying)
                GAM_fn_vSetEngineInFixMode();
            GLI_vDownLoadAllTextures();
            switch (fn_eGetEngineMode())
            {
            case EM_ModeStartingProgram:
            case EM_ModeEnterGame:
            case EM_ModeEnterLevel:
                VIG_fn_vRefreshActualVignette();
                break;
            }
            GLI_fn_vCloseBigFileTextures();
            SDL_SignalSemaphore(gs_p_stDrawSemaphore);
        }
        g_stEngineStructure.eInputMode = 0;
        fn_vSetTitle(C_szTitle);
        VID_fn_vRestoreVideoTexture();
        SND_fn_vResumeSound();
        GAM_fn_vClipCursor();
    }
    return 0;
}

void GAM_fn_vInitTexts(const char *szLanguage)
{
    if (!SDL_strcasecmp(szLanguage, "French"))
    {
        strcpy(gs_szRestoreTitle, C_szTitle " - Restauration des données...");
        strcpy(Erm_g_szQuitText, "ou appuyez sur Echap pour quitter Rayman 3.");
        strcpy(Erm_g_szQuitButton, "QUITTER");
        strcpy(gs_szPauseTitle, C_szTitle " - Pause");
    }
    else if (!SDL_strcasecmp(szLanguage, "Spanish"))
    {
        strcpy(gs_szRestoreTitle, C_szTitle " - Restablecer datos...");
        strcpy(Erm_g_szQuitText, "Pulsa ESC para salir Rayman 3.");
        strcpy(Erm_g_szQuitButton, "SALIR");
        strcpy(gs_szPauseTitle, C_szTitle " - Rotura");
    }
    else if (!SDL_strcasecmp(szLanguage, "Italian"))
    {
        strcpy(gs_szRestoreTitle, C_szTitle " - Ripristino dati...");
        strcpy(Erm_g_szQuitText, "Premi ESC per uscire da Rayman 3.");
        strcpy(Erm_g_szQuitButton, "USCIRE");
        strcpy(gs_szPauseTitle, C_szTitle " - Pausa");
    }
    else if (!SDL_strcasecmp(szLanguage, "German"))
    {
        strcpy(gs_szRestoreTitle, C_szTitle " - Daten-Reparatur...");
        strcpy(Erm_g_szQuitText, "ESC drücken, um Rayman 3 zu beendigen.");
        strcpy(Erm_g_szQuitButton, "BEENDIGEN");
        strcpy(gs_szPauseTitle, C_szTitle " - Pause");
    }
    else
    {
        strcpy(gs_szRestoreTitle, C_szTitle " - Restoring data...");
        strcpy(Erm_g_szQuitText, "or press ESC to quit Rayman 3.");
        strcpy(Erm_g_szQuitButton, "QUIT");
        strcpy(gs_szPauseTitle, C_szTitle " - Pause");
    }
}

static int fn_bCreateMainDisplayScreen(void)
{
    struct GLD_tdstDeviceAttributes_ stDevAttrib;
    struct GLD_tdstViewportAttributes_ stVpAttrib;

    stDevAttrib.bFullScreen = 1;
    stDevAttrib.dwFullScreenModeX = GLI_fn_lDisplayModeWidth();
    stDevAttrib.dwFullScreenModeY = GLI_fn_lDisplayModeHeight();
    stDevAttrib.dwFullScreenModeBpp = 16;

    if (GLD_bCreateDevice(&stDevAttrib, &g_h_AllCm_MainDisplayDevice))
    {
        stVpAttrib.dwClipRightInPerMille = 1000;
        stVpAttrib.dwClipBottomInPerMille = 1000;
        stVpAttrib.dwClipLeftInPerMille = 0;
        stVpAttrib.dwClipTopInPerMille = 0;
        stVpAttrib.dwWidthInPercent = 100;
        stVpAttrib.dwHeightInPercent = 100;
        stVpAttrib.iOffsetPosX = 0;
        stVpAttrib.iOffsetPosY = 0;

        if (GLD_bCreateViewport(g_h_AllCm_MainDisplayDevice, &stVpAttrib, &g_h_AllCm_MainDisplayViewPort)
            && GLD_bGiveSpecificAttributesToViewport(g_h_AllCm_MainDisplayDevice, g_h_AllCm_MainDisplayViewPort, &g_st_AllCm_Attributes3D))
        {
            if (g_st_AllCm_Attributes3D.p_stCam != 0)
                GLI_xAdjustCameraToViewport(g_h_AllCm_MainDisplayDevice, g_h_AllCm_MainDisplayViewPort, (struct GLI_tdstCamera_*)g_st_AllCm_Attributes3D.p_stCam);
            return 1;
        }
    }
    return 0;
}

static int fn_bCreateMainWindow(int bFullScreen)
{
    SDL_WindowFlags ulFlags = 0;
    int             iWidth = GLI_fn_lDisplayModeWidth();
    int             iHeight = GLI_fn_lDisplayModeHeight();

    if (!SDL_InitSubSystem(SDL_INIT_VIDEO))
        return 0;
    if (bFullScreen)
        ulFlags = SDL_WINDOW_BORDERLESS;
    else
    {
        /* as large as Windows made the window of a program that knows nothing of the size of the points */
        float f_Scale = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());

        if (f_Scale > 1.0f)
        {
            iWidth = (int)(iWidth * f_Scale);
            iHeight = (int)(iHeight * f_Scale);
        }
    }
    if (GLI_g_p_stDriver->eWindow == GLI_E_WindowOpenGL)
        ulFlags |= SDL_WINDOW_OPENGL;
    else if (GLI_g_p_stDriver->eWindow == GLI_E_WindowVulkan)
        ulFlags |= SDL_WINDOW_VULKAN;
    gs_p_stWindow = SDL_CreateWindow(C_szTitle, iWidth, iHeight, ulFlags);
    if (gs_p_stWindow == NULL)
        return 0;
    GAM_PC_g_bApplicationActive = 1;
    return fn_bCreateMainDisplayScreen();
}

int GAM_fn_iRunGame(const char *szCmdLine, int bFullScreen)
{
    SDL_strlcpy(gs_szCmdLine, szCmdLine, sizeof(gs_szCmdLine));
    GAM_PC_g_bFullScreen = bFullScreen;
    gs_p_stDrawSemaphore = SDL_CreateSemaphore(1);
    fn_v_EngMain_ModuleInit();
    if (!fn_bCreateMainWindow(bFullScreen))
    {
        Erm_fn_vShowError("Rayman 3 Error", SDL_GetError());
        return -1;
    }
    GAM_fn_vActivateClipCursor();
    GAM_fn_vClipCursor();
    GLI_xInitGli();
    fn_vClearMainDisplayScreen();
    GAM_PC_g_bApplicationRunning = 1;
    fn_v_EngMain_MainLoop();
    GLI_vReleaseDynamicBuffers();
    MOR_fn_vRemoveAllMorphedObjects();
    fn_vLastDeinitMorphTaskList();
    VIG_fn_vFreeVignette();
    GLI_vReleaseAllTextures();
    GLI_vCloseGli();
    SDL_DestroyWindow(gs_p_stWindow);
    gs_p_stWindow = NULL;
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
    return 0;
}

/* only the thread that made the window gets its events; the one that shows a loading picture asks, too */
void GAM_fn_vTreatMessages(void)
{
    SDL_Event stEvent;

    if (!SDL_IsMainThread())
        return;
    while (SDL_PollEvent(&stEvent))
    {
        switch (stEvent.type)
        {
        case SDL_EVENT_WINDOW_FOCUS_GAINED:
            GAM_PC_g_bApplicationActive = 1;
            break;
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            GAM_PC_g_bApplicationActive = 0;
            break;
        case SDL_EVENT_QUIT:
            GAM_fn_vUnclipCursor();
            GAM_PC_g_bQuitApplication = 1;
            break;
        }
    }
    if (!GAM_PC_g_bApplicationActive && !GAM_PC_g_bApplicationRunning)     /* FIX(BUGS.md#109) */
        SDL_Delay(10);
}
