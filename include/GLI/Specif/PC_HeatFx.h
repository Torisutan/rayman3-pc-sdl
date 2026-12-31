#ifndef __GLI_SPECIF_PC_HEATFX_H__
#define __GLI_SPECIF_PC_HEATFX_H__

#include "HDL.h"
#include "GLI/Specif/d3d8.h"

struct GEO_tdstElementIndexedTriangles_;
struct GLI_tdstMaterial_;

/* palettes 0 and 1 belong to the water effect */
#define GLI_C_ulHeatPalette 2

void GLI_vReleaseHeatFx(void);
BOOL GLI_bIsHeatFxSupported(D3DCAPS8 *p_stCaps);
long GLI_lIsHeatFxElement(struct GEO_tdstElementIndexedTriangles_* p_stElement);

void GLI_vSetHeatFxSize(unsigned long ulSize);
BOOL GLI_bCreateHeatFx(ACP_tdxHandleOfMaterial hMaterial);

void GLI_vAnimateHeatTexture(void);
void GLI_vSetHeatTexture(void);

extern unsigned long GLI_g_ulHeatFxStage;

#endif
