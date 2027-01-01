#ifndef __GAM_GAMEMENU2D_SOUNDMENU2D_H__
#define __GAM_GAMEMENU2D_SOUNDMENU2D_H__

#include "SND/sndids.h"
#include "SND/sndtype.h"

enum {
    eSoundMenu2DStamp = 0,
    eSoundMenu2DClose = 1,
    eSoundMenu2DMove = 2,
    eSoundMenu2DValidate = 3,
    eSoundMenu2DChangePage = 4,
    eSoundMenu2DTestVoice = 5,
    eSoundMenu2DTestMusic = 6,
    eSoundMenu2DTestSound = 7,
    eSoundMenu2DStartLoop = 8,
    eSoundMenu2DStopLoop = 9,
    eSoundMenu2DForbidden = 10,
    eSoundMenu2DNumber
};

/* the lines of the audio page */
enum {
    eVolumeMusic = 0,
    eVolumeSound = 1,
    eVolumeVoice = 2,
};

extern struct _SND_tdstBlockEvent* g_aSoundEvent[eSoundMenu2DNumber];

int __stdcall SND_fn_s32SendRequestSound(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, int s32_TypeId,
                               union _SND_tduRefEvt u_RefEvt, void* pData, void* pData2);
void fn_vDeinitSoundInGameMenu2D(unsigned int uiResume);
void fn_vPlaySoundInGameMenu2D(unsigned int uiGameMenuSoundID);
void fn_vSetStereoGameMenu2D(unsigned int uiSet);
void fn_vUpdateVolumeLineGameMenu2D(unsigned int uiLine, unsigned int uiValue, unsigned int uiMax);

#endif
