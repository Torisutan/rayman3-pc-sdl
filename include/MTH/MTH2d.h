#ifndef __MTH_MTH2D_H__
#define __MTH_MTH2D_H__
#include "MTH/MTH_Real.h"

struct MTH2D_tdstVector_ {
    MTH_tdxReal xX;
    MTH_tdxReal xY;
};

struct MTH2D_tdstMatrix_
{
    struct MTH2D_tdstVector_ stCol_0;
    struct MTH2D_tdstVector_ stCol_1;
};

#endif
