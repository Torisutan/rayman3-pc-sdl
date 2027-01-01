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
#include "HMU.h"
#include "IPT.h"
#include "MMG.h"
#include "MOR.h"
#include "RM3.h"
#include "SND.h"
#include "SPO.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DllInterface.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Surface.h"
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
#include "RM3/exitcode.h"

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
/* the renderer to go on with, NULL: the same; the one before it while the new one begins */
static const GLI_tdstDriver *gs_p_stWantedDriver = NULL;
static const GLI_tdstDriver *gs_p_stLastDriver = NULL;
static char           gs_szWantedMode[64];       /* Gli_Mode to go on with, empty: the same */
/* the first of those that could not begin, NULL: none */
static const GLI_tdstDriver *gs_p_stFirstFailed = NULL;

static int fn_bReplaceMainWindow(void);
static void fn_vTakeWantedMode(void);

void fn_v_EngMain_EmptyFunction__Fv(void)
{
}

short fn_hGetGLDDevice(unsigned int _ulValue)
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
    unsigned short uwLoadingMode;
    unsigned char ucNormalBlock, ucTempBlock;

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
        if (GLI_fn_lIsFullScreenMode() || gs_p_stWantedDriver != NULL)
        {
            if (!SDL_WaitSemaphoreTimeout(gs_p_stDrawSemaphore, 500))
                return 0;
            uwLoadingMode = GAM_fn_uwGetEngineLoading();
            ucNormalBlock = HMU_fn_ucGetActualNormalMemoryBlockUsed();
            ucTempBlock = HMU_fn_ucGetActualTempMemoryBlockUsed();
            GLI_vReleaseDynamicBuffers();
            if (!VID_g_bIsPlaying)
                GLI_vFreeVertexBuffersOfAllObjects();
            SHW_fn_vCloseShadow(g_stEngineStructure.hGLDDevice);
            MOR_fn_vRemoveAllMorphedObjects();
            fn_vLastDeinitMorphTaskList();
            VIG_fn_vFreeVignette();
            GLI_vReleaseSnapShotTextures();
            GLI_vReleaseRenderSurface();
            GLI_vReleaseAllTextures();
            GLI_vCloseGli();
            if (gs_p_stWantedDriver != NULL)
            {
                gs_p_stLastDriver = GLI_g_p_stDriver;
                GLI_g_p_stDriver = gs_p_stWantedDriver;
                gs_p_stWantedDriver = NULL;
                fn_vTakeWantedMode();
                if (!fn_bReplaceMainWindow())
                    GAM_fn_bTakeOtherDriver();
            }
            GAM_fn_vSetEngineInFixMode();
            GLI_xInitGli();
            if (gs_p_stLastDriver != NULL)
                GAM_fn_vWriteStringInUbiIniFile("Rayman3", "Renderer", (char *)GLI_g_p_stDriver->szName);
            gs_p_stLastDriver = gs_p_stFirstFailed = NULL;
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
            else                                /* FIX(BUGS.md#116) */
            {
                GAM_fn_vSetAllocMode(uwLoadingMode);
                HMU_fn_vSetActualNormalMemoryBlock(ucNormalBlock);
                HMU_fn_vSetActualTempMemoryBlock(ucTempBlock);
            }
            GLI_vDownLoadAllTextures();
            GLI_vRestoreSnapShotTextures();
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

/* the settings are read before there is a window */
int GAM_fn_bGetDesktopSize(int *p_iWidth, int *p_iHeight)
{
    const SDL_DisplayMode *p_stMode;

    if (!SDL_InitSubSystem(SDL_INIT_VIDEO))
        return 0;
    p_stMode = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay());
    if (p_stMode != NULL)
    {
        *p_iWidth = (int)(p_stMode->w * p_stMode->pixel_density + 0.5f);
        *p_iHeight = (int)(p_stMode->h * p_stMode->pixel_density + 0.5f);
    }
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
    return p_stMode != NULL;
}

static SDL_Window *fn_p_stCreateWindow(int bFullScreen)
{
    SDL_WindowFlags ulFlags = 0;
    int             iWidth = GLI_fn_lDisplayModeWidth();
    int             iHeight = GLI_fn_lDisplayModeHeight();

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
    return SDL_CreateWindow(C_szTitle, iWidth, iHeight, ulFlags);
}

