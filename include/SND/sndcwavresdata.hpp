#ifndef SND_SNDCWAVRESDATA_HPP
#define SND_SNDCWAVRESDATA_HPP

#include <string.h>
#include <windows.h>
#include <mmsystem.h>
#include "SND/sndcediwavefile.hpp"
#include "SND/smap.hpp"
#include "SND/sndcobjectvartypes.hpp"
#include "SND/sndthread.hpp"
#include "SND/sndcprogramresobj.hpp"
#include "SND/sndrestype.hpp"
#include "SND/sndsampledata.hpp"
#include "SND/snddsound.hpp"

/* the SDK of the time has the exchange for pointers only */
inline long PC_fn_lCompareExchange(long *p_lValue, long lNew, long lOld)
{
#if defined(_MSC_VER) && _MSC_VER < 1300
    return (long)InterlockedCompareExchange((void **)p_lValue, (void *)lNew, (void *)lOld);
#else
    return InterlockedCompareExchange(p_lValue, lNew, lOld);
#endif
}

namespace usnd
{

class CPCEdiWaveFile : public CEdiWaveFile
{
public:
    CPCEdiWaveFile(void);
    virtual ~CPCEdiWaveFile();
    virtual bool fv_bReadFromFlow(CSrcFlow &ro_Flow, bool bLoad);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual bool fv_bReadData(CSrcFlow &ro_Flow);
    virtual void fv_vUnloadWaveData(void);
};

class CWaveFileIdObj : public CRefIdObj
{
public:
    /* m_ucFileFlags */
    enum
    {
        E_ExternalFile = 1,
        E_Streamed = 2,
        E_DataInMemory = 4
    };
    CWaveFileIdObj(void);
    virtual ~CWaveFileIdObj();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    CEdiWaveFile *f_poGetEdiWaveFile(void);
    void f_vSetFlag(unsigned int uiFlag, bool bValue) { m_ucFileFlags = (m_ucFileFlags & ~uiFlag) | (bValue ? uiFlag : 0); }
    bool f_bGetFlag(unsigned int uiFlag) const { return (m_ucFileFlags & uiFlag) != 0; }
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    float         m_fVolume;                  /* 0 is the loudest */
    unsigned int  m_uiFilePos;
    unsigned int  m_uiFileSize;
    CEdiWaveFile *m_poEdiWaveFile;
    sstring       m_oFileName;
    sstring       m_oRelativeName;
    unsigned int  m_uiFileVersion;
    unsigned char m_ucFileFlags;
};

class CWavResData : public CResData
{
public:
    /* m_ucWavFlags */
    enum
    {
        E_Loop = 1,
        E_MultiLanguage = 2,
        E_CanBeStopped = 4,
        E_Use2DVolume = 8,
        E_Use2DPan = 0x10,
        E_Use2DPitch = 0x20
    };
    CWavResData(void);
    virtual ~CWavResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual void fv_vGetReferencedObjects(CRefIdObj **ppo_Objs, unsigned int &rui_NbObjs, CUUID *po_Ids, unsigned int &rui_NbIds);
    virtual CResType &fv_roGetResType(void);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
    bool f_bGetFlag(unsigned int uiFlag) const { return (m_ucWavFlags & uiFlag) != 0; }
    void f_vSetFlag(unsigned int uiFlag, bool bValue);
    void f_vSetUse2DParams(bool bValue) { f_vSetFlag(E_Use2DPan, bValue); f_vSetFlag(E_Use2DVolume, bValue); }
    float         m_fVolume;
    float         m_fPitch;
    CUUID         m_oWaveFileId;
    smap<unsigned int, CUUID, less<unsigned int> > m_oWaveFileIds;
    float         m_fPan;
    unsigned char m_ucWavFlags;
    CIdObjPtr<CWaveFileIdObj> m_oWaveFile;
};

template <class T> class CObjPool
{
public:
    struct sNode
    {
        SND_M_UsndNewDelete
        sNode(unsigned int uiSize) : m_poNext(NULL), m_poData((T *)usnd_malloc(uiSize)) {}
        ~sNode() { usnd_free(m_poData); }
        sNode *m_poNext;
        T     *m_poData;
    };
    CObjPool(void) : m_poFree(NULL), m_poUsed(NULL) {}
    ~CObjPool()
    {
        while (m_poUsed)
        {
            sNode *po_Next = m_poUsed->m_poNext;

            delete m_poUsed;
            m_poUsed = po_Next;
        }
        while (m_poFree)
        {
            sNode *po_Next = m_poFree->m_poNext;

            delete m_poFree;
            m_poFree = po_Next;
        }
    }
    void *f_pvAlloc(void)
    {
        sNode *po_Node;

        m_oMutex.f_vEnter();
        if (m_poFree)
        {
            po_Node = m_poFree;
            m_poFree = m_poFree->m_poNext;
        }
        else
            po_Node = new sNode(sizeof(T));
        po_Node->m_poNext = m_poUsed;
        m_poUsed = po_Node;
        m_oMutex.f_vLeave();
        return po_Node->m_poData;
    }
    void f_vFree(void *pv_Data)
    {
        sNode *po_Node;

        m_oMutex.f_vEnter();
        po_Node = m_poUsed;
        m_poUsed = m_poUsed->m_poNext;
        po_Node->m_poData = (T *)pv_Data;
        po_Node->m_poNext = m_poFree;
        m_poFree = po_Node;
        m_oMutex.f_vLeave();
    }
    sNode        *m_poFree;
    sNode        *m_poUsed;
    CMutex m_oMutex;
};

#define SND_M_PoolNewDelete(Class) \
    void *operator new(size_t ui_Size) { return ms_oPool.f_pvAlloc(); } \
    void operator delete(void *pv_Ptr) { ms_oPool.f_vFree(pv_Ptr); } \
    static CObjPool<Class> ms_oPool;

class CBaseRenderer : public CPullingBox
{
public:
    SND_M_UsndNewDelete
    virtual ~CBaseRenderer() {}
    virtual unsigned int fv_uiOpenChannel(void) = 0;
    virtual void fv_vCloseChannel(unsigned int uiChannel) = 0;
    virtual bool fv_bSetEopCB(unsigned int uiChannel, void (*pfn_vProc)(void *), void *pv_User) { return false; }
    virtual bool fv_bPlay(unsigned int uiChannel) = 0;
    virtual void fv_vStop(unsigned int uiChannel) = 0;
    virtual void fv_vPause(unsigned int uiChannel) = 0;
    virtual void fv_vResume(unsigned int uiChannel) = 0;
    virtual bool fv_bIsPlaying(unsigned int uiChannel) = 0;
    virtual void fv_vSetVol(float f_Volume, unsigned int uiChannel) = 0;
    virtual float fv_fGetVol(unsigned int uiChannel) = 0;
    virtual void fv_vSetPitch(float f_Pitch, unsigned int uiChannel) = 0;
    virtual float fv_fGetPitch(unsigned int uiChannel) = 0;
};

class C2DRenderer : public CBaseRenderer
{
public:
    virtual ~C2DRenderer() {}
    virtual void fv_vSetPan(float f_Pan, unsigned int uiChannel) = 0;
    virtual float fv_fGetPan(unsigned int uiChannel) = 0;
    virtual void fv_vSetSpace(float f_Space, unsigned int uiChannel) {}
    virtual float fv_fGetSpace(unsigned int uiChannel) { return 1.0f; }
};

struct sFreeBuffer
{
    SND_M_PoolNewDelete(sFreeBuffer)
    sFreeBuffer(IDirectSoundBuffer *p_stBuffer, unsigned int uiFlags) : m_poNext(NULL), m_poPrev(NULL), m_p_stBuffer(p_stBuffer), m_uiFlags(uiFlags) {}
    ~sFreeBuffer() {}
    sFreeBuffer      *m_poNext;
    sFreeBuffer      *m_poPrev;
    IDirectSoundBuffer *m_p_stBuffer;
    unsigned int        m_uiFlags;
};

class CPCSamples
{
public:
    SND_M_UsndNewDelete
    CPCSamples(unsigned int uiNbSamples, const sSampleFormat &ro_Format, bool bLoop)
        : m_lNbUsers(0), m_p_ucData(NULL), m_uiNbSamples(uiNbSamples), m_bLoop(bLoop), m_poBuffers(NULL)
    {
        memset(&m_stFormat, 0, sizeof(m_stFormat));
        m_stFormat.wFormatTag = WAVE_FORMAT_PCM;
        m_stFormat.nChannels = (WORD)ro_Format.m_uiNbChannels;
        m_stFormat.nSamplesPerSec = ro_Format.m_uiFrequency;
        m_stFormat.wBitsPerSample = ro_Format.m_ucNbBits;
        m_stFormat.nBlockAlign = ro_Format.m_uwNbBlockBytes;
        m_stFormat.nAvgBytesPerSec = m_stFormat.nSamplesPerSec * m_stFormat.nBlockAlign;
    }
    ~CPCSamples()
    {
        while (m_poBuffers)
        {
            sFreeBuffer *po_Next = m_poBuffers->m_poNext;

            if (m_poBuffers->m_p_stBuffer)
            {
                m_poBuffers->m_p_stBuffer->Release();
                m_poBuffers->m_p_stBuffer = NULL;
            }
            delete m_poBuffers;
            m_poBuffers = po_Next;
        }
        if (m_p_ucData)
            usnd_free(m_p_ucData);
    }
    CPCSamples *f_poAddUser(void)
    {
        InterlockedIncrement(&m_lNbUsers);
        return this;
    }
    void f_vRemoveUser(void) { if (InterlockedDecrement(&m_lNbUsers) < 0) delete this; }
    unsigned char *f_p_ucGetData(void)
    {
        if (!m_p_ucData)
            m_p_ucData = (unsigned char *)usnd_malloc(m_uiNbSamples * m_stFormat.nBlockAlign);
        return m_p_ucData;
    }
    void f_vAddBuffer(IDirectSoundBuffer *p_stBuffer, unsigned int uiFlags)
    {
        sFreeBuffer *po_Buffer = new sFreeBuffer(p_stBuffer, uiFlags);

        if (m_poBuffers)
            m_poBuffers->m_poPrev = po_Buffer;
        po_Buffer->m_poNext = m_poBuffers;
        m_poBuffers = po_Buffer;
    }
    IDirectSoundBuffer *f_p_stGetBuffer(unsigned int uiFlags)
    {
        IDirectSoundBuffer *p_stBuffer = NULL;
        sFreeBuffer      *po_Buffer = m_poBuffers;

        while (po_Buffer && po_Buffer->m_uiFlags != uiFlags)
            po_Buffer = po_Buffer->m_poNext;
        if (po_Buffer)
        {
            sFreeBuffer *po_Prev = po_Buffer->m_poPrev;
            sFreeBuffer *po_Next;

            p_stBuffer = po_Buffer->m_p_stBuffer;
            po_Next = po_Buffer->m_poNext;
            if (!po_Prev)
                m_poBuffers = po_Next;
            else
                po_Prev->m_poNext = po_Next;
            if (po_Next)
                po_Next->m_poPrev = po_Prev;
            delete po_Buffer;
        }
        return p_stBuffer;
    }
    sSampleFormat f_oGetFormat(void)
    {
        sSampleFormat o_Format(sSampleFormat::ms_iFormatPcm, (unsigned char)m_stFormat.nChannels, m_stFormat.nSamplesPerSec, (unsigned char)m_stFormat.wBitsPerSample, m_stFormat.nBlockAlign);

        return o_Format;
    }
    unsigned int f_uiGetNbSamples(void) { return m_uiNbSamples; }
    unsigned int f_uiGetSize(void) { return m_uiNbSamples * m_stFormat.nBlockAlign; }
    void f_vSetLoop(bool bLoop) { m_bLoop = bLoop; }
    long           m_lNbUsers;
    unsigned char *m_p_ucData;
    unsigned int   m_uiNbSamples;
    bool           m_bLoop;
#pragma pack(push, 1)
    WAVEFORMATEX   m_stFormat;
#pragma pack(pop)
    sFreeBuffer *m_poBuffers;
};

class CEopCallback
{
public:
    SND_M_PoolNewDelete(CEopCallback)
    CEopCallback(void (*pfn_vProc)(void *), void *pv_User) : m_poNext(NULL), m_pfn_vProc(pfn_vProc), m_pvUser(pv_User) {}
    ~CEopCallback() {}
    void f_vCall(void) { m_pfn_vProc(m_pvUser); }
    CEopCallback *m_poNext;
    void         (*m_pfn_vProc)(void *);
    void          *m_pvUser;
};

class CPCSound
{
public:
    static const int ms_iStateToStart;
    static const int ms_iStatePlaying;
    static const int ms_iStateToPause;
    static const int ms_iStatePaused;
    static const int ms_iStateToStop;
    static const int ms_iStateStopped;
    CPCSound(CPCSamples *po_Samples)
        : m_lState(ms_iStateStopped), m_p_stBuffer(NULL), m_uiPos(0), m_bDeleteWhenStopped(false), m_fVolume(1.0f), m_fPitch(1.0f), m_fFade(1.0f),
          m_poSamples(po_Samples->f_poAddUser()), m_poProc(NULL), m_poNextWork(NULL)
    {
        EnterCriticalSection(&ms_stCritSect);
        m_poNextSound = ms_poFirst;
        ms_poFirst = this;
        LeaveCriticalSection(&ms_stCritSect);
    }
    virtual ~CPCSound()
    {
        if (m_poSamples)
            m_poSamples->f_vRemoveUser();
        if (m_poProc)
            delete m_poProc;
    }
    virtual void fv_vDelete(void) = 0;
    virtual bool fv_bStartBuffer(void);
    virtual bool fv_bUpdate(bool bFirst);
    virtual unsigned int fv_uiGetFlags(void) { return ms_uiBufferFlags | (DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLFREQUENCY); }
    bool f_bChangeState(int iFrom, int iTo)
    {
        return PC_fn_lCompareExchange(&m_lState, iTo, iFrom) == iFrom ? true : false;
    }
    void f_vSetState(int iState) { InterlockedExchange(&m_lState, iState); }
    void f_vStop(void)
    {
        if (f_bChangeState(ms_iStateStopped, ms_iStateStopped) || f_bChangeState(ms_iStatePlaying, ms_iStateToStop) || f_bChangeState(ms_iStateToPause, ms_iStateToStop))
            return;
        if (f_bChangeState(ms_iStateToStart, ms_iStateStopped) || f_bChangeState(ms_iStatePaused, ms_iStateStopped))
        {
            if (m_poProc)
                m_poProc->f_vCall();
        }
    }
    bool f_bStart(void)
    {
        if (f_bChangeState(ms_iStateStopped, ms_iStateToStart))
            return true;
        return false;
    }

