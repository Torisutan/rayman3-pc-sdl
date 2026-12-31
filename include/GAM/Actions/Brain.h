#ifndef __GAM_ACTIONS_BRAIN_H__
#define __GAM_ACTIONS_BRAIN_H__

#include "HDL.h"

#include "SCT/Sector.h"

struct tdstEngineObject_;

void fn_vBrainAlloc(struct tdstEngineObject_* p_stObject);
void fn_vBrainCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vBrainDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vBrainFree(struct tdstEngineObject_* p_stObject);
void fn_vBrainInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
unsigned int fn_ulBrainSizeOf(void);

#define AI_M_stGetMindOfSuperObj(hSupObj) ((struct AI_tdstMind_ *)fn_p_stBrainGetMind(M_GetMSHandle((hSupObj), Brain)))
#define M_pstGetMindOfBrain(h_Brain) fn_p_stBrainGetMind(h_Brain)
#define M_vSetLastCollidedGoThroughMaterialOfBrain(h_Brain, hGameMaterial) fn_vBrainSetLastCollidedGoThroughMaterial((h_Brain),(hGameMaterial))
#define M_vSetWarnMechanicsFlagOfBrain(h_Brain, bFlag) fn_vBrainSetWarnMechanicsFlag((h_Brain),(bFlag))
#define fn_bBrainWaterCollideSO(hSupObj)	fn_bBrainGetWarnMechanicsFlag(M_GetMSHandle(hSupObj,Brain))

static __inline ACP_tdxBool fn_bBrainGetWarnMechanicsFlag(MS_tdxHandleToBrain h_Brain)
{
	return(h_Brain->bWarnMechanicsFlag);
}

static __inline struct AI_tdstMind_ *fn_p_stBrainGetMind(MS_tdxHandleToBrain h_Brain)
	{ return(h_Brain->p_stMind); }

static __inline
void fn_vBrainSetLastCollidedGoThroughMaterial(MS_tdxHandleToBrain h_Brain, GMT_tdxHandleToGameMaterial _hGameMaterial)
{
	h_Brain->hLastCollidedGoThroughMaterial = _hGameMaterial;
}

static __inline
void fn_vBrainSetWarnMechanicsFlag(MS_tdxHandleToBrain h_Brain, ACP_tdxBool _bFlag)
{
	h_Brain->bWarnMechanicsFlag = _bFlag;
}

#endif
