#include <windows.h>
#include <mmsystem.h>
#ifdef _MSC_VER
#include <intrin.h>
#else
#define __rdtsc() __builtin_ia32_rdtsc()
#endif
#include "TMR.h"
#include "TMR/Specif/TimerPrv.h"
#include "acp_base.h"

unsigned int fn_ulTimerTickPerSecond(short wTimerType)
{
    LARGE_INTEGER stFrequency;

    switch (wTimerType)
    {
        case C_wTimerFrequencyMedium:
            if (QueryPerformanceFrequency(&stFrequency) == TRUE)
                return stFrequency.LowPart;
    }
    return 0;
}

unsigned int fn_ulTimerEventTickPerSecond(short wTimerType)
{
    switch (wTimerType)
    {
        case C_wTimerFrequencyMedium:
            return 0;
    }
    return 0;
}

void fn_vTimerGetCounter(short wTimerType, void *p_vValue)
{
    switch (wTimerType)
    {
        case C_wTimerFrequencyMedium:
            QueryPerformanceCounter((LARGE_INTEGER *)p_vValue);
            break;
    }
}

void fn_vTimerWait(unsigned int ulTicksToWait)
{
    unsigned long ulStart = timeGetTime();

    while (timeGetTime() - ulStart < ulTicksToWait)
        ;
}

/* cycles of the processor */
unsigned long TMR_fn_ulFastGetInternalCounter(void)
{
    return (unsigned long)__rdtsc();
}

/* days, every month with 31 of them */
long TMR_fn_lGetSystemDate(void)
{
    SYSTEMTIME stTime;

    GetLocalTime(&stTime);
    return (stTime.wYear * 12 + stTime.wMonth) * 31 + stTime.wDay;
}

/* milliseconds since midnight */
long TMR_fn_lGetSystemTime(void)
{
    SYSTEMTIME stTime;

    GetLocalTime(&stTime);
    return ((stTime.wHour * 60 + stTime.wMinute) * 60 + stTime.wSecond) * 1000 + stTime.wMilliseconds;
}