    void f_vReleaseBuffer(void)
    {
        m_p_stBuffer->Stop();
        m_uiPos = fn_uiGetPos(m_p_stBuffer);
        m_poSamples->f_vAddBuffer(m_p_stBuffer, fv_uiGetFlags());
        m_p_stBuffer = NULL;
    }
    void f_vFadeOut(void)
    {
        m_fFade -= 0.1f;
        if (m_fFade < 0.0f)
            m_fFade = 0.0f;
    }
    void f_vFadeIn(void)
    {
        if (m_fFade < 1.0f)
        {
            m_fFade = m_fFade + 0.1f <= 1.0f ? m_fFade + 0.1f : 1.0f;
        }
    }
    void f_vReleaseProc(void)
    {
        if (m_poProc)
        {
            m_poProc->m_poNext = ms_poOldProcs;
            ms_poOldProcs = m_poProc;
            m_poProc = NULL;
        }
    }
    float f_fGetVolume(void) { return m_fVolume; }
    float f_fGetPitch(void) { return m_fPitch; }
    long                m_lState;
    IDirectSoundBuffer *m_p_stBuffer;
    unsigned int        m_uiPos;
    bool                m_bDeleteWhenStopped;
    float               m_fVolume;
    float               m_fPitch;
    float               m_fFade;
    CPCSamples      *m_poSamples;
    CEopCallback      *m_poProc;
    CPCSound      *m_poNextSound;
    CPCSound      *m_poNextWork;
    static CPCSound   *ms_poFirst;
    static CPCSound   *ms_poToDelete;
    static CEopCallback   *ms_poProcsToDelete;
    static CEopCallback   *ms_poOldProcs;
    static CRITICAL_SECTION ms_stCritSect;
    static unsigned int     ms_uiBufferFlags;
};

inline void fn_vDeleteOldSounds(void)
{
    EnterCriticalSection(&CPCSound::ms_stCritSect);

    CPCSound *po_Sound = CPCSound::ms_poToDelete;
    CEopCallback *po_Proc = CPCSound::ms_poProcsToDelete;

    CPCSound::ms_poToDelete = NULL;
    CPCSound::ms_poProcsToDelete = NULL;
    LeaveCriticalSection(&CPCSound::ms_stCritSect);
    while (po_Proc)
    {
        CEopCallback *po_Old = po_Proc;

        po_Proc = po_Proc->m_poNext;
        delete po_Old;
    }
    while (po_Sound)
    {
        CPCSound *po_Old = po_Sound;

        po_Sound = po_Sound->m_poNextSound;
        po_Old->fv_vDelete();
    }
    Sleep(0);
}

class CPCStaticSound : public CPCSound
{
public:
    SND_M_PoolNewDelete(CPCStaticSound)
    CPCStaticSound(CPCSamples *po_Samples) : CPCSound(po_Samples), m_poNext(NULL), m_poPrev(NULL), m_fPan(0.5f) {}
    virtual ~CPCStaticSound() {}
    virtual void fv_vDelete(void) { delete this; }
    virtual bool fv_bUpdate(bool bFirst);
    virtual unsigned int fv_uiGetFlags(void) { return ms_uiBufferFlags | (DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPAN | DSBCAPS_CTRLFREQUENCY | DSBCAPS_STATIC); }
    float f_fGetPan(void) { return m_fPan; }
    CPCStaticSound *m_poNext;
    CPCStaticSound *m_poPrev;
    float         m_fPan;
};

class CPCStreamSample;

class CPCStreamSound : public CPCSound
{
public:
    SND_M_PoolNewDelete(CPCStreamSound)
    CPCStreamSound(CPCSamples *po_Samples)
        : CPCSound(po_Samples), m_fPan(0.5f), m_poStream(NULL), m_hEvent(NULL), m_iNbBytes(0), m_bSecondHalf(true), m_bSilent(false)
    {
        InitializeCriticalSection(&m_stCritSect);
        m_hEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
    }
    virtual ~CPCStreamSound()
    {
        DeleteCriticalSection(&m_stCritSect);
        CloseHandle(m_hEvent);
    }
    virtual void fv_vDelete(void) { delete this; }
    virtual bool fv_bStartBuffer(void);
    virtual bool fv_bUpdate(bool bFirst);
    virtual unsigned int fv_uiGetFlags(void)
    {
        return ms_uiBufferFlags | (DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_CTRLPOSITIONNOTIFY | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPAN | DSBCAPS_CTRLFREQUENCY | DSBCAPS_LOCSOFTWARE);
    }
    static bool fs_bSetNotify(IDirectSoundBuffer *p_stBuffer, DSBPOSITIONNOTIFY *a_stNotify, unsigned int uiNb)
    {
        bool bOk = true;
        IDirectSoundNotify *p_stNotify = NULL;

        if (p_stBuffer->QueryInterface(IID_IDirectSoundNotify, (void **)&p_stNotify) < 0 || p_stNotify->SetNotificationPositions(uiNb, a_stNotify) < 0)
            bOk = false;
        if (p_stNotify)
            p_stNotify->Release();
        return bOk;
    }
    bool f_bStart(CPCStreamSample *po_Stream)
    {
        EnterCriticalSection(&m_stCritSect);
        m_poStream = po_Stream;
        m_bSecondHalf = true;
        LeaveCriticalSection(&m_stCritSect);
        return f_bChangeState(ms_iStateStopped, ms_iStateToStart);
    }
    void f_vSetStream(CPCStreamSample *po_Stream)
    {
        EnterCriticalSection(&m_stCritSect);
        m_poStream = po_Stream;
        LeaveCriticalSection(&m_stCritSect);
    }
    void f_vStop(void)
    {
        if (f_bChangeState(ms_iStateToStart, ms_iStateStopped))
        {
            if (m_poProc)
                m_poProc->f_vCall();
        }
        else if (f_bChangeState(ms_iStatePaused, ms_iStateStopped))
        {
            if (m_poProc)
                m_poProc->f_vCall();
        }
    }
    void f_vReadStream(void);
    bool f_bFillNextHalf(void);
    bool f_bFillWithSilence(void);
    bool f_bWriteHalf(void *pv_Data, unsigned int uiSize);
    CRITICAL_SECTION m_stCritSect;
    float            m_fPan;
    CPCStreamSample *volatile m_poStream;
    HANDLE           m_hEvent;
    int              m_iNbBytes;
    bool             m_bSecondHalf;
    volatile bool    m_bSilent;
};

class CPCStreamSample : public C2DRenderer
{
public:
    CPCStreamSample(const sSampleFormat &ro_Format, unsigned int uiMilliSeconds);
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiOutput, unsigned int uiInput);
    virtual ~CPCStreamSample();
    virtual unsigned int fv_uiOpenChannel(void);
    virtual void fv_vCloseChannel(unsigned int uiChannel);
    virtual bool fv_bSetEopCB(unsigned int uiChannel, void (*pfn_vProc)(void *), void *pv_User);
    virtual bool fv_bPlay(unsigned int uiChannel);
    virtual void fv_vStop(unsigned int uiChannel);
    virtual void fv_vPause(unsigned int uiChannel);
    virtual void fv_vResume(unsigned int uiChannel);
    virtual bool fv_bIsPlaying(unsigned int uiChannel);
    virtual void fv_vSetVol(float f_Volume, unsigned int uiChannel);
    virtual float fv_fGetVol(unsigned int uiChannel);
    virtual void fv_vSetPitch(float f_Pitch, unsigned int uiChannel);
    virtual float fv_fGetPitch(unsigned int uiChannel);
    virtual void fv_vSetPan(float f_Pan, unsigned int uiChannel);
    virtual float fv_fGetPan(unsigned int uiChannel);
    unsigned int f_uiFillBuffer(void *pv_Data);
    sSampleFormat   m_oFormat;
    unsigned int   m_uiSourceOutput;
    unsigned int   m_uiNbSamples;
    CPCStreamSound *m_poSound;
    CPulledBox  *m_poSource;
    CPCSamples *m_poSamples;
};

