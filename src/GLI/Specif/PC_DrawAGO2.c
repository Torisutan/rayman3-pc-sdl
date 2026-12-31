#include "GLI.h"
#include "AI.h"
#include "HMU.h"
#include "SPO.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GEO.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/GLI_Drivers.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GAM.h"
#include "MTH.h"
#include "MAT.h"
#include "ago.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawAGO2.h"
#include "GLI/Specif/PC_DrawMat.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Quads.h"

#define C_Quads 2000


__inline MTH_tdxReal GLI_xRandom(MTH_tdxReal xMin, MTH_tdxReal xMax)
{
    return xMin + (xMax - xMin) * (float)rand() * (1.0f / RAND_MAX);
}

void GLI_v_StartDrawingRain(struct GLD_tdstViewportAttributes_ *pViewport)
{
    struct GLI_tdstMatrix_ stMatrix;

    stMatrix.a4_a4_x[0][1] = stMatrix.a4_a4_x[0][2] = stMatrix.a4_a4_x[0][3] = stMatrix.a4_a4_x[1][0] = stMatrix.a4_a4_x[1][2] = stMatrix.a4_a4_x[1][3] = 0.0f;
    stMatrix.a4_a4_x[2][0] = stMatrix.a4_a4_x[2][1] = stMatrix.a4_a4_x[2][3] = stMatrix.a4_a4_x[3][0] = stMatrix.a4_a4_x[3][1] = stMatrix.a4_a4_x[3][2] = 0.0f;
    stMatrix.a4_a4_x[0][0] = stMatrix.a4_a4_x[1][1] = stMatrix.a4_a4_x[2][2] = stMatrix.a4_a4_x[3][3] = 1.0f;
    GLI_g_p_stDriver->vSetTransform(GLI_E_TransformWorld, &stMatrix);
    if (GLI_g_p_stQuadVertexBuffer == NULL)
        GLI_g_p_stQuadVertexBuffer = GLI_p_stCreateQuadVertexBuffer(C_Quads);
    if (GLI_g_p_stQuadIndexBuffer == NULL)
        GLI_g_p_stQuadIndexBuffer = GLI_p_stCreateQuadIndexBuffer(C_Quads);
    if (GLI_g_hQuadMaterial == NULL)
        GLI_xCreateMaterial(&GLI_g_hQuadMaterial);
    if (GLI_g_p_stQuadVertexBuffer != NULL && SUCCEEDED(GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertices, D3DLOCK_DISCARD)))
        GLI_g_p_stQuadVertex = GLI_g_p_stQuadVertices;
    else
        GLI_g_p_stQuadVertices = NULL;
}

void GLI_v_StopDrawingRain(struct GLD_tdstViewportAttributes_ *pViewport)
{
    if (GLI_g_ulNbQuadVertices > 0)
    {
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, 0);
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
        GLI_g_ulNbQuadVertices = 0;
    }
    else if (GLI_g_p_stQuadVertexBuffer != NULL)                        /* FIX(BUGS.md#74) */
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
}

long GLI_xRefreshAnimatedTextureIfNeeded(ACP_tdxHandleOfMaterial hMaterial)
{
    if (hMaterial != NULL && hMaterial->uwNumberOfDisplayNode > 1)
    {
        GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
        GLI_xRefreshAnimatedTexture(hMaterial);
    }
    return 0;
}

void GLI_v_CalculateVectorsFor3DRain(struct MAT_tdstTransformation_ *p_stInvertedCam, struct MTH3D_tdstVector_ *pDirection, float sx, float sy)
{
    struct MTH3D_tdstVector_ stCross, stFront, stDirection;

    MTH3D_M_vSetVectorElements(&stFront, 0.0f, 0.0f, -1.0f);
    MAT_fn_vApplyOnVector(&stDirection, p_stInvertedCam, &stFront);
    GLI_g_stYVect.xX = pDirection->xX;
    GLI_g_stYVect.xY = pDirection->xY;
    GLI_g_stYVect.xZ = pDirection->xZ;
    MTH3D_M_vNormalizeVector(&GLI_g_stYVect, &GLI_g_stYVect);
    MTH3D_M_vCrossProductVector(&stCross, &GLI_g_stYVect, &stDirection);
    MTH3D_M_vNormalizeVector(&GLI_g_stXVect, &stCross);
    GLI_g_stXVect.xX = GLI_g_stXVect.xX * sx;
    GLI_g_stXVect.xY = GLI_g_stXVect.xY * sx;
    GLI_g_stXVect.xZ = GLI_g_stXVect.xZ * sx;
    GLI_g_stYVect.xX = GLI_g_stYVect.xX * sy;
    GLI_g_stYVect.xY = GLI_g_stYVect.xY * sy;
    GLI_g_stYVect.xZ = GLI_g_stYVect.xZ * sy;
}

