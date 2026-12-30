#ifndef __GLI_SPECIF_PC_HEATFX_H__
#define __GLI_SPECIF_PC_HEATFX_H__

#include "GLI/Specif/d3d8.h"

struct GEO_tdstElementIndexedTriangles_;

void GLI_vReleaseHeatFx(void);
BOOL FUN_00499fe0(D3DCAPS8 *p_stCaps);
long GLI_lIsHeatFxElement(struct GEO_tdstElementIndexedTriangles_* p_stElement);

void GLI_vSetHeatFxSize(unsigned long ulSize);
BOOL GLI_bCreateHeatFx(unsigned long ulParam);

void GLI_vAnimateHeatTexture(void);
void GLI_vSetHeatTexture(void);

extern unsigned long GLI_g_ulHeatFxStage;

#endif
