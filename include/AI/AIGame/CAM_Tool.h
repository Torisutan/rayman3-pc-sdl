#ifndef __AI_AIGAME_CAM_TOOL_H__
#define __AI_AIGAME_CAM_TOOL_H__
struct tdstInternalStructurCineinfo_;

#include "HDL.h"
#include "MTH/MTH3d.h"
#include "acp_base.h"

struct CAM_tdstUpdateCamera_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstCineinfo_;


/* _lTypeOfChange */
#define CAM_C_lChangeAll  0     /* the current values and with them the others */
#define CAM_C_lChangeWork 1     /* only the work values: for this picture */

/* _lChangingMode of a value */
#define CAM_C_lModeInit (-1)    /* back to the initial value */
#define CAM_C_lModeAdd  0
#define CAM_C_lModeNone 0       /* of a target or a channel: nothing instead */
#define CAM_C_lModeSet  1

/* _lChangingMode of a flag */
#define CAM_C_lFlagReset 0
#define CAM_C_lFlagSet   1

ACP_tdxBool CAM_fn_bEqualVectorWithEpsilon(struct MTH3D_tdstVector_* _p_stVector1, struct MTH3D_tdstVector_* _p_stVector2, MTH_tdxReal _xEpsilon);
ACP_tdxBool CAM_fn_bPersoIsMoving(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stMove);
ACP_tdxBool CAM_fn_bPersoIsTurning(HIE_tdxHandleToSuperObject _h_SuperObjPerso, MTH_tdxReal * _p_xAngularSpeed);
ACP_tdxBool CAM_fn_bPersoOnFace(HIE_tdxHandleToSuperObject _h_SuperObjPerso, struct MTH3D_tdstVector_* _p_stNormal);
HIE_tdxHandleToSuperObject CAM_fn_hGetFather(HIE_tdxHandleToSuperObject _h_SuperObjPerso);
void CAM_fn_vComputeAnglesBetweenTwoVectors(MS_tdxHandleToInternalCineinfo _hCineinfoWork, struct MTH3D_tdstVector_* _p_stOrgVector, struct MTH3D_tdstVector_* _p_stDestVector, MTH_tdxReal * _p_xHorizontalAngle, MTH_tdxReal * _p_xVerticalAngle, struct MTH3D_tdstVector_* _p_stRefAxisZ);
void CAM_fn_vComputeProjection(struct MTH3D_tdstVector_* _p_sDestVector, struct MTH3D_tdstVector_* _p_sSrcVector, struct MTH3D_tdstVector_* _p_sNormVector);
void CAM_fn_vForceBestPosition(HIE_tdxHandleToSuperObject _hCamera);
void CAM_fn_vForceCameraPos(HIE_tdxHandleToSuperObject _hSuperObjCamera, struct MTH3D_tdstVector_* _p_stPosition);
void CAM_fn_vForceCameraTgt(HIE_tdxHandleToSuperObject _hSuperObjCamera, struct MTH3D_tdstVector_* _p_stPosition, struct MTH3D_tdstVector_* _p_stRefAxisZ);
void CAM_fn_vGetPersoSightAxis(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stAxis, struct MTH3D_tdstVector_* _p_stAxisZ);
void CAM_fn_vInitCameraStructure(HIE_tdxHandleToSuperObject _hSuperObjPerso, struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vSendParametersToParsing(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vSetResetInternalFlag(MS_tdxHandleToCineinfo _hCineInfo, unsigned short* _p_uwCurrentValue, unsigned short* _p_uwVisibilityValue, unsigned short* _p_uwWorkValue, int _lTypeOfChange, int _lChangingMode, unsigned short _uwFlag);
/* double: the angle is not rounded before the caller calculates with it (docs/PLAN.md, "Arithmetic") */
double CAM_fn_xComputeRotation(struct MTH3D_tdstVector_* _p_stDestVector, struct MTH3D_tdstVector_* _p_stSrcVector, struct MTH3D_tdstVector_* _p_stAxisVector);
MTH_tdxReal CAM_fn_xSetAngleInInterval02Pi(MTH_tdxReal _xAngle);
MTH_tdxReal CAM_fn_xSetAngleInIntervalPiPi(MTH_tdxReal _xAngle);
void Cam_fn_vComputeMovingOnRail(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stWantedPosition, struct MTH3D_tdstVector_* _p_stWpPosition, struct MTH3D_tdstVector_* _p_stPreviousWpPosition, MTH_tdxReal _xDistWanted);
MTH_tdxReal Cam_fn_xComputeProjectionRail(struct MTH3D_tdstVector_* _p_stTargetedPersoPos, struct MTH3D_tdstVector_* _p_stWpPosition, struct MTH3D_tdstVector_* _p_stDestWpPosition);

#endif
