#ifndef __GAM_ACTIONS_DYNAM_H__
#define __GAM_ACTIONS_DYNAM_H__

#include "HDL.h"

#include "GAM/InitEnum.h"
#include "acp_base.h"

struct DNM_stDynamics;
struct DNM_stParsingDatas;
struct HIE_tdstSuperObject_;
struct tdstEngineObject_;

enum eDynamicSize_ {
    eDynamicSizeBase = 0,
    eDynamicSizeAdvanced = 1,
    eDynamicSizeComplex = 2,
};

struct tdstDynam_ {
    struct DNM_stDynamics* p_stDynamics;
    struct DNM_stParsingDatas* p_stParsingDatas;
    int eUsedMechanics;
};

extern signed char g_cInitializingTransitionSPO;

struct DNM_stDynamics* fn_p_stDynamGetDynamics(MS_tdxHandleToDynam h_Dynam);
struct DNM_stDynamics* fn_p_stDynamGetDynamicsSO(HIE_tdxHandleToSuperObject hSupObj);
struct DNM_stParsingDatas* fn_p_stDynamGetParsingDatas(MS_tdxHandleToDynam h_Dynam);
void fn_vDynamAlloc(struct tdstEngineObject_* p_stObject);
void fn_vDynamCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vDynamDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vDynamFree(struct tdstEngineObject_* p_stObject);
void fn_vDynamInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vDynamSetUsedMechanics(MS_tdxHandleToDynam h_Dynam, int eUsedMechanics);
void fn_v_DynamicAlloc(MS_tdxHandleToDynam h_Dynam, enum eDynamicSize_ eSize, ACP_tdxBool bCollision, ACP_tdxBool bAlways);
void fn_v_DynamicFree(MS_tdxHandleToDynam h_Dynam);
unsigned int fn_ulDynamSizeOf(void);

void fn_vDynamSetDynamics(MS_tdxHandleToDynam h_Dynam, struct DNM_stDynamics* p_stDynam);


void fn_vDynamSetParsingDatas(MS_tdxHandleToDynam h_Dynam, struct DNM_stParsingDatas* p_stParsingDatas);

#endif
