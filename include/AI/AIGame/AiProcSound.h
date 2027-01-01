#ifndef __AI_AIGAME_AIPROCSOUND_H__
#define __AI_AIGAME_AIPROCSOUND_H__

#include "SND/sndids.h"
#include "MTH/MTH_Real.h"
#include "GAM/GameMenu2D/SoundMenu2D.h"
#include "SND/sndmarker.h"
#include "SND/sound3D.h"

struct HIE_tdstSuperObject_;
union _SND_tduRefEvt;
struct tdstNodeInterpret_;

extern int g_lSoundObjectTypeVoice;
extern int g_lSoundObjectTypeAmbiance;
extern int g_lSoundObjectTypeMenu;

struct stMusicMarkerSlot* SND_fn_p_stGetMusicMarkerSlots(void);
int __stdcall SND_fn_bGetLastTheme(union _SND_tduRefEvt* p_RefEvt);
int __stdcall SND_fn_bRemoveSemaphoreSound(int s32_SemaphoreId);
int __stdcall SND_fn_s32AddSemaphoreSound(int s32_SemaphoreId, int s32_SemaphoreSize);
int __stdcall SND_fn_s32SendRequestJingle(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, int s32_TypeId, union _SND_tduRefEvt u_RefEvt, int s32_Prio, void (*pfn_Proc)(int), int s32_VolumeLine);
int __stdcall SND_fn_s32SendRequestSemaphoreSound(int s32_SemaphoreId, SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, int s32_TypeId, union _SND_tduRefEvt u_RefEvt, int s32_Prio, void (*pfn_Proc)(int));
void SND_fn_vPauseAllObjectTypeSound(int s32_TypeId);
void SND_fn_vResumeAllObjectTypeSound(int s32_TypeId);
void __stdcall SND_fn_vSaveLastTheme(void);
void SND_fn_vSetMusicFadeOut(MTH_tdxReal xFadeOut);
struct tdstNodeInterpret_* fn_p_stLipsChannelControl(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stMusicMarkerSlotControlProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSaveCurrentSoundRequest(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetDopplerEffect(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetInStereoMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetPrevMusicFadeOut(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetRollOffDistances(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedureChangeVolume(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedureChangeVolumeId(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedurePS2ChangeReverb(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedurePS2SetReverbOn(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedurePause(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedureResume(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedureSendRequest(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedureSetVolume(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedureStopRequest(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);

#endif
