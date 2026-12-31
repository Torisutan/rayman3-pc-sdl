#include <windows.h>
#include "AI.h"
#include "GAM.h"
#include "HMU.h"
#include "MEC.h"
#include "MMG.h"
#include "GAM/specif/PC/PC_OneTrame.h"
#include "SND/sndlock.h"
#include "RM3/gameitf.h"

/* the thread that plays the transition while the main thread loads the next level */
static CRITICAL_SECTION gs_stCriticalSection;
static HANDLE gs_hThread;
static volatile long gs_bThreadIsIdle = 1;
static long gs_bMainThreadIsSuspended = 0;

static void fs_vSuspendMainThread(void)
{
    if (!gs_bMainThreadIsSuspended)
    {
        SuspendThread(GAM_fn_hGetMainThread());
        gs_bMainThreadIsSuspended = 1;
    }
}

static void fs_vResumeMainThread(void)
{
    if (gs_bMainThreadIsSuspended == 1)
    {
        gs_bMainThreadIsSuspended = 0;
        ResumeThread(GAM_fn_hGetMainThread());
    }
}

static DWORD WINAPI fs_ulOneTrameThread(LPVOID p_vParam)
{
    unsigned char ucNormalMemoryBlock;
    unsigned char ucTempMemoryBlock;

    for (;;)
    {
        while (fn_bIsTransitionRunning() || fn_bIsLoadInProgress())
        {
            gs_bThreadIsIdle = 0;
            EnterCriticalSection(&gs_stCriticalSection);
            HMU_fn_vEnterCriticalSection();
            Mmg_MEnterCriticalSection();
            SND_fn_pvLock();
            fs_vSuspendMainThread();
            Mmg_MLeaveCriticalSection();
            HMU_fn_vLeaveCriticalSection();
            SND_fn_vUnlock();

            ucNormalMemoryBlock = HMU_fn_ucGetActualNormalMemoryBlockUsed();
            ucTempMemoryBlock = HMU_fn_ucGetActualTempMemoryBlockUsed();
            MEC_fn_vImposeActorMatrix(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()));
            fn_vOneTrame();
            HMU_fn_vSetActualNormalMemoryBlock(ucNormalMemoryBlock);
            HMU_fn_vSetActualTempMemoryBlock(ucTempMemoryBlock);
            LeaveCriticalSection(&gs_stCriticalSection);

            if (fn_bIsLoadInProgress())
            {
                SetThreadPriority(GAM_fn_hGetMainThread(), THREAD_PRIORITY_NORMAL);
                SetThreadPriority(gs_hThread, THREAD_PRIORITY_NORMAL);
                fs_vResumeMainThread();
                Sleep(3);
                SetThreadPriority(GAM_fn_hGetMainThread(), THREAD_PRIORITY_NORMAL);
                SetThreadPriority(gs_hThread, THREAD_PRIORITY_ABOVE_NORMAL);
            }
            else if (SAV2_g_szSaveAfterTransition[0])
            {
                SAV2_fn_bSaveAllOnDisk(SAV2_g_szSaveAfterTransition);
                SAV2_g_szSaveAfterTransition[0] = 0;
            }
        }
        SetThreadPriority(gs_hThread, THREAD_PRIORITY_NORMAL);
        SetThreadPriority(GAM_fn_hGetMainThread(), THREAD_PRIORITY_NORMAL);
        gs_bThreadIsIdle = 1;
        fs_vResumeMainThread();
        Sleep(0);
    }
}

void fn_vCreateOneTrameThread(void)
{
    DWORD ulThreadId;

    InitializeCriticalSection(&gs_stCriticalSection);
    gs_hThread = CreateThread(NULL, 0, fs_ulOneTrameThread, NULL, CREATE_SUSPENDED, &ulThreadId);
    SetThreadPriority(gs_hThread, THREAD_PRIORITY_ABOVE_NORMAL);
}

void fn_vResumeOneTrameThread(void)
{
    ResumeThread(gs_hThread);
}

unsigned char fn_bIsOneTrameThreadIdle(void)
{
    return gs_bThreadIsIdle != 0;
}

void fn_vSuspendOneTrameThread(void)
{
    while (!gs_bThreadIsIdle)
        Sleep(0);
    SuspendThread(gs_hThread);
    SetThreadPriority(gs_hThread, THREAD_PRIORITY_ABOVE_NORMAL);
}

void fn_vEnterOneTrameCriticalSection(void)
{
    SetThreadPriority(GAM_fn_hGetMainThread(), THREAD_PRIORITY_NORMAL);
    SetThreadPriority(gs_hThread, THREAD_PRIORITY_ABOVE_NORMAL);
    EnterCriticalSection(&gs_stCriticalSection);
}

void fn_vLeaveOneTrameCriticalSection(void)
{
    LeaveCriticalSection(&gs_stCriticalSection);
    Sleep(0);
}
