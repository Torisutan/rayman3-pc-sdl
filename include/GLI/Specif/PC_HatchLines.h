#ifndef __GLI_SPECIF_PC_HATCHLINES_H__
#define __GLI_SPECIF_PC_HATCHLINES_H__

#include "MTH/MTH2d.h"
#include "MTH/MTH3d.h"

typedef struct tdstHatchTriangle_
{
    MTH_tdxReal a3_xPoint[3][4];
    MTH_tdxReal a3_xColor[3][4];
    struct MTH2D_tdstVector_ a3_stUV[3];
} tdstHatchTriangle;

#define GLI_C_ucHatchInside  0
#define GLI_C_ucHatchAtEdge  1
#define GLI_C_ucHatchDoubled 2  /* the triangle beside it draws it */

/* one end of a stroke; drawn as a quad (PC_Quads.c) */
typedef struct tdstHatchLine_
{
    MTH_tdxReal a4_xPoint[4];
    MTH_tdxReal a4_xColor[4];
    unsigned char ucType;  /* GLI_C_ucHatch... */
    unsigned char ucNewAxis;
    struct MTH3D_tdstVector_ stAxis;
    long lNotUsed;
} tdstHatchLine;

extern unsigned char GLI_g_ucOutlineIsOn;

void GLI_vSetOutline(unsigned char ucActive, unsigned long ulColor, MTH_tdxReal xWidth);
void GLI_vPrepareOutlineOfObject(void);

extern unsigned long GLI_g_ulOutlineColor;
void GLI_vMarkDoubledHatchLines(tdstHatchLine *a_stLine, unsigned long ulNumberOfLines);
unsigned long GLI_ulComputeHatchLines(tdstHatchLine *a_stLine, unsigned long ulMaxLines, tdstHatchTriangle *p_stTriangle, MTH_tdxReal xStepU, MTH_tdxReal xStepV, MTH_tdxReal xNoise, MTH_tdxReal xNoiseZ);

typedef struct tdstHatchEnd_
{
    MTH_tdxReal a4_xPoint[4];
    MTH_tdxReal a4_xColor[4];
    MTH_tdxReal xU;
    MTH_tdxReal xV;
} tdstHatchEnd;

#endif
