#ifndef __GLI_SPECIF_PC_FIREFX_H__
#define __GLI_SPECIF_PC_FIREFX_H__

#include "GLI/Specif/d3d8.h"
struct GEO_tdstElementIndexedTriangles_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstMaterial_;
struct MTH3D_tdstVector_;
void GLI_vClearFireFx(void);
void GLI_vAddFireFx(struct GEO_tdstElementIndexedTriangles_ *p_stElement);
long GLI_lIsFireFxElement(struct GEO_tdstElementIndexedTriangles_* p_stElement);
void GLI_vDrawFire(struct GLD_tdstViewportAttributes_ *p_stViewport, struct MTH3D_tdstVector_ *p_stPosition, struct GEO_tdstElementIndexedTriangles_ *p_stElement, struct GLI_tdstMaterial_ *p_stMaterial);

#endif
