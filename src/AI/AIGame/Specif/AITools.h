#ifndef __AI_AIGAME_SPECIF_AITOOLS_H__
#define __AI_AIGAME_SPECIF_AITOOLS_H__
#include "HDL.h"
#include "MTH/MTH_Real.h"

struct DNM_stReport;
struct GEO_tdstColor_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct WP_tdstWayPoint_;
struct tdstGetSetParam_;

struct DNM_stReport* fn_pstGetDNMReport(struct HIE_tdstSuperObject_* p_SuperObjPerso);
char* fn_szGetStringFromTextOrStringParam(struct tdstGetSetParam_* p_stValue);
unsigned char fn_ucAreThereFloatIfYesConvertThem(struct tdstGetSetParam_* p_stParam1, struct tdstGetSetParam_* p_stParam2);
unsigned char fn_ucInternalTurn(struct HIE_tdstSuperObject_* p_SuperObjPerso, MTH_tdxReal xAngle);
unsigned char fn_ucIsThereFloatIfYesConvertItToInteger(struct tdstGetSetParam_* p_stParam);
void fn_vConvertColorToParam(struct GEO_tdstColor_* p_stColor, struct tdstGetSetParam_* p_stParam);
void fn_vConvertParamToColor(struct tdstGetSetParam_* p_stParam, struct GEO_tdstColor_* p_stColor);
void fn_vGetCenterOfBoundingVolume(HIE_tdxHandleToSuperObject hPerso, struct MTH3D_tdstVector_* p_stVertex);
MTH_tdxReal fn_xComputeBestEcartDirectionAngle(MTH_tdxReal xAngleFollowed, MTH_tdxReal xAngleToFollow);
MTH_tdxReal fn_xComputeDirectionAngle(struct MTH3D_tdstVector_* p_stVector);
MTH_tdxReal fn_xDistanceBetweenPersoAndWP(struct HIE_tdstSuperObject_* p_SuperObjPerso, WP_tdhWayPoint hWP);
MTH_tdxReal fn_xExtendedDistanceBetweenPerso(struct HIE_tdstSuperObject_* param0, struct HIE_tdstSuperObject_* p_SuperObjPerso2, unsigned char ucFlags);
MTH_tdxReal fn_xRealModuloAround(MTH_tdxReal xFrom, MTH_tdxReal xModulus, MTH_tdxReal xValue);

#endif