class CPCStaticSample : public C2DRenderer
{
public:
    CPCStaticSample(unsigned int uiNbSamples, const sSampleFormat &ro_Format, bool bLoop);
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiOutput, unsigned int uiInput);
    virtual ~CPCStaticSample();
    virtual unsigned int fv_uiOpenChannel(void);
    virtual void fv_vCloseChannel(unsigned int uiChannel);
    virtual bool fv_bSetEopCB(unsigned int uiChannel, void (*pfn_vProc)(void *), void *pv_User);
    virtual bool fv_bPlay(unsigned int uiChannel);
    virtual void fv_vStop(unsigned int uiChannel);
    virtual void fv_vPause(unsigned int uiChannel);
    virtual void fv_vResume(unsigned int uiChannel);
    virtual bool fv_bIsPlaying(unsigned int uiChannel);
    virtual void fv_vSetVol(float f_Volume, unsigned int uiChannel);
    virtual float fv_fGetVol(unsigned int uiChannel);
    virtual void fv_vSetPitch(float f_Pitch, unsigned int uiChannel);
    virtual float fv_fGetPitch(unsigned int uiChannel);
    virtual void fv_vSetPan(float f_Pan, unsigned int uiChannel);
    virtual float fv_fGetPan(unsigned int uiChannel);
    virtual bool fv_bLoadSamples(void);

    void f_vStopAllSounds(void)
    {
        while (m_poSounds)
        {
            CPCStaticSound *poSound = m_poSounds;

            m_poSounds = m_poSounds->m_poNext;
            poSound->f_vStop();
            poSound->m_bDeleteWhenStopped = true;
        }
    }
    bool f_bIsValidChannel(unsigned int uiChannel);
    void f_vSetLooping(bool bLoop);
    unsigned int   m_uiSourceOutput;
    CPulledBox  *m_poSource;
    CPCSamples *m_poSamples;
    CPCStaticSound  *m_poSounds;
};

