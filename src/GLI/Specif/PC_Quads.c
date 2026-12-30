#include "GLI.h"
#include "AI.h"
#include "HMU.h"
#include "SPO.h"
#include <string.h>
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GEO.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GAM.h"
#include "MTH.h"
#include "MAT.h"

#include "MTH.h"

#include "GMT.h"
#include "ISI.h"
#include "MTH.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawMat.h"
#include "GLI/Specif/PC_Quads.h"
#include "GLI/Specif/PC_DrawBuf.h"
#include "ago/AGO_pub.h"
#include "COL/CsSphElt.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_HatchLines.h"
#include "GLI/Specif/PC_ShadowVol.h"
#include "ago/AGO2.h"

#define C_HatchLines 8192
#define GLI_M_vGetVertexColor(_i) \
{ \
    xR = (float)p_stRLI->xRed * (1.0f / 255.0f); \
    xG = (float)p_stRLI->xGreen * (1.0f / 255.0f); \
    xB = (float)p_stRLI->xBlue * (1.0f / 255.0f); \
    if (*(long *)&xR & 0x80000000) \
        xR = 0.0f; \
    if (*(long *)&xG & 0x80000000) \
        xG = 0.0f; \
    if (*(long *)&xB & 0x80000000) \
        xB = 0.0f; \
    xL = (MTH_M_xMax(xR, MTH_M_xMax(xG, xB)) + MTH_M_xMin(xR, MTH_M_xMin(xG, xB))) * 0.25f; \
    if (xL <= 0.5f) \
        xCoef = GLI_g_a_xLightMap[-(long)(xL * -255.0f)]; \
    else \
        xCoef = 1.0f; \
    stTriangle.a3_xColor[_i][0] = xR * xCoef * xR; \
    stTriangle.a3_xColor[_i][1] = xG * xCoef * xG; \
    stTriangle.a3_xColor[_i][2] = xB * xCoef * xB; \
    stTriangle.a3_xColor[_i][3] = ((float)p_stRLI->xAlpha * (1.0f / 255.0f) + 1.0f) * xAlpha; \
    M_vClampColor(stTriangle.a3_xColor[_i][0]); \
    M_vClampColor(stTriangle.a3_xColor[_i][1]); \
    M_vClampColor(stTriangle.a3_xColor[_i][2]); \
    M_vClampColor(stTriangle.a3_xColor[_i][3]); \
}
#define M_vClampColor(_x) if ((_x) < 0.0f) (_x) = 0.0f; else if ((_x) > 1.0f) (_x) = 1.0f
unsigned long            DAT_005bfb14 = 1;
unsigned long            DAT_00637db4;
unsigned long            DAT_00637db8;
unsigned long            DAT_00637da4;
unsigned long            DAT_00637dcc;

#define C_Quads 2000

unsigned long            DAT_005bfb10 = 10000;
unsigned long            DAT_00637db0;
unsigned long            GLI_g_ulNbQuadVertices;
IDirect3DVertexBuffer8  *GLI_g_p_stQuadVertexBuffer;
IDirect3DIndexBuffer8   *GLI_g_p_stQuadIndexBuffer;
struct GLI_tdstMaterial_ *GLI_g_hQuadMaterial;
GLI_tdstSpriteVertex    *GLI_g_p_stQuadVertex;
GLI_tdstSpriteVertex    *GLI_g_p_stQuadVertices;
struct MTH3D_tdstVector_ GLI_g_stXVect;
struct MTH3D_tdstVector_ GLI_g_stYVect;
struct GLI_tdstCamera_  *GLI_g_p_stCurrentCam;
struct GLD_tdstViewportAttributes_ *GLI_g_p_stCurrentViewport;


void FUN_0048cb60(void *p_vUnused, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, long lUnused)
{
    struct MAT_tdstTransformation_ stInverse;

    if (GLI_g_p_stQuadVertexBuffer == NULL)
        GLI_g_p_stQuadVertexBuffer = GLI_p_stCreateQuadVertexBuffer(C_Quads);
    if (GLI_g_p_stQuadIndexBuffer == NULL)
        GLI_g_p_stQuadIndexBuffer = GLI_p_stCreateQuadIndexBuffer(C_Quads);
    if (GLI_g_hQuadMaterial == NULL)
        GLI_xCreateMaterial(&GLI_g_hQuadMaterial);
    *GLI_g_hQuadMaterial = *GLI_BIG_GLOBALS->hCurrentMaterial;
    GLI_g_hQuadMaterial->a_stMultiMaterial[0].a2_fDynamicTrans[0] = 0.0f;
    GLI_g_hQuadMaterial->a_stMultiMaterial[0].a2_fDynamicTrans[1] = 0.0f;
    GLI_BIG_GLOBALS->hCurrentMaterial = GLI_g_hQuadMaterial;
    GLI_BIG_GLOBALS->p_vLightMapCoordinates = NULL;
    GLI_vSetMaterialStatesOfWorldSprites();
    GLI_g_p_stCurrentCam = ((struct GLI_tdstSpecificAttributesFor3D_ *)p_stVpt->p_vSpecificToXD)->p_stCam;
    MAT_fn_vCompose(&stInverse, &GLI_g_p_stCurrentCam->stMatrix, GLI_BIG_GLOBALS->gs_st_CurrentMatrix);
    MAT_fn_vFastInvert(&stInverse, &stInverse);
    GLI_g_stXVect.xX = stInverse.stTransformMatrix.stCol_0.xX * xSizeX;
    GLI_g_stXVect.xY = stInverse.stTransformMatrix.stCol_0.xY * xSizeX;
    GLI_g_stXVect.xZ = stInverse.stTransformMatrix.stCol_0.xZ * xSizeX;
    GLI_g_stYVect.xX = stInverse.stTransformMatrix.stCol_1.xX * xSizeY;
    GLI_g_stYVect.xY = stInverse.stTransformMatrix.stCol_1.xY * xSizeY;
    GLI_g_stYVect.xZ = stInverse.stTransformMatrix.stCol_1.xZ * xSizeY;
    if (GLI_g_p_stQuadVertexBuffer != NULL && SUCCEEDED(GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertices, D3DLOCK_DISCARD)))
        GLI_g_p_stQuadVertex = GLI_g_p_stQuadVertices;
    else
        GLI_g_p_stQuadVertices = NULL;
}

