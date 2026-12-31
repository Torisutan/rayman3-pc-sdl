#include "SND/sndcwavresdata.hpp"

using namespace usnd;

const int usnd::CPCSound::ms_iStateToStart = 1;
const int usnd::CPCSound::ms_iStatePlaying = 2;
const int usnd::CPCSound::ms_iStateToPause = 4;
const int usnd::CPCSound::ms_iStatePaused = 8;
const int usnd::CPCSound::ms_iStateToStop = 0x10;
const int usnd::CPCSound::ms_iStateStopped = 0x20;

CRITICAL_SECTION usnd::CPCSound::ms_stCritSect;
unsigned int usnd::CPCSound::ms_uiBufferFlags = 0;
CPCSound *usnd::CPCSound::ms_poFirst = NULL;
CPCSound *usnd::CPCSound::ms_poToDelete = NULL;
CEopCallback *usnd::CPCSound::ms_poProcsToDelete = NULL;
CEopCallback *usnd::CPCSound::ms_poOldProcs = NULL;

static HANDLE        gs_hThread;
static HANDLE        gs_hThreadEnd;
static volatile bool gs_bStopThread = false;

void fn_vSoundThread(void *pv_Param);

void fn_vSoundThread(void *pv_Param)
{
    CPCSound *po_Stopped = NULL;
    CPCSound *po_ToStart = NULL;
    CPCSound *po_ToPause = NULL;
    CPCSound *po_ToUpdate = NULL;
    CPCSound *po_ToStop = NULL;

    while (true)
    {
        if (gs_bStopThread)
            break;
        EnterCriticalSection(&CPCSound::ms_stCritSect);
        while (po_Stopped)
        {
            po_Stopped->f_vSetState(CPCSound::ms_iStateStopped);
            po_Stopped->f_vReleaseProc();
            po_Stopped = po_Stopped->m_poNextWork;
        }

        CPCSound *po_Prev = NULL;

        for (CPCSound *po_Sound = CPCSound::ms_poFirst; po_Sound; )
        {
            CPCSound *po_Next = po_Sound->m_poNextSound;
            if (po_Sound->f_bChangeState(CPCSound::ms_iStateStopped, CPCSound::ms_iStateStopped))
            {
                if (po_Sound->m_bDeleteWhenStopped)
                {
                    if (!po_Prev)
                        CPCSound::ms_poFirst = po_Next;
                    else
                        po_Prev->m_poNextSound = po_Next;
                    po_Sound->m_poNextSound = CPCSound::ms_poToDelete;
                    CPCSound::ms_poToDelete = po_Sound;
                }
                else
                    po_Prev = po_Sound;
            }
            else
            {
                po_Prev = po_Sound;
                if (po_Sound->f_bChangeState(CPCSound::ms_iStatePlaying, CPCSound::ms_iStatePlaying))
                {
                    po_Sound->m_poNextWork = po_ToUpdate;
                    po_ToUpdate = po_Sound;
                }
                else if (po_Sound->f_bChangeState(CPCSound::ms_iStateToStart, CPCSound::ms_iStatePlaying))
                {
                    po_Sound->m_poNextWork = po_ToStart;
                    po_ToStart = po_Sound;
                }
                else if (po_Sound->f_bChangeState(CPCSound::ms_iStateToStop, CPCSound::ms_iStateToStop))
                {
                    po_Sound->f_vReleaseProc();
                    po_Sound->m_poNextWork = po_ToStop;
                    po_ToStop = po_Sound;
                }
                else if (po_Sound->f_bChangeState(CPCSound::ms_iStateToPause, CPCSound::ms_iStateToPause))
                {
                    po_Sound->m_poNextWork = po_ToPause;
                    po_ToPause = po_Sound;
                }
            }
            po_Sound = po_Next;
        }
        if (!CPCSound::ms_poProcsToDelete)                         /* FIX(BUGS.md#71) */
        {
            CPCSound::ms_poProcsToDelete = CPCSound::ms_poOldProcs;
            CPCSound::ms_poOldProcs = NULL;
        }
        LeaveCriticalSection(&CPCSound::ms_stCritSect);
        while (po_ToStop)
        {
            po_ToStop->f_vFadeOut();
            CPCSound *po_Next = po_ToStop->m_poNextWork;
            if (!po_ToStop->fv_bUpdate(false) || po_ToStop->m_fFade == 0.0f)
            {
                po_ToStop->f_vSetState(CPCSound::ms_iStateStopped);
                po_ToStop->f_vReleaseBuffer();
                po_ToStop->m_uiPos = 0;
                po_ToStop->m_poNextWork = po_Stopped;
                po_Stopped = po_ToStop;
            }
            po_ToStop = po_Next;
        }
        while (po_ToPause)
        {
            po_ToPause->f_vFadeOut();
            CPCSound *po_Next = po_ToPause->m_poNextWork;
            if (!po_ToPause->fv_bUpdate(false))
            {
                po_ToPause->f_vSetState(CPCSound::ms_iStateStopped);
                po_ToPause->f_vReleaseBuffer();
                po_ToPause->m_uiPos = 0;
                po_ToPause->m_poNextWork = po_Stopped;
                po_Stopped = po_ToPause;
            }
            else if (po_ToPause->m_fFade == 0.0f)
            {
                if (po_ToPause->f_bChangeState(CPCSound::ms_iStateToPause, CPCSound::ms_iStatePaused))   /* FIX(BUGS.md#72) */
                    po_ToPause->f_vReleaseBuffer();
            }
            po_ToPause = po_Next;
        }
        while (po_ToStart)
        {
            po_ToStart->f_vFadeIn();
            CPCSound *po_Next = po_ToStart->m_poNextWork;
            if (!po_ToStart->fv_bStartBuffer())
            {
                po_ToStart->f_vSetState(CPCSound::ms_iStateStopped);
                if (po_ToStart->m_p_stBuffer)
                    po_ToStart->f_vReleaseBuffer();
                po_ToStart->m_poNextWork = po_Stopped;
                po_Stopped = po_ToStart;
            }
            po_ToStart = po_Next;
        }
        while (po_ToUpdate)
        {
            po_ToUpdate->f_vFadeIn();
            CPCSound *po_Next = po_ToUpdate->m_poNextWork;
            if (!po_ToUpdate->fv_bUpdate(false))
            {
                po_ToUpdate->f_vSetState(CPCSound::ms_iStateStopped);
                po_ToUpdate->f_vReleaseBuffer();
                po_ToUpdate->m_poNextWork = po_Stopped;
                po_Stopped = po_ToUpdate;
            }
            po_ToUpdate = po_Next;
        }
        Sleep(20);
    }
    SetEvent(gs_hThreadEnd);
}