class CPCWaveFileIdObj : public CWaveFileIdObj
{
public:
    CPCWaveFileIdObj(void);
    virtual ~CPCWaveFileIdObj();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    void f_vCreateSample(void);
    C2DRenderer *f_poGetSample(void);
    C2DRenderer *m_poSample;
};

class CPCWavResData : public CWavResData
{
public:
    CPCWavResData(void);
    virtual ~CPCWavResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual CResObj *fv_poCreateResObj(void);
    void f_vResObjDeleted(CResObj *po_Obj);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    int  m_iNbStaticObjs;
};

class C2DParams
{
public:
    C2DParams(void) : m_fPan(0.5f), m_fPitch(1.0f), m_fVol(0.0f), m_fSpace(0.5f) {}
    float m_fPan;
    float m_fPitch;
    float m_fVol;
    float m_fSpace;
};

class CWavResObj : public CResObj
{
public:
    CWavResObj(CWavResData &ro_ResData);
    virtual ~CWavResObj();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    virtual void fv_vPlay(void);
    virtual bool fv_bIsPlaying(void);
    void fv_vSetVol(float f_Volume);
    void f_vSet2DParams(const C2DParams &ro_Params);
    void f_vSetVolumeOfSource(unsigned int uiSource, float f_Volume);
    float f_fGetVolumeOfSource(unsigned int uiSource);
    void f_vSetPitchOfSource(unsigned int uiSource, float f_Pitch);
    float f_fGetPitchOfSource(unsigned int uiSource);
    unsigned int f_uiGetVolumeModifier(void);
    void f_vReleaseVolumeModifier(unsigned int uiSource);
    unsigned int f_uiGetPitchModifier(void);
    void f_vReleasePitchModifier(unsigned int uiSource);
    void f_vUpdateVolume(void);
    void f_vUpdatePitch(void);
    void f_vSetVolumeSourceUsed(unsigned int uiSource, bool bUsed);
    bool f_bIsVolumeSourceUsed(unsigned int uiSource);
    void f_vSetPitchSourceUsed(unsigned int uiSource, bool bUsed);
    bool f_bIsPitchSourceUsed(unsigned int uiSource);
    C2DParams      m_o2DParams;
    unsigned int           m_uiChannel;
    C2DRenderer  *m_poSample;

