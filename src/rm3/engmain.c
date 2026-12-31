#include <windows.h>
#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "GMT.h"
#include "IPT.h"
#include "MMG.h"
#include "RM3.h"
#include "GLD.h"
#include "GAM/specif/PC/Initeng.h"
#include "GLI/DevVpt.h"

int GAM_PC_g_bFullScreen;
int GAM_PC_g_bApplicationActive;
int GAM_PC_g_bApplicationRunning;
int GAM_PC_g_bQuitApplication;


void fn_v_EngMain_ModuleInit(void)
{
    char szPath[256];
    char szDirectory[256];
    long i;

    if (g_ucErmModuleId == C_ucModuleNotInitialized)
        g_ucErmModuleId = Erm_fn_ucInitErrMsg();
    if (g_ucMmgModuleId == C_ucModuleNotInitialized)
        g_ucMmgModuleId = Erm_fn_ucInitErrMsg();
    Mmg_fn_vFirstInitMmgModule(10);
    GetModuleFileName(NULL, szPath, 255);
    for (i = strlen(szPath); i >= 0 && szPath[i] != '\\'; i--)
        ;
    strncpy(szDirectory, szPath, i);
    szDirectory[i] = 0;
    SetCurrentDirectory(szDirectory);
    GMT_fn_vInitFor3DOS();
    fn_vInitEngineWhenInitApplication();
}

void fn_vClearMainDisplayScreen(void)
{
    GLD_bClearDevice(g_h_AllCm_MainDisplayDevice);
    GLD_bFlipDevice(g_h_AllCm_MainDisplayDevice);
    GLD_bClearDevice(g_h_AllCm_MainDisplayDevice);
    GLD_bFlipDevice(g_h_AllCm_MainDisplayDevice);
    GAM_fn_vClipCursor();
}

void fn_vEngMain_InitMode(void)
{
    fn_vChooseTheGoodInit();
}

void fn_vEngMain_DesInitMode(void)
{
    fn_vChooseTheGoodDesInit();
}

int fn_b_EngMain_EndOfGame(void)
{
    if (GAM_PC_g_bQuitApplication)
        return 1;
    return fn_bEndOfGame();
}

int fn_b_EngMain_EndOfOneStep(void)
{
    if (GAM_PC_g_bQuitApplication)
    {
        fn_vChangeEngineMode(EM_ModeStoppingProgram);
        return 1;
    }
    return fn_bEndOfOneStep();
}

void fn_vCheckIfApplicationIsActive(void)
{
    if (!GAM_PC_g_bApplicationActive)
    {
        if (GAM_PC_g_bApplicationRunning)
        {
            fn_vSetEngineInPaused();
            GAM_fn_iPauseApplication(1);
            GAM_fn_vUnclipCursor();
            GAM_PC_g_bApplicationRunning = 0;
        }
    }
    else if (!GAM_PC_g_bApplicationRunning)
    {
        GAM_fn_iRestoreApplication(GAM_PC_g_bFullScreen);
        fn_vResetEngineFromPaused();
        GAM_PC_g_bApplicationRunning = 1;
    }
}

void fn_vEngMain_OneLoop(void)
{
    g_stEngineStructure.hGLDDevice = fn_hGetGLDDevice(0);
    g_stEngineStructure.hDrawSem = fn_hGetDrawSemaphore();
    GAM_fn_vTreatMessages();
    fn_vCheckIfApplicationIsActive();
    if (!g_stEngineStructure.bEngineIsInPaused)
        fn_vOneTrame();
}

void fn_v_EngMain_MainLoop(void)
{
    fn_v_EngMain_EmptyFunction__Fv();
    while (!fn_b_EngMain_EndOfGame())
    {
        fn_vEngMain_InitMode();
        fn_v_EngMain_EmptyFunction__Fv();
        while (!fn_b_EngMain_EndOfOneStep())
            fn_vEngMain_OneLoop();
        fn_v_EngMain_EmptyFunction__Fv();
        fn_vEngMain_DesInitMode();
    }
}

void fn_v_EngMain_GlobalInitAfterCreateFrame(void)
{
}
