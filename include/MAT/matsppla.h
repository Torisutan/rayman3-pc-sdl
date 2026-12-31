#ifndef __MAT_MATSPPLA_H__
#define __MAT_MATSPPLA_H__
#include "MTH/MTH_Real.h"

struct MAT_tdstTransformation_;

struct MTH4D_tdstVector_;

void MAT_fn_vInitTransformationWithNormQuaternion(struct MAT_tdstTransformation_* _hTransform, struct MTH4D_tdstVector_* _p_stQuat);
MTH_tdxReal MTH_fn_xSqrAddSqrAddSqrOpt2(float a, float b, float c);

#endif
