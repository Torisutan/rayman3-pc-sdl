#ifndef __GAM_ACTIONS_MSSOUND_H__
#define __GAM_ACTIONS_MSSOUND_H__

#include "HDL.h"

#include "GAM/InitEnum.h"
#include "SND/sndtype.h"

struct HIE_tdstSuperObject_;
struct tdstEngineObject_;

struct tdstMSSound_ {
    struct _RollOffParam stRollOff;
    HIE_tdxHandleToSuperObject hMechaCharacter;
};

HIE_tdxHandleToSuperObject fn_hMSSoundGetMechaCharacter(MS_tdxHandleToMSSound h_MSSound);
void fn_vMSSoundAlloc(struct tdstEngineObject_* p_stObject);
void fn_vMSSoundCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vMSSoundDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vMSSoundFree(struct tdstEngineObject_* p_stObject);
void fn_vMSSoundInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vMSSoundSetBackGroundDistance(MS_tdxHandleToMSSound h_MSSound, int _xBackGroundDistance);
void fn_vMSSoundSetMechaCharacter(MS_tdxHandleToMSSound h_MSSound, HIE_tdxHandleToSuperObject _hMechaCharacter);
void fn_vMSSoundSetSaturationDistance(MS_tdxHandleToMSSound h_MSSound, int _xSaturationDistance);
int fn_xMSSoundGetBackGroundDistance(MS_tdxHandleToMSSound h_MSSound);
int fn_xMSSoundGetSaturationDistance(MS_tdxHandleToMSSound h_MSSound);
unsigned int fn_ulMSSoundSizeOf(void);


void fn_vMSSoundSavedValueSAI(MS_tdxHandleToMSSound h_MSSound);

#endif
