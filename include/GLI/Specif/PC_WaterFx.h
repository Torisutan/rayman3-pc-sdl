#ifndef __GLI_SPECIF_PC_WATERFX_H__
#define __GLI_SPECIF_PC_WATERFX_H__

#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/GLI_Drivers.h"
struct GEO_tdstElementIndexedTriangles_;
struct MTH3D_tdstVector_;
void GLI_vGenerateWaterFxWave(struct MTH3D_tdstVector_ *p_stPosition, float fForce);
void GLI_vSetWaterFxRain(struct MTH3D_tdstVector_ *p_stPosition, int bRain, float fForce);
void GLI_vMoveWaterFx(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stMove);
void GLI_vClearWaterFx(void);
void GLI_vUpdateWaitingWaterFx(void);
void GLI_vAddWaterFx(void *hObject, struct GEO_tdstElementIndexedTriangles_ *p_stElement, void *hRLI);
long GLI_lIsWaterFxElement(struct GEO_tdstElementIndexedTriangles_ *p_stElement);
void GLI_vDrawWater(struct GEO_tdstElementIndexedTriangles_ *p_stElement, struct GLI_tdstMatrix_ *p_stMatrix);

#endif