__inline void GLI_fn_vAddQuad(struct MTH3D_tdstVector_ *p_stCenter, struct GEO_tdstColor_ *p_stColor)
{
    struct MTH3D_tdstVector_ stInCamera;
    float xAlpha, xDistance;
    unsigned long ulColor;

    MTH4D_M_vMulMatrixVertexWithoutBuffer(&stInCamera, &GLI_g_p_stCurrentCam->stMatrix.stTransformMatrix, p_stCenter);
    xDistance = stInCamera.xZ * stInCamera.xZ;
    xAlpha = p_stColor->xA;
    if (xDistance <= 9.0f)
        return;
    if (xDistance < 25.0f)
        xAlpha = xAlpha * (xDistance - 9.0f) * 0.0625f;
    if (GLI_g_p_stQuadVertices != NULL)
    {
        ulColor = ((((((unsigned long)(long)(xAlpha * 255.0f) << 8) | (long)(p_stColor->xR * 255.0f)) << 8) | (long)(p_stColor->xG * 255.0f)) << 8) | (long)(p_stColor->xB * 255.0f);
        GLI_g_p_stQuadVertex[0].stPosition.xX = p_stCenter->xX - GLI_g_stXVect.xX - GLI_g_stYVect.xX;
        GLI_g_p_stQuadVertex[0].stPosition.xY = p_stCenter->xY - GLI_g_stXVect.xY - GLI_g_stYVect.xY;
        GLI_g_p_stQuadVertex[0].stPosition.xZ = p_stCenter->xZ - GLI_g_stXVect.xZ - GLI_g_stYVect.xZ;
        GLI_g_p_stQuadVertices[0].ulColor = ulColor;
        GLI_g_p_stQuadVertex[0].xU = 0.0f;
        GLI_g_p_stQuadVertex[0].xV = 0.0f;
        GLI_g_p_stQuadVertex[1].stPosition.xX = GLI_g_stXVect.xX + p_stCenter->xX - GLI_g_stYVect.xX;
        GLI_g_p_stQuadVertex[1].stPosition.xY = GLI_g_stXVect.xY + p_stCenter->xY - GLI_g_stYVect.xY;
        GLI_g_p_stQuadVertex[1].stPosition.xZ = GLI_g_stXVect.xZ + p_stCenter->xZ - GLI_g_stYVect.xZ;
        GLI_g_p_stQuadVertices[1].ulColor = ulColor;
        GLI_g_p_stQuadVertex[1].xU = 1.0f;
        GLI_g_p_stQuadVertex[1].xV = 0.0f;
        GLI_g_p_stQuadVertex[2].stPosition.xX = p_stCenter->xX + GLI_g_stXVect.xX + GLI_g_stYVect.xX;
        GLI_g_p_stQuadVertex[2].stPosition.xY = p_stCenter->xY + GLI_g_stXVect.xY + GLI_g_stYVect.xY;
        GLI_g_p_stQuadVertex[2].stPosition.xZ = p_stCenter->xZ + GLI_g_stXVect.xZ + GLI_g_stYVect.xZ;
        GLI_g_p_stQuadVertices[2].ulColor = ulColor;
        GLI_g_p_stQuadVertex[2].xU = 1.0f;
        GLI_g_p_stQuadVertex[2].xV = 1.0f;
        GLI_g_p_stQuadVertex[3].stPosition.xX = p_stCenter->xX - GLI_g_stXVect.xX + GLI_g_stYVect.xX;
        GLI_g_p_stQuadVertex[3].stPosition.xY = p_stCenter->xY - GLI_g_stXVect.xY + GLI_g_stYVect.xY;
        GLI_g_p_stQuadVertex[3].stPosition.xZ = p_stCenter->xZ - GLI_g_stXVect.xZ + GLI_g_stYVect.xZ;
        GLI_g_p_stQuadVertices[3].ulColor = ulColor;
        GLI_g_p_stQuadVertex[3].xU = 0.0f;
        GLI_g_p_stQuadVertex[3].xV = 1.0f;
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

void FUN_0048ccd0(struct GLI_tdstMaterial_ *hMaterial, struct tdstHatchLine_ *d_stParticles, unsigned long ulNbParticles)
{
    float xSizeX, xSizeY;
    unsigned long i;

    xSizeX = hMaterial->stAmbient.xR * 10.0f;
    xSizeY = hMaterial->stAmbient.xG * 10.0f;
    if (xSizeX <= 0.0f)
        xSizeX = 0.01f;
    if (xSizeY <= 0.0f)
        xSizeY = 0.01f;
    FUN_0048cb60(hMaterial, xSizeX, xSizeY, GLI_g_p_stCurrentViewport, 1);
    for (i = 0; i < ulNbParticles; i++)
    {
        struct tdstHatchLine_ *p_stParticle = &d_stParticles[i];
        GLI_fn_vAddQuad((struct MTH3D_tdstVector_ *)p_stParticle->a4_xPoint, (struct GEO_tdstColor_ *)p_stParticle->a4_xColor);
    }
    GLI_v_StopDrawingRain(NULL);
}

void FUN_0048d110(struct MAT_tdstTransformation_ *p_stTransform, struct tdstHatchLine_ *p_stParticle, float xSizeX, float xSizeY)
{
    struct MTH3D_tdstVector_ stCross, stFront, stDirection;

    MTH3D_M_vSetVectorElements(&stFront, 0.0f, 0.0f, -1.0f);
    MAT_fn_vApplyOnVector(&stDirection, p_stTransform, &stFront);
    GLI_g_stYVect.xX = p_stParticle->stAxis.xX;
    GLI_g_stYVect.xY = p_stParticle->stAxis.xY;
    GLI_g_stYVect.xZ = p_stParticle->stAxis.xZ;
    MTH3D_M_vCrossProductVector(&stCross, &GLI_g_stYVect, &stDirection);
    MTH3D_M_vNormalizeVector(&GLI_g_stXVect, &stCross);
    GLI_g_stXVect.xX *= xSizeX;
    GLI_g_stXVect.xY *= xSizeX;
    GLI_g_stXVect.xZ *= xSizeX;
    GLI_g_stYVect.xX *= xSizeY;
    GLI_g_stYVect.xY *= xSizeY;
    GLI_g_stYVect.xZ *= xSizeY;
}

void GLI_v_CalculateInverseCamMat(struct MAT_tdstTransformation_ *p_stInverse, struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    GLI_g_p_stCurrentCam = ((struct GLI_tdstSpecificAttributesFor3D_ *)p_stVpt->p_vSpecificToXD)->p_stCam;
    MAT_fn_vInvert(p_stInverse, &GLI_g_p_stCurrentCam->stMatrix);
}

void FUN_0048d280(struct GLI_tdstMaterial_ *hMaterial, struct tdstHatchLine_ *d_stParticles, unsigned long ulNbParticles)
{
    struct GEO_tdstColor_ stDiffuse;
    struct MAT_tdstTransformation_ stInverse;
    unsigned long ulFrames, ulNbColumns, ulNbRows, ulNbFrames, ulFrame, ulRow, ulColor, i, ulStep;
    float xSizeX, xSizeY, xStepU, xStepV, xU, xV;
    float xSumX, xSumY, xSumZ, xDiffX, xDiffY, xDiffZ;
    float xX, xY, xZ;

    GLI_xGetMaterialDiffuseCoef(hMaterial, &stDiffuse);
    ulFrames = (unsigned long)(MTH_tdllInteger)stDiffuse.xB;
    ulNbColumns = ulFrames & 0xff;
    ulNbRows = (ulFrames >> 8) & 0xff;
    ulNbFrames = (ulFrames >> 16) & 0xff;
    if (ulNbColumns == 0)
        ulNbColumns = 1;
    if (ulNbRows == 0)
        ulNbRows = 1;
    if (ulNbFrames == 0)
        ulNbFrames = 1;
    xStepU = 1.0f / (float)ulNbColumns;
    xStepV = 1.0f / (float)ulNbRows;
    if (ulNbParticles == 0)
        return;
    ulFrame = (unsigned long)(MTH_tdllInteger)(g_ffFrameTime * 20.0f) % ulNbFrames;
    xSizeX = hMaterial->stAmbient.xR * 10.0f;
    xSizeY = hMaterial->stAmbient.xG * 10.0f;
    if (xSizeX <= 0.0f)
        xSizeX = 0.01f;
    if (xSizeY <= 0.0f)
        xSizeY = 0.01f;
    GLI_v_CalculateInverseCamMat(&stInverse, GLI_g_p_stCurrentViewport);
    FUN_0048cb60(hMaterial, xSizeX, xSizeY, GLI_g_p_stCurrentViewport, 1);
    xStepU = -xStepU;
    xStepV = -xStepV;
    xSumX = GLI_g_stXVect.xX + GLI_g_stYVect.xX;
    xSumY = GLI_g_stXVect.xY + GLI_g_stYVect.xY;
    xSumZ = GLI_g_stXVect.xZ + GLI_g_stYVect.xZ;
    xDiffX = GLI_g_stXVect.xX - GLI_g_stYVect.xX;
    xDiffY = GLI_g_stXVect.xY - GLI_g_stYVect.xY;
    xDiffZ = GLI_g_stXVect.xZ - GLI_g_stYVect.xZ;
    ulStep = GLI_g_ulNbHatchTextures;
    for (i = 0; i < ulNbParticles; i += ulStep)
    {
        if (d_stParticles[i].ucType == GLI_C_ucHatchDoubled)
            continue;
        xX = d_stParticles[i].a4_xPoint[0];
        xY = d_stParticles[i].a4_xPoint[1];
        xZ = d_stParticles[i].a4_xPoint[2];
        ulRow = ulFrame / ulNbColumns;
        xU = -((float)(ulFrame - ulRow * ulNbColumns) * xStepU);
        xV = (float)(long)ulRow * xStepV + 1.0f;
        ulFrame++;
        if (ulFrame == ulNbFrames)
            ulFrame = 0;
        ulColor = ((((((unsigned long)(long)(d_stParticles[i].a4_xColor[3] * 255.0f) << 8) | (long)(d_stParticles[i].a4_xColor[0] * 255.0f)) << 8) | (long)(d_stParticles[i].a4_xColor[1] * 255.0f)) << 8) | (long)(d_stParticles[i].a4_xColor[2] * 255.0f);
        GLI_g_p_stQuadVertex[0].stPosition.xX = xX - xSumX;
        GLI_g_p_stQuadVertex[0].stPosition.xY = xY - xSumY;
        GLI_g_p_stQuadVertex[0].stPosition.xZ = xZ - xSumZ;
        GLI_g_p_stQuadVertices[0].ulColor = ulColor;
        GLI_g_p_stQuadVertex[0].xU = xU;
        GLI_g_p_stQuadVertex[0].xV = xV + xStepV;
        GLI_g_p_stQuadVertex[1].stPosition.xX = xX + xDiffX;
        GLI_g_p_stQuadVertex[1].stPosition.xY = xY + xDiffY;
        GLI_g_p_stQuadVertex[1].stPosition.xZ = xZ + xDiffZ;
        GLI_g_p_stQuadVertices[1].ulColor = ulColor;
        GLI_g_p_stQuadVertex[1].xU = xU - xStepU;
        GLI_g_p_stQuadVertex[1].xV = xV + xStepV;
        GLI_g_p_stQuadVertex[2].stPosition.xX = xX + xSumX;
        GLI_g_p_stQuadVertex[2].stPosition.xY = xY + xSumY;
        GLI_g_p_stQuadVertex[2].stPosition.xZ = xZ + xSumZ;
        GLI_g_p_stQuadVertices[2].ulColor = ulColor;
        GLI_g_p_stQuadVertex[2].xU = xU - xStepU;
        GLI_g_p_stQuadVertex[2].xV = xV;
        GLI_g_p_stQuadVertex[3].stPosition.xX = xX - xDiffX;
        GLI_g_p_stQuadVertex[3].stPosition.xY = xY - xDiffY;
        GLI_g_p_stQuadVertex[3].stPosition.xZ = xZ - xDiffZ;
        GLI_g_p_stQuadVertices[3].ulColor = ulColor;
        GLI_g_p_stQuadVertex[3].xU = xU;
        GLI_g_p_stQuadVertex[3].xV = xV;
        GLI_g_p_stQuadVertex += 4;
        GLI_g_p_stQuadVertices += 4;
        GLI_g_ulNbQuadVertices += 4;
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
    GLI_v_StopDrawingRain(NULL);
}

void FUN_0048d760(struct GLI_tdstMaterial_ *hMaterial, struct tdstHatchLine_ *d_stParticles, unsigned long ulNbParticles)
{
    struct MAT_tdstTransformation_ stInverse;
    float xSizeX, xSizeY;
    float xSumX, xSumY, xSumZ, xDiffX, xDiffY, xDiffZ;
    float xX, xY, xZ;
    unsigned long ulColor, i, j, ulStep;
    BOOL bNewAxis;

    if (ulNbParticles == 0)
        return;
    xSizeX = hMaterial->stAmbient.xR * 10.0f;
    xSizeY = hMaterial->stAmbient.xG * 10.0f;
    if (xSizeX <= 0.0f)
        xSizeX = 0.01f;
    if (xSizeY <= 0.0f)
        xSizeY = 0.01f;
    GLI_v_CalculateInverseCamMat(&stInverse, GLI_g_p_stCurrentViewport);
    FUN_0048cb60(hMaterial, xSizeX, xSizeY, GLI_g_p_stCurrentViewport, 1);
    xSumX = 0.0f;
    xSumY = 0.0f;
    xSumZ = 0.0f;
    xDiffX = 0.0f;
    xDiffY = 0.0f;
    xDiffZ = 0.0f;
    bNewAxis = TRUE;
    ulStep = GLI_g_ulNbHatchTextures;
    if (GLI_g_p_stQuadVertices != NULL)
    {
        for (i = 0; i < ulNbParticles; i += ulStep)
        {
            if (bNewAxis)
            {
                bNewAxis = FALSE;
                FUN_0048d110(&stInverse, &d_stParticles[i], xSizeX, xSizeY);
                xSumX = GLI_g_stXVect.xX + GLI_g_stYVect.xX;
                xSumY = GLI_g_stXVect.xY + GLI_g_stYVect.xY;
                xSumZ = GLI_g_stXVect.xZ + GLI_g_stYVect.xZ;
                xDiffX = GLI_g_stXVect.xX - GLI_g_stYVect.xX;
                xDiffY = GLI_g_stXVect.xY - GLI_g_stYVect.xY;
                xDiffZ = GLI_g_stXVect.xZ - GLI_g_stYVect.xZ;
            }
            if (d_stParticles[i].ucType != GLI_C_ucHatchDoubled)
            {
                xX = d_stParticles[i].a4_xPoint[0];
                xY = d_stParticles[i].a4_xPoint[1];
                xZ = d_stParticles[i].a4_xPoint[2];
                ulColor = ((((((unsigned long)(long)(d_stParticles[i].a4_xColor[3] * 255.0f) << 8) | (long)(d_stParticles[i].a4_xColor[0] * 255.0f)) << 8) | (long)(d_stParticles[i].a4_xColor[1] * 255.0f)) << 8) | (long)(d_stParticles[i].a4_xColor[2] * 255.0f);
                GLI_g_p_stQuadVertex[0].stPosition.xX = xX - xSumX;
                GLI_g_p_stQuadVertex[0].stPosition.xY = xY - xSumY;
                GLI_g_p_stQuadVertex[0].stPosition.xZ = xZ - xSumZ;
                GLI_g_p_stQuadVertices[0].ulColor = ulColor;
                GLI_g_p_stQuadVertex[0].xU = 0.0f;
                GLI_g_p_stQuadVertex[0].xV = 0.0f;
                GLI_g_p_stQuadVertex[1].stPosition.xX = xX + xSumX;
                GLI_g_p_stQuadVertex[1].stPosition.xY = xY + xSumY;
                GLI_g_p_stQuadVertex[1].stPosition.xZ = xZ + xSumZ;
                GLI_g_p_stQuadVertices[1].ulColor = ulColor;
                GLI_g_p_stQuadVertex[1].xU = 1.0f;
                GLI_g_p_stQuadVertex[1].xV = 0.0f;
                GLI_g_p_stQuadVertex[2].stPosition.xX = xX + xDiffX;
                GLI_g_p_stQuadVertex[2].stPosition.xY = xY + xDiffY;
                GLI_g_p_stQuadVertex[2].stPosition.xZ = xZ + xDiffZ;
                GLI_g_p_stQuadVertices[2].ulColor = ulColor;
                GLI_g_p_stQuadVertex[2].xU = 1.0f;
                GLI_g_p_stQuadVertex[2].xV = 1.0f;
                GLI_g_p_stQuadVertex[3].stPosition.xX = xX - xDiffX;
                GLI_g_p_stQuadVertex[3].stPosition.xY = xY - xDiffY;
                GLI_g_p_stQuadVertex[3].stPosition.xZ = xZ - xDiffZ;
                GLI_g_p_stQuadVertices[3].ulColor = ulColor;
                GLI_g_p_stQuadVertex[3].xU = 0.0f;
                GLI_g_p_stQuadVertex[3].xV = 1.0f;
                GLI_g_p_stQuadVertex += 4;
                GLI_g_p_stQuadVertices += 4;
                GLI_g_ulNbQuadVertices += 4;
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
            for (j = i + 1; j <= i + ulStep; j++)
            {
                if (d_stParticles[j].ucNewAxis)
                    bNewAxis = TRUE;
            }
        }
    }
    GLI_v_StopDrawingRain(NULL);
}

void FUN_0048dbc0(struct GLI_tdstMaterial_ *hMaterial, struct tdstHatchLine_ *d_stParticles, unsigned long ulNbParticles)
{
    struct GEO_tdstColor_ stDiffuse;
    struct MAT_tdstTransformation_ stInverse;
    unsigned long ulFrames, ulNbColumns, ulNbRows, ulNbFrames, ulFrame, ulRow, ulColor, i, ulStep;
    float xSizeX, xSizeY, xStepU, xStepV, xU, xV;
    float xSumX, xSumY, xSumZ, xDiffX, xDiffY, xDiffZ;
    float xX, xY, xZ;
    unsigned long j;
    BOOL bNewAxis;

    GLI_xGetMaterialDiffuseCoef(hMaterial, &stDiffuse);
    ulFrames = (unsigned long)(MTH_tdllInteger)stDiffuse.xB;
    ulNbColumns = ulFrames & 0xff;
    ulNbRows = (ulFrames >> 8) & 0xff;
    ulNbFrames = (ulFrames >> 16) & 0xff;
    if (ulNbColumns == 0)
        ulNbColumns = 1;
    if (ulNbRows == 0)
        ulNbRows = 1;
    if (ulNbFrames == 0)
        ulNbFrames = 1;
    xStepU = 1.0f / (float)ulNbColumns;
    xStepV = 1.0f / (float)ulNbRows;
    if (ulNbParticles == 0)
        return;
    ulFrame = (unsigned long)(MTH_tdllInteger)(g_ffFrameTime * 20.0f) % ulNbFrames;
    xSizeX = hMaterial->stAmbient.xR * 10.0f;
    xSizeY = hMaterial->stAmbient.xG * 10.0f;
    if (xSizeX <= 0.0f)
        xSizeX = 0.01f;
    if (xSizeY <= 0.0f)
        xSizeY = 0.01f;
    GLI_v_CalculateInverseCamMat(&stInverse, GLI_g_p_stCurrentViewport);
    FUN_0048cb60(hMaterial, xSizeX, xSizeY, GLI_g_p_stCurrentViewport, 1);
    ulStep = GLI_g_ulNbHatchTextures;
    xStepU = -xStepU;
    xStepV = -xStepV;
    xSumX = 0.0f;
    xSumY = 0.0f;
    xSumZ = 0.0f;
    xDiffX = 0.0f;
    xDiffY = 0.0f;
    xDiffZ = 0.0f;
    bNewAxis = TRUE;
    for (i = 0; i < ulNbParticles; i += ulStep)
    {
        if (bNewAxis)
        {
            bNewAxis = FALSE;
            FUN_0048d110(&stInverse, &d_stParticles[i], xSizeX, xSizeY);
            xSumX = GLI_g_stXVect.xX + GLI_g_stYVect.xX;
            xSumY = GLI_g_stXVect.xY + GLI_g_stYVect.xY;
            xSumZ = GLI_g_stXVect.xZ + GLI_g_stYVect.xZ;
            xDiffX = GLI_g_stXVect.xX - GLI_g_stYVect.xX;
            xDiffY = GLI_g_stXVect.xY - GLI_g_stYVect.xY;
            xDiffZ = GLI_g_stXVect.xZ - GLI_g_stYVect.xZ;
        }
        if (d_stParticles[i].ucType != GLI_C_ucHatchDoubled)
        {
            xX = d_stParticles[i].a4_xPoint[0];
            xY = d_stParticles[i].a4_xPoint[1];
            xZ = d_stParticles[i].a4_xPoint[2];
            ulRow = ulFrame / ulNbColumns;
            xU = -((float)(ulFrame - ulRow * ulNbColumns) * xStepU);
            xV = (float)(long)ulRow * xStepV + 1.0f;
            ulFrame++;
            if (ulFrame == ulNbFrames)
                ulFrame = 0;
            ulColor = ((((((unsigned long)(long)(d_stParticles[i].a4_xColor[3] * 255.0f) << 8) | (long)(d_stParticles[i].a4_xColor[0] * 255.0f)) << 8) | (long)(d_stParticles[i].a4_xColor[1] * 255.0f)) << 8) | (long)(d_stParticles[i].a4_xColor[2] * 255.0f);
            GLI_g_p_stQuadVertex[0].stPosition.xX = xX - xSumX;
            GLI_g_p_stQuadVertex[0].stPosition.xY = xY - xSumY;
            GLI_g_p_stQuadVertex[0].stPosition.xZ = xZ - xSumZ;
            GLI_g_p_stQuadVertices[0].ulColor = ulColor;
            GLI_g_p_stQuadVertex[0].xU = xU;
            GLI_g_p_stQuadVertex[0].xV = xV + xStepV;
            GLI_g_p_stQuadVertex[1].stPosition.xX = xX + xDiffX;
            GLI_g_p_stQuadVertex[1].stPosition.xY = xY + xDiffY;
            GLI_g_p_stQuadVertex[1].stPosition.xZ = xZ + xDiffZ;
            GLI_g_p_stQuadVertices[1].ulColor = ulColor;
            GLI_g_p_stQuadVertex[1].xU = xU - xStepU;
            GLI_g_p_stQuadVertex[1].xV = xV + xStepV;
            GLI_g_p_stQuadVertex[2].stPosition.xX = xX + xSumX;
            GLI_g_p_stQuadVertex[2].stPosition.xY = xY + xSumY;
            GLI_g_p_stQuadVertex[2].stPosition.xZ = xZ + xSumZ;
            GLI_g_p_stQuadVertices[2].ulColor = ulColor;
            GLI_g_p_stQuadVertex[2].xU = xU - xStepU;
            GLI_g_p_stQuadVertex[2].xV = xV;
            GLI_g_p_stQuadVertex[3].stPosition.xX = xX - xDiffX;
            GLI_g_p_stQuadVertex[3].stPosition.xY = xY - xDiffY;
            GLI_g_p_stQuadVertex[3].stPosition.xZ = xZ - xDiffZ;
            GLI_g_p_stQuadVertices[3].ulColor = ulColor;
            GLI_g_p_stQuadVertex[3].xU = xU;
            GLI_g_p_stQuadVertex[3].xV = xV;
            GLI_g_p_stQuadVertex += 4;
            GLI_g_p_stQuadVertices += 4;
            GLI_g_ulNbQuadVertices += 4;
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
        for (j = i + 1; j <= i + ulStep; j++)
        {
            if (d_stParticles[j].ucNewAxis)
                bNewAxis = TRUE;
        }
    }
    GLI_v_StopDrawingRain(NULL);
}

float FUN_0048e150(struct MTH3D_tdstVector_ *p_stCenter, float xRadius)
{
    struct MTH3D_tdstVector_ stCamera, stCenter, stDelta;
    struct MAT_tdstTransformation_ stInverse;

    MAT_fn_vFastInvert(&stInverse, GLI_BIG_GLOBALS->gs_st_CameraMatrix);
    stCamera.xX = stInverse.stTransformMatrix.stCol_3.xX;
    stCamera.xY = stInverse.stTransformMatrix.stCol_3.xY;
    stCamera.xZ = stInverse.stTransformMatrix.stCol_3.xZ;
    MAT_fn_vApplyOnVertex(&stCenter, GLI_BIG_GLOBALS->gs_st_CurrentMatrix, p_stCenter);
    stDelta.xX = stCenter.xX - stCamera.xX;
    stDelta.xY = stCenter.xY - stCamera.xY;
    stDelta.xZ = stCenter.xZ - stCamera.xZ;
    DAT_005bfb10 = 10000;
    DAT_00637db0 = 0;
    return MTH_M_xSqrt(MTH_M_xAdd(MTH_M_xAdd(MTH_M_xSqr(stDelta.xX), MTH_M_xSqr(stDelta.xY)), MTH_M_xSqr(stDelta.xZ))) - xRadius;
}

void GLI_vDrawHatchedTriangles(struct GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    struct tdstHatchLine_ a_stLine[C_HatchLines];
    struct tdstHatchLine_ *d_stLines;
    struct tdstHatchTriangle_ stTriangle;
    long *p_lNbLines = NULL;
    struct MTH3D_tdstVector_ *d_stPoints = GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints;
    BOOL bStatic = FALSE;
    long *p_lBuffer = (long *)p_stElement->p_xSpecialValue;
    unsigned long ulNbLines = 0;
    void *hISI;
    float xDistance;
    float xStepU, xStepV, xNoiseU, xNoiseV, xTransU, xTransV;
    struct GEO_tdstTripledIndex_ *p_stFace, *p_stFaceUV;
    struct ACP_tdst2DUVValues_ *d_stUV;
    unsigned long i;
    long lPoint1, lPoint2, lPoint3;

    if (GLI_g_hCurrentIPO)
        hISI = GMT_fn_hGetCollideMaterial((struct GMT_tdstGameMaterial_ *)GLI_g_hCurrentIPO);
    else
        hISI = NULL;
    xDistance = FUN_0048e150(&GLI_BIG_GLOBALS->p_stObj->xBoudingSphereCenter, GLI_BIG_GLOBALS->p_stObj->xBoudingSphereRadius);
    DAT_00637db4 = 0;
    GLI_g_ulNbHatchTextures = 0;
    if (xDistance > 70.0f)
        return;
    DAT_00637db8 = FALSE;
    if (FUN_00486340(p_stElement->hVisualMaterial))
        DAT_00637db8 = TRUE;
    DAT_005bfb14 = FALSE;
    if (FUN_00486370(p_stElement->hVisualMaterial))
        DAT_005bfb14 = TRUE;
    if (p_stElement->hVisualMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0] == 0.0f && p_stElement->hVisualMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1] == 0.0f)
        bStatic = TRUE;
    if (p_lBuffer && bStatic)
    {
        ulNbLines = p_lBuffer[0];
        d_stLines = (struct tdstHatchLine_ *)(p_lBuffer + 4);
    }
    else
    {
        if (bStatic)
        {
            p_lBuffer = (long *)HMU_fn_p_vMalloc(C_HatchLines * sizeof(struct tdstHatchLine_) + 16, 1);
            memset(p_lBuffer + 4, 0, 20);
            d_stLines = (struct tdstHatchLine_ *)(p_lBuffer + 4);
            p_lNbLines = p_lBuffer;
            p_stElement->p_xSpecialValue = (int)p_lBuffer;
        }
        else
            d_stLines = a_stLine;
        xStepU = p_stElement->hVisualMaterial->stDiffuse.xR;
        xNoiseU = p_stElement->hVisualMaterial->stAmbient.xB;
        xNoiseV = p_stElement->hVisualMaterial->stAmbient.xA;
        xStepV = p_stElement->hVisualMaterial->stDiffuse.xG;
        if (xStepU <= 0.1f)
            xStepU = 0.1f;
        if (xStepV <= 0.1f)
            xStepV = 0.1f;
        xTransU = g_ffFrameTime * p_stElement->hVisualMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0] * 1000.0f;
        xTransV = g_ffFrameTime * p_stElement->hVisualMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1] * 1000.0f;
        p_stFace = p_stElement->d_stListOfFacesTripled;
        p_stFaceUV = p_stElement->d_stListOfFacesTripledIndexUV;
        d_stUV = p_stElement->d_stListOfElementUV;
        for (i = 0; i < (unsigned long)p_stElement->xNbFaces; i++)
        {
            struct ISI_tdstColor_ *p_stRLI;
            float xAlpha = 1.0f;
            float xR, xG, xB, xL, xCoef;

            lPoint1 = p_stFace->a3_xIndex[0];
            lPoint2 = p_stFace->a3_xIndex[1];
            lPoint3 = p_stFace->a3_xIndex[2];
            stTriangle.a3_xPoint[0][0] = d_stPoints[lPoint1].xX;
            stTriangle.a3_xPoint[0][1] = d_stPoints[lPoint1].xY;
            stTriangle.a3_xPoint[0][2] = d_stPoints[lPoint1].xZ;
            stTriangle.a3_xPoint[1][0] = d_stPoints[lPoint2].xX;
            stTriangle.a3_xPoint[1][1] = d_stPoints[lPoint2].xY;
            stTriangle.a3_xPoint[1][2] = d_stPoints[lPoint2].xZ;
            stTriangle.a3_xPoint[2][0] = d_stPoints[lPoint3].xX;
            stTriangle.a3_xPoint[2][1] = d_stPoints[lPoint3].xY;
            stTriangle.a3_xPoint[2][2] = d_stPoints[lPoint3].xZ;
            if (hISI == NULL)
            {
                stTriangle.a3_xColor[0][0] = 1.0f;
                stTriangle.a3_xColor[0][1] = 1.0f;
                stTriangle.a3_xColor[0][2] = 1.0f;
                stTriangle.a3_xColor[0][3] = 0.1f;
                stTriangle.a3_xColor[1][0] = 1.0f;
                stTriangle.a3_xColor[1][1] = 1.0f;
                stTriangle.a3_xColor[1][2] = 1.0f;
                stTriangle.a3_xColor[1][3] = 0.1f;
                stTriangle.a3_xColor[2][0] = 1.0f;
                stTriangle.a3_xColor[2][1] = 1.0f;
                stTriangle.a3_xColor[2][2] = 1.0f;
                stTriangle.a3_xColor[2][3] = 0.1f;
            }
            else
            {
                p_stRLI = &ISI_fn_dGetVertexRLI(hISI)[lPoint1];
                if (GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[0])
                    xAlpha = GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[0][lPoint1];
                GLI_M_vGetVertexColor(0);
                p_stRLI = &ISI_fn_dGetVertexRLI(hISI)[lPoint2];
                xAlpha = 1.0f;
                if (GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[0])
                    xAlpha = GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[0][lPoint2];
                GLI_M_vGetVertexColor(1);
                p_stRLI = &ISI_fn_dGetVertexRLI(hISI)[lPoint3];
                xAlpha = 1.0f;
                if (GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[0])
                    xAlpha = GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[0][lPoint3];
                GLI_M_vGetVertexColor(2);
            }
            stTriangle.a3_stUV[0].xX = d_stUV[p_stFaceUV->a3_xIndex[0]].xU + xTransU;
            stTriangle.a3_stUV[0].xY = d_stUV[p_stFaceUV->a3_xIndex[0]].xV + xTransV;
            stTriangle.a3_stUV[1].xX = d_stUV[p_stFaceUV->a3_xIndex[1]].xU + xTransU;
            stTriangle.a3_stUV[1].xY = d_stUV[p_stFaceUV->a3_xIndex[1]].xV + xTransV;
            stTriangle.a3_stUV[2].xX = d_stUV[p_stFaceUV->a3_xIndex[2]].xU + xTransU;
            stTriangle.a3_stUV[2].xY = d_stUV[p_stFaceUV->a3_xIndex[2]].xV + xTransV;
            ulNbLines += GLI_ulComputeHatchLines(&d_stLines[ulNbLines], C_HatchLines - 1 - ulNbLines, &stTriangle, xStepU, xStepV, xNoiseU, xNoiseV);
            p_stFace++;
            p_stFaceUV++;
        }
        GLI_vMarkDoubledHatchLines(d_stLines, ulNbLines);
        if (bStatic)
        {
            d_stLines = (struct tdstHatchLine_ *)(p_lBuffer + 4);
            p_lNbLines[0] = ulNbLines;
        }
    }
    DAT_00637dcc += ulNbLines;
    if (xDistance <= 30.0f)
        DAT_00637db0 = ulNbLines;
    else
        DAT_00637db0 = (unsigned long)(MTH_tdllInteger)((float)ulNbLines * (1.0f - (xDistance - 30.0f) * 0.025f));
    GLI_g_ulNbHatchTextures = p_stElement->hVisualMaterial->uwNumberOfDisplayNode ? p_stElement->hVisualMaterial->uwNumberOfDisplayNode : 1;
    GLI_g_bLightingIsOff = TRUE;
    for (DAT_00637da4 = 0; DAT_00637da4 < GLI_g_ulNbHatchTextures; DAT_00637da4++)
    {
        if (DAT_005bfb14)
        {
            if (DAT_00637db8)
            {
                GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
                if (DAT_00637db0 != 0 && DAT_00637db0 > DAT_00637da4)
                    FUN_0048dbc0(p_stElement->hVisualMaterial, &d_stLines[DAT_00637da4], DAT_00637db0 - DAT_00637da4);
            }
            else if (DAT_00637db0 != 0 && DAT_00637db0 > DAT_00637da4)
                FUN_0048d760(p_stElement->hVisualMaterial, &d_stLines[DAT_00637da4], DAT_00637db0 - DAT_00637da4);
        }
        else if (DAT_00637db8)
        {
            GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
            if (DAT_00637db0 != 0 && DAT_00637db0 > DAT_00637da4)
                FUN_0048d280(p_stElement->hVisualMaterial, &d_stLines[DAT_00637da4], DAT_00637db0 - DAT_00637da4);
        }
        else if (DAT_00637db0 != 0 && DAT_00637db0 > DAT_00637da4)
            FUN_0048ccd0(p_stElement->hVisualMaterial, &d_stLines[DAT_00637da4], DAT_00637db0 - DAT_00637da4);
    }
    GLI_g_bLightingIsOff = FALSE;
}

IDirect3DVertexBuffer8 *GLI_p_stCreateQuadVertexBuffer(long lNbVertices)
{
    IDirect3DVertexBuffer8 *p_stVertexBuffer;
    struct _D3DVERTEXBUFFER_DESC stDesc;
    HRESULT hr;

    stDesc.Usage = D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY;
    if (!GLI_bIsTnL())
        stDesc.Usage = D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY | D3DUSAGE_SOFTWAREPROCESSING;
    stDesc.Size = lNbVertices * sizeof(struct GLI_tdstSpriteVertex_);
    stDesc.FVF = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
    stDesc.Pool = D3DPOOL_DEFAULT;
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, stDesc.Size, stDesc.Usage, stDesc.FVF, stDesc.Pool, &p_stVertexBuffer);
    if (FAILED(hr))
    {
        GLI_vReportD3DError(hr);
        return NULL;
    }
    return p_stVertexBuffer;
}

