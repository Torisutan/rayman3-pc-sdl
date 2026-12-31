#include <stddef.h>
#include <stdio.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "DPT.h"
#include "ERM.h"
#include "FIL.h"
#include "TMR.h"
#include "GEO.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "PLD.h"
#include "RM3.h"
#include "SHW.h"
#include "SVG.h"
#include "ago.h"
#include "GAM/TTrouble/Specif/DspFix.h"
#include "GAM/specif/PC/Initeng.h"
#include "GAM/specif/PC/LoadGame.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/texture.h"
#include "VIG/Specif/PC_Vignette.h"
#include "IPT/Specif/PC_ipt.h"
#include "RM3/Specif/PC_gameitf.h"
#include "GLI/DevVpt.h"
#include "SND/sound3D.h"

/* the engine and the picture until a level runs, and the picture while the program rests */
void fn_vNoEngine(int lUnused) {}
void fn_vNoDisplay(unsigned char ucViewport) {}

void (*p_fn_vReadInput)(void) = fn_vEngineReadInput;
void (*p_fn_vEngine)(int) = fn_vNoEngine;
void (*p_fn_vDisplayAll)(unsigned char) = fn_vNoDisplay;
int bChangedGamedataDirectory = 0;
unsigned char g_ucCurrentViewport = 0;
unsigned char g_bSectorDisplayPriorityFixed = 0;
struct tdstDataPath_ g_stDataPath;

__inline unsigned char ENG_bIsModeDeadLoop(void)
{
    unsigned char b = 0;
    if (g_stEngineStructure.eEngineMode == EM_ModeStoppingProgram)
        b = 1;
    return b;
}

unsigned char fn_bEndOfGame(void)
{
    unsigned char ucReturn;
    ucReturn = 0;
    if (g_stEngineStructure.eEngineMode == EM_ModeStoppingProgram)
        ucReturn = 1;
    return ucReturn;
}

unsigned char fn_bEndOfOneStep(void)
{
    unsigned char ucReturn;
    ucReturn = 0;
    if ((g_stEngineStructure.eEngineMode == EM_ModeStoppingProgram) ||
        (g_stEngineStructure.eEngineMode == EM_ModeChangeLevel) ||
        (g_stEngineStructure.eEngineMode == EM_ModePlayerDead))
    {
        ucReturn = 1;
    }
    return ucReturn;
}

int fn_iGetCurrentLanguage(void)
{
    return g_stEngineStructure.ucCurrentLanguage;
}

void fn_vChooseTheGoodInit(void)
{
    char szFixName[256];
    char szPath[256];

    g_stEngineStructure.ucCurrentImportance = 10;

    switch (g_stEngineStructure.eEngineMode)
    {
    case NbTotalEngineMode:
        g_stEngineStructure.eEngineMode = EM_ModeStartingProgram;

    /* falls through */
    case EM_ModeStartingProgram:
        fn_vFirstInitEngine();
        fn_vFreeNextLevelName();
        fn_vChangeEngineMode(EM_ModeEnterGame);

    /* falls through */
    case EM_ModeEnterGame:
        GAM_fn_vActualizeAllGameViewportSize();
        fn_vInitGameLoop();
        p_fn_vEngine = fn_vEngine;
        if (!fn_bIsEngineInPause())
            p_fn_vDisplayAll = fn_vDisplayAll;
        else
            p_fn_vDisplayAll = fn_vNoDisplay;
        fn_vChangeEngineMode(EM_ModePlaying);
        fn_vValidateAllOption();
        fn_vFreeNextLevelName();
        fn_vStartEngineClock();
        if (g_bFrozenWhenStart)
        {
            fn_vSaveEngineClock();
            g_stEngineStructure.bEngineFrozen = 1;
        }
        GLI_fn_vInitInstantFadeIn(4);
        SAV2_fn_vUpdateVibrations();
        break;

    case EM_ModeEnterLevel:
        if (bChangedGamedataDirectory)
        {
            bChangedGamedataDirectory = 0;
            sprintf(szPath, "%sBIN/fix.lvl", g_stDataPath.szGameData);
            if (_stricmp(szLastFixLoaded, szPath))
            {
                SND_fn_vPurgeDataDirectory();
                fn_vInitSoundDataDirectories();
                IPT_fn_vDesinitInput();
                PLD_fn_vUnLoadFix();
                PLD_fn_vLoadFix();
                IPT_fn_vInitDevices(GAM_PC_fn_hGetAppInstance(), GAM_fn_hGetMainWindow(), 0);
                GLI_fn_vCloseBigFileTextures();
                VIG_fn_vCloseBigFileVignette();
                sprintf(szFixName, "%sBIN\\%s", g_stDataPath.szGameData, GAM_fn_szGetTexturesFile());
                GLI_fn_vOpenBigFileTextures(szFixName);
                sprintf(szFixName, "%sBIN\\%s", g_stDataPath.szGameData, GAM_fn_szGetVignettesFile());
                VIG_fn_vOpenBigFileVignette(szFixName);
                VIG_fn_vFreeVignette();
                VIG_fn_vLoadVignetteInStructure("UbiSoft.bmp");
                VIG_fn_vDisplayVignette(1);
            }
        }
        p_fn_vEngine = fn_vEngine;
        if (!fn_bIsEngineInPause())
            p_fn_vDisplayAll = fn_vDisplayAll;
        else
            p_fn_vDisplayAll = fn_vNoDisplay;
        fn_vInitLevelLoop();
        fn_vChangeEngineMode(EM_ModePlaying);
        fn_vValidateAllOption();
        GLI_fn_vInitInstantFadeIn(4);
        break;

    case EM_ModeDeadLoop:
        fn_vInitDeadLoop();
        fn_vValidateAllOption();
        fn_vChangeEngineMode(EM_ModePlaying);
        GLI_fn_vInitInstantFadeIn(4);
        break;

    default:
        M_GameFatalError(E_uwGameChooseTheGoodInitInvalidMode);
        break;
    }
}

