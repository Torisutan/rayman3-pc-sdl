#ifndef SND_SNDBUFFER_HPP
#define SND_SNDBUFFER_HPP

/* what a wave file says of its samples */
#pragma pack(push, 1)
struct sWaveFormat
{
    unsigned short wFormatTag;
    unsigned short nChannels;
    unsigned int   nSamplesPerSec;
    unsigned int   nAvgBytesPerSec;
    unsigned short nBlockAlign;
    unsigned short wBitsPerSample;
    unsigned short cbSize;
};
#pragma pack(pop)

namespace usnd
{

/* samples the mixer plays (Specif/sdl_sndbuffer.cpp); it does what the game needs of a buffer of DirectSound */
struct sSoundBuffer;

bool fn_bInitMixer(unsigned int uiFrequency);
void fn_vDesInitMixer(void);
/* adds up what plays: uiNbFrames times left and right */
void fn_vMix(float *p_fOut, unsigned int uiNbFrames);

sSoundBuffer *fn_p_stCreateBuffer(const sWaveFormat *p_stFormat, unsigned int uiSize);
void fn_vDeleteBuffer(sSoundBuffer *p_stBuffer);
void fn_vFillBuffer(sSoundBuffer *p_stBuffer, unsigned int uiPos, const void *pv_Data, unsigned int uiSize);
void fn_vPlay(sSoundBuffer *p_stBuffer, bool bLoop);
void fn_vStop(sSoundBuffer *p_stBuffer);
bool fn_bIsPlaying(sSoundBuffer *p_stBuffer);
/* whether the end of a half was played since the last call */
bool fn_bIsHalfPlayed(sSoundBuffer *p_stBuffer);
void fn_vSetPos(sSoundBuffer *p_stBuffer, unsigned int uiPos);
unsigned int fn_uiGetPos(sSoundBuffer *p_stBuffer);
/* 0 to 1; the middle is 0.5 */
void fn_vSetVolume(sSoundBuffer *p_stBuffer, float f_Volume);
void fn_vSetPan(sSoundBuffer *p_stBuffer, float f_Pan);
void fn_vSetFrequency(sSoundBuffer *p_stBuffer, float f_Frequency);

bool fn_bInitSoundSystem(unsigned int uiFrequency);
void fn_vDesInitSoundSystem(void);
void fn_vUpdateSoundSystem(void);
void fn_vInitSoundThread(void);
void fn_vStopSoundThread(void);
}

#endif
