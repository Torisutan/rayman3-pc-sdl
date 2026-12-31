#include <SDL3/SDL_mutex.h>
#include "HMU.h"

static SDL_Mutex *gs_p_stMutex;

void HMU_fn_vCreateCriticalSection(void)
{
    if (!gs_p_stMutex)
        gs_p_stMutex = SDL_CreateMutex();
}

void HMU_fn_vEnterCriticalSection(void)
{
    HMU_fn_vCreateCriticalSection();
    SDL_LockMutex(gs_p_stMutex);
}

void HMU_fn_vLeaveCriticalSection(void)
{
    SDL_UnlockMutex(gs_p_stMutex);
}
