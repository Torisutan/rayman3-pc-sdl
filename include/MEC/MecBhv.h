#ifndef __MEC_MECBHV_H__
#define __MEC_MECBHV_H__

#include "HDL.h"
#include "MTH/MTH_Real.h"
#include <math.h>
#include "acp_base.h"

struct DNM_stDynamics;
struct DNM_stMecObstacle;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;

#define MTH_EPSILON_TO(_result)                 \
    do {                                        \
        unsigned long _mthBits;                 \
        _result = 0.00100000005f;          \
    } while (0)
#define DNM_M_vSetEndFlags(_pulFlags, _ulValue) \
    { \
        unsigned int _ulFlags = (_ulValue); \
        *(_pulFlags) = _ulFlags; \
        *(_pulFlags) = _ulFlags; \
    }
#define MTH3D_M_bIsNullVectorWithEps(_p, _value, _eps, _bResult) \
    { \
        int _bTest; \
        MTH_tdxReal _xAbs; \
        (_bResult) = 0; \
        _value = (_p)->xX; \
        MTH_EPSILON_TO(_eps); \
        _bTest = 1; \
        _xAbs = MTH_xAbs(_value); \
        if (!(_xAbs < _eps)) { _bTest = 0; } \
        if (_bTest != 0) \
        { \
            _bTest = 1; \
            MTH_EPSILON_TO(_eps); \
            _xAbs = (_p)->xY; \
            _xAbs = MTH_xAbs(_xAbs); \
            if (!(_xAbs < _eps)) { _bTest = 0; } \
        } \
        _bTest = (_bTest != 0); \
        if (_bTest != 0) \
        { \
            _bTest = 1; \
            MTH_EPSILON_TO(_eps); \
            _xAbs = (_p)->xZ; \
            _xAbs = MTH_xAbs(_xAbs); \
            if (!(_xAbs < _eps)) { _bTest = 0; } \
            (_bResult) = (unsigned char)_bTest; \
        } \
    }

extern ACP_tdxBool g_bHighSpeed;
extern int g_lCallCounter;

long MEC_fn_lComputeCall(struct DNM_stDynamics *p_stDynamic, HIE_tdxHandleToSuperObject hSupObj, MTH_tdxReal xDT, MTH_tdxReal xCoef);
void MEC_fn_vBaseObstacleManagement(struct DNM_stDynamics* p_stDynamic, HIE_tdxHandleToSuperObject hSupObj, MTH_tdxReal xDT);
void MEC_fn_vClimbObstacleManagement(struct DNM_stDynamics* p_stDynamic, HIE_tdxHandleToSuperObject hSupObj, MTH_tdxReal xDT);
void MEC_fn_vCollideBaseMechanic(struct DNM_stDynamics *p_stDynamic, HIE_tdxHandleToSuperObject hSupObj, long lObstacle, struct DNM_stMecObstacle *a_stObstacle, MTH_tdxReal xDT);
void MEC_fn_vGiObstacleManagement(struct DNM_stDynamics* p_stDynamic, HIE_tdxHandleToSuperObject hSupObj, MTH_tdxReal xDT);
void MEC_fn_vGroundGuess(struct DNM_stDynamics* p_stDynamic, MTH_tdxReal xDT);
void MEC_fn_vGroundObstacleManagement(struct DNM_stDynamics* p_stDynamic, HIE_tdxHandleToSuperObject hSupObj, MTH_tdxReal xDT);
void MEC_fn_vOrient(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stNormal);
void MEC_fn_vWallObstacleManagement(struct MTH3D_tdstVector_* pstResultMove, struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* pstMove, struct MTH3D_tdstVector_* pstGroundNormal, struct MTH3D_tdstVector_* pstWallNormal, MTH_tdxReal xDT, ACP_tdxBool bAngleLimit);

static __inline MTH_tdxReal MEC_M_xCrossComponent(MTH_tdxReal _xA, MTH_tdxReal _xB, MTH_tdxReal _xC, MTH_tdxReal _xD)
{
    MTH_tdxReal _xResult;
    _xResult = _xA * _xB - _xC * _xD;
    return _xResult;
}

#endif
