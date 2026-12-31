#ifndef __MTH_MTH2D_H__
#define __MTH_MTH2D_H__

struct MTH2D_tdstVector_ {
    float xX;
    float xY;
};

struct MTH2D_tdstMatrix_
{
    struct MTH2D_tdstVector_ stCol_0;
    struct MTH2D_tdstVector_ stCol_1;
};

#endif
