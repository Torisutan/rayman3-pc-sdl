#include <SDL3/SDL_time.h>
#include <SDL3/SDL_timer.h>
#include "SND/sndtime.hpp"

#define C_ui64CyclesPerSecond 3000000000u

unsigned __int64 SND_fn_ui64GetCycles(void)
{
    return SDL_GetPerformanceCounter() * (C_ui64CyclesPerSecond / SDL_GetPerformanceFrequency());
}

unsigned __int64 SND_fn_ui64GetSystemTime(void)
{
    SDL_Time llTime = 0;
    Uint32   ulLow, ulHigh;

    SDL_GetCurrentTime(&llTime);
    SDL_TimeToWindows(llTime, &ulLow, &ulHigh);
    return ((unsigned __int64)ulHigh << 32) | ulLow;
}
