#ifndef __AI_AIGAME_CAM_PROC_H__
#define __AI_AIGAME_CAM_PROC_H__

#include "HDL.h"
#include "MTH/MTH_Real.h"
#include "acp_base.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstCineinfo_;
struct tdstNodeInterpret_;

struct tdstNodeInterpret_* CAM_fn_p_stActivate(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stAssociateViewport(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stCameraMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stCameraSetTransparencyFlag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stChangeChannel(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stChangeConstants(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stChangeRealParameter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stChangeSecondTgtPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stChangeTgtPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stChangeVectorParameter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stConstants(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stForceBestPos(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stForceMovingOnRail(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stForceNormalState(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stReset(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stSetDNMFlags(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stSetForce(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stSetIAFlags(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stShowInfo(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stUpdatePosition(HIE_tdxHandleToSuperObject _hSuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* CAM_fn_p_stUpdatePosition2(HIE_tdxHandleToSuperObject _hSuperObjPerso, struct tdstNodeInterpret_* p_stTree);
void CAM_fn_vActivateCamera(MS_tdxHandleToCineinfo _hCineInfo, int _lTypeOfChange, ACP_tdxBool _bActive);
void CAM_fn_vChangeARealParameter(MS_tdxHandleToCineinfo _hCineInfo, MTH_tdxReal * _p_xInitialValue, MTH_tdxReal * _p_xCurrentValue, MTH_tdxReal * _p_xVisibilityValue, MTH_tdxReal * _p_xWorkValue, int _lTypeOfChange, int _lChangingMode, MTH_tdxReal _xValue);
void CAM_fn_vChangeAVectorParameter(MS_tdxHandleToCineinfo _hCineInfo, struct MTH3D_tdstVector_* _p_stInitialValue, struct MTH3D_tdstVector_* _p_stCurrentValue, struct MTH3D_tdstVector_* _p_stVisibilityValue, struct MTH3D_tdstVector_* _p_stWorkValue, long _lTypeOfChange, long _lChangingMode, struct MTH3D_tdstVector_* _p_stValue);

static __inline MTH_tdxReal CAM_xCrossComponent(MTH_tdxReal _xA, MTH_tdxReal _xB, MTH_tdxReal _xC, MTH_tdxReal _xD)
{
    MTH_tdxReal _xResult;
    _xResult = _xA * _xB - _xC * _xD;
    return _xResult;
}

#endif
