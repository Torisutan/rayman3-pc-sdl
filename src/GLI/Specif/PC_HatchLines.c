#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "GLI.h"
#include "GAM.h"
#include "HMU.h"
#include "MTH.h"
#include "GLI/Specif/PC_HatchLines.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/PC_DrawBuf.h"
#include "GLI/Specif/PC_ShadowVol.h"

#define C_HatchNoiseMask 0x7ff
#define C_HatchNoiseSize (C_HatchNoiseMask + 1 + 4)

MTH_tdxReal        *GLI_g_d_xHatchNoise;
MTH_tdxReal         GLI_g_xHatchNoiseXY;
MTH_tdxReal         GLI_g_xHatchNoiseZ;
unsigned char GLI_g_ucOutlineIsOn;
unsigned long GLI_g_ulOutlineColor = 0xFFFF0000;
MTH_tdxReal         GLI_g_xOutlineWidth = 1.5f;

void GLI_vComputeHatchLine(tdstHatchLine *p_stLine, tdstHatchEnd *p_stEnd1, tdstHatchEnd *p_stEnd2, MTH_tdxReal xV);
void GLI_vComputeHatchEnd(tdstHatchTriangle *p_stTriangle, tdstHatchEnd *p_stEnd, long lEdge, MTH_tdxReal xU);

void GLI_vCreateHatchNoise(void)
{
    long i;

    GAM_fn_vPushAllocMode(0);
    GLI_g_d_xHatchNoise = (float *)HMU_fn_p_vMalloc(C_HatchNoiseSize * sizeof(float), 1);
    for (i = 0; i < C_HatchNoiseSize; i++)
        GLI_g_d_xHatchNoise[i] = (float)rand() * (10.0f / RAND_MAX) - 5.0f;
    GAM_fn_vPopAllocMode();
}

long GLI_lGetHatchNoiseIndex(MTH_tdxReal xU, MTH_tdxReal xV)
{
    return (long)((xU * 1.5f + xV * 3.0f) * 1024.0f) & C_HatchNoiseMask;
}

unsigned char GLI_ucIsHatchCrossingEdge(MTH_tdxReal xU, struct MTH2D_tdstVector_ *p_stUV1, struct MTH2D_tdstVector_ *p_stUV2)
{
    if (xU == p_stUV1->xX && xU == p_stUV2->xX)
        return FALSE;
    if ((xU >= p_stUV1->xX && xU <= p_stUV2->xX) || (xU >= p_stUV2->xX && xU <= p_stUV1->xX))
        return TRUE;
    return FALSE;
}

MTH_tdxReal GLI_xAbsoluteValue(MTH_tdxReal xValue)
{
    if (xValue < 0.0f)
        return -xValue;
    return xValue;
}

BOOL GLI_bAreHatchPointsEqual(MTH_tdxReal *p_xPoint1, MTH_tdxReal *p_xPoint2)
{
    if (GLI_xAbsoluteValue(p_xPoint1[0] - p_xPoint2[0]) < 0.0000001f
        && GLI_xAbsoluteValue(p_xPoint1[1] - p_xPoint2[1]) < 0.0000001f
        && GLI_xAbsoluteValue(p_xPoint1[2] - p_xPoint2[2]) < 0.0000001f)
        return TRUE;
    return FALSE;
}

void GLI_vMarkDoubledHatchLines(tdstHatchLine *a_stLine, unsigned long ulNumberOfLines)
{
    unsigned long i;
    unsigned long j;

    for (i = 0; i < ulNumberOfLines; i++)
    {
        if (a_stLine[i].ucType == GLI_C_ucHatchAtEdge)
        {
            for (j = i + 1; j < ulNumberOfLines; j++)
            {
                if (a_stLine[j].ucType == GLI_C_ucHatchAtEdge && GLI_bAreHatchPointsEqual(a_stLine[j].a4_xPoint, a_stLine[i].a4_xPoint))
                    a_stLine[j].ucType = GLI_C_ucHatchDoubled;
            }
        }
    }
}

