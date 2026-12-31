#ifndef __MAT_MATSPSCL_H__
#define __MAT_MATSPSCL_H__
#include "HDL.h"
#include "MTH/MTH_Real.h"

struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

typedef struct { MTH_tdxReal xX; MTH_tdxReal xY; MTH_tdxReal xZ; MTH_tdxReal xW; } MAT_tdstVec4U_;

#define M_MAX(a, b) (((a) > (b)) ? (a) : (b))

void MAT_fn_vGetScale(POS_tdxHandleToPosition _hTransform, struct MTH3D_tdstVector_* _p_stScaleVector);
void MAT_fn_vRemoveScale(POS_tdxHandleToPosition _hDest, POS_tdxHandleToPosition _hSource);
void MAT_fn_vScale(POS_tdxHandleToPosition _hTransform, struct MTH3D_tdstVector_* _p_stScale);
void MAT_fn_vSetIdentity(POS_tdxHandleToPosition _hTransform);
void MAT_fn_vSetScale(POS_tdxHandleToPosition _hTransform, struct MTH3D_tdstVector_* _p_stScale);
void MAT_fn_vSetZoom(POS_tdxHandleToPosition _hTransform, MTH_tdxReal _xZoomFactor);
MTH_tdxReal MAT_fn_xGetMaxScaleNonOpt(POS_tdxHandleToPosition _hTransform);
MTH_tdxReal MAT_fn_xGetXScale(POS_tdxHandleToPosition _hTransform);
MTH_tdxReal MAT_fn_xGetYScale(POS_tdxHandleToPosition _hTransform);

MTH_tdxReal MAT_fn_xGetMaxScale(POS_tdxHandleToPosition _hTransform);

void MAT_fn_vFirstInit(void);

#endif