IDirect3DIndexBuffer8 *GLI_p_stCreateQuadIndexBuffer(long lNbQuads)
{
    IDirect3DIndexBuffer8 *p_stIndexBuffer;
    unsigned short *p_uwIndex = NULL;
    struct _D3DINDEXBUFFER_DESC stDesc;
    unsigned long ulNbVertices;
    unsigned long i;
    HRESULT hr;

    ulNbVertices = lNbQuads * 4;
    stDesc.Usage = D3DUSAGE_DYNAMIC;
    if (!GLI_bIsTnL())
        stDesc.Usage = D3DUSAGE_DYNAMIC | D3DUSAGE_SOFTWAREPROCESSING;
    stDesc.Format = D3DFMT_INDEX16;
    stDesc.Pool = D3DPOOL_SYSTEMMEM;
    stDesc.Size = ulNbVertices * 6 / 4 * sizeof(short);
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateIndexBuffer(GLI_g_p_stD3DDevice, stDesc.Size, stDesc.Usage, stDesc.Format, stDesc.Pool, &p_stIndexBuffer);
    if (FAILED(hr))
    {
        GLI_vReportD3DError(hr);
        return NULL;
    }
    if (FAILED(p_stIndexBuffer->lpVtbl->Lock(p_stIndexBuffer, 0, 0, (BYTE **)&p_uwIndex, D3DLOCK_DISCARD)))
    {
        p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
        return NULL;
    }
    if (p_uwIndex == NULL)
        return NULL;
    for (i = 0; i < ulNbVertices * 6 / 24; i++)
    {
        p_uwIndex[i * 6] = (unsigned short)(i * 4);
        p_uwIndex[i * 6 + 1] = (unsigned short)(i * 4 + 1);
        p_uwIndex[i * 6 + 2] = (unsigned short)(i * 4 + 2);
        p_uwIndex[i * 6 + 3] = (unsigned short)(i * 4);
        p_uwIndex[i * 6 + 4] = (unsigned short)(i * 4 + 2);
        p_uwIndex[i * 6 + 5] = (unsigned short)(i * 4 + 3);
    }
    if (FAILED(p_stIndexBuffer->lpVtbl->Unlock(p_stIndexBuffer)))
    {
        p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
        return NULL;
    }
    return p_stIndexBuffer;
}
