#ifndef __AI_AIGAME_AICOMMONTOOLS_H__
#define __AI_AIGAME_AICOMMONTOOLS_H__
#include "HDL.h"
#include "MTH/MTH_Real.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;

/* ulMode of the ray casts */
#define AI_C_ulRayCastSectors 0
#define AI_C_ulRayCastActors  1
#define AI_C_ulRayCastAll     2

void fn_CollisionRayCast(HIE_tdxHandleToSuperObject hSender, struct MTH3D_tdstVector_* p_vPoint, struct MTH3D_tdstVector_* p_vDirection, unsigned long ulMode);
void fn_GetPersoBanking(struct MTH3D_tdstVector_* p_stDest, HIE_tdxHandleToSuperObject hSuperObjPerso);
void fn_GetPersoHorizon(struct MTH3D_tdstVector_* p_stDest, HIE_tdxHandleToSuperObject hSuperObjPerso);
void fn_GetPersoNegativeSighting(struct MTH3D_tdstVector_* p_stDest, HIE_tdxHandleToSuperObject hSuperObjPerso);
void fn_GetPersoSighting(struct MTH3D_tdstVector_* p_stDest, HIE_tdxHandleToSuperObject hSuperObjPerso);
void fn_RotateVectorByAngle(struct MTH3D_tdstVector_* vector1, MTH_tdxReal xAngle, struct MTH3D_tdstVector_* vector2);
int fn_bCollideWithGround(HIE_tdxHandleToSuperObject hPerso);
int fn_bIsValidObject(struct HIE_tdstSuperObject_* pPerso);
MTH_tdxReal fn_xAngleVectorVertical(struct MTH3D_tdstVector_* stVectorU, struct MTH3D_tdstVector_* stVectorV);
MTH_tdxReal fn_xAngleVectorXOY(struct MTH3D_tdstVector_* stVectorU, struct MTH3D_tdstVector_* stVectorV);

#endif
