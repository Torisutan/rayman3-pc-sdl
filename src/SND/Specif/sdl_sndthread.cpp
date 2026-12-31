#include <SDL3/SDL_atomic.h>
#include <SDL3/SDL_mutex.h>
#include <SDL3/SDL_thread.h>
#include <SDL3/SDL_timer.h>
#include "SND/sndthread.hpp"

static int SDLCALL fn_iRunThread(void *pv_Function)
{
    SDL_SetCurrentThreadPriority(SDL_THREAD_PRIORITY_HIGH);
    return ((tdpfn_iThread)pv_Function)(NULL);
}

void *SND_fn_pvStartThread(tdpfn_iThread pfn_iThread, const char *czName)
{
    return SDL_CreateThread(fn_iRunThread, czName, (void *)pfn_iThread);
}

void SND_fn_vWaitForThread(void *pv_Thread)
{
    SDL_WaitThread((SDL_Thread *)pv_Thread, NULL);
}

void SND_fn_vSleep(unsigned int uiMilliSeconds)
{
    SDL_Delay(uiMilliSeconds);
}

unsigned int usnd_uiGetTime(void)
{
    return (unsigned int)SDL_GetTicks();
}

void *usnd_pvCreateCritSect(void)
{
    return SDL_CreateMutex();
}

void usnd_vDeleteCritSect(void *pvCritSect)
{
    SDL_DestroyMutex((SDL_Mutex *)pvCritSect);
}

void usnd_vEnterCritSect(void *pvCritSect)
{
    SDL_LockMutex((SDL_Mutex *)pvCritSect);
}

unsigned int usnd_uiTryToEnterCritSect(void *pvCritSect)
{
    return SDL_TryLockMutex((SDL_Mutex *)pvCritSect);
}

void usnd_vLeaveCritSect(void *pvCritSect)
{
    SDL_UnlockMutex((SDL_Mutex *)pvCritSect);
}

int SND_fn_iAdd(int *p_iValue, int iToAdd)
{
    return SDL_AddAtomicInt((SDL_AtomicInt *)p_iValue, iToAdd) + iToAdd;
}

bool SND_fn_bCompareAndSwap(int *p_iValue, int iFrom, int iTo)
{
    return SDL_CompareAndSwapAtomicInt((SDL_AtomicInt *)p_iValue, iFrom, iTo);
}

void SND_fn_vSet(int *p_iValue, int iNew)
{
    SDL_SetAtomicInt((SDL_AtomicInt *)p_iValue, iNew);
}