__inline void MTH4D_vMulScalarVector(struct MTH4D_tdstVector_ *_p_stDest, MTH_tdxReal _xScalar, struct MTH4D_tdstVector_ *_p_stVector)
{
    MTH3D_M_vMulScalarVectorORG(_p_stDest, _xScalar, _p_stVector);
    _p_stDest->xW = 1.0f;
}

static __inline MTH_tdxReal GLI_xGetFirstHatchStep(MTH_tdxReal xMin, MTH_tdxReal xStep, MTH_tdxReal xInvStep)
{
    MTH_tdxReal x = (long)(xMin * xInvStep) * xStep;

    return (x < xMin) ? x + xStep : x;
}

static __inline MTH_tdxReal GLI_xGetLastHatchStep(MTH_tdxReal xStart, MTH_tdxReal xMax, MTH_tdxReal xStep)
{
    MTH_tdxReal x = xStart;

    while (x + xStep <= xMax)
        x += xStep;
    return x + xStep * 0.5f;
}

unsigned long GLI_ulComputeHatchLines(tdstHatchLine *a_stLine, unsigned long ulMaxLines, tdstHatchTriangle *p_stTriangle, MTH_tdxReal xStepU, MTH_tdxReal xStepV, MTH_tdxReal xNoise, MTH_tdxReal xNoiseZ)
{
    tdstHatchEnd stEnd1, stEnd2;
    tdstHatchEnd *p_stFirst, *p_stLast;
    struct MTH4D_tdstVector_ stEdge1;
    struct MTH4D_tdstVector_ stEdge2;
    struct MTH4D_tdstVector_ stCross;
    struct MTH4D_tdstVector_ stNormal;
    MTH_tdxReal xLength, xU, xV, xMinU, xMaxU, xMinV, xMaxV;
    MTH_tdxReal xInvU, xInvV;
    MTH_tdxReal xOldMinU, xOldMaxU, xOldMinV, xOldMaxV;
    unsigned long ulNumberOfLines;
    long i, lNumberOfEdges;
    char a3_cEdge[3];
    unsigned char ucFirst;

    xInvU = 1.0f / xStepU;
    xInvV = 1.0f / xStepV;
    ulNumberOfLines = 0;
    ucFirst = TRUE;
    if (!GLI_g_d_xHatchNoise)
        GLI_vCreateHatchNoise();
    stEdge1.xX = p_stTriangle->a3_xPoint[1][0] - p_stTriangle->a3_xPoint[0][0];
    stEdge1.xY = p_stTriangle->a3_xPoint[1][1] - p_stTriangle->a3_xPoint[0][1];
    stEdge1.xZ = p_stTriangle->a3_xPoint[1][2] - p_stTriangle->a3_xPoint[0][2];
    stEdge2.xX = p_stTriangle->a3_xPoint[2][0] - p_stTriangle->a3_xPoint[1][0];
    stEdge2.xY = p_stTriangle->a3_xPoint[2][1] - p_stTriangle->a3_xPoint[1][1];
    stEdge2.xZ = p_stTriangle->a3_xPoint[2][2] - p_stTriangle->a3_xPoint[1][2];
    stCross.xX = stEdge1.xY * stEdge2.xZ - stEdge1.xZ * stEdge2.xY;
    stCross.xY = stEdge1.xZ * stEdge2.xX - stEdge1.xX * stEdge2.xZ;
    stCross.xZ = stEdge1.xX * stEdge2.xY - stEdge1.xY * stEdge2.xX;
    xLength = stCross.xX * stCross.xX + stCross.xY * stCross.xY + stCross.xZ * stCross.xZ;
    if (xLength == 0.0f)
        return 0;
    xLength = 1.0f / (float)sqrt(xLength);
    MTH4D_vMulScalarVector(&stNormal, xLength, &stCross);
    GLI_g_xHatchNoiseXY = xNoise;
    GLI_g_xHatchNoiseZ = xNoiseZ;
    xMinU = p_stTriangle->a3_stUV[0].xX;
    xMaxU = p_stTriangle->a3_stUV[0].xX;
    for (i = 1; i < 3; i++)
    {
        if (xMinU > p_stTriangle->a3_stUV[i].xX)
            xMinU = p_stTriangle->a3_stUV[i].xX;
        if (p_stTriangle->a3_stUV[i].xX > xMaxU)
            xMaxU = p_stTriangle->a3_stUV[i].xX;
    }
    xOldMinU = xMinU;
    xOldMaxU = xMaxU;
    xMinU = GLI_xGetFirstHatchStep(xMinU, xStepU, xInvU);
    xMaxU = GLI_xGetLastHatchStep(xMinU, xMaxU, xStepU);
    if (xMinU > xOldMaxU || xMaxU < xOldMinU)
        return 0;
    for (xU = xMinU; xU <= xMaxU && ulNumberOfLines < ulMaxLines; xU += xStepU)
    {
        lNumberOfEdges = 0;
        if (GLI_ucIsHatchCrossingEdge(xU, &p_stTriangle->a3_stUV[0], &p_stTriangle->a3_stUV[1]))
            a3_cEdge[lNumberOfEdges++] = 0;
        if (GLI_ucIsHatchCrossingEdge(xU, &p_stTriangle->a3_stUV[1], &p_stTriangle->a3_stUV[2]))
            a3_cEdge[lNumberOfEdges++] = 1;
        if (GLI_ucIsHatchCrossingEdge(xU, &p_stTriangle->a3_stUV[2], &p_stTriangle->a3_stUV[0]))
            a3_cEdge[lNumberOfEdges++] = 2;
        if (lNumberOfEdges == 3)
            continue;
        if (lNumberOfEdges == 2)
        {
            GLI_vComputeHatchEnd(p_stTriangle, &stEnd1, a3_cEdge[0], xU);
            GLI_vComputeHatchEnd(p_stTriangle, &stEnd2, a3_cEdge[1], xU);
            if (stEnd1.xV < stEnd2.xV)
            {
                p_stFirst = &stEnd1;
                p_stLast = &stEnd2;
            }
            else
            {
                p_stFirst = &stEnd2;
                p_stLast = &stEnd1;
            }
            xMinV = p_stFirst->xV;
            xOldMinV = xMinV;
            xMaxV = p_stLast->xV;
            xOldMaxV = xMaxV;
            xMinV = GLI_xGetFirstHatchStep(xMinV, xStepV, xInvV);
            xMaxV = GLI_xGetLastHatchStep(xMinV, xMaxV, xStepV);
            if (xMinV <= xOldMaxV && xMaxV >= xOldMinV)
            {
                for (xV = xMinV; xV <= xMaxV && ulNumberOfLines < ulMaxLines; xV += xStepV)
                {
                    a_stLine[ulNumberOfLines].ucNewAxis = ucFirst;
                    a_stLine[ulNumberOfLines].stAxis.xX = stNormal.xX;
                    a_stLine[ulNumberOfLines].stAxis.xY = stNormal.xY;
                    a_stLine[ulNumberOfLines].stAxis.xZ = stNormal.xZ;
                    ucFirst = FALSE;
                    GLI_vComputeHatchLine(&a_stLine[ulNumberOfLines++], p_stFirst, p_stLast, xV);
                }
            }
        }
    }
    return ulNumberOfLines;
}

