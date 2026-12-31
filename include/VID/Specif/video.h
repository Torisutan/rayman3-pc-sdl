#ifndef __VID_SPECIF_VIDEO_H__
#define __VID_SPECIF_VIDEO_H__

#include "acp_base.h"

/* one video at a time: its pictures come one by one, its sound plays by itself */
struct VID_tdstVideo_
{
    unsigned long ulWidth;
    unsigned long ulHeight;
    unsigned long ulNbPictures;
    unsigned long ulPicture;            /* the one that VID_fn_vCopyPicture gives, from 1 */
};

/* iSoundTrack is the number of a track in the file; without such a one the first is played.
   lVolume is Bink's: 0 to 0x8000. NULL: there is no such file, or it cannot be read */
struct VID_tdstVideo_ *VID_fn_p_stOpenVideo(const char *szFileName, int iSoundTrack, long lVolume);
void VID_fn_vCloseVideo(void);
/* from the beginning */
void VID_fn_vStartVideo(void);
/* how many pictures are due after the current one: with more than 1 the first ones are late */
int VID_fn_iGetNbPicturesDue(void);
void VID_fn_vRest(unsigned long ulTime);
ACP_tdxBool VID_fn_bNextPicture(void);
/* in 32 bits (blue first) or 16 (5, 6, 5) */
void VID_fn_vCopyPicture(void *p_vDest, long lPitch, long lNbBits);
void VID_fn_vPauseVideo(ACP_tdxBool bPause);

#endif