    float          m_a3_fVolume[E_NbSources];
    unsigned short m_uwNbVolumes;
    float          m_a3_fPitch[E_NbSources];
    unsigned short m_uwNbPitches;
    unsigned short m_uwUsedSources;
};

class CPCWavResObj : public CWavResObj
{
public:
    CPCWavResObj(CPCWavResData &ro_ResData);
    virtual ~CPCWavResObj();
};

class CConvertNotifToCB
{
public:
    typedef void (*tdfnProc)(void *);
    static void *fs_pvGetParam(CNotifTarget *po_Target);
    static tdfnProc fs_pfnGetCallback(void);
    static void fs_vCallback(void *pv_This);
};

/* its wave file is missing */
class CPCSilentWavResObj : public CPCWavResObj
{
public:
    CPCSilentWavResObj(CPCWavResData &ro_ResData);
    virtual ~CPCSilentWavResObj();
};

class CPCStaticWavResObj : public CPCWavResObj, public CNotifTarget
{
public:
    CPCStaticWavResObj(CPCWavResData &ro_ResData);
    virtual ~CPCStaticWavResObj();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param);
    CNotifTarget *m_poEndNotifTarget;
};

struct tdstWaitMarkerName
{
    sstring      *m_poName;
    CNotifTarget *m_poTarget;
};

