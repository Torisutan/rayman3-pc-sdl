#include <windows.h>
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
