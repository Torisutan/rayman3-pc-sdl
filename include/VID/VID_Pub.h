#ifndef __VID_VID_PUB_H__
#define __VID_VID_PUB_H__

#include "PLD/pld_call.h"

struct VID_tdstGeneral_ {
    unsigned int ulTrueNumberOfVideos;
    unsigned int ulNumberOfVideos;
    unsigned int ulNumberOfLanguages;
    struct VID_tdstVideoDescription_* p_stVideos;
    struct VID_tdstVideoLanguageDescription_* a_stVideoLanguages;
    struct VID_tdstNextVideoToPlay_ stNextVideoToPlay;
};

struct VID_tdstVideoDescription_ {
    int p_szVideoName;
    char *p_szVideoFileName;
};

struct VID_tdstVideoLanguageDescription_ {
    int szAudioFileNameSuffix;
};

extern struct VID_tdstGeneral_ VID_g_stGeneralVideos;

void VID_fn_vNextVideoToPlay(char* p_szVideoName, unsigned char bCanBeInterrupt, unsigned char bLoop);
void VID_fn_vPlayVideoAfterLevel(void);
void VID_fn_vPlayVideoIfAskedAfterLevel(void);
void VID_fn_vPlayVideoNow(void);
void VID_fn_vSetVideoQuality(unsigned char ucBPP, unsigned char ucVideoQuality);
void VID_fn_vSetVideoSoundVolume(unsigned int ulVideoSoundVolume);

void VID_fn_vFirstInit(void);
void VID_fn_vPlayVideoFileNow(char *p_szFileName, unsigned char bCanBeInterrupt, unsigned char bLoop, unsigned char bStopSound, long lVolume);

extern int VID_g_bIsPlaying;

#endif
