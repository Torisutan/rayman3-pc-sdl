#include <math.h>
#include "GLI.h"
#include "MAT.h"
#include "GLD.h"
#include "MTH.h"
#include "ago.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/PC_DrawMat.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Particle.h"

#define TOBY_C_xTextureLength 20.0f     /* length of a segment the texture covers once */
#define TOBY_C_ulNbQuadVertices 6

#define TOBY_C_ulBandColor 0x30101010

static TOBY_tdstBand gs_a_stBands[] =
{
    { 1.0f, 1.0f, 0.75f },
    { 0.8f, 0.7f, 0.5f },
    { 1.5f, 0.8f, 0.25f },
};

static TOBY_tdstSprites gs_a_stSprites[] =
{
    { 1.5f, 0.0f, 0.2f, 0.6f, 0.0f, 0.0f, FALSE, 0.0f, 0x20808080 },
    { 0.5f, 0.213333f, 0.3f, 0.07f, 1.2f, 1.0f, FALSE, 0.5f, 0x80404040 },
    { 0.3f, 0.13333f, 0.25f, 0.05f, 1.2f, 1.54f, TRUE, 0.25f, 0x80404040 },
};

void GLI_vPrepareDisplayingAGOs(struct GLD_tdstViewportAttributes_ *_p_stViewport)
{
    MAT_fn_vInvert(&GLI_g_stInvertedCameraMatrix, &(*(struct GLI_tdstCamera_ **)_p_stViewport->p_vSpecificToXD)->stMatrix);
}

static MTH_tdxReal TOBY_xFraction(MTH_tdxReal xValue)
{
    return xValue - (float)(long)xValue;
}

static void TOBY_vAddVertex(GLI_tdstSpriteVertex **p_p_stVertex, struct MTH3D_tdstVector_ *p_stPosition, MTH_tdxReal xU, MTH_tdxReal xV, unsigned long ulColor)
{
    (*p_p_stVertex)->stPosition = *p_stPosition;
    (*p_p_stVertex)->ulColor = ulColor;
    (*p_p_stVertex)->xU = xU;
    (*p_p_stVertex)->xV = xV;
    (*p_p_stVertex)++;
}

/* corners in turn: (U0, V), (U0, V + 1/4), (U1, V + 1/4), (U1, V) */
static void TOBY_vAddQuad(GLI_tdstSpriteVertex **p_p_stVertex, struct MTH3D_tdstVector_ *a4_stCorner, MTH_tdxReal xU0, MTH_tdxReal xU1, MTH_tdxReal xV, unsigned long ulColor)
{
    TOBY_vAddVertex(p_p_stVertex, &a4_stCorner[0], xU0, xV, ulColor);
    TOBY_vAddVertex(p_p_stVertex, &a4_stCorner[1], xU0, xV + 0.25f, ulColor);
    TOBY_vAddVertex(p_p_stVertex, &a4_stCorner[2], xU1, xV + 0.25f, ulColor);
    TOBY_vAddVertex(p_p_stVertex, &a4_stCorner[0], xU0, xV, ulColor);
    TOBY_vAddVertex(p_p_stVertex, &a4_stCorner[2], xU1, xV + 0.25f, ulColor);
    TOBY_vAddVertex(p_p_stVertex, &a4_stCorner[3], xU1, xV, ulColor);
}

static void TOBY_vAddBand(GLI_tdstSpriteVertex **p_p_stVertex, struct _Toby_Part_ *p_stSegment, TOBY_tdstBand *p_stBand, MTH_tdxReal xLength)
{
    static struct MTH3D_tdstVector_ a3_stAxis[3] = { { 0.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } };
    struct MTH3D_tdstVector_ a4_stCorner[4];
    struct MTH3D_tdstVector_ stRadius;
    MTH_tdxReal xU = TOBY_xFraction((float)(fabs(g_ffFrameTime) * p_stBand->xSpeed));
    long lAxis;

    for (lAxis = 0; lAxis < 3; lAxis++)
    {
        MTH3D_M_vMulScalarVector(&stRadius, p_stBand->xRadius, &a3_stAxis[lAxis]);
        MTH3D_M_vSubVector(&a4_stCorner[0], &p_stSegment->stStart, &stRadius);
        MTH3D_M_vAddVector(&a4_stCorner[1], &p_stSegment->stStart, &stRadius);
        MTH3D_M_vAddVector(&a4_stCorner[2], &p_stSegment->stEnd, &stRadius);
        MTH3D_M_vSubVector(&a4_stCorner[3], &p_stSegment->stEnd, &stRadius);
        TOBY_vAddQuad(p_p_stVertex, a4_stCorner, xU, xU + xLength, p_stBand->xV, TOBY_C_ulBandColor);
    }
}

