#include <windows.h>
#include <mmsystem.h>
#include "SND/sndthread.hpp"
#include "SND/Specif/PC_Thread.hpp"

#define C_uiStackSize 4000

void SND_fn_vStartThread(tdpfn_ulThread pfn_ulThread, void *pv_Param)
{
    DWORD  ulId;
    HANDLE hThread = CreateThread(NULL, C_uiStackSize, pfn_ulThread, pv_Param, CREATE_SUSPENDED, &ulId);

    SetThreadPriority(hThread, THREAD_PRIORITY_ABOVE_NORMAL);
    ResumeThread(hThread);
    CloseHandle(hThread);
}

void SND_fn_vSleep(unsigned int uiMilliSeconds)
{
    Sleep(uiMilliSeconds);
}

unsigned int usnd_uiGetTime(void)
{
    return timeGetTime();
}

unsigned int usnd_uiCreateCritSect(void)
{
    return (unsigned int)CreateMutexA(0, 0, 0);
}

void usnd_vDeleteCritSect(unsigned int uiCritSect)
{
    if (uiCritSect)
        CloseHandle((HANDLE)uiCritSect);
}

void usnd_vEnterCritSect(unsigned int uiCritSect)
{
    while (WaitForSingleObject((HANDLE)uiCritSect, 100) == WAIT_TIMEOUT)
        OutputDebugStringA("Timeout while entering CWin32Mutex, possible deadlock !!!!!!!!!!!\n");
}

unsigned int usnd_uiTryToEnterCritSect(unsigned int uiCritSect)
{
    return WaitForSingleObject((HANDLE)uiCritSect, 0) != WAIT_TIMEOUT;
}

void usnd_vLeaveCritSect(unsigned int uiCritSect)
{
    ReleaseMutex((HANDLE)uiCritSect);
}
