#ifndef SND_SNDDSOUND_HPP
#define SND_SNDDSOUND_HPP

#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>

struct tdstBufferDesc
{
    DWORD          dwSize;
    DWORD          dwFlags;
    DWORD          dwBufferBytes;
    DWORD          dwReserved;
    LPWAVEFORMATEX lpwfxFormat;
    GUID           guid3DAlgorithm;
};

extern "C" const GUID IID_IDirectSoundBuffer8;
extern "C" const GUID DS3DALG_NO_VIRTUALIZATION;
#if !defined(DIRECTSOUND_VERSION) || DIRECTSOUND_VERSION < 0x0800    /* a header older than DirectX 8 */
typedef IDirectSound IDirectSound8;
extern "C" HRESULT WINAPI DirectSoundCreate8(const GUID *p_stGuidDevice, IDirectSound8 **ppDS8, LPUNKNOWN pUnkOuter);
#endif

namespace usnd
{

void fn_vDSoundError(const char *cz_Function, long lResult);

long fn_lVolumeToDSound(float f_Volume);
long fn_lPanToDSound(float f_Pan);

struct sDirectSoundParams
{
    sDirectSoundParams(void);
    ~sDirectSoundParams(void);
    HWND           m_hWnd;
    int            m_iFormat;
    unsigned int   m_uiNbChannels;
    unsigned int   m_uiFrequency;
    unsigned char  m_ucNbBits;
    unsigned short m_uwNbBlockBytes;
    unsigned int   m_uiBufferFlags;
};
bool fn_bInitSoundDevice(sDirectSoundParams *p_stParams);

struct sSoundSystemParams
{
    sSoundSystemParams(HWND hWnd);
    HWND           m_hWnd;
    int            m_iFormat;
    unsigned int   m_uiNbChannels;
    unsigned int   m_uiFrequency;
    unsigned char  m_ucNbBits;
    unsigned short m_uwNbBlockBytes;
};

bool fn_bInitSoundSystem(sSoundSystemParams *p_stParams);
void fn_vDesInitSoundSystem(void);
void fn_vUpdateSoundSystem(void);
void fn_vDesInitSoundDevice(void);

void fn_vInitSoundThread(unsigned int uiBufferFlags);
void fn_vStopSoundThread(void);
void fn_vUpdateSoundDevice(void);
bool fn_bInitDirectSound(HWND hWnd, WAVEFORMATEX *p_stFormat);
void fn_vReleaseDirectSound(void);
IDirectSoundBuffer *fn_p_stCreatePrimaryBuffer(WAVEFORMATEX *p_stFormat, unsigned int uiFlags);
IDirectSoundBuffer *fn_p_stCreateBuffer(WAVEFORMATEX *p_stFormat, unsigned int uiFlags, unsigned int uiSize);
bool fn_bFillBuffer(IDirectSoundBuffer *p_stBuffer, unsigned int uiPos, void *pv_Data, unsigned int uiSize);

inline bool fn_bIsPlaying(IDirectSoundBuffer *p_stBuffer)
{
    DWORD ulStatus;

    p_stBuffer->GetStatus(&ulStatus);
    return (ulStatus & DSBSTATUS_PLAYING) != 0;
}
inline bool fn_bSetVolume(IDirectSoundBuffer *p_stBuffer, float f_Volume)
{
    long lVolume = fn_lVolumeToDSound(f_Volume);
    long lResult = p_stBuffer->SetVolume(lVolume);

    if (lResult < 0)
    {
        fn_vDSoundError("SetVol", lResult);
        return false;
    }
    return true;
}
inline bool fn_bSetPan(IDirectSoundBuffer *p_stBuffer, float f_Pan)
{
    long lResult = p_stBuffer->SetPan(fn_lPanToDSound(f_Pan));

    if (lResult < 0)
    {
        fn_vDSoundError("SetPan", lResult);
        return false;
    }
    return true;
}
inline bool fn_bSetFrequency(IDirectSoundBuffer *p_stBuffer, float f_Frequency)
{
    unsigned int uiFrequency = (unsigned int)(__int64)f_Frequency;

    if (uiFrequency < DSBFREQUENCY_MIN)
        uiFrequency = DSBFREQUENCY_MIN;
    else if (uiFrequency > DSBFREQUENCY_MAX)
        uiFrequency = DSBFREQUENCY_MAX;
    return p_stBuffer->SetFrequency(uiFrequency) >= 0;
}
inline bool fn_bSetPos(IDirectSoundBuffer *p_stBuffer, unsigned int uiPos)
{
    return p_stBuffer->SetCurrentPosition(uiPos) >= 0;
}
inline unsigned int fn_uiGetPos(IDirectSoundBuffer *p_stBuffer)
{
    DWORD ulWrite = 0;
    DWORD ulPlay = 0;

    if (p_stBuffer->GetCurrentPosition(&ulPlay, &ulWrite) < 0)
        return 0;
    return ulPlay;
}
inline bool fn_bPlay(IDirectSoundBuffer *p_stBuffer, bool bLoop)
{
    return p_stBuffer->Play(0, 0, bLoop ? DSBPLAY_LOOPING : 0) >= 0;
}
}

#endif
