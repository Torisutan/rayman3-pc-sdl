#ifndef SND_SNDTHREAD_HPP
#define SND_SNDTHREAD_HPP

extern "C"
{

/* a lock its thread may take again */
void *usnd_pvCreateCritSect(void);
void usnd_vDeleteCritSect(void *pvCritSect);
void usnd_vEnterCritSect(void *pvCritSect);
unsigned int usnd_uiTryToEnterCritSect(void *pvCritSect);
void usnd_vLeaveCritSect(void *pvCritSect);

unsigned int usnd_uiRand(unsigned int uiMax);

struct tdstTimer;
typedef void (*tdpfn_vTimer)(tdstTimer *p_stTimer, void *pv_Param);
struct tdstTimer
{
    tdstTimer   *m_p_stNext;
    tdstTimer   *m_p_stPrev;
    void        *m_pvParam;
    tdpfn_vTimer m_pfnTimer;
    unsigned int m_uiNextTime;
    unsigned int m_uiDelay;
};
tdstTimer *usnd_uiSetTimer(unsigned int uiDelay, unsigned int uiResolution, tdpfn_vTimer pfn_vTimer, void *pv_Param);
void usnd_vKillTimer(tdstTimer *p_stTimer);
int usnd_uiInitTimers(void);
int usnd_uiDesinitTimers(void);
void usnd_vUpdateTimers(void);
unsigned int usnd_uiGetTime(void);

/* what several threads change in one step; the value after it, or whether iFrom was there */
int SND_fn_iAdd(int *p_iValue, int iToAdd);
bool SND_fn_bCompareAndSwap(int *p_iValue, int iFrom, int iTo);
void SND_fn_vSet(int *p_iValue, int iNew);

/* they run before the game when both have something to do */
typedef int (__cdecl *tdpfn_iThread)(void *pv_Param);
void *SND_fn_pvStartThread(tdpfn_iThread pfn_iThread, const char *czName);
void SND_fn_vWaitForThread(void *pv_Thread);
void SND_fn_vSleep(unsigned int uiMilliSeconds);

}

namespace usnd
{
class CCritSect
{
public:
    CCritSect(void);
    ~CCritSect();
    void f_vEnter(void);
    void f_vLeave(void);
    void *m_pvCritSect;
};

class CMutex
{
public:
    CMutex(void);
    ~CMutex();
    void f_vEnter(void);
    void f_vLeave(void);
};

class CMutexUser
{
public:
    CMutexUser(CMutex &ro_Mutex) : m_roMutex(ro_Mutex) { m_roMutex.f_vEnter(); }
    ~CMutexUser() { m_roMutex.f_vLeave(); }
    CMutex &m_roMutex;
};

class CCritSectUser
{
public:
    CCritSectUser(CCritSect &ro_CritSect) : m_roCritSect(ro_CritSect) { m_roCritSect.f_vEnter(); }
    ~CCritSectUser() { m_roCritSect.f_vLeave(); }
    CCritSect &m_roCritSect;
};
}

#endif