void GAM_fn_vAskForScreen(const GLI_tdstDriver *p_stDriver, const char *szMode)
{
    gs_p_stWantedDriver = p_stDriver != NULL ? p_stDriver : GLI_g_p_stDriver;
    SDL_strlcpy(gs_szWantedMode, szMode != NULL ? szMode : "", sizeof(gs_szWantedMode));
    GAM_PC_g_bApplicationActive = 0;        /* as if another window were in front; fn_vTreatMessages goes on */
}

static void fn_vTakeWantedMode(void)
{
    int i;

    if (gs_szWantedMode[0] == 0)
        return;
    GLI_vParseDisplayMode(gs_szWantedMode);
    GAM_PC_g_bFullScreen = GLI_fn_lIsFullScreenMode();
    GLD_fn_vChangeSizeOfDevice(g_h_AllCm_MainDisplayDevice, GLI_fn_lDisplayModeWidth(), GLI_fn_lDisplayModeHeight());
    for (i = 0; i < (int)SDL_arraysize(g_stEngineStructure.a_hGLDViewport); i++)
    {
        GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[i], &g_stEngineStructure.a_stViewportAttr[i]);
        GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[i], &g_stEngineStructure.a_stFixViewportAttr[i]);
    }
    GAM_fn_vWriteStringInUbiIniFile("Rayman3", "Gli_Mode", gs_szWantedMode);
    SDL_SetWindowFullscreen(gs_p_stWindow, false);      /* the next window takes its place */
    SDL_SyncWindow(gs_p_stWindow);
    gs_szWantedMode[0] = 0;
}

/* a window is made for one kind of renderer */
static int fn_bReplaceMainWindow(void)
{
    SDL_Window *p_stNew = fn_p_stCreateWindow(GAM_PC_g_bFullScreen);
    int         iLeft, iTop;

    if (p_stNew == NULL)
        return 0;
    if (SDL_GetWindowPosition(gs_p_stWindow, &iLeft, &iTop))
        SDL_SetWindowPosition(p_stNew, iLeft, iTop);
    SDL_DestroyWindow(gs_p_stWindow);
    gs_p_stWindow = p_stNew;
    SDL_RaiseWindow(gs_p_stWindow);
    return 1;
}

int GAM_fn_bTakeOtherDriver(void)
{
    const GLI_tdstDriver *p_stOther;

    do
    {
        if (gs_p_stLastDriver != NULL)
        {
            p_stOther = gs_p_stLastDriver;
            gs_p_stLastDriver = NULL;
        }
        else
        {
            if (gs_p_stFirstFailed == NULL)
                gs_p_stFirstFailed = GLI_g_p_stDriver;
            p_stOther = GLI_fn_p_stGetNextDriver();
            if (p_stOther == gs_p_stFirstFailed)
                return 0;
        }
        SDL_LogError(SDL_LOG_CATEGORY_RENDER, "the renderer %s cannot be used, %s takes its place", GLI_g_p_stDriver->szName, p_stOther->szName);
        GLI_g_p_stDriver = p_stOther;
    } while (!fn_bReplaceMainWindow());
    return 1;
}

static int fn_bCreateMainWindow(int bFullScreen)
{
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO))
        return 0;
    gs_p_stWindow = fn_p_stCreateWindow(bFullScreen);
    if (gs_p_stWindow == NULL && !GAM_fn_bTakeOtherDriver())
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
        return GAM_E_ExitNoWindow;
    }
    GAM_fn_vActivateClipCursor();
    GAM_fn_vClipCursor();
    GLI_xInitGli();
    gs_p_stFirstFailed = NULL;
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
    if (gs_p_stWantedDriver != NULL && !GAM_PC_g_bApplicationRunning && SDL_GetKeyboardFocus() == gs_p_stWindow)
        GAM_PC_g_bApplicationActive = 1;
    while (SDL_PollEvent(&stEvent))
    {
        switch (stEvent.type)
        {
        case SDL_EVENT_WINDOW_FOCUS_GAINED:
            GAM_PC_g_bApplicationActive = 1;
            break;
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            if (stEvent.window.windowID == SDL_GetWindowID(gs_p_stWindow))
                GAM_PC_g_bApplicationActive = 0;
            break;
        case SDL_EVENT_KEY_DOWN:
            /* Alt+F11: the next renderer. The game pauses as if another window were in front and goes on with the new one */
            if (stEvent.key.scancode == SDL_SCANCODE_F11 && (stEvent.key.mod & SDL_KMOD_ALT) && !stEvent.key.repeat && GAM_PC_g_bApplicationRunning)
            {
                gs_p_stWantedDriver = GLI_fn_p_stGetNextDriver();
                GAM_PC_g_bApplicationActive = 0;
            }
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
