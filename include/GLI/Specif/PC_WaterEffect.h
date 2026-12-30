#ifndef __GLI_SPECIF_PC_WATEREFFECT_H__
#define __GLI_SPECIF_PC_WATEREFFECT_H__

#include "GLI/Specif/d3d8.h"

struct GEO_tdstElementIndexedTriangles_;
struct MTH3D_tdstVector_;

extern BOOL GLI_g_bWaterEffectMustBeComputed;

void GLI_vReleaseWaterEffect(void);
void GLI_vSetRandomWaterImpulses(unsigned long ulActive, unsigned long ulNbImpulses);
BOOL GLI_bIsWaterEffectSupported(D3DCAPS8 *p_stCaps);
void GLI_vGenerateWaterImpulse(struct MTH3D_tdstVector_ *p_stPosition);
void GLI_vGenerateWaterSplash(struct MTH3D_tdstVector_ *p_stPosition, float fRadius, unsigned long ulNbImpulses);
void GLI_vDrawWaterCircles(void);
long GLI_lIsWaterEffectElement(struct GEO_tdstElementIndexedTriangles_ *p_stElement);

void GLI_vSetWaterEffectSize(unsigned long ulSize);
void GLI_vCreateWaterEffect(unsigned long ulFVF, float *p_xSource, unsigned long ulPrimitiveType, unsigned long ulNbVertices, unsigned long ulNbPrimitives, IDirect3DIndexBuffer8 *p_stIndexBuffer);

extern unsigned long GLI_g_ulWaterEffectStage;

#endif