void fn_vChooseTheGoodDesInit(void)
{
    switch (g_stEngineStructure.eEngineMode)
    {
    case EM_ModeStoppingProgram:
        fn_vDesInitLevelLoop();
        PLD_fn_vUnLoadFix();
        fn_vLastDesinitEngine();
        break;

    case EM_ModeChangeLevel:

        fn_vDesInitLevelLoop();
        fn_vSetLevelName(fn_p_szGetNextLevelName());
        fn_vChangeEngineMode(EM_ModeEnterLevel);
        break;

    case EM_ModePlayerDead:
        fn_vDesInitDeadLoop();
        fn_vChangeEngineMode(EM_ModeDeadLoop);
        break;

    default:
        M_GameFatalError(E_uwGameChooseTheGoodDesinitInvalidMode);
        break;
    }
}

void fn_vOneTrame(void)
{
    int i;
    unsigned char uc_ViewPortIndex;

    g_stEngineStructure.hGLDDevice = fn_hGetGLDDevice(0);
    g_stEngineStructure.hDrawSem = fn_hGetDrawSemaphore();
    if (!fn_bEndOfGame())
    {
        p_fn_vEngine(0);
        AI_vBatchProccessOrder();
        if (g_stEngineStructure.eEngineMode != EM_ModeStoppingProgram)
        {
            if (g_stEngineStructure.eEngineMode != EM_ModePlayerDead)
            {
                GLI_fn_vDoInstantFadeIn();
                if (!GLD_bFlipDeviceWithSynchro(g_stEngineStructure.hGLDDevice, C_DefaultSynchro))
                    M_GameFatalError(E_uwGameCantFlipDevice);
            }
            fn_vActualizeEngineClock();
            SHW_fn_vGlobalInitShadowCounter();
            GLD_bClearViewportWithChoice(g_stEngineStructure.hGLDDevice, 0, GLD_C_sClearPicture | GLD_C_sClearZBuffer);
            if (g_bSectorDisplayPriorityFixed)
            {
                for (i = 0; i < 4; i++)
                {
                    uc_ViewPortIndex = g_a4_ucSectorDisplayPriority[i];
                    if (uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode)
                    {
                        g_ucCurrentViewport = uc_ViewPortIndex;
                        p_fn_vDisplayAll(uc_ViewPortIndex);
                    }
                }
            }
            else
            {
                for (uc_ViewPortIndex = 0; uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; uc_ViewPortIndex++)
                {
                    g_ucCurrentViewport = uc_ViewPortIndex;
                    p_fn_vDisplayAll(uc_ViewPortIndex);
                }
            }
            g_ucCurrentViewport = AGO_C_ucWholeScreen;
            CAM_fn_vActualizeAViewport(4);
            HIE_fn_vInitMatrixStack();
            HIE_fn_bInitCameraMatrixStack(&g_stEngineStructure.a_stViewportAttr[4]);
            fn_vDisplayFix(4);
            fn_vClearPlayanimTempGeometricObjects();
            p_fn_vReadInput();
            DEMO_fn_vCloseFirstInit();
        }
    }
}
