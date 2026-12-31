#include <stdlib.h>
#include "SND/smap.hpp"
#include "SND/sndthread.hpp"

extern "C"
{
#include "GAM/transition.h"
}

static tdstTimer *gs_p_stFirstTimer;
static tdstTimer *gs_p_stNextTimer;     /* the one usnd_vUpdateTimers goes on with */

static usnd::_Lockit *gs_poLockit;

void *SND_fn_pvLock(void)
{
    if (!gs_poLockit)
        gs_poLockit = (usnd::_Lockit *)usnd_malloc(sizeof(usnd::_Lockit));
    gs_poLockit = new (gs_poLockit) usnd::_Lockit;
    return gs_poLockit;
}

void SND_fn_vUnlock(void)
{
    if (gs_poLockit)
        gs_poLockit->~_Lockit();
}

unsigned int usnd_uiRand(unsigned int uiMax)
{
    __int64 i64Result;

    if (fn_bIsLoadInProgress() == 1 && fn_bIsTransitionInProgress() == 1)
        i64Result = uiMax >> 1;
    else
        i64Result = (__int64)rand() * uiMax / 0x7FFF;
    return (unsigned int)i64Result;
}

int usnd_uiInitTimers(void)
{
    return 1;
}

int usnd_uiDesinitTimers(void)
{
    while (gs_p_stFirstTimer)
        usnd_vKillTimer(gs_p_stFirstTimer);
    return 1;
}

void usnd_vUpdateTimers(void)
{
    tdstTimer *p_stTimer = gs_p_stFirstTimer;

    if (p_stTimer)
    {
        unsigned int uiTime = usnd_uiGetTime();

        while (p_stTimer)
        {
            tdstTimer *p_stCurrent = p_stTimer;

            gs_p_stNextTimer = p_stTimer->m_p_stNext;
            if (uiTime >= p_stCurrent->m_uiNextTime)
            {
                p_stCurrent->m_uiNextTime += p_stCurrent->m_uiDelay;
                p_stCurrent->m_pfnTimer(p_stCurrent, p_stCurrent->m_pvParam);
            }
            p_stTimer = gs_p_stNextTimer;       /* FIX(BUGS.md#103) */
        }
    }
}

tdstTimer *usnd_uiSetTimer(unsigned int uiDelay, unsigned int uiResolution, tdpfn_vTimer pfn_vTimer, void *pv_Param)
{
    tdstTimer *p_stTimer = (tdstTimer *)usnd_malloc(sizeof(tdstTimer));

    p_stTimer->m_pvParam = pv_Param;
    p_stTimer->m_pfnTimer = pfn_vTimer;
    p_stTimer->m_uiDelay = uiDelay;
    unsigned int uiTime = usnd_uiGetTime();

    p_stTimer->m_uiNextTime = p_stTimer->m_uiDelay + uiTime;
    if (!gs_p_stFirstTimer)
    {
        gs_p_stFirstTimer = p_stTimer;
        p_stTimer->m_p_stNext = 0;
        p_stTimer->m_p_stPrev = 0;
    }
    else
    {
        p_stTimer->m_p_stNext = gs_p_stFirstTimer->m_p_stNext;
        p_stTimer->m_p_stPrev = gs_p_stFirstTimer;
        if (gs_p_stFirstTimer->m_p_stNext)
            gs_p_stFirstTimer->m_p_stNext->m_p_stPrev = p_stTimer;
        gs_p_stFirstTimer->m_p_stNext = p_stTimer;
    }
    return p_stTimer;
}

void usnd_vKillTimer(tdstTimer *p_stTimer)
{
    for (tdstTimer *p_stCurrent = gs_p_stFirstTimer; p_stCurrent; p_stCurrent = p_stCurrent->m_p_stNext)
    {
        if (p_stTimer == p_stCurrent)
        {
            if (p_stCurrent == gs_p_stNextTimer)
                gs_p_stNextTimer = p_stCurrent->m_p_stNext;
            if (p_stCurrent == gs_p_stFirstTimer)
                gs_p_stFirstTimer = p_stCurrent->m_p_stNext;
            if (p_stCurrent->m_p_stNext)
                p_stCurrent->m_p_stNext->m_p_stPrev = p_stCurrent->m_p_stPrev;
            if (p_stCurrent->m_p_stPrev)
                p_stCurrent->m_p_stPrev->m_p_stNext = p_stCurrent->m_p_stNext;
            p_stCurrent->m_p_stPrev = 0;
            p_stCurrent->m_p_stNext = 0;
            usnd_free(p_stCurrent);
            return;
        }
    }
}
