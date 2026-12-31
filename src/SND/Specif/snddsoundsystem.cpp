#include "SND/sndcwavresdata.hpp"
#include "SND/sndthread.hpp"

using namespace usnd;

usnd::sSoundSystemParams::sSoundSystemParams(HWND hWnd)
    : m_hWnd(hWnd), m_iFormat(1), m_uiNbChannels(2), m_uiFrequency(44100), m_ucNbBits(16), m_uwNbBlockBytes(4)
{
}

bool usnd::fn_bInitSoundSystem(sSoundSystemParams *p_stParams)
{
    usnd_uiInitTimers();
    CReadAheadBuffer::fs_vInitReadAhead();

    sDirectSoundParams st_Params;

    st_Params.m_hWnd = p_stParams->m_hWnd;
    st_Params.m_iFormat = p_stParams->m_iFormat;
    st_Params.m_uiNbChannels = p_stParams->m_uiNbChannels;
    st_Params.m_uiFrequency = p_stParams->m_uiFrequency;
    st_Params.m_ucNbBits = p_stParams->m_ucNbBits;
    st_Params.m_uwNbBlockBytes = p_stParams->m_uwNbBlockBytes;
    return fn_bInitSoundDevice(&st_Params);
}

void usnd::fn_vDesInitSoundSystem(void)
{
    fn_vDesInitSoundDevice();
    CReadAheadBuffer::fs_vDesInitReadAhead();
    usnd_uiDesinitTimers();
}

void usnd::fn_vUpdateSoundSystem(void)
{
    CReadAheadBuffer::fs_vReadAheadAll();
    fn_vUpdateSoundDevice();
    usnd_vUpdateTimers();
}
