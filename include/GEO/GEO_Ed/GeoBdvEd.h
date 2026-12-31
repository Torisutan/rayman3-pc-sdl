#ifndef __GEO_GEO_ED_GEOBDVED_H__
#define __GEO_GEO_ED_GEOBDVED_H__
#include "MTH/MTH_Real.h"

struct MTH3D_tdstVector_;

#define MTH_SQR2_TO(_result, _x, _y) \
    _result = _x * _x + _y * _y;

void GEO_fn_vComputeBoundingSphereOfOneSphereAndOnePoint(struct MTH3D_tdstVector_* _p_stReturnedSphereCenter, MTH_tdxReal * _p_xReturnedSphereRadius, struct MTH3D_tdstVector_* _p_stFirstSphereCenter, MTH_tdxReal _xFirstSphereRadius, struct MTH3D_tdstVector_* _p_stSecondSphereCenter);

#endif
