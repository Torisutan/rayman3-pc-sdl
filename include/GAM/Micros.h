#ifndef __GAM_MICROS_H__
#define __GAM_MICROS_H__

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
int fn_bObjectPositionNull(int s32_Unused0, int s32_Unused1, struct _stVector* pst_Vector);
int fn_bObjectTypeAmbianceInfo(int s32_ObjectId, int s32_Unused, char* pch_Buffer, int s32_Size);
int fn_bObjectTypeAnimationInfo(int s32_ObjectId, int s32_Unused, char* pch_String, int s32_Size);
long fn_bObjectTypeAnimationLink(long objet, long micro);
int fn_bObjectTypeAnimationLinkBis(int s32_Unused, int s32_ObjectId, int s32_MicroId);
int fn_bObjectTypeAnimationPosition(int s32_ObjectId, int s32_ChannelId, struct _stVector* pst_Vector);
int fn_bObjectTypeAnimationRollOff(int s32_ObjectId, int s32_Unused, struct _RollOffParam* pst_RollOff);
int fn_bObjectTypeAnimationVelocity(int s32_ObjectId, int s32_ChannelId, struct _stVector* pst_Vector);
int fn_bObjectTypeMusicInfo(int s32_ObjectId, int s32_Unused, char* pch_String, int s32_Size);
int fn_bObjectTypeVoiceInfo(int s32_ObjectId, int s32_Unused, char* pch_String, int s32_Size);
int fn_bRetObjectLinkBisNull(int s32_ObjectId, int s32_MicroId, int s32_InfoId);
long fn_bRetObjectLinkNull(long s32_ObjectId, long s32_MicroId);
int fn_bRetObjectRollOffNull(int s32_Unused0, int s32_Unused1, struct _RollOffParam* pst_RollOff);
HIE_tdxHandleToSuperObject fn_hGetSuperObjectActorHandle(int s32_ObjectId);
void fn_s32ObjectTypeAnimationExtraCoef(long s32_ObjectId, union _SND_tduRefEvt u_RefEvt, long* pr_Pitch, long* pr_Pan, long* pr_Vol);
long fn_s32ObjectTypeAnimationSwitch(long s32_ObjectId, long s32_InfoId);
long fn_s32ObjectTypeAnimationVX(long s32_ObjectId);
long fn_s32ObjectTypeAnimationVY(long s32_ObjectId);
long fn_s32ObjectTypeAnimationVZ(long s32_ObjectId);
long fn_s32ObjectTypeAnimationX(long s32_ObjectId);
long fn_s32ObjectTypeAnimationY(long s32_ObjectId);
long fn_s32ObjectTypeAnimationZ(long s32_ObjectId);
long fn_s32RetObjectSwitchNull(long s32_ObjectId, long s32_InfoId);
unsigned char fn_u8RetObjectReverbNull(long s32_ObjectId);
void fn_vRetObjectExtraCoefNull(long s32_Unused, union _SND_tduRefEvt u_Unused, long* pr_Pitch, long* pr_Pan, long* pr_Vol);

#endif