DWORD WINAPI fn_ulSoundThreadProc(void *pv_Param)
{
    fn_vSoundThread(pv_Param);
    return 0;
}

void usnd::fn_vInitSoundThread(unsigned int uiBufferFlags)
{
    DWORD ulId;

    CPCSound::ms_uiBufferFlags = uiBufferFlags;
    gs_hThreadEnd = CreateEvent(NULL, FALSE, FALSE, NULL);
    InitializeCriticalSection(&CPCSound::ms_stCritSect);
    gs_hThread = CreateThread(NULL, 4000, fn_ulSoundThreadProc, NULL, CREATE_SUSPENDED, &ulId);
    SetThreadPriority(gs_hThread, THREAD_PRIORITY_ABOVE_NORMAL);
    ResumeThread(gs_hThread);
}

void usnd::fn_vStopSoundThread(void)
{
    int i = 0;

    EnterCriticalSection(&CPCSound::ms_stCritSect);
    while (CPCSound::ms_poFirst && i < 100)
    {
        i++;
        LeaveCriticalSection(&CPCSound::ms_stCritSect);
        fn_vDeleteOldSounds();
        Sleep(100);
        EnterCriticalSection(&CPCSound::ms_stCritSect);
    }
    LeaveCriticalSection(&CPCSound::ms_stCritSect);
    gs_bStopThread = true;
    fn_vDeleteOldSounds();
    WaitForSingleObject(gs_hThreadEnd, INFINITE);
    CloseHandle(gs_hThreadEnd);
    DeleteCriticalSection(&CPCSound::ms_stCritSect);
    CloseHandle(gs_hThread);
}

bool usnd::CPCSound::fv_bStartBuffer(void)
{
    WAVEFORMATEX *p_stFormat = &m_poSamples->m_stFormat;
    unsigned int uiSize = m_poSamples->m_uiNbSamples * m_poSamples->m_stFormat.nBlockAlign;
    unsigned char *p_ucData = m_poSamples->f_p_ucGetData();

    if (!p_ucData)
        return false;
    m_p_stBuffer = m_poSamples->f_p_stGetBuffer(fv_uiGetFlags());
    if (m_p_stBuffer && !fn_bSetPos(m_p_stBuffer, m_uiPos))
        return false;
    if (!m_p_stBuffer)
    {
        m_p_stBuffer = fn_p_stCreateBuffer(p_stFormat, fv_uiGetFlags(), uiSize);
        if (m_p_stBuffer && !fn_bFillBuffer(m_p_stBuffer, 0, p_ucData, uiSize))
            return false;
    }
    if (m_p_stBuffer && fv_bUpdate(true) && fn_bPlay(m_p_stBuffer, m_poSamples->m_bLoop))
        return true;
    return false;
}

bool usnd::CPCSound::fv_bUpdate(bool bFirst)
{
    if (fn_bSetFrequency(m_p_stBuffer, m_poSamples->m_stFormat.nSamplesPerSec * m_fPitch) && fn_bSetVolume(m_p_stBuffer, m_fFade * m_fVolume))
        return true;
    return false;
}

CObjPool<CPCStaticSound> usnd::CPCStaticSound::ms_oPool;

bool usnd::CPCStaticSound::fv_bUpdate(bool bFirst)
{
    if (!fn_bIsPlaying(m_p_stBuffer) && !bFirst)
        return false;
    if (fn_bSetPan(m_p_stBuffer, m_fPan) && CPCSound::fv_bUpdate(bFirst))
        return true;
    return false;
}
