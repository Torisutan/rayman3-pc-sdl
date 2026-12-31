#include <SDL3/SDL_time.h>
#include <SDL3/SDL_timer.h>
#include "TMR.h"
#include "TMR/Specif/TimerPrv.h"
#include "acp_base.h"

unsigned int fn_ulTimerTickPerSecond(short wTimerType)
{
    switch (wTimerType)
    {
        case C_wTimerFrequencyMedium:
            return (unsigned int)SDL_GetPerformanceFrequency();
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
            *(Uint64 *)p_vValue = SDL_GetPerformanceCounter();
            break;
    }
}

/* milliseconds */
void fn_vTimerWait(unsigned int ulTicksToWait)
{
    SDL_Delay(ulTicksToWait);
}

/* the original reads the cycles of the processor: here those of one with 3 GHz */
#define TMR_C_ulCyclesPerSecond 3000000000u

unsigned long TMR_fn_ulFastGetInternalCounter(void)
{
    return (unsigned long)(SDL_GetPerformanceCounter() * (TMR_C_ulCyclesPerSecond / SDL_GetPerformanceFrequency()));
}

static void fn_vGetLocalTime(SDL_DateTime *p_stTime)
{
    SDL_Time llTime = 0;

    SDL_GetCurrentTime(&llTime);
    SDL_TimeToDateTime(llTime, p_stTime, true);
}

/* days, every month with 31 of them */
long TMR_fn_lGetSystemDate(void)
{
    SDL_DateTime stTime;

    fn_vGetLocalTime(&stTime);
    return (stTime.year * 12 + stTime.month) * 31 + stTime.day;
}

/* milliseconds since midnight */
long TMR_fn_lGetSystemTime(void)
{
    SDL_DateTime stTime;

    fn_vGetLocalTime(&stTime);
    return ((stTime.hour * 60 + stTime.minute) * 60 + stTime.second) * 1000 + stTime.nanosecond / 1000000;
}