void GLI_vDisplaySerialParticleRain(struct GLD_tdstViewportAttributes_ *pViewport, struct AGO2_RainParticle_ *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy)
{
    struct MAT_tdstTransformation_ InvertedCam;
    MTH_tdxReal xAxisXX, xAxisXY, xAxisXZ;
    MTH_tdxReal xAxisZX, xAxisZY, xAxisZZ;
    MTH_tdxReal xX, xY, xZ;
    unsigned long ulColor;
    long i;

    GLI_BIG_GLOBALS->hCurrentMaterial = pMaterial;
    GLI_vSetMaterialStatesOfWorldSprites();
    if (GLI_g_p_stQuadVertexBuffer == NULL)
        GLI_g_p_stQuadVertexBuffer = GLI_p_stCreateQuadVertexBuffer(C_Quads);
    if (GLI_g_p_stQuadIndexBuffer == NULL)
        GLI_g_p_stQuadIndexBuffer = GLI_p_stCreateQuadIndexBuffer(C_Quads);
    if (GLI_g_hQuadMaterial == NULL)
        GLI_xCreateMaterial(&GLI_g_hQuadMaterial);
    GLI_v_CalculateInverseCamMat(&InvertedCam, pViewport);
    GLI_v_CalculateVectorsFor3DRain(&InvertedCam, (struct MTH3D_tdstVector_ *)&pParticleArray->Direction, sx, sy);
    xAxisXX = GLI_g_stXVect.xX;
    xAxisXY = GLI_g_stXVect.xY;
    xAxisXZ = GLI_g_stXVect.xZ;
    xAxisZX = GLI_g_stYVect.xX;
    xAxisZY = GLI_g_stYVect.xY;
    xAxisZZ = GLI_g_stYVect.xZ;
    if (GLI_g_p_stQuadVertices == NULL)
        return;
    for (i = NumberOfParticles; i; i--, pParticleArray++)
    {
        if (!pParticleArray->Flags)
        {
            ulColor = ((unsigned long)(unsigned char)(MTH_tdllInteger)pParticleArray->xTransparency << 24) | 0xffffff;
            xX = pParticleArray->Position.xX;
            xY = pParticleArray->Position.xY;
            xZ = pParticleArray->Position.xZ;
            GLI_g_p_stQuadVertex[0].stPosition.xX = xX - xAxisXX - xAxisZX;
            GLI_g_p_stQuadVertex[0].stPosition.xY = xY - xAxisXY - xAxisZY;
            GLI_g_p_stQuadVertex[0].stPosition.xZ = xZ - xAxisXZ - xAxisZZ;
            GLI_g_p_stQuadVertices[0].ulColor = ulColor;
            GLI_g_p_stQuadVertex[0].xU = 1.0f;
            GLI_g_p_stQuadVertex[0].xV = 1.0f;
            GLI_g_p_stQuadVertex[1].stPosition.xX = xX + xAxisXX - xAxisZX;
            GLI_g_p_stQuadVertex[1].stPosition.xY = xY + xAxisXY - xAxisZY;
            GLI_g_p_stQuadVertex[1].stPosition.xZ = xZ + xAxisXZ - xAxisZZ;
            GLI_g_p_stQuadVertices[1].ulColor = ulColor;
            GLI_g_p_stQuadVertex[1].xU = 0.0f;
            GLI_g_p_stQuadVertex[1].xV = 1.0f;
            GLI_g_p_stQuadVertex[2].stPosition.xX = xX + xAxisZX + xAxisXX;
            GLI_g_p_stQuadVertex[2].stPosition.xY = xY + xAxisZY + xAxisXY;
            GLI_g_p_stQuadVertex[2].stPosition.xZ = xZ + xAxisZZ + xAxisXZ;
            GLI_g_p_stQuadVertices[2].ulColor = ulColor;
            GLI_g_p_stQuadVertex[2].xU = 0.0f;
            GLI_g_p_stQuadVertex[2].xV = 0.0f;
            GLI_g_p_stQuadVertex[3].stPosition.xX = xX - xAxisXX + xAxisZX;
            GLI_g_p_stQuadVertex[3].stPosition.xY = xY - xAxisXY + xAxisZY;
            GLI_g_p_stQuadVertex[3].stPosition.xZ = xZ - xAxisXZ + xAxisZZ;
            GLI_g_p_stQuadVertices[3].ulColor = ulColor;
            GLI_g_p_stQuadVertex[3].xU = 1.0f;
            GLI_g_p_stQuadVertex[3].xV = 0.0f;
            GLI_g_p_stQuadVertex += 4;
            GLI_g_p_stQuadVertices += 4;
            GLI_g_ulNbQuadVertices += 4;
        }
        if (GLI_g_ulNbQuadVertices >= C_Quads - 4)
        {
            GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
            if (FAILED(GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertices, D3DLOCK_DISCARD)))
                GLI_g_p_stQuadVertices = NULL;
            GLI_g_p_stQuadVertex = GLI_g_p_stQuadVertices;
            GLI_g_ulNbQuadVertices = 0;
        }
    }
}

