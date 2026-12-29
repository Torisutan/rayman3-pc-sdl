#include <windows.h>
#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "GMT.h"
#include "IPT.h"
#include "MMG.h"
#include "RM3.h"
#include "GLD.h"

int GAM_PC_g_bFullScreen;
int GAM_PC_g_bApplicationActive;
int GAM_PC_g_bApplicationRunning;
int GAM_PC_g_bQuitApplication;

BOOL GLD_bClearDevice(short hDev);
BOOL GLD_bFlipDeviceWithSynchro(GLD_tdhDevice hDev,enum Synchro eSynchro);

void GAM_fn_vClipCursor(void);
void GAM_fn_vUnclipCursor(void);
int GAM_fn_iPauseApplication(int _iReason);
int GAM_fn_iRestoreApplication(int _iReason);
void GAM_fn_vTreatMessages(void);
void *fn_hGetDrawSemaphore(void);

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

void FUN_00401110(void)
{
    fn_vChooseTheGoodInit();
}

void FUN_00401120(void)
{
    fn_vChooseTheGoodDesInit();
}

int FUN_00401130(void)
{
    if (GAM_PC_g_bQuitApplication)
        return 1;
    return fn_bEndOfGame();
}

int FUN_00401150(void)
{
    if (GAM_PC_g_bQuitApplication)
    {
        fn_vChangeEngineMode(2);
        return 1;
    }
    return fn_bEndOfOneStep();
}

void FUN_00401180(void)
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

void FUN_004011e0(void)
{
    g_stEngineStructure.hGLDDevice = fn_hGetGLDDevice(0);
    g_stEngineStructure.hDrawSem = fn_hGetDrawSemaphore();
    GAM_fn_vTreatMessages();
    FUN_00401180();
    if (!g_stEngineStructure.bEngineIsInPaused)
        fn_vOneTrame();
}

void fn_v_EngMain_MainLoop(void)
{
    fn_v_EngMain_EmptyFunction__Fv();
    while (!FUN_00401130())
    {
        FUN_00401110();
        fn_v_EngMain_EmptyFunction__Fv();
        while (!FUN_00401150())
            FUN_004011e0();
        fn_v_EngMain_EmptyFunction__Fv();
        FUN_00401120();
    }
}

void fn_v_EngMain_GlobalInitAfterCreateFrame(void)
{
}
