#ifndef __AI_AIGAME_CAM_VIS_H__
#define __AI_AIGAME_CAM_VIS_H__

#include <math.h>

#include "GAM/Actions/cineinfo.h"

struct CAM_tdstUpdateCamera_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstCineinfo_;

#define MTH_CROSS_COMPONENT_TO(_destination, _leftA, _rightB, _leftC, _rightD) \
    do {                                                                        \
        float _mthLeftA;                                                        \
        float _mthRightB;                                                       \
        float _mthLeftC;                                                        \
        float _mthRightD;                                                       \
        float _mthResult;                                                       \
        _mthRightB = (_rightB);                                                 \
        _mthLeftA = (_leftA);                                                   \
        _mthRightD = (_rightD);                                                 \
        _mthLeftC = (_leftC);                                                   \
        MTH_CROSS_TO(_mthResult, _mthLeftA, _mthRightB, _mthLeftC, _mthRightD); \
        (_destination) = _mthResult;                                            \
    } while (0)
#define MTH_CROSS_TO(_result, _a, _b, _c, _d) \
    _result = _a * _b - _c * _d;

extern signed char cCanTestStatic;
extern struct tdstInternalStructurCineinfo_ gst_Ideal;
typedef struct tdst_PosPound_ {
    struct MTH3D_tdstVector_ stDir;
    MTH_tdxReal xPound;
} tdst_PosPound;

extern tdst_PosPound gast_VectorArrayCpt[256];
extern unsigned short guw_NbVectorArrayCpt;

signed char CAM_fn_cCameraCantGoFailure(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stSourcePos, struct MTH3D_tdstVector_* _p_stTargetPos);
signed char CAM_fn_cCameraCantSee(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stSourcePos, struct MTH3D_tdstVector_* _p_stTargetPos);
signed char CAM_fn_cCanResetConstraintMoveVisFailure(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stWanted);
signed char CAM_fn_cFindNewGoodIdealPos(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stComputeVector, signed char _cMode);
signed char CAM_fn_cIsWantedPosIncorrect(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stWantedPos, signed char _cMode);
signed char CAM_fn_cSendMultiSegment(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stSourcePos, struct MTH3D_tdstVector_* _p_stTargetPos, MTH_tdxReal _xRadiusCamera, MTH_tdxReal _xRadiusTarget, long _lNbRay, MS_tdxHandleToCineinfo _hCineinfo);
signed char CAM_fn_cSendSegment(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stSource, struct MTH3D_tdstVector_* _p_stDest, MS_tdxHandleToCineinfo _hCineinfo);
signed char CAM_fn_cSendSegmentInDynamicWorld(struct MTH3D_tdstVector_* _p_stSource, struct MTH3D_tdstVector_* _p_stDest, HIE_tdxHandleToSuperObject _hSector, HIE_tdxHandleToSuperObject _hCamera, MS_tdxHandleToCineinfo _hCineinfo);
void CAM_fn_vCheckForABetterPos(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vComputeCineinfoCurrentForAPosition(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stPosition);
void CAM_fn_vComputeCineinfoWorkForAPosition(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stPosition);
void CAM_fn_vComputeFailureVisibility(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vFillVectorArray(struct CAM_tdstUpdateCamera_* _p_stStruct, signed char _cMode);
void CAM_fn_vForceFailureVisibility(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vMakeAsNewIdealPosition(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stPosition);
void CAM_fn_vTestBadDistance(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vTestBadVisibility(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vTestOppositeCollision(struct CAM_tdstUpdateCamera_* _p_stStruct);
signed char CAM_fnc_IsDirectionCorrect(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _pst_Dir, float _x_Pound, float _x_PoundRef, signed char _c_Mode);
int CAM_fni_ComparePositions(const void * _pv_Elem1, const void * _pv_Elem2);
float CAM_fnx_ComputePosPound(struct CAM_tdstUpdateCamera_* _pst_Struct, struct MTH3D_tdstVector_* _pst_Dir);

static __inline MTH_tdxReal MTH_xSqrt(MTH_tdxReal _xValue)
{
    MTH_tdxReal xResult;
    xResult = (float)sqrt((double)(_xValue));
    return xResult;
}

static __inline MTH_tdxReal MTH3D_xSqrVector(struct MTH3D_tdstVector_* _p_stV)
{
    MTH_tdxReal xZ, xY, xX, xResult;
    xZ = _p_stV->xZ; xY = _p_stV->xY; xX = _p_stV->xX;
    xResult = xX * xX + xY * xY + xZ * xZ;
    return xResult;
}

#endif
