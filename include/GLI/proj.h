#ifndef __GLI_PROJ_H__
#define __GLI_PROJ_H__
#include "MTH/MTH_Real.h"

struct GLI_tdstAligned3DVector_ {
    MTH_tdxReal xX;
    MTH_tdxReal xY;
    MTH_tdxReal xZ;
    float ALIGN;
};

struct GLI_tdstAligned2DVector_;
struct GLI_tdstCamera_;
void GLI_xSerialProjection(struct GLI_tdstCamera_ *p_stCam, long lNbOfVertex, struct GLI_tdstAligned3DVector_ *p_stSource, struct GLI_tdstAligned2DVector_ *p_stDest);

#endif
