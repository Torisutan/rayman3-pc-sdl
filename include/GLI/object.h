#ifndef __GLI_OBJECT_H__
#define __GLI_OBJECT_H__

struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;

float GLI_vGetGlobalAlpha(void);
void GLI_vSetGlobalAlpha(float Alpha);
void GLI_xSendObjectToViewportWithLights(struct GLD_tdstViewportAttributes_* p_stVpt, struct GEO_tdstGeometricObject_* p_stObj, int lDrawModeMask);

float FUN_0047cd00(void);
void FUN_0047cc80(float xAlpha);

#endif