void GLI_vDisplaySerialFlow(struct GLD_tdstViewportAttributes_ *pViewport, struct AGO2_RainParticle_ *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy)
{
    struct MAT_tdstTransformation_ InvertedCam;
    MTH_tdxReal xAxisXX, xAxisXY, xAxisXZ;
    MTH_tdxReal xAxisZX, xAxisZY, xAxisZZ;
    MTH_tdxReal xX, xY, xZ;
    unsigned long ulColor;
    long i;

    GLI_BIG_GLOBALS->hCurrentMaterial = pMaterial;
    GLI_vSetMaterialStatesOfWorldSprites();
    GLI_v_CalculateInverseCamMat(&InvertedCam, pViewport);
    xAxisXX = InvertedCam.stTransformMatrix.stCol_0.xX * sx;
    xAxisXY = InvertedCam.stTransformMatrix.stCol_0.xY * sx;
    xAxisXZ = InvertedCam.stTransformMatrix.stCol_0.xZ * sx;
    xAxisZX = InvertedCam.stTransformMatrix.stCol_1.xX * sy;
    xAxisZY = InvertedCam.stTransformMatrix.stCol_1.xY * sy;
    xAxisZZ = InvertedCam.stTransformMatrix.stCol_1.xZ * sy;
    if (GLI_g_p_stQuadVertices != NULL)
    {
        for (i = NumberOfParticles; i; i--, pParticleArray++)
        {
            if (!pParticleArray->Flags)
            {
                ulColor = ((unsigned long)(unsigned char)(MTH_tdllInteger)pParticleArray->xTransparency << 24) | 0xffffff;
                xX = pParticleArray->Position.xX;
                xY = pParticleArray->Position.xY;
                xZ = pParticleArray->Position.xZ;
                GLI_g_p_stQuadVertex[0].stPosition.xX = xX - xAxisXX - xAxisZX;
                GLI_g_p_stQuadVertex[0].stPosition.xY = xY - xAxisXY - xAxisZY;
                GLI_g_p_stQuadVertex[0].stPosition.xZ = xZ - xAxisXZ - xAxisZZ;
                GLI_g_p_stQuadVertices[0].ulColor = ulColor;
                GLI_g_p_stQuadVertex[0].xU = 1.0f;
                GLI_g_p_stQuadVertex[0].xV = 1.0f;
                GLI_g_p_stQuadVertex[1].stPosition.xX = xX + xAxisXX - xAxisZX;
                GLI_g_p_stQuadVertex[1].stPosition.xY = xY + xAxisXY - xAxisZY;
                GLI_g_p_stQuadVertex[1].stPosition.xZ = xZ + xAxisXZ - xAxisZZ;
                GLI_g_p_stQuadVertices[1].ulColor = ulColor;
                GLI_g_p_stQuadVertex[1].xU = 0.0f;
                GLI_g_p_stQuadVertex[1].xV = 1.0f;
                GLI_g_p_stQuadVertex[2].stPosition.xX = xX + xAxisZX + xAxisXX;
                GLI_g_p_stQuadVertex[2].stPosition.xY = xY + xAxisZY + xAxisXY;
                GLI_g_p_stQuadVertex[2].stPosition.xZ = xZ + xAxisZZ + xAxisXZ;
                GLI_g_p_stQuadVertices[2].ulColor = ulColor;
                GLI_g_p_stQuadVertex[2].xU = 0.0f;
                GLI_g_p_stQuadVertex[2].xV = 0.0f;
                GLI_g_p_stQuadVertex[3].stPosition.xX = xX - xAxisXX + xAxisZX;
                GLI_g_p_stQuadVertex[3].stPosition.xY = xY - xAxisXY + xAxisZY;
                GLI_g_p_stQuadVertex[3].stPosition.xZ = xZ - xAxisXZ + xAxisZZ;
                GLI_g_p_stQuadVertices[3].ulColor = ulColor;
                GLI_g_p_stQuadVertex[3].xU = 1.0f;
                GLI_g_p_stQuadVertex[3].xV = 0.0f;
                GLI_g_p_stQuadVertex += 4;
                GLI_g_p_stQuadVertices += 4;
                GLI_g_ulNbQuadVertices += 4;
            }
            if (GLI_g_ulNbQuadVertices >= C_Quads - 4)
            {
                GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
                GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
                GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, 0);
                GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
                GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
                if (FAILED(GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertices, D3DLOCK_DISCARD)))
                    GLI_g_p_stQuadVertices = NULL;
                GLI_g_p_stQuadVertex = GLI_g_p_stQuadVertices;
                GLI_g_ulNbQuadVertices = 0;
            }
        }
        if (GLI_g_ulNbQuadVertices > 0)
        {
            GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
            GLI_g_ulNbQuadVertices = 0;
        }
        else
            GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
    }
}

