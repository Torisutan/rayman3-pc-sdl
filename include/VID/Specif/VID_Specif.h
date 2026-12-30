#ifndef __VID_SPECIF_VID_SPECIF_H__
#define __VID_SPECIF_VID_SPECIF_H__

struct tdstVideoQuality_
{
	unsigned char ucBPP;
	unsigned char ucDisplayBPP;
	unsigned char ucWantedQuality;
	unsigned char ucRealQuality;
	unsigned char bAutoAdjustQuality;
	long lSurfaceType;
	unsigned long ulCopyFlags;
	unsigned long ulNbFramesToDo;
	unsigned long ulNbFramesLate;
};

void VIDSPE_fn_vPlayVideoNow(char* p_szDirectFileName, unsigned char bStopSound, long lVolume);
void VIDSPE_fn_vSetVideoQuality(unsigned char ucBPP, unsigned char ucVideoQuality);
void VIDSPE_fn_vSetVideoSoundVolume(unsigned long ulVideoSoundVolume);

void VIDSPE_fn_vInitSound(void);
void VIDSPE_fn_vFirstInit(void);
void VID_fn_vReleaseVideoTexture(void);
void VID_fn_vRestoreVideoTexture(void);

#endif
