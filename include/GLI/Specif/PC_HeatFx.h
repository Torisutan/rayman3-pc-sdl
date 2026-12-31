#ifndef __GLI_SPECIF_PC_HEATFX_H__
#define __GLI_SPECIF_PC_HEATFX_H__

#include <windows.h>
#include "HDL.h"
#include "GLI/Specif/GLI_Drivers.h"

struct GEO_tdstElementIndexedTriangles_;
struct GLI_tdstMaterial_;

/* palettes 0 and 1 belong to the water effect */
#define GLI_C_ulHeatPalette 2

void GLI_vReleaseHeatFx(void);
BOOL GLI_bIsHeatFxSupported(const struct GLI_tdstDriverCaps_ *p_stCaps);
long GLI_lIsHeatFxElement(struct GEO_tdstElementIndexedTriangles_* p_stElement);

void GLI_vSetHeatFxSize(unsigned long ulSize);
BOOL GLI_bCreateHeatFx(ACP_tdxHandleOfMaterial hMaterial);

void GLI_vAnimateHeatTexture(void);
void GLI_vSetHeatTexture(void);

extern unsigned long GLI_g_ulHeatFxStage;

#endif
