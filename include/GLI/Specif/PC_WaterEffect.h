#ifndef __GLI_SPECIF_PC_WATEREFFECT_H__
#define __GLI_SPECIF_PC_WATEREFFECT_H__

#include <windows.h>
#include "GLI/Specif/GLI_Drivers.h"
#include "MTH/MTH_Real.h"

struct GEO_tdstElementIndexedTriangles_;
struct MTH3D_tdstVector_;

/* numbers of the palettes; 2 belongs to the heat effect */
#define GLI_C_ulWaterLightPalette 0
#define GLI_C_ulWaterDarkPalette  1

extern BOOL GLI_g_bWaterEffectMustBeComputed;

void GLI_vReleaseWaterEffect(void);
void GLI_vSetRandomWaterImpulses(unsigned long ulActive, unsigned long ulNbImpulses);
BOOL GLI_bIsWaterEffectSupported(const struct GLI_tdstDriverCaps_ *p_stCaps);
void GLI_vGenerateWaterImpulse(struct MTH3D_tdstVector_ *p_stPosition);
void GLI_vGenerateWaterSplash(struct MTH3D_tdstVector_ *p_stPosition, float fRadius, unsigned long ulNbImpulses);
void GLI_vDrawWaterCircles(void);
long GLI_lIsWaterEffectElement(struct GEO_tdstElementIndexedTriangles_ *p_stElement);

void GLI_vSetWaterEffectSize(unsigned long ulSize);
void GLI_vCreateWaterEffect(unsigned long ulFVF, MTH_tdxReal *p_xSource, enum GLI_tdePrimitive_ ePrimitive, unsigned long ulNbVertices, unsigned long ulNbPrimitives, struct GLI_tdstDriverBuffer_ *p_stIndexBuffer);

extern unsigned long GLI_g_ulWaterEffectStage;

#endif
