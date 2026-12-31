#include "acp_base.h"
#include <windows.h>
#include "HMU.h"

static ACP_tdxBool gs_bCriticalSectionCreated = 0;
static CRITICAL_SECTION gs_stCriticalSection;

void HMU_fn_vCreateCriticalSection(void)
{
    if (!gs_bCriticalSectionCreated)
    {
        InitializeCriticalSection(&gs_stCriticalSection);
        gs_bCriticalSectionCreated = 1;
    }
}

void HMU_fn_vEnterCriticalSection(void)
{
    if (!gs_bCriticalSectionCreated)
    {
        HMU_fn_vCreateCriticalSection();
    }
    EnterCriticalSection(&gs_stCriticalSection);
}

void HMU_fn_vLeaveCriticalSection(void)
{
    LeaveCriticalSection(&gs_stCriticalSection);
}
