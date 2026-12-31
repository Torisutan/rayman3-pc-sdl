#ifndef __GAM_PLAYANIM_INTERPOL_A3X_INT_H__
#define __GAM_PLAYANIM_INTERPOL_A3X_INT_H__
#include "MTH/MTH_Real.h"

struct tdstA3dGENERAL_;

extern struct tdstA3dGENERAL_* gp_stA3dGENERAL;
extern MTH_tdxReal a4_xQuater1[4];

void fn_v_ExpandQuat(MTH_tdxReal * _a4_xQuatD, short* _a4_xQuatS);
void fn_v_QuatSlerp(MTH_tdxReal * _a4_xQuatD, MTH_tdxReal * _a4_xQuatS1, MTH_tdxReal * _a4_xQuatS2, MTH_tdxReal _xT);
void fn_v_QuatToMatrix(float (*_a3a3_xMtx)[3], MTH_tdxReal * _a4_xQuat);
MTH_tdxReal fn_xRModulus(MTH_tdxReal xValue, MTH_tdxReal xModulus);

#endif