void GLI_v_DisplayLightning(struct GLD_tdstViewportAttributes_ *pViewport, struct MTH3D_tdstVector_ *pDestination, struct MTH3D_tdstVector_ *pSource, ACP_tdxHandleOfMaterial hMaterial, MTH_tdxReal xSize)
{
    struct GLI_tdstMatrix_ stMatrix;
    struct MAT_tdstTransformation_ InvertedCam;
    struct MTH3D_tdstVector_ Pos2, Direction, Direction2, Pos1, DirectionStep, PosCurrent, Pos3;
    unsigned long ulColor, ulBranchColor;
    MTH_tdxReal xAlpha, xLength, Length;
    long i;

    stMatrix.a4_a4_x[0][1] = stMatrix.a4_a4_x[0][2] = stMatrix.a4_a4_x[0][3] = stMatrix.a4_a4_x[1][0] = stMatrix.a4_a4_x[1][2] = stMatrix.a4_a4_x[1][3] = 0.0f;
    stMatrix.a4_a4_x[2][0] = stMatrix.a4_a4_x[2][1] = stMatrix.a4_a4_x[2][3] = stMatrix.a4_a4_x[3][0] = stMatrix.a4_a4_x[3][1] = stMatrix.a4_a4_x[3][2] = 0.0f;
    stMatrix.a4_a4_x[0][0] = stMatrix.a4_a4_x[1][1] = stMatrix.a4_a4_x[2][2] = stMatrix.a4_a4_x[3][3] = 1.0f;
    GLI_g_p_stDriver->vSetTransform(GLI_E_TransformWorld, &stMatrix);
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_vSetMaterialStatesOfWorldSprites();
    if (GLI_g_p_stQuadVertexBuffer == NULL)
        GLI_g_p_stQuadVertexBuffer = GLI_p_stCreateQuadVertexBuffer(C_Quads);
    if (GLI_g_p_stQuadIndexBuffer == NULL)
        GLI_g_p_stQuadIndexBuffer = GLI_p_stCreateQuadIndexBuffer(C_Quads);
    if (GLI_g_hQuadMaterial == NULL)
        GLI_xCreateMaterial(&GLI_g_hQuadMaterial);
    if (GLI_g_p_stQuadVertexBuffer != NULL && SUCCEEDED(GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertices, D3DLOCK_DISCARD)))
        GLI_g_p_stQuadVertex = GLI_g_p_stQuadVertices;
    else
    {
        GLI_g_p_stQuadVertices = NULL;
        return;
    }
    MTH3D_M_vSubVector(&Direction, pDestination, pSource);
    MTH3D_M_vCopyVector(&DirectionStep, &Direction);
    DirectionStep.xX *= 1.0f / 7.0f;
    DirectionStep.xY *= 1.0f / 7.0f;
    DirectionStep.xZ *= 1.0f / 7.0f;
    xLength = MTH_M_xSqrt(MTH3D_M_xSqrVector(&Direction));
    Length = xLength * (1.0f / 14.0f);
    MTH3D_M_vDivScalarVector(&Direction, &Direction, xLength);
    GLI_v_CalculateInverseCamMat(&InvertedCam, pViewport);
    MTH3D_M_vCopyVector(&Pos1, pSource);
    MTH3D_M_vCopyVector(&PosCurrent, pSource);
    xAlpha = FLOAT_RANGED_RANDOM(0.0f, 255.0f);
    GLI_BIG_GLOBALS->xGlobalAlpha = xAlpha * (1.0f / 255.0f);
    ulColor = ((unsigned long)(unsigned char)(MTH_tdllInteger)xAlpha << 24) | 0xffffff;
    ulBranchColor = ((unsigned long)(unsigned char)(MTH_tdllInteger)(xAlpha * 0.1f) << 24) | 0xffffff;
    for (i = 0; i < 7; i++)
    {
        MTH3D_M_vAddVector(&Pos2, &PosCurrent, &DirectionStep);
        MTH3D_M_vCopyVector(&PosCurrent, &Pos2);
        if (i != 6)
        {
            Pos2.xX += FLOAT_RANGED_RANDOM(-Length, Length);
            Pos2.xY += FLOAT_RANGED_RANDOM(-Length, Length);
        }
        MTH3D_M_vSubVector(&Direction2, &Pos2, &Pos1);
        MTH3D_M_vNormalizeVector(&Direction2, &Direction2);
        GLI_v_CalculateVectorsFor3DRain(&InvertedCam, &Direction2, xSize, 1.0f);
        GLI_g_p_stQuadVertex[0].stPosition.xX = Pos1.xX - GLI_g_stXVect.xX;
        GLI_g_p_stQuadVertex[0].stPosition.xY = Pos1.xY - GLI_g_stXVect.xY;
        GLI_g_p_stQuadVertex[0].stPosition.xZ = Pos1.xZ - GLI_g_stXVect.xZ;
        GLI_g_p_stQuadVertices[0].ulColor = ulColor;
        GLI_g_p_stQuadVertex[0].xU = 0.0f;
        GLI_g_p_stQuadVertex[0].xV = 0.0f;
        GLI_g_p_stQuadVertex[1].stPosition.xX = Pos1.xX + GLI_g_stXVect.xX;
        GLI_g_p_stQuadVertex[1].stPosition.xY = Pos1.xY + GLI_g_stXVect.xY;
        GLI_g_p_stQuadVertex[1].stPosition.xZ = Pos1.xZ + GLI_g_stXVect.xZ;
        GLI_g_p_stQuadVertices[1].ulColor = ulColor;
        GLI_g_p_stQuadVertex[1].xU = 1.0f;
        GLI_g_p_stQuadVertex[1].xV = 0.0f;
        GLI_g_p_stQuadVertex[2].stPosition.xX = Pos2.xX + GLI_g_stXVect.xX;
        GLI_g_p_stQuadVertex[2].stPosition.xY = Pos2.xY + GLI_g_stXVect.xY;
        GLI_g_p_stQuadVertex[2].stPosition.xZ = Pos2.xZ + GLI_g_stXVect.xZ;
        GLI_g_p_stQuadVertices[2].ulColor = ulColor;
        GLI_g_p_stQuadVertex[2].xU = 1.0f;
        GLI_g_p_stQuadVertex[2].xV = 1.0f;
        GLI_g_p_stQuadVertex[3].stPosition.xX = Pos2.xX - GLI_g_stXVect.xX;
        GLI_g_p_stQuadVertex[3].stPosition.xY = Pos2.xY - GLI_g_stXVect.xY;
        GLI_g_p_stQuadVertex[3].stPosition.xZ = Pos2.xZ - GLI_g_stXVect.xZ;
        GLI_g_p_stQuadVertices[3].ulColor = ulColor;
        GLI_g_p_stQuadVertex[3].xU = 0.0f;
        GLI_g_p_stQuadVertex[3].xV = 1.0f;
        GLI_g_p_stQuadVertex += 4;
        GLI_g_p_stQuadVertices += 4;
        GLI_g_ulNbQuadVertices += 4;
        if (i != 6)
        {
            MTH3D_M_vCopyVector(&Pos3, &Pos2);
            Pos3.xX += FLOAT_RANGED_RANDOM(-2.0f * Length, 2.0f * Length);
            Pos3.xY += FLOAT_RANGED_RANDOM(-2.0f * Length, 2.0f * Length);
            Pos3.xZ += FLOAT_RANGED_RANDOM(-2.0f * Length, -Length);
            GLI_g_p_stQuadVertex[0].stPosition.xX = Pos2.xX - GLI_g_stXVect.xX;
            GLI_g_p_stQuadVertex[0].stPosition.xY = Pos2.xY - GLI_g_stXVect.xY;
            GLI_g_p_stQuadVertex[0].stPosition.xZ = Pos2.xZ - GLI_g_stXVect.xZ;
            GLI_g_p_stQuadVertices[0].ulColor = ulColor;
            GLI_g_p_stQuadVertex[0].xU = 0.0f;
            GLI_g_p_stQuadVertex[0].xV = 0.0f;
            GLI_g_p_stQuadVertex[1].stPosition.xX = Pos2.xX + GLI_g_stXVect.xX;
            GLI_g_p_stQuadVertex[1].stPosition.xY = Pos2.xY + GLI_g_stXVect.xY;
            GLI_g_p_stQuadVertex[1].stPosition.xZ = Pos2.xZ + GLI_g_stXVect.xZ;
            GLI_g_p_stQuadVertices[1].ulColor = ulColor;
            GLI_g_p_stQuadVertex[1].xU = 1.0f;
            GLI_g_p_stQuadVertex[1].xV = 0.0f;
            GLI_g_p_stQuadVertex[2].stPosition.xX = Pos3.xX + GLI_g_stXVect.xX;
            GLI_g_p_stQuadVertex[2].stPosition.xY = Pos3.xY + GLI_g_stXVect.xY;
            GLI_g_p_stQuadVertex[2].stPosition.xZ = Pos3.xZ + GLI_g_stXVect.xZ;
            GLI_g_p_stQuadVertices[2].ulColor = ulBranchColor;
            GLI_g_p_stQuadVertex[2].xU = 1.0f;
            GLI_g_p_stQuadVertex[2].xV = 1.0f;
            GLI_g_p_stQuadVertex[3].stPosition.xX = Pos3.xX - GLI_g_stXVect.xX;
            GLI_g_p_stQuadVertex[3].stPosition.xY = Pos3.xY - GLI_g_stXVect.xY;
            GLI_g_p_stQuadVertex[3].stPosition.xZ = Pos3.xZ - GLI_g_stXVect.xZ;
            GLI_g_p_stQuadVertices[3].ulColor = ulBranchColor;
            GLI_g_p_stQuadVertex[3].xU = 0.0f;
            GLI_g_p_stQuadVertex[3].xV = 1.0f;
            GLI_g_p_stQuadVertex += 4;
            GLI_g_p_stQuadVertices += 4;
            GLI_g_ulNbQuadVertices += 4;
        }
        MTH3D_M_vCopyVector(&Pos1, &Pos2);
        if (GLI_g_ulNbQuadVertices >= C_Quads - 8)
        {
            GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
            if (FAILED(GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertices, D3DLOCK_DISCARD)))
                GLI_g_p_stQuadVertices = NULL;
            GLI_g_p_stQuadVertex = GLI_g_p_stQuadVertices;
            GLI_g_ulNbQuadVertices = 0;
        }
    }
    if (GLI_g_ulNbQuadVertices > 0)
    {
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, 0);
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
        GLI_g_ulNbQuadVertices = 0;
    }
    else
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
}

