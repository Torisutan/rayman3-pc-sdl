#ifndef __GLI_SPECIF_PC_WATEREFFECT_H__
#define __GLI_SPECIF_PC_WATEREFFECT_H__

#include "GLI/Specif/d3d8.h"

struct GEO_tdstElementIndexedTriangles_;
struct MTH3D_tdstVector_;

extern BOOL DAT_0063be24;

void GLI_vReleaseWaterEffect(void);
void FUN_00491da0(unsigned long ulUnknown1, unsigned long ulUnknown2);
BOOL FUN_00491510(D3DCAPS8 *p_stCaps);
void FUN_00491c00(struct MTH3D_tdstVector_ *p_stPosition);
void FUN_00491dc0(struct MTH3D_tdstVector_ *p_stPosition, float fRadius, unsigned long ulNbImpulses);
void GLI_vDrawWaterCircles(void);
long GLI_lIsWaterEffectElement(struct GEO_tdstElementIndexedTriangles_ *p_stElement);

void GLI_vSetWaterEffectSize(unsigned long ulSize);
void GLI_vCreateWaterEffect(unsigned long ulFVF, float *p_xSource, unsigned long ulPrimitiveType, unsigned long ulNbVertices, unsigned long ulNbPrimitives, unsigned long ulBase);

extern unsigned long GLI_g_ulWaterEffectStage;

#endif
