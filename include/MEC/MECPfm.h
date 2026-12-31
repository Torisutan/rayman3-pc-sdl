#ifndef __MEC_MECPFM_H__
#define __MEC_MECPFM_H__

#include "HDL.h"
#include "MTH/MTH_Real.h"
#include "acp_base.h"

struct DNM_stDynamics;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;

void MEC_fn_vDynamicComputeAbsoluteMatrix(struct DNM_stDynamics* p_stDynamic, HIE_tdxHandleToSuperObject hSupObj, POS_tdxHandleToPosition hPreviousMatrix, POS_tdxHandleToPosition hInvPreviousMatrix, POS_tdxHandleToPosition hCurrentMatrix);
void MEC_fn_vForcePlatformLink(struct DNM_stDynamics* p_stDynamic, HIE_tdxHandleToSuperObject hSupObj, HIE_tdxHandleToSuperObject hFatherSupObj);
void MEC_fn_vFreePlatformLink(struct DNM_stDynamics* p_stDynamic, HIE_tdxHandleToSuperObject hSupObj);
void MEC_fn_vInertiaCoeff(struct DNM_stDynamics* p_stDynamic, MTH_tdxReal xDT, MTH_tdxReal xInertiaX, MTH_tdxReal xInertiaY, MTH_tdxReal xInertiaZ, POS_tdxHandleToPosition hMatrix, POS_tdxHandleToPosition hInvMatrix);
void MEC_fn_vSetPlatformLink(struct DNM_stDynamics* p_stDynamic, HIE_tdxHandleToSuperObject hSupObj, HIE_tdxHandleToSuperObject hFatherSupObj);
ACP_tdxBool MEC_fn_vBasePlatformManagement(struct DNM_stDynamics* p_stDynamic, HIE_tdxHandleToSuperObject hSupObj);
void MEC_fn_vUpdatePlatform(struct DNM_stDynamics* p_stDynamic, HIE_tdxHandleToSuperObject hSupObj, POS_tdxHandleToPosition hPreviousReferenceMatrix, POS_tdxHandleToPosition hInvPreviousReferenceMatrix);

void __cdecl MEC_fn_vCutPlatformLink(struct DNM_stDynamics *p_stDynamic, HIE_tdxHandleToSuperObject hSupObj);

#endif
