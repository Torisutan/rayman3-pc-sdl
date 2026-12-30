#include "GAM.h"
#include "AI.h"
#include "SND.h"
#include "PLD.h"

unsigned int g_aSoundEventID[eSoundMenu2DNumber] =
{
    6553615, 6553614, 6553616, 6553613, 6553617, 5570560, 5570560, 5570560, 0xFFFFFFFF, 0xFFFFFFFF, 6553610
};
unsigned int g_uiInitialised = 0;
struct _SND_tdstBlockEvent* g_aSoundEvent[eSoundMenu2DNumber] = { 0 };

void fn_vInitSoundInGameMenu2D(unsigned int uiPause)
{
    int i;

    if (g_uiInitialised != 1)
    {
        for (i = 0; i < eSoundMenu2DNumber; i++)
            g_aSoundEvent[i] = SND_fn_pstGetBlockEventFromId(g_aSoundEventID[i]);
        g_uiInitialised = 1;
    }

    if (uiPause == 1)
        SND_fn_vPauseSound();

    fn_vPlaySoundInGameMenu2D(eSoundMenu2DValidate);
    fn_vPlaySoundInGameMenu2D(eSoundMenu2DStartLoop);
}

void fn_vDeinitSoundInGameMenu2D(unsigned int uiResume)
{
    fn_vPlaySoundInGameMenu2D(eSoundMenu2DClose);
    fn_vPlaySoundInGameMenu2D(eSoundMenu2DStopLoop);

    if (uiResume == 1)
        SND_fn_vResumeSound();
}

void fn_vPlaySoundInGameMenu2D(unsigned int uiGameMenuSoundID)
{
    int uiTypeId;
    union _SND_tduRefEvt u_RefEvt;

    if (uiGameMenuSoundID < eSoundMenu2DNumber && g_aSoundEvent[uiGameMenuSoundID])
    {
        switch (uiGameMenuSoundID)
        {
        case eSoundMenu2DTestVoice:
            uiTypeId = g_lSoundObjectTypeVoice;
            break;
        case eSoundMenu2DTestMusic:
            uiTypeId = g_lSoundObjectTypeMusic;
            break;
        case eSoundMenu2DTestSound:
            uiTypeId = g_lSoundObjectTypeAnim;
            break;
        case eSoundMenu2DStamp:
        case eSoundMenu2DClose:
        case eSoundMenu2DMove:
        case eSoundMenu2DValidate:
        case eSoundMenu2DChangePage:
        default:
            uiTypeId = g_lSoundObjectTypeMenu;
            break;
        }

        u_RefEvt.pstPtr = (struct _SND_tdstBlockEvent*)g_aSoundEvent[uiGameMenuSoundID];
        SND_fn_s32SendRequestSound(-1, -1, uiTypeId, u_RefEvt, 0, 0);
    }
}

void fn_vUpdateVolumeLineGameMenu2D(unsigned int uiLine, unsigned int uiValue, unsigned int uiMax)
{
    unsigned int uiSoundID;
    int uiLineId;
    unsigned int uiVolume;

    switch (uiLine)
    {
        case eVolumeVoice:
            uiLineId = g_lSoundVolumeLineVoices;
            uiSoundID = eSoundMenu2DTestVoice;
            break;
        case eVolumeMusic:
            uiLineId = g_lSoundVolumeLineMusic;
            uiSoundID = eSoundMenu2DTestMusic;
            break;
        case eVolumeSound:
        default:
            uiLineId = g_lSoundVolumeLineSound;
            uiSoundID = eSoundMenu2DTestSound;
            break;
    }

    uiVolume = (uiValue == uiMax) ? 127 : ((uiValue * 127) / uiMax);
    SND_fn_vSetVolumeLineSound(uiLineId, uiVolume);
    if (uiLine == eVolumeSound)
    {
        SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineAmbiance, uiVolume);
        SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineMenu, uiVolume);
    }

    fn_vPlaySoundInGameMenu2D(uiSoundID);
}

void fn_vSetStereoGameMenu2D(unsigned int uiSet)
{
    if (uiSet == 1) {
        uiSet = 1;
    } else {
        uiSet = 0;
    }
    SND_fn_vSetStereoSound(uiSet);
}
