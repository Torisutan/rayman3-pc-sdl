#include "SND/sndcwavresdata.hpp"

using namespace usnd;

usnd::sDirectSoundParams::sDirectSoundParams(void)
    : m_iFormat(sSampleFormat::ms_iFormatPcm), m_uiNbChannels(2), m_uiFrequency(44100), m_ucNbBits(16), m_uwNbBlockBytes(4), m_uiBufferFlags(DSBCAPS_GLOBALFOCUS)
{
}

usnd::sDirectSoundParams::~sDirectSoundParams(void)
{
}

bool usnd::fn_bInitSoundDevice(sDirectSoundParams *p_stParams)
{
    WAVEFORMATEX st_Format;

    memset(&st_Format, 0, sizeof(st_Format));
    st_Format.wFormatTag = WAVE_FORMAT_PCM;
    st_Format.nChannels = (WORD)p_stParams->m_uiNbChannels;
    st_Format.nSamplesPerSec = p_stParams->m_uiFrequency;
    st_Format.wBitsPerSample = p_stParams->m_ucNbBits;
    st_Format.nBlockAlign = st_Format.wBitsPerSample / 8 * st_Format.nChannels;
    st_Format.nAvgBytesPerSec = st_Format.nBlockAlign * st_Format.nSamplesPerSec;
    fn_vInitSoundThread(p_stParams->m_uiBufferFlags);
    return fn_bInitDirectSound(p_stParams->m_hWnd, &st_Format);
}

void usnd::fn_vDesInitSoundDevice(void)
{
    fn_vStopSoundThread();
    fn_vReleaseDirectSound();
}

void usnd::fn_vUpdateSoundDevice(void)
{
    fn_vDeleteOldSounds();
}
