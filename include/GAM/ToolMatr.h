#ifndef __GAM_TOOLMATR_H__
#define __GAM_TOOLMATR_H__
#include "MTH/MTH_Real.h"

struct MAT_tdstTransformation_;

void fn_vTurnMatrixY(struct MAT_tdstTransformation_* _p_stMatrix, MTH_tdxReal _xAngle);
void fn_vTurnMatrixZ(struct MAT_tdstTransformation_* _p_stMatrix, MTH_tdxReal _xAngle);
void fn_vTurnMatrixX(struct MAT_tdstTransformation_* _p_stMatrix, MTH_tdxReal _xAngle);

#endif
