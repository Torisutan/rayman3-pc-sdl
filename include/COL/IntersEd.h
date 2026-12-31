#ifndef __COL_INTERSED_H__
#define __COL_INTERSED_H__
#include "acp_base.h"
#include "MTH/MTH_Real.h"

struct MTH3D_tdstVector_;

ACP_tdxBool INT_fn_bFastRejectIntersectSemiaxeWithSphere(struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVect12, struct MTH3D_tdstVector_* p_stSphereCenter, MTH_tdxReal xSphereRadius);

#endif