/* p_stLastVertex: FIX(BUGS.md#94) */
static void TOBY_vAddSprites(GLI_tdstSpriteVertex **p_p_stVertex, GLI_tdstSpriteVertex *p_stLastVertex, struct _Toby_Part_ *p_stSegment, TOBY_tdstSprites *p_stSprites, MTH_tdxReal xLength)
{
    static struct MTH3D_tdstVector_ stUp = { 0.0f, 0.0f, 1.0f };
    struct MTH3D_tdstVector_ stDirection, stSide, stNormal, stPosition, stTurned, stX, stY, stSum, stDifference;
    struct MTH3D_tdstVector_ a4_stCorner[4];
    MTH_tdxReal xTime, xFirst, xLast, xEnd, xPos, xAngle, xSin, xCos;

    xTime = (float)(fabs(g_ffFrameTime) * p_stSprites->xSpeed);
    xTime = TOBY_xFraction(xTime) + p_stSprites->xOffset;
    xFirst = xTime - (float)(long)(xTime * (1.0f / p_stSprites->xStep)) * p_stSprites->xStep;
    xLast = xFirst + xLength;
    xEnd = xLength * (1.0f / p_stSprites->xStep);

    MTH3D_M_vSubVector(&stDirection, &p_stSegment->stEnd, &p_stSegment->stStart);
    if (!MTH3D_M_bIsNullVector(&stDirection))
        MTH3D_M_vNormalizeVector(&stDirection, &stDirection);       /* FIX(BUGS.md#93) */
    MTH3D_M_vCrossProductVector(&stSide, &stDirection, &stUp);
    MTH3D_M_vCrossProductVector(&stNormal, &stDirection, &stSide);
    if (p_stSprites->xRadius == 0.0f)
    {
        MTH3D_M_vMulScalarVector(&stX, p_stSprites->xSize, &stSide);
        MTH3D_M_vMulScalarVector(&stY, p_stSprites->xSize, &stNormal);
    }
    else
    {
        MTH3D_M_vMulScalarVector(&stX, p_stSprites->xSize, &GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0);
        MTH3D_M_vMulScalarVector(&stY, p_stSprites->xSize, &GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1);
        MTH3D_M_vMulScalarVector(&stSide, p_stSprites->xRadius, &stSide);
        MTH3D_M_vMulScalarVector(&stNormal, p_stSprites->xRadius, &stNormal);
    }
    MTH3D_M_vAddVector(&stSum, &stX, &stY);
    MTH3D_M_vSubVector(&stDifference, &stX, &stY);

    for (xPos = 0.0f; xPos <= xEnd && *p_p_stVertex + TOBY_C_ulNbQuadVertices <= p_stLastVertex; xPos += p_stSprites->xStep)
    {
        if (xPos < xFirst || xPos > xLast)
            continue;
        MTH3D_M_vLinearInterpolVector(&stPosition, &p_stSegment->stStart, &p_stSegment->stEnd, (xPos - xFirst) / (xLast - xFirst));
        if (p_stSprites->xRadius != 0.0f)
        {
            xAngle = (stPosition.xX + stPosition.xY + stPosition.xZ) * p_stSprites->xTurn;
            xSin = MTH_M_xSin(xAngle);
            xCos = MTH_M_xCos(xAngle);
            MTH3D_M_vMulScalarVector(&stTurned, p_stSprites->bFromSide ? xSin : xCos, &stSide);
            MTH3D_M_vAddVector(&stPosition, &stPosition, &stTurned);
            MTH3D_M_vMulScalarVector(&stTurned, p_stSprites->bFromSide ? xCos : xSin, &stNormal);
            MTH3D_M_vAddVector(&stPosition, &stPosition, &stTurned);
        }
        MTH3D_M_vSubVector(&a4_stCorner[0], &stPosition, &stSum);
        MTH3D_M_vAddVector(&a4_stCorner[1], &stPosition, &stDifference);
        MTH3D_M_vAddVector(&a4_stCorner[2], &stPosition, &stSum);
        MTH3D_M_vSubVector(&a4_stCorner[3], &stPosition, &stDifference);
        TOBY_vAddQuad(p_p_stVertex, a4_stCorner, p_stSprites->xU, p_stSprites->xU + 0.25f, 0.0f, p_stSprites->ulColor);
    }
}

