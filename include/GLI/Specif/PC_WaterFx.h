#ifndef __GLI_SPECIF_PC_WATERFX_H__
#define __GLI_SPECIF_PC_WATERFX_H__

#include "GLI/Specif/d3d8.h"
struct GEO_tdstElementIndexedTriangles_;
struct MTH3D_tdstVector_;
void FUN_00499690(struct MTH3D_tdstVector_ *p_stPosition, float fForce);
void FUN_004996c0(struct MTH3D_tdstVector_ *p_stPosition, int bRain, float fForce);
void FUN_00499700(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stMove);
void FUN_00499620(void);
void GLI_vAddWaterFx(void *hObject, struct GEO_tdstElementIndexedTriangles_ *p_stElement, void *hRLI);
long GLI_lIsWaterFxElement(struct GEO_tdstElementIndexedTriangles_ *p_stElement);
void GLI_vDrawWater(struct GEO_tdstElementIndexedTriangles_ *p_stElement, D3DMATRIX *p_stMatrix);

#endif
