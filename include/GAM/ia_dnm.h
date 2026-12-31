#ifndef __GAM_IA_DNM_H__
#define __GAM_IA_DNM_H__
#include "HDL.h"
#include "MTH/MTH_Real.h"

struct DNM_stDynamics;
struct DNM_stParsingDatas;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;

extern struct DNM_stDynamics* (*g_a_pfnDynamicFunction[2])(struct DNM_stDynamics*, struct HIE_tdstSuperObject_*, struct DNM_stParsingDatas*, void*, float);

void fn_vGetScrollSpeedMatCollided(struct HIE_tdstSuperObject_* p_stSuperObj, struct MTH3D_tdstVector_* p_stVector, unsigned int ulObstacleType, int ulMTIndex);
void GAM_vClearCop0Register24Sync(void);
void InitArrayOfDynamicFunction(struct DNM_stDynamics* (**p_fnDynamicFunction)(struct DNM_stDynamics*, struct HIE_tdstSuperObject_*, struct DNM_stParsingDatas*, void*, float));
void *fn_h_GetCurrentDNMIdCard(struct HIE_tdstSuperObject_* p_SuperObjPerso);
void fn_vMakeCharacterReact(struct HIE_tdstSuperObject_* p_stSuperObj);
void fn_vMakeCharacterThink(struct HIE_tdstSuperObject_* p_stSuperObj);
void fn_vTransferSpeedInformationPLA_DNM(struct HIE_tdstSuperObject_* p_SuperObjPerso, MTH_tdxReal xLastFrame);
HIE_tdxHandleToSuperObject fn_hSuperObjectGetLastCollidedCharacter(HIE_tdxHandleToSuperObject hCharacter);
void fn_vSuperObjectSetLastCollidedCharacter(HIE_tdxHandleToSuperObject hCharacter, HIE_tdxHandleToSuperObject _h_LastCollidedCharacter);

#endif
