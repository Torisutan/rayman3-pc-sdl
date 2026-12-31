#include <SDL3/SDL_mutex.h>
#include <SDL3/SDL_thread.h>
#include "MMG.h"

/* the lock of the memory manager and the number of the calling thread, by which it finds the channel;
   the thread that holds the lock may take it again, as with a critical section of Windows */
static SDL_Mutex *gs_p_stMmgMutex;

void MMG_fn_vCreateCriticalSection(void)
{
    gs_p_stMmgMutex = SDL_CreateMutex();
}

void MMG_fn_vEnterCriticalSection(void)
{
    SDL_LockMutex(gs_p_stMmgMutex);
}

void MMG_fn_vLeaveCriticalSection(void)
{
    SDL_UnlockMutex(gs_p_stMmgMutex);
}

unsigned long MMG_fn_ulGetCurrentThreadId(void)
{
    return (unsigned long)SDL_GetCurrentThreadID();
}