void GLI_vComputeHatchLine(tdstHatchLine *p_stLine, tdstHatchEnd *p_stEnd1, tdstHatchEnd *p_stEnd2, MTH_tdxReal xV)
{
    unsigned long i;
    long  lNoise;
    MTH_tdxReal xDelta;
    MTH_tdxReal xT;
    MTH_tdxReal xInvT;

    xDelta = p_stEnd2->xV - p_stEnd1->xV;
    if (xDelta != 0.0f)
        xT = (xV - p_stEnd1->xV) / xDelta;
    else
        xT = 1.0f;
    xInvT = 1.0f - xT;
    lNoise = GLI_lGetHatchNoiseIndex(p_stEnd1->xU, xV);
    if (GLI_xAbsoluteValue(xInvT) < 0.0000001f || GLI_xAbsoluteValue(xT) < 0.0000001f)
        p_stLine->ucType = GLI_C_ucHatchAtEdge;
    else
        p_stLine->ucType = GLI_C_ucHatchInside;
    for (i = 0; i < 4; i++)
    {
        p_stLine->a4_xPoint[i] = xInvT * p_stEnd1->a4_xPoint[i] + xT * p_stEnd2->a4_xPoint[i] + GLI_g_d_xHatchNoise[lNoise + i] * ((i == 2) ? GLI_g_xHatchNoiseZ : GLI_g_xHatchNoiseXY);
        p_stLine->a4_xColor[i] = xInvT * p_stEnd1->a4_xColor[i] + xT * p_stEnd2->a4_xColor[i];
    }
}

