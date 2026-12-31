#ifndef __GEO_FMD_H__
#define __GEO_FMD_H__
#include "HDL.h"
#include "MTH/MTH_Real.h"

struct GLI_tdstMaterial_;

struct ACP_tdst2DUVValues_ {
    MTH_tdxReal xU;
    MTH_tdxReal xV;
};

struct GEO_tdstFaceMapDescriptor_ {
    struct ACP_tdst2DUVValues_ stUVValues[3];
    ACP_tdxHandleOfMaterial hVisualMaterial;
};

#endif
