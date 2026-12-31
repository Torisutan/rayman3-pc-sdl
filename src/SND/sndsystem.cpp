#include "SND/sndcwavresdata.hpp"
#include "SND/sndcclassinfo.hpp"
#include "SND/sndsystem.hpp"

using namespace usnd;

sUsndParams::sUsndParams(HWND hWnd)
    : m_hWnd(hWnd), m_iFormat(1), m_uiNbChannels(2), m_uiFrequency(44100), m_ucNbBits(16), m_uwNbBlockBytes(4), m_uiBufferTime(100), m_uiReadAheadTime(600)
{
}

void usnd_vInitSystem(const sUsndParams *p_stParams)
{
    CResInitMgr::fs_roGetInst().f_bInit();
    CPCStreamWavResObj::fs_vSetBufferTime(p_stParams->m_uiBufferTime);
    CPCStreamWavResObj::fs_vSetReadAheadTime(p_stParams->m_uiReadAheadTime);

    sSoundSystemParams st_Params(p_stParams->m_hWnd);

    st_Params.m_iFormat = p_stParams->m_iFormat;
    st_Params.m_uiNbChannels = p_stParams->m_uiNbChannels;
    st_Params.m_uiFrequency = p_stParams->m_uiFrequency;
    st_Params.m_ucNbBits = p_stParams->m_ucNbBits;
    st_Params.m_uwNbBlockBytes = p_stParams->m_uwNbBlockBytes;
    fn_bInitSoundSystem(&st_Params);
}

void usnd_vDesInitSystem(void)
{
    fn_vDesInitSoundSystem();
}

extern "C" void usnd_vUpdateSystem(void)
{
    fn_vUpdateSoundSystem();
}
