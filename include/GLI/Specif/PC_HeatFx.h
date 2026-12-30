#ifndef __GLI_SPECIF_PC_HEATFX_H__
#define __GLI_SPECIF_PC_HEATFX_H__

#include "GLI/Specif/d3d8.h"

struct GEO_tdstElementIndexedTriangles_;

void FUN_0049a250(void);
BOOL FUN_00499fe0(D3DCAPS8 *p_stCaps);
long FUN_0049a3d0(struct GEO_tdstElementIndexedTriangles_* p_stElement);

void FUN_00499fd0(unsigned long ulSize);
BOOL FUN_0049a010(unsigned long ulParam);

void GLI_vAnimateHeatTexture(void);
void GLI_vSetHeatTexture(void);

extern unsigned long DAT_007e3a80;

#endif
