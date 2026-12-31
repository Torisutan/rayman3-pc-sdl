#include "SND/sndcwavresdata.hpp"
#include "SND/sndcclassinfo.hpp"
#include "SND/sndsystem.hpp"

using namespace usnd;

#define C_uiFrequency     44100
/* milliseconds */
#define C_uiBufferTime    150
#define C_uiReadAheadTime 600

void usnd_vInitSystem(void)
{
    CResInitMgr::fs_roGetInst().f_bInit();
    CPCStreamWavResObj::fs_vSetBufferTime(C_uiBufferTime);
    CPCStreamWavResObj::fs_vSetReadAheadTime(C_uiReadAheadTime);
    fn_bInitSoundSystem(C_uiFrequency);
}

void usnd_vDesInitSystem(void)
{
    fn_vDesInitSoundSystem();
}

extern "C" void usnd_vUpdateSystem(void)
{
    fn_vUpdateSoundSystem();
}

bool usnd::fn_bInitSoundSystem(unsigned int uiFrequency)
{
    usnd_uiInitTimers();
    CReadAheadBuffer::fs_vInitReadAhead();
    fn_vInitSoundThread();
    return fn_bInitMixer(uiFrequency);
}

void usnd::fn_vDesInitSoundSystem(void)
{
    fn_vStopSoundThread();
    fn_vDesInitMixer();
    CReadAheadBuffer::fs_vDesInitReadAhead();
    usnd_uiDesinitTimers();
}

void usnd::fn_vUpdateSoundSystem(void)
{
    CReadAheadBuffer::fs_vReadAheadAll();
    fn_vDeleteOldSounds();
    usnd_vUpdateTimers();
}
