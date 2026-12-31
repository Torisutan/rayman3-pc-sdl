#ifndef __GLI_VPT3D_H__
#define __GLI_VPT3D_H__
#include "MTH/MTH_Real.h"

struct GLI_tdstCamera_;

struct GLI_tdstSpecificAttributesFor3D_ {
    struct GLI_tdstCamera_* p_stCam;
    MTH_tdxReal xNear;
};

#endif
