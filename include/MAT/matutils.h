#ifndef __MAT_MATUTILS_H__
#define __MAT_MATUTILS_H__
#include "HDL.h"
#include "MTH/MTH_Real.h"

struct MAT_tdstTransformation_;
struct MTH4D_tdstMatrix_;

void MAT_fn_vNormQuatToMatrix(struct MTH4D_tdstMatrix_* _p_stMatrix, MTH_tdxReal _xX, MTH_tdxReal _xY, MTH_tdxReal _xZ, MTH_tdxReal _xW);
void MAT_fn_vQuatToMatrix(struct MTH4D_tdstMatrix_* _p_stMatrix, MTH_tdxReal _xX, MTH_tdxReal _xY, MTH_tdxReal _xZ, MTH_tdxReal _xW);
void MAT_fn_vZoom(POS_tdxHandleToPosition _hTransform, MTH_tdxReal _xZoomFactor);

#endif
