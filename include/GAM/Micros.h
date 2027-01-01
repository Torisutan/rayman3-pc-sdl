#ifndef __GAM_MICROS_H__
#define __GAM_MICROS_H__

#include "SND/sndids.h"
#include "HDL.h"
#include "GAM/GameMenu2D/SoundMenu2D.h"

struct HIE_tdstSuperObject_;
struct SECT_tdstListOfSOSectorsInSoundInteraction_;
struct _RollOffParam;
struct _stVector;

struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstSoundInteractionOpt {
    SECT_tdxHandleOfElementLstSoundInteraction hFirstElementSLk;
    SECT_tdxHandleOfElementLstSoundInteraction hLastElementSLk;
    int lNumberOfElementsSLk;
};

extern int g_lSoundObjectTypeMusic;
extern int g_lSoundVolumeLineAmbiance;
extern int g_lSoundVolumeLineMenu;
extern int g_lSoundVolumeLineMusic;
extern int g_lSoundVolumeLineSound;
extern int g_lSoundVolumeLineVoices;
extern struct _SND_tdstBlockEvent *ga_pstBlockEventSlotMemory[10];

int GAM_fn_bInitSoundTypes(void);
void GAM_fn_vSaveBlockEventSlotMemory(struct _SND_tdstBlockEvent* pst_BlockEvent, int s32_Index);
struct _SND_tdstBlockEvent* GAM_p_stGetBlockEventSlotMemory(int s32_Index);
int __stdcall SND_fn_s32AddVolumeLineSound(void);
int fn_bObjectPositionNull(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, struct _stVector* pst_Vector);
int fn_bObjectTypeAmbianceInfo(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, char* pch_Buffer, int s32_Size);
int fn_bObjectTypeAnimationInfo(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, char* pch_String, int s32_Size);
long fn_bObjectTypeAnimationLink(SND_tdxObjectId objet, long micro);
int fn_bObjectTypeAnimationLinkBis(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, int s32_MicroId);
int fn_bObjectTypeAnimationPosition(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, struct _stVector* pst_Vector);
int fn_bObjectTypeAnimationRollOff(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, struct _RollOffParam* pst_RollOff);
int fn_bObjectTypeAnimationVelocity(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, struct _stVector* pst_Vector);
int fn_bObjectTypeMusicInfo(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, char* pch_String, int s32_Size);
int fn_bObjectTypeVoiceInfo(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, char* pch_String, int s32_Size);
int fn_bRetObjectLinkBisNull(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, int s32_MicroId);
long fn_bRetObjectLinkNull(SND_tdxObjectId s32_ObjectId, long s32_MicroId);
int fn_bRetObjectRollOffNull(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, struct _RollOffParam* pst_RollOff);
HIE_tdxHandleToSuperObject fn_hGetSuperObjectActorHandle(SND_tdxObjectId s32_ObjectId);
void fn_s32ObjectTypeAnimationExtraCoef(SND_tdxObjectId s32_ObjectId, union _SND_tduRefEvt u_RefEvt, long* pr_Pitch, long* pr_Pan, long* pr_Vol);
long fn_s32ObjectTypeAnimationSwitch(SND_tdxObjectId s32_ObjectId, long s32_InfoId);
long fn_s32ObjectTypeAnimationVX(SND_tdxObjectId s32_ObjectId);
long fn_s32ObjectTypeAnimationVY(SND_tdxObjectId s32_ObjectId);
long fn_s32ObjectTypeAnimationVZ(SND_tdxObjectId s32_ObjectId);
long fn_s32ObjectTypeAnimationX(SND_tdxObjectId s32_ObjectId);
long fn_s32ObjectTypeAnimationY(SND_tdxObjectId s32_ObjectId);
long fn_s32ObjectTypeAnimationZ(SND_tdxObjectId s32_ObjectId);
long fn_s32RetObjectSwitchNull(SND_tdxObjectId s32_ObjectId, long s32_InfoId);
unsigned char fn_u8RetObjectReverbNull(SND_tdxObjectId s32_ObjectId);
void fn_vRetObjectExtraCoefNull(SND_tdxObjectId s32_ObjectId, union _SND_tduRefEvt u_Unused, long* pr_Pitch, long* pr_Pan, long* pr_Vol);

#endif
