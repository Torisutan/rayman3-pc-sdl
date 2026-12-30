#ifndef __GLI_SPECIF_PC_HATCHLINES_H__
#define __GLI_SPECIF_PC_HATCHLINES_H__

#include "MTH/MTH2d.h"
#include "MTH/MTH3d.h"

typedef struct tdstHatchTriangle_
{
    float a3_xPoint[3][4];
    float a3_xColor[3][4];
    struct MTH2D_tdstVector_ a3_stUV[3];
} tdstHatchTriangle;

/* one end of a stroke; drawn as a quad (PC_Quads.c) */
typedef struct tdstHatchLine_
{
    float a4_xPoint[4];
    float a4_xColor[4];
    unsigned char ucType;
    unsigned char ucNewAxis;
    struct MTH3D_tdstVector_ stAxis;
    long lUnknown30;
} tdstHatchLine;

extern unsigned char GLI_g_ucOutlineIsOn;

void GLI_vSetOutline(unsigned char ucActive, unsigned long ulColor, float xWidth);
void GLI_vPrepareOutlineOfObject(void);

extern unsigned long GLI_g_ulOutlineColor;
void FUN_0049a5f0(tdstHatchLine *a_stLine, unsigned long ulNumberOfLines);
unsigned long FUN_0049a650(tdstHatchLine *a_stLine, unsigned long ulMaxLines, tdstHatchTriangle *p_stTriangle, float xStepU, float xStepV, float xNoise, float xNoiseZ);

#endif
