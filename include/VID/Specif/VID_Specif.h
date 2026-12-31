#ifndef __VID_SPECIF_VID_SPECIF_H__
#define __VID_SPECIF_VID_SPECIF_H__

/* where the video is on the screen */
struct VID_tdstRect_
{
    unsigned long ulLeft;
    unsigned long ulTop;
    unsigned long ulRight;
    unsigned long ulBottom;
};

void VIDSPE_fn_vPlayVideoNow(char* p_szDirectFileName, unsigned char bStopSound, long lVolume);
void VIDSPE_fn_vSetVideoSoundVolume(unsigned long ulVideoSoundVolume);

void VID_fn_vReleaseVideoTexture(void);
void VID_fn_vRestoreVideoTexture(void);

#endif