void GLI_vComputeHatchEnd(tdstHatchTriangle *p_stTriangle, tdstHatchEnd *p_stEnd, long lEdge, MTH_tdxReal xU)
{
    unsigned long i;
    long  lPoint1;
    long  lPoint2;
    MTH_tdxReal xT;
    MTH_tdxReal xInvT;

    if (lEdge == 0)
    {
        lPoint1 = 0;
        lPoint2 = 1;
    }
    else if (lEdge == 1)
    {
        lPoint1 = 1;
        lPoint2 = 2;
    }
    else if (lEdge == 2)
    {
        lPoint1 = 2;
        lPoint2 = 0;
    }
    else
    {
        lPoint1 = 0;
        lPoint2 = 1;
    }
    xT = (xU - p_stTriangle->a3_stUV[lPoint1].xX) / (p_stTriangle->a3_stUV[lPoint2].xX - p_stTriangle->a3_stUV[lPoint1].xX);
    xInvT = 1.0f - xT;
    for (i = 0; i < 4; i++)
    {
        p_stEnd->a4_xPoint[i] = xInvT * p_stTriangle->a3_xPoint[lPoint1][i] + xT * p_stTriangle->a3_xPoint[lPoint2][i];
        p_stEnd->a4_xColor[i] = xInvT * p_stTriangle->a3_xColor[lPoint1][i] + xT * p_stTriangle->a3_xColor[lPoint2][i];
    }
    p_stEnd->xU = xU;
    p_stEnd->xV = xInvT * p_stTriangle->a3_stUV[lPoint1].xY + xT * p_stTriangle->a3_stUV[lPoint2].xY;
}

void GLI_vSetOutline(unsigned char ucActive, unsigned long ulColor, MTH_tdxReal xWidth)
{
    GLI_g_ucOutlineIsOn = ucActive;
    GLI_g_ulOutlineColor = ulColor;
    GLI_g_xOutlineWidth = xWidth;
}

void GLI_vPrepareOutlineOfObject(void)
{
    if (!GLI_g_ucOutlineIsOn)
    {
        if (GLI_BIG_GLOBALS->p_stObj->ucOutlined)
        {
            GLI_BIG_GLOBALS->p_stObj->ucOutlined = 0;
            if (GLI_g_hCurrentIPO)
                GLI_vResetVertexColorsForIPO(GLI_g_hCurrentIPO);
        }
    }
    else
    {
        GLI_BIG_GLOBALS->p_stObj->ucOutlined = 1;
        if (!GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI)
            GLI_vComputeEdgesOfObject();
    }
}
