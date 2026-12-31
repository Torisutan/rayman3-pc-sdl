#include <windows.h>
#include "MMG.h"

/* the lock of the memory manager and the number of the calling thread, by which it finds the channel */
static CRITICAL_SECTION gs_stMmgCriticalSection;

void MMG_fn_vCreateCriticalSection(void)
{
    InitializeCriticalSection(&gs_stMmgCriticalSection);
}

void MMG_fn_vEnterCriticalSection(void)
{
    EnterCriticalSection(&gs_stMmgCriticalSection);
}

void MMG_fn_vLeaveCriticalSection(void)
{
    LeaveCriticalSection(&gs_stMmgCriticalSection);
}

unsigned long MMG_fn_ulGetCurrentThreadId(void)
{
    return GetCurrentThreadId();
}
