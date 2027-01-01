#ifndef __VID_SPECIF_VID_SPECIF_H__
#define __VID_SPECIF_VID_SPECIF_H__

/* where the video is on the screen */
struct VID_tdstRect_
{
    unsigned int ulLeft;
    unsigned int ulTop;
    unsigned int ulRight;
    unsigned int ulBottom;
};

void VIDSPE_fn_vPlayVideoNow(char* p_szDirectFileName, unsigned char bStopSound, int lVolume);
void VIDSPE_fn_vSetVideoSoundVolume(unsigned int ulVideoSoundVolume);

void VID_fn_vReleaseVideoTexture(void);
void VID_fn_vRestoreVideoTexture(void);

#endif
