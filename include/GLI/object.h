#ifndef __GLI_OBJECT_H__
#define __GLI_OBJECT_H__
#include "MTH/MTH_Real.h"

struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;

float GLI_vGetGlobalAlpha(void);
void GLI_vSetGlobalAlpha(float Alpha);
void GLI_xSendObjectToViewportWithLights(struct GLD_tdstViewportAttributes_* p_stVpt, struct GEO_tdstGeometricObject_* p_stObj, int lDrawModeMask);

MTH_tdxReal GLI_xGetGlobalAlpha(void);
void GLI_vSetGlobalAlphaRatio(MTH_tdxReal xAlpha);

#endif