void GLI_vDisplaySerialLeaves(struct GLD_tdstViewportAttributes_ *pViewport, struct AGO2_LeavesParticle_ *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy)
{
    MTH_tdxReal xV1X, xV1Y, xV1Z;
    MTH_tdxReal xV2X, xV2Y, xV2Z;
    MTH_tdxReal xX, xY, xZ;
    unsigned long ulColor;
    long i;

    GLI_BIG_GLOBALS->hCurrentMaterial = pMaterial;
    GLI_vSetMaterialStatesOfWorldSprites();
    for (i = NumberOfParticles; i; i--, pParticleArray++)
    {
        if (!pParticleArray->Flags)
        {
            ulColor = ((unsigned long)(unsigned char)(MTH_tdllInteger)pParticleArray->xTransparency << 24) | 0xffffff;
            xX = pParticleArray->Position.xX;
            xY = pParticleArray->Position.xY;
            xZ = pParticleArray->Position.xZ;
            xV1X = pParticleArray->UsedV1.xX;
            xV1Y = pParticleArray->UsedV1.xY;
            xV1Z = pParticleArray->UsedV1.xZ;
            xV2X = pParticleArray->UsedV2.xX;
            xV2Y = pParticleArray->UsedV2.xY;
            xV2Z = pParticleArray->UsedV2.xZ;
            GLI_g_p_stQuadVertex[0].stPosition.xX = xX - xV1X - xV2X;
            GLI_g_p_stQuadVertex[0].stPosition.xY = xY - xV1Y - xV2Y;
            GLI_g_p_stQuadVertex[0].stPosition.xZ = xZ - xV1Z - xV2Z;
            GLI_g_p_stQuadVertices[0].ulColor = ulColor;
            GLI_g_p_stQuadVertex[0].xU = 1.0f;
            GLI_g_p_stQuadVertex[0].xV = 1.0f;
            GLI_g_p_stQuadVertex[1].stPosition.xX = xX + xV1X - xV2X;
            GLI_g_p_stQuadVertex[1].stPosition.xY = xY + xV1Y - xV2Y;
            GLI_g_p_stQuadVertex[1].stPosition.xZ = xZ + xV1Z - xV2Z;
            GLI_g_p_stQuadVertices[1].ulColor = ulColor;
            GLI_g_p_stQuadVertex[1].xU = 0.0f;
            GLI_g_p_stQuadVertex[1].xV = 1.0f;
            GLI_g_p_stQuadVertex[2].stPosition.xX = xV2X + xV1X + xX;
            GLI_g_p_stQuadVertex[2].stPosition.xY = xV2Y + xV1Y + xY;
            GLI_g_p_stQuadVertex[2].stPosition.xZ = xV2Z + xV1Z + xZ;
            GLI_g_p_stQuadVertices[2].ulColor = ulColor;
            GLI_g_p_stQuadVertex[2].xU = 0.0f;
            GLI_g_p_stQuadVertex[2].xV = 0.0f;
            GLI_g_p_stQuadVertex[3].stPosition.xX = xX - xV1X + xV2X;
            GLI_g_p_stQuadVertex[3].stPosition.xY = xY - xV1Y + xV2Y;
            GLI_g_p_stQuadVertex[3].stPosition.xZ = xZ - xV1Z + xV2Z;
            GLI_g_p_stQuadVertices[3].ulColor = ulColor;
            GLI_g_p_stQuadVertex[3].xU = 1.0f;
            GLI_g_p_stQuadVertex[3].xV = 0.0f;
            GLI_g_p_stQuadVertex += 4;
            GLI_g_p_stQuadVertices += 4;
            GLI_g_ulNbQuadVertices += 4;
        }
        if (GLI_g_ulNbQuadVertices >= C_Quads - 4)
        {
            GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
            if (FAILED(GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertices, D3DLOCK_DISCARD)))
                GLI_g_p_stQuadVertices = NULL;
            GLI_g_p_stQuadVertex = GLI_g_p_stQuadVertices;
            GLI_g_ulNbQuadVertices = 0;
        }
    }
    if (GLI_g_ulNbQuadVertices > 0)
    {
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, 0);
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
        GLI_g_ulNbQuadVertices = 0;
    }
    else
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
}