static void TOBY_vDrawSegment(struct _Toby_Part_ *p_stSegment)
{
    GLI_tdstSpriteVertex *p_stFirst;
    GLI_tdstSpriteVertex *p_stVertex;
    MTH_tdxReal xLength;
    unsigned long ulNbVertices;
    unsigned long i;

    xLength = (float)(long)(MTH3D_M_xVectorGap(&p_stSegment->stStart, &p_stSegment->stEnd) * (1.0f / TOBY_C_xTextureLength) + 1.0f);
    GLI_M_vLockSpriteVertices(GLI_C_ulNbSpriteVertices);
    p_stFirst = p_stVertex = &GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex];
    for (i = 0; i < sizeof(gs_a_stBands) / sizeof(gs_a_stBands[0]); i++)
        TOBY_vAddBand(&p_stVertex, p_stSegment, &gs_a_stBands[i], xLength);
    for (i = 0; i < sizeof(gs_a_stSprites) / sizeof(gs_a_stSprites[0]); i++)
        TOBY_vAddSprites(&p_stVertex, &GLI_g_d_stSpriteVertices[GLI_C_ulNbSpriteVertices], p_stSegment, &gs_a_stSprites[i], xLength);
    ulNbVertices = p_stVertex - p_stFirst;
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_M_vResetTextureTransform();
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, sizeof(GLI_tdstSpriteVertex));
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    GLI_g_p_stD3DDevice->lpVtbl->DrawPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, GLI_g_ulNextSpriteVertex, ulNbVertices / 3);
    GLI_g_ulNextSpriteVertex += ulNbVertices;
    GLI_g_ulFirstSpriteVertex += ulNbVertices;
}

void GLI_v_DisplayTobies(struct GLD_tdstViewportAttributes_ *p_stViewport)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct _Toby_ *p_stToby;
    unsigned int i, j;

    if (!AGO_g_TobyMaterial)
        return;
    GLI_vPrepareDisplayingAGOs(p_stViewport);
    p_stGlobals->xGlobalAlpha = 1.0f;
    GLI_vEndWorldSprites();
    p_stGlobals->hCurrentMaterial = AGO_g_TobyMaterial;
    p_stGlobals->hCurrentMaterial->ulMaterialType = ~GLI_C_lIsTestingBackface;
    p_stGlobals->lDrawModeMask = ~GLI_C_lIsTestingBackface;
    p_stGlobals->lCurrentDrawMask = ~GLI_C_lIsTestingBackface;
    GLI_vBeginDrawState();
    GLI_vPrepareMaterial();
    p_stGlobals->xTextureDontAcceptFog = TRUE;
    if (p_stGlobals->lClippingModeMask & GLI_C_lIsSorted)
    {
        GLI_vSetZWriteOfMaterial();
        GLI_vSetMaterialStatesOfSortedElement();
    }
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &GLI_g_stIdentityMatrix)))
        return;
    for (i = 0; i < TOBY_C_ulNbTobies; i++)
    {
        p_stToby = &Toby_g_Container->pTobies[i];
        if (p_stToby->pSegments && MTH_M_bDifferent(p_stToby->fTransparency, 0.0f))
            p_stGlobals->xGlobalAlpha = p_stToby->fTransparency;
        for (j = 0; j < p_stToby->NbActualSegments; j++)
            TOBY_vDrawSegment(&p_stToby->pSegments[j]);
    }
}