struct sMarkerNotif
{
    /* m_ucFlags */
    enum
    {
        E_Sync = 1, /* told when it is heard, not when it is read */
        E_Once = 2
    };
    void *operator new(size_t ui_Size) { return fs_pvAlloc(ui_Size); }
    void operator delete(void *pv_Ptr) { fs_vFree(pv_Ptr); }
    sMarkerNotif(int iPos, CNotifTarget *po_Target, sstring *po_Name, unsigned char ucFlags)
        : m_poPrev(NULL), m_poNext(NULL), m_ucFlags(ucFlags), m_iPos(iPos), m_poName(po_Name), m_poTarget(po_Target) {}
    static void *fs_pvAlloc(size_t ui_Size);
    static void fs_vFree(void *pv_Ptr);
    sMarkerNotif *m_poPrev;
    sMarkerNotif *m_poNext;
    unsigned char  m_ucFlags;
    int            m_iPos;
    sstring       *m_poName;
    CNotifTarget  *m_poTarget;
    static CMutex  ms_oMutex;
    static sMarkerNotif *ms_poFree;
};

class CPCStreamWavResObj : public CWavResObj, public CNotifTarget
{
public:
    CPCStreamWavResObj(CPCWavResData &ro_ResData);
    virtual ~CPCStreamWavResObj();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    virtual void fv_vPlay(void);
    virtual bool fv_bIsPlaying(void);
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param);
    static void fs_vSetBufferTime(unsigned int uiTime);
    static void fs_vSetReadAheadTime(unsigned int uiTime);
    void f_vTransitionFrom(CPCStreamWavResObj *po_Other);
    void f_vNotifyTargets(void);
    void f_vGotoPos(unsigned int uiPos);
    void f_vSetNextNotifPos(int iPos);
    void f_vAddNotif(int iPos, CNotifTarget *po_Target, sstring *po_Name, unsigned char ucFlags);
    void f_vRemoveNotif(sMarkerNotif *po_Wait);
    sMarkerNotif *f_pGetNextNotif(int iPos);
    void f_vInsertNotif(sMarkerNotif *po_Wait);
    void f_vRemoveOnceNotifs(void);
    typedef smultimap<unsigned int, sstring, less<unsigned int> > tdoMarkers;
    typedef sset<CTimer *, less<CTimer *> > tdoTimers;
    tdoTimers      m_oTimers;
    tdoMarkers    *m_poMarkers;
    unsigned int   m_uiPos;
    CNotifTarget  *m_poEndTarget;
    sMarkerNotif *m_poFirstWait;
    CSimpleTriggerBox *m_poMarkerSource;
    CReadAheadBox *m_poAhead;
    CMutex  m_oMutex;
    CReadAheadSource *m_poSource;
};
}

#endif