void GLI_vDisplaySerialBees(struct GLD_tdstViewportAttributes_ *pViewport, struct AGO2_BeeParticle_ *_pParticleArray_, int NumberOfParticles, void *pMaterial, void *pMaterial2, float sx, float sy)
{
    struct MAT_tdstTransformation_ InvertedCam;
    struct MTH3D_tdstVector_ stUp, stCross;
    struct AGO2_BeeParticle_ *pParticleArray;
    float PosX, PosY, PosZ;
    float XVX, XVY, XVZ;
    float YVX, YVY, YVZ;
    MTH_tdxReal xRnd;
    int i;

    GLI_BIG_GLOBALS->hCurrentMaterial = pMaterial2;
    GLI_vSetMaterialStatesOfWorldSprites();
    GLI_v_StartDrawingRain(pViewport);
    GLI_v_CalculateInverseCamMat(&InvertedCam, pViewport);
    XVX = InvertedCam.stTransformMatrix.stCol_0.xX * sx;
    XVY = InvertedCam.stTransformMatrix.stCol_0.xY * sx;
    XVZ = InvertedCam.stTransformMatrix.stCol_0.xZ * sx;
    YVX = InvertedCam.stTransformMatrix.stCol_1.xX * sy;
    YVY = InvertedCam.stTransformMatrix.stCol_1.xY * sy;
    YVZ = InvertedCam.stTransformMatrix.stCol_1.xZ * sy;
    pParticleArray = _pParticleArray_;
    for (i = NumberOfParticles; i; i--, pParticleArray++)
    {
        if (pParticleArray->Flags == 0)
        {
            PosX = pParticleArray->Position.xX;
            PosY = pParticleArray->Position.xY;
            PosZ = pParticleArray->Position.xZ;
            GLI_g_p_stQuadVertex[0].stPosition.xX = PosX - XVX - YVX;
            GLI_g_p_stQuadVertex[0].stPosition.xY = PosY - XVY - YVY;
            GLI_g_p_stQuadVertex[0].stPosition.xZ = PosZ - XVZ - YVZ;
            GLI_g_p_stQuadVertices[0].ulColor = 0xffffffff;
            GLI_g_p_stQuadVertex[0].xU = 1.0f;
            GLI_g_p_stQuadVertex[0].xV = 1.0f;
            GLI_g_p_stQuadVertex[1].stPosition.xX = PosX + XVX - YVX;
            GLI_g_p_stQuadVertex[1].stPosition.xY = PosY + XVY - YVY;
            GLI_g_p_stQuadVertex[1].stPosition.xZ = PosZ + XVZ - YVZ;
            GLI_g_p_stQuadVertices[1].ulColor = 0xffffffff;
            GLI_g_p_stQuadVertex[1].xU = 0.0f;
            GLI_g_p_stQuadVertex[1].xV = 1.0f;
            GLI_g_p_stQuadVertex[2].stPosition.xX = PosX + YVX + XVX;
            GLI_g_p_stQuadVertex[2].stPosition.xY = PosY + YVY + XVY;
            GLI_g_p_stQuadVertex[2].stPosition.xZ = PosZ + YVZ + XVZ;
            GLI_g_p_stQuadVertices[2].ulColor = 0xffffffff;
            GLI_g_p_stQuadVertex[2].xU = 0.0f;
            GLI_g_p_stQuadVertex[2].xV = 0.0f;
            GLI_g_p_stQuadVertex[3].stPosition.xX = PosX - XVX + YVX;
            GLI_g_p_stQuadVertex[3].stPosition.xY = PosY - XVY + YVY;
            GLI_g_p_stQuadVertex[3].stPosition.xZ = PosZ - XVZ + YVZ;
            GLI_g_p_stQuadVertices[3].ulColor = 0xffffffff;
            GLI_g_p_stQuadVertex[3].xU = 1.0f;
            GLI_g_p_stQuadVertex[3].xV = 0.0f;
            GLI_g_p_stQuadVertex += 4;
            GLI_g_p_stQuadVertices += 4;
            GLI_g_ulNbQuadVertices += 4;
        }
        if (GLI_g_ulNbQuadVertices >= C_Quads - 4)
        {
            GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
            if (FAILED(GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertices, D3DLOCK_DISCARD)))
                GLI_g_p_stQuadVertices = NULL;
            GLI_g_p_stQuadVertex = GLI_g_p_stQuadVertices;
            GLI_g_ulNbQuadVertices = 0;
        }
    }
    if (GLI_g_ulNbQuadVertices > 0)
    {
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, 0);
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
        GLI_g_ulNbQuadVertices = 0;
    }
    else
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
    GLI_v_StopDrawingRain(pViewport);

    GLI_BIG_GLOBALS->hCurrentMaterial = pMaterial;
    GLI_vSetMaterialStatesOfWorldSprites();
    GLI_v_StartDrawingRain(pViewport);
    stUp.xX = 0.0f;
    stUp.xY = 0.0f;
    stUp.xZ = -1.0f;
    pParticleArray = _pParticleArray_;
    for (i = NumberOfParticles; i; i--, pParticleArray++)
    {
        if (pParticleArray->Flags == 0)
        {
            PosX = pParticleArray->Position.xX;
            PosY = pParticleArray->Position.xY;
            PosZ = pParticleArray->Position.xZ;
            MTH3D_M_vCrossProductVector(&stCross, (struct MTH3D_tdstVector_ *)&pParticleArray->PreviousPosition, &stUp);
            xRnd = GLI_xRandom(-1.0f * sx, sx);
            XVX = pParticleArray->Direction.xX * sx;
            XVY = pParticleArray->Direction.xY * sx;
            XVZ = pParticleArray->Direction.xZ * sx;
            stCross.xX = stCross.xX * sx * 3.0f;
            stCross.xY = stCross.xY * sx * 3.0f;
            stCross.xZ = stCross.xZ * sx * 3.0f;
            GLI_g_p_stQuadVertex[0].stPosition.xX = PosX - XVX;
            GLI_g_p_stQuadVertex[0].stPosition.xY = PosY - XVY;
            GLI_g_p_stQuadVertex[0].stPosition.xZ = PosZ - XVZ;
            GLI_g_p_stQuadVertices[0].ulColor = 0xffffffff;
            GLI_g_p_stQuadVertex[0].xU = 1.0f;
            GLI_g_p_stQuadVertex[0].xV = 1.0f;
            GLI_g_p_stQuadVertex[1].stPosition.xX = PosX + XVX;
            GLI_g_p_stQuadVertex[1].stPosition.xY = PosY + XVY;
            GLI_g_p_stQuadVertex[1].stPosition.xZ = PosZ + XVZ;
            GLI_g_p_stQuadVertices[1].ulColor = 0xffffffff;
            GLI_g_p_stQuadVertex[1].xU = 0.0f;
            GLI_g_p_stQuadVertex[1].xV = 1.0f;
            GLI_g_p_stQuadVertex[2].stPosition.xX = stCross.xX + PosX + XVX;
            GLI_g_p_stQuadVertex[2].stPosition.xY = stCross.xY + PosY + XVY;
            GLI_g_p_stQuadVertex[2].stPosition.xZ = stCross.xZ + xRnd + PosZ + XVZ;
            GLI_g_p_stQuadVertices[2].ulColor = 0xffffffff;
            GLI_g_p_stQuadVertex[2].xU = 0.0f;
            GLI_g_p_stQuadVertex[2].xV = 0.0f;
            GLI_g_p_stQuadVertex[3].stPosition.xX = PosX - XVX + stCross.xX;
            GLI_g_p_stQuadVertex[3].stPosition.xY = PosY - XVY + stCross.xY;
            GLI_g_p_stQuadVertex[3].stPosition.xZ = PosZ - XVZ + stCross.xZ + xRnd;
            GLI_g_p_stQuadVertices[3].ulColor = 0xffffffff;
            GLI_g_p_stQuadVertex[3].xU = 1.0f;
            GLI_g_p_stQuadVertex[3].xV = 0.0f;
            GLI_g_p_stQuadVertex += 4;
            GLI_g_p_stQuadVertices += 4;
            GLI_g_ulNbQuadVertices += 4;
            GLI_g_p_stQuadVertex[0].stPosition.xX = PosX - XVX;
            GLI_g_p_stQuadVertex[0].stPosition.xY = PosY - XVY;
            GLI_g_p_stQuadVertex[0].stPosition.xZ = PosZ - XVZ;
            GLI_g_p_stQuadVertices[0].ulColor = 0xffffffff;
            GLI_g_p_stQuadVertex[0].xU = 1.0f;
            GLI_g_p_stQuadVertex[0].xV = 1.0f;
            GLI_g_p_stQuadVertex[1].stPosition.xX = PosX + XVX;
            GLI_g_p_stQuadVertex[1].stPosition.xY = PosY + XVY;
            GLI_g_p_stQuadVertex[1].stPosition.xZ = PosZ + XVZ;
            GLI_g_p_stQuadVertices[1].ulColor = 0xffffffff;
            GLI_g_p_stQuadVertex[1].xU = 0.0f;
            GLI_g_p_stQuadVertex[1].xV = 1.0f;
            GLI_g_p_stQuadVertex[2].stPosition.xX = PosX + XVX - stCross.xX;
            GLI_g_p_stQuadVertex[2].stPosition.xY = PosY + XVY - stCross.xY;
            GLI_g_p_stQuadVertex[2].stPosition.xZ = PosZ + XVZ - stCross.xZ + xRnd;
            GLI_g_p_stQuadVertices[2].ulColor = 0xffffffff;
            GLI_g_p_stQuadVertex[2].xU = 0.0f;
            GLI_g_p_stQuadVertex[2].xV = 0.0f;
            GLI_g_p_stQuadVertex[3].stPosition.xX = PosX - XVX - stCross.xX;
            GLI_g_p_stQuadVertex[3].stPosition.xY = PosY - XVY - stCross.xY;
            GLI_g_p_stQuadVertex[3].stPosition.xZ = PosZ - XVZ - stCross.xZ + xRnd;
            GLI_g_p_stQuadVertices[3].ulColor = 0xffffffff;
            GLI_g_p_stQuadVertex[3].xU = 1.0f;
            GLI_g_p_stQuadVertex[3].xV = 0.0f;
            GLI_g_p_stQuadVertex += 4;
            GLI_g_p_stQuadVertices += 4;
            GLI_g_ulNbQuadVertices += 4;
        }
        if (GLI_g_ulNbQuadVertices >= C_Quads - 8)
        {
            GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
            if (FAILED(GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertices, D3DLOCK_DISCARD)))
                GLI_g_p_stQuadVertices = NULL;
            GLI_g_p_stQuadVertex = GLI_g_p_stQuadVertices;
            GLI_g_ulNbQuadVertices = 0;
        }
    }
    if (GLI_g_ulNbQuadVertices > 0)
    {
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, 0);
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
        GLI_g_ulNbQuadVertices = 0;
    }
    else
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
    GLI_v_StopDrawingRain(pViewport);
}
