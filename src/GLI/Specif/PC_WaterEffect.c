#include <float.h>
#include <string.h>
#include "GLI.h"
#include "GEO.h"
#include "HMU.h"
#include "GAM.h"
#include "ago.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/GLI_Drivers.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/PC_DrawList.h"
#include <stdlib.h>
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Specif/PC_WaterEffect.h"

BOOL                     GLI_g_bWaterEffectMustBeComputed;
void GLI_vComputeWaterEffect(void);

#define GLI_C_ulWaterColor 0x5F33727F
#define GLI_M_fRandom() (rand() * (1.0f / RAND_MAX))

BOOL                      GLI_g_bWaterEffectIsCreated;

BOOL                      GLI_g_bWaterEffectSupportIsKnown;
BOOL                      GLI_g_bWaterEffectIsSupported;
BOOL                      GLI_g_bWaterEffectIsInitialized;
PALETTEENTRY             *GLI_g_d_stWaterDarkPalette;
PALETTEENTRY             *GLI_g_d_stWaterLightPalette;
IDirect3DTexture8        *GLI_g_a2_p_stWaterTextures[2];
IDirect3DVertexBuffer8   *GLI_g_p_stWaterVertexBuffer;
IDirect3DIndexBuffer8    *GLI_g_p_stWaterIndexBuffer;
unsigned long             GLI_g_ulRandomWaterImpulses;
unsigned long             GLI_g_ulNbRandomWaterImpulses;
unsigned long             GLI_g_ulWaterEffectStage;
IDirect3DTexture8        *GLI_g_p_stCurrentWaterTexture;
IDirect3DTexture8        *GLI_g_p_stNextWaterTexture;
unsigned long             GLI_g_ulNbWaterVertices;
unsigned long             GLI_g_ulNbWaterPrimitives;
unsigned long             GLI_g_ulWaterPrimitiveType;
long                      GLI_g_lCurrentWaterTexture;
void                     *GLI_g_p_vNextWaterHeights;
void                     *GLI_g_p_vCurrentWaterHeights;
signed char              *GLI_g_d_cFirstWaterHeights;
signed char              *GLI_g_d_cSecondWaterHeights;
unsigned long             GLI_g_ulWaterTextureSize = 256;
unsigned long             GLI_g_ulFirstLineOfSecondWaterHalf = 127;
unsigned long             GLI_g_ulWaterFVF = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
static const unsigned long GLI_gs_a4_ulTextureCountFVF[4] = { D3DFVF_TEX1, D3DFVF_TEX2, D3DFVF_TEX3, D3DFVF_TEX4 };

struct MTH3D_tdstVector_ GLI_g_stWaterMin;
struct MTH3D_tdstVector_ GLI_g_stWaterMax;

void GLI_vSetWaterEffectSize(unsigned long ulSize)
{
    GLI_g_ulWaterTextureSize = ulSize;
    GLI_g_ulFirstLineOfSecondWaterHalf = ulSize / 2 - 1;
}

BOOL GLI_bIsWaterEffectSupported(D3DCAPS8 *p_stCaps)
{
    if (!GLI_g_bWaterEffectSupportIsKnown && p_stCaps != NULL)
    {
        GLI_g_bWaterEffectIsSupported = (p_stCaps->TextureOpCaps & (D3DTEXOPCAPS_ADDSIGNED | D3DTEXOPCAPS_SUBTRACT)) == (D3DTEXOPCAPS_ADDSIGNED | D3DTEXOPCAPS_SUBTRACT);
        GLI_g_bWaterEffectSupportIsKnown = TRUE;
    }
    return GLI_g_bWaterEffectIsSupported;
}

BOOL GLI_bInitWaterEffect(void)
{
    struct _D3DLOCKED_RECT stRect1, stRect2;
    long           i;
    long           lColor;
    unsigned long  ulPixel;

    if (GLI_g_bWaterEffectIsInitialized)
        return TRUE;

    GLI_g_lCurrentWaterTexture = 0;
    GLI_g_d_stWaterDarkPalette = (PALETTEENTRY *)HMU_fn_p_vMalloc(256 * sizeof(PALETTEENTRY), 1);
    GLI_g_d_stWaterLightPalette = (PALETTEENTRY *)HMU_fn_p_vMalloc(256 * sizeof(PALETTEENTRY), 1);
    for (i = 0; i < 127; i++)
    {
        lColor = i >> 1;
        GLI_g_d_stWaterLightPalette[i].peRed = 0;
        GLI_g_d_stWaterLightPalette[i].peGreen = 0;
        GLI_g_d_stWaterLightPalette[i].peBlue = 0;
        GLI_g_d_stWaterLightPalette[i].peFlags = (BYTE)(i * 2);
        GLI_g_d_stWaterDarkPalette[i].peRed = (BYTE)lColor;
        GLI_g_d_stWaterDarkPalette[i].peGreen = (BYTE)lColor;
        GLI_g_d_stWaterDarkPalette[i].peBlue = (BYTE)lColor;
        GLI_g_d_stWaterDarkPalette[i].peFlags = (BYTE)lColor;
    }
    for (i = 127; i < 256; i++)
    {
        lColor = (255 - i) * 2;
        GLI_g_d_stWaterDarkPalette[i].peRed = 0;
        GLI_g_d_stWaterDarkPalette[i].peGreen = 0;
        GLI_g_d_stWaterDarkPalette[i].peBlue = 0;
        GLI_g_d_stWaterDarkPalette[i].peFlags = (BYTE)((255 - i) >> 1);
        GLI_g_d_stWaterLightPalette[i].peRed = (BYTE)lColor;
        GLI_g_d_stWaterLightPalette[i].peGreen = (BYTE)lColor;
        GLI_g_d_stWaterLightPalette[i].peBlue = (BYTE)lColor;
        GLI_g_d_stWaterLightPalette[i].peFlags = (BYTE)lColor;
    }
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetPaletteEntries(GLI_g_p_stD3DDevice, GLI_C_ulWaterLightPalette, GLI_g_d_stWaterLightPalette)) || FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetPaletteEntries(GLI_g_p_stD3DDevice, GLI_C_ulWaterDarkPalette, GLI_g_d_stWaterDarkPalette)))
    {
        GLI_vReleaseWaterEffect();
        return FALSE;
    }
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateTexture(GLI_g_p_stD3DDevice, GLI_g_ulWaterTextureSize, GLI_g_ulWaterTextureSize, 1, 0, D3DFMT_P8, D3DPOOL_MANAGED, &GLI_g_a2_p_stWaterTextures[0])))
        return FALSE;
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateTexture(GLI_g_p_stD3DDevice, GLI_g_ulWaterTextureSize, GLI_g_ulWaterTextureSize, 1, 0, D3DFMT_P8, D3DPOOL_MANAGED, &GLI_g_a2_p_stWaterTextures[1])))
    {
        GLI_vReleaseWaterEffect();
        return FALSE;
    }
    if (FAILED(GLI_g_a2_p_stWaterTextures[0]->lpVtbl->LockRect(GLI_g_a2_p_stWaterTextures[0], 0, &stRect1, NULL, 0)))
    {
        GLI_vReleaseWaterEffect();
        return FALSE;
    }
    GLI_g_d_cFirstWaterHeights = (signed char *)stRect1.pBits;
    if (FAILED(GLI_g_a2_p_stWaterTextures[1]->lpVtbl->LockRect(GLI_g_a2_p_stWaterTextures[1], 0, &stRect2, NULL, 0)))
    {
        GLI_vReleaseWaterEffect();
        return FALSE;
    }
    GLI_g_d_cSecondWaterHeights = (signed char *)stRect2.pBits;
    for (ulPixel = 0; ulPixel < GLI_g_ulWaterTextureSize * GLI_g_ulWaterTextureSize; ulPixel++)
    {
        GLI_g_d_cFirstWaterHeights[ulPixel] = (signed char)FLOAT_RANGED_RANDOM(-10.0f, 10.0f);
        GLI_g_d_cSecondWaterHeights[ulPixel] = (signed char)FLOAT_RANGED_RANDOM(-10.0f, 10.0f);
    }
    if (FAILED(GLI_g_a2_p_stWaterTextures[0]->lpVtbl->UnlockRect(GLI_g_a2_p_stWaterTextures[0], 0)) || FAILED(GLI_g_a2_p_stWaterTextures[1]->lpVtbl->UnlockRect(GLI_g_a2_p_stWaterTextures[1], 0)))
    {
        GLI_vReleaseWaterEffect();
        return FALSE;
    }
    GLI_g_p_vCurrentWaterHeights = NULL;
    GLI_g_p_vNextWaterHeights = NULL;
    GLI_g_ulWaterEffectStage = 0;
    GLI_g_bWaterEffectIsInitialized = TRUE;
    return TRUE;
}

void GLI_vReleaseWaterEffect(void)
{
    if (GLI_g_a2_p_stWaterTextures[0] != NULL)
    {
        GLI_g_a2_p_stWaterTextures[0]->lpVtbl->Release(GLI_g_a2_p_stWaterTextures[0]);
        GLI_g_a2_p_stWaterTextures[0] = NULL;
    }
    if (GLI_g_a2_p_stWaterTextures[1] != NULL)
    {
        GLI_g_a2_p_stWaterTextures[1]->lpVtbl->Release(GLI_g_a2_p_stWaterTextures[1]);
        GLI_g_a2_p_stWaterTextures[1] = NULL;
    }
    if (GLI_g_d_stWaterDarkPalette != NULL)
    {
        HMU_fn_vFree((void **)&GLI_g_d_stWaterDarkPalette, 1);
        GLI_g_d_stWaterDarkPalette = NULL;
    }
    if (GLI_g_d_stWaterLightPalette != NULL)
    {
        HMU_fn_vFree((void **)&GLI_g_d_stWaterLightPalette, 1);
        GLI_g_d_stWaterLightPalette = NULL;
    }
    if (GLI_g_p_stWaterVertexBuffer != NULL)
    {
        GLI_g_p_stWaterVertexBuffer->lpVtbl->Release(GLI_g_p_stWaterVertexBuffer);
        GLI_g_p_stWaterVertexBuffer = NULL;
    }
    GLI_vSetRandomWaterImpulses(0, 0);
    GLI_g_bWaterEffectIsInitialized = FALSE;
    GLI_g_bWaterEffectIsCreated = FALSE;
}

void GLI_vCreateWaterEffect(unsigned long ulFVF, MTH_tdxReal *p_xSource, unsigned long ulPrimitiveType, unsigned long ulNbVertices, unsigned long ulNbPrimitives, IDirect3DIndexBuffer8 *p_stIndexBuffer)
{
    struct GLI_tdstSpriteVertex_ *p_stVertex;
    unsigned long i, j;

    if (GLI_g_p_stWaterVertexBuffer == NULL)
    {
        GLI_g_ulWaterPrimitiveType = ulPrimitiveType;
        GLI_g_ulNbWaterVertices = ulNbVertices;
        GLI_g_ulNbWaterPrimitives = ulNbPrimitives;
        GLI_g_p_stWaterIndexBuffer = p_stIndexBuffer;
        if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, ulNbVertices * sizeof(struct GLI_tdstSpriteVertex_), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY | (GLI_bIsTnL() ? 0 : D3DUSAGE_SOFTWAREPROCESSING), GLI_g_ulWaterFVF, D3DPOOL_DEFAULT, &GLI_g_p_stWaterVertexBuffer)))
            return;
        if (FAILED(GLI_g_p_stWaterVertexBuffer->lpVtbl->Lock(GLI_g_p_stWaterVertexBuffer, 0, ulNbVertices * sizeof(struct GLI_tdstSpriteVertex_), (BYTE **)&p_stVertex, D3DLOCK_DISCARD)))
        {
            GLI_g_p_stWaterVertexBuffer->lpVtbl->Release(GLI_g_p_stWaterVertexBuffer);
            GLI_g_p_stWaterVertexBuffer = NULL;
            return;
        }
        GLI_g_stWaterMin.xX = GLI_g_stWaterMin.xY = FLT_MAX;
        GLI_g_stWaterMax.xX = GLI_g_stWaterMax.xY = -FLT_MAX;
        for (i = 0; i < ulNbVertices; i++)
        {
            if (ulFVF & D3DFVF_POSITION_MASK)
            {
                p_stVertex->stPosition.xX = *p_xSource++;
                p_stVertex->stPosition.xY = *p_xSource++;
                p_stVertex->stPosition.xZ = *p_xSource++;
                if ((ulFVF & D3DFVF_XYZRHW) == D3DFVF_XYZRHW)
                    p_xSource++;
                if ((ulFVF & D3DFVF_XYZB1) == D3DFVF_XYZB1)
                    p_xSource++;
                if ((ulFVF & D3DFVF_XYZB2) == D3DFVF_XYZB2)
                    p_xSource += 2;
                if ((ulFVF & D3DFVF_XYZB3) == D3DFVF_XYZB3)
                    p_xSource += 3;
                if ((ulFVF & D3DFVF_XYZB4) == D3DFVF_XYZB4)
                    p_xSource += 4;
                if ((ulFVF & D3DFVF_XYZB5) == D3DFVF_XYZB5)
                    p_xSource += 5;
            }
            if ((ulFVF & D3DFVF_PSIZE) == D3DFVF_PSIZE)
                p_xSource++;
            if ((ulFVF & D3DFVF_NORMAL) == D3DFVF_NORMAL)
                p_xSource += 3;
            if ((ulFVF & D3DFVF_DIFFUSE) == D3DFVF_DIFFUSE)
                p_xSource++;
            if ((ulFVF & D3DFVF_SPECULAR) == D3DFVF_SPECULAR)
                p_xSource++;
            for (j = 0; j < 4; j++)
            {
                if ((ulFVF & D3DFVF_TEXCOUNT_MASK) == GLI_gs_a4_ulTextureCountFVF[j])
                {
                    p_xSource += GLI_g_ulWaterEffectStage * 2;
                    p_stVertex->xU = *p_xSource++;
                    p_stVertex->xV = *p_xSource++;
                    p_xSource += (j - GLI_g_ulWaterEffectStage) * 2;
                }
            }
            p_stVertex->ulColor = GLI_C_ulWaterColor;
            if (p_stVertex->stPosition.xX < GLI_g_stWaterMin.xX)
                GLI_g_stWaterMin.xX = p_stVertex->stPosition.xX;
            if (p_stVertex->stPosition.xY < GLI_g_stWaterMin.xY)
                GLI_g_stWaterMin.xY = p_stVertex->stPosition.xY;
            if (p_stVertex->stPosition.xX > GLI_g_stWaterMax.xX)
                GLI_g_stWaterMax.xX = p_stVertex->stPosition.xX;
            if (p_stVertex->stPosition.xY > GLI_g_stWaterMax.xY)
                GLI_g_stWaterMax.xY = p_stVertex->stPosition.xY;
            p_stVertex++;
        }
        GLI_g_p_stWaterVertexBuffer->lpVtbl->Unlock(GLI_g_p_stWaterVertexBuffer);
        GLI_g_bWaterEffectIsCreated = TRUE;
    }
}

void GLI_vLockWaterTextures(void)
{
    struct _D3DLOCKED_RECT stRect1, stRect2;

    if (GLI_g_p_vCurrentWaterHeights == NULL)
    {
        GLI_g_p_stNextWaterTexture = GLI_g_a2_p_stWaterTextures[GLI_g_lCurrentWaterTexture ^ 1];
        GLI_g_p_stCurrentWaterTexture = GLI_g_a2_p_stWaterTextures[GLI_g_lCurrentWaterTexture];
        GLI_g_p_stNextWaterTexture->lpVtbl->LockRect(GLI_g_p_stNextWaterTexture, 0, &stRect1, NULL, 0);
        GLI_g_p_vNextWaterHeights = stRect1.pBits;
        GLI_g_p_stCurrentWaterTexture->lpVtbl->LockRect(GLI_g_p_stCurrentWaterTexture, 0, &stRect2, NULL, 0);
        GLI_g_p_vCurrentWaterHeights = stRect2.pBits;
    }
}

void GLI_vUnlockWaterTextures(void)
{
    GLI_g_p_stNextWaterTexture->lpVtbl->UnlockRect(GLI_g_p_stNextWaterTexture, 0);
    GLI_g_p_stCurrentWaterTexture->lpVtbl->UnlockRect(GLI_g_p_stCurrentWaterTexture, 0);
    GLI_g_p_vCurrentWaterHeights = NULL;
    GLI_g_p_vNextWaterHeights = NULL;
}

void GLI_vGenerateWaterImpulse(struct MTH3D_tdstVector_ *p_stPosition)
{
    unsigned long ulX, ulY;
    float fSize;

    if (GLI_g_bWaterEffectIsCreated && GLI_bInitWaterEffect())
    {
        GLI_vLockWaterTextures();
        fSize = (float)GLI_g_ulWaterTextureSize;
        ulX = (unsigned long)(MTH_tdllInteger)((p_stPosition->xX - GLI_g_stWaterMin.xX) / (GLI_g_stWaterMax.xX - GLI_g_stWaterMin.xX) * fSize);
        ulY = (unsigned long)(MTH_tdllInteger)((p_stPosition->xY - GLI_g_stWaterMin.xY) / (GLI_g_stWaterMax.xY - GLI_g_stWaterMin.xY) * fSize);
        if (ulX >= 5 && ulX < GLI_g_ulWaterTextureSize - 5 && ulY >= 5 && ulY < GLI_g_ulWaterTextureSize - 5)
            ((signed char *)GLI_g_p_vNextWaterHeights)[ulY * GLI_g_ulWaterTextureSize + ulX] = (signed char)(GLI_M_fRandom() * 112.0f + 48.0f);
    }
}

void GLI_vGenerateRandomWaterImpulse(void)
{
    unsigned long ulX, ulY;

    if (GLI_g_bWaterEffectIsCreated && GLI_bInitWaterEffect())
    {
        GLI_vLockWaterTextures();
        ulX = (unsigned long)(MTH_tdllInteger)(GLI_M_fRandom() * (GLI_g_ulWaterTextureSize - 1));
        ulY = (unsigned long)(MTH_tdllInteger)(GLI_M_fRandom() * (GLI_g_ulWaterTextureSize - 1));
        ((signed char *)GLI_g_p_vNextWaterHeights)[ulY * GLI_g_ulWaterTextureSize + ulX] = (signed char)(GLI_M_fRandom() * 112.0f + 48.0f);
    }
}

void GLI_vSetRandomWaterImpulses(unsigned long ulActive, unsigned long ulNbImpulses)
{
    GLI_g_ulRandomWaterImpulses = ulActive;
    GLI_g_ulNbRandomWaterImpulses = ulNbImpulses;
}

void GLI_vGenerateWaterSplash(struct MTH3D_tdstVector_ *p_stPosition, float fRadius, unsigned long ulNbImpulses)
{
    struct MTH3D_tdstVector_ stImpulse;
    float fSqrDist;
    unsigned long i;

    if (GLI_g_bWaterEffectIsCreated && fRadius != 0.0f)
    {
        fRadius *= fRadius;
        for (i = 0; i < ulNbImpulses; i++)
        {
            stImpulse.xX = ((rand() * 2.0f) * (1.0f / RAND_MAX) - 1.0f) * fRadius;
            stImpulse.xY = ((rand() * 2.0f) * (1.0f / RAND_MAX) - 1.0f) * fRadius;
            fSqrDist = stImpulse.xX * stImpulse.xX + stImpulse.xY * stImpulse.xY;
            if (fSqrDist > fRadius)
            {
                fSqrDist = 1.0f / (fSqrDist / fRadius);
                stImpulse.xX *= fSqrDist;
                stImpulse.xY *= fSqrDist;
            }
            stImpulse.xX += p_stPosition->xX;
            stImpulse.xY += p_stPosition->xY;
            stImpulse.xZ = p_stPosition->xZ;
            GLI_vGenerateWaterImpulse(&stImpulse);
        }
    }
}

unsigned long GLI_g_ulWaterHalf = 0;

static signed char GLI_cClampWaterHeight(long lValue)
{
    return (signed char)(lValue < -128 ? -128 : lValue > 127 ? 127 : lValue);
}

void GLI_vComputeWaterEffect(void)
{
    signed char *p_cHeight, *p_cNext;
    unsigned long ulMask, ulTexel, i, ulNb;
    long lUp, lDown, lLeft, lRight, lValue;

    if (!GLI_g_bWaterEffectIsCreated || !GLI_bInitWaterEffect())
        return;
    GLI_vLockWaterTextures();
    if (GLI_g_ulRandomWaterImpulses)
    {
        for (i = 0; i < GLI_g_ulNbRandomWaterImpulses; i++)
            GLI_vGenerateRandomWaterImpulse();
    }
    GLI_g_p_vCurrentWaterHeights = (signed char *)GLI_g_p_vCurrentWaterHeights + GLI_g_ulWaterHalf * GLI_g_ulWaterTextureSize * GLI_g_ulFirstLineOfSecondWaterHalf;
    GLI_g_p_vNextWaterHeights = (signed char *)GLI_g_p_vNextWaterHeights + GLI_g_ulWaterHalf * GLI_g_ulWaterTextureSize * GLI_g_ulFirstLineOfSecondWaterHalf;
    p_cHeight = GLI_g_p_vCurrentWaterHeights;
    p_cNext = GLI_g_p_vNextWaterHeights;
    ulMask = 0;
    for (i = GLI_g_ulWaterTextureSize * GLI_g_ulWaterTextureSize / 4; i; i >>= 1)
        ulMask |= i;
    ulNb = GLI_g_ulWaterTextureSize * GLI_g_ulWaterTextureSize / 16 * 8;
    for (ulTexel = 0; ulTexel < ulNb; ulTexel++)
    {

        i = ulTexel & ~7UL;
        lUp = p_cHeight[((i - GLI_g_ulWaterTextureSize) & ulMask) + (ulTexel & 7)] >> 1;
        lDown = p_cHeight[((i + GLI_g_ulWaterTextureSize) & ulMask) + (ulTexel & 7)] >> 1;
        lLeft = p_cHeight[(long)ulTexel - 1] >> 1;
        lRight = p_cHeight[(long)ulTexel + 1] >> 1;
        lValue = GLI_cClampWaterHeight(lUp + lDown);
        lValue = GLI_cClampWaterHeight(lValue + lLeft);
        lValue = GLI_cClampWaterHeight(lValue + lRight);
        lValue = GLI_cClampWaterHeight(lValue - p_cNext[ulTexel]);
        p_cNext[ulTexel] = GLI_cClampWaterHeight(lValue - (lValue >> 4));
    }
    GLI_vUnlockWaterTextures();
    GLI_g_ulWaterHalf ^= 1;
    if (!GLI_g_ulWaterHalf)
        GLI_g_lCurrentWaterTexture ^= 1;
}

void GLI_vDrawWaterCircles(void)
{
    if (GLI_bInitWaterEffect() && GLI_g_a2_p_stWaterTextures[0] != NULL)
    {
        GLI_vLockWaterTextures();
        if (GLI_g_bWaterEffectMustBeComputed)
        {
            GLI_vComputeWaterEffect();
            GLI_g_bWaterEffectMustBeComputed = FALSE;
        }
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, GLI_E_StateAlphaBlendEnable, TRUE);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, GLI_E_StateFogEnable, FALSE);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulLighting, GLI_E_StateLighting, FALSE);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZEnable, GLI_E_StateZEnable, TRUE);
        GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, GLI_E_StageAddressU, GLI_E_AddressWrap);
        GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, GLI_E_StageAddressV, GLI_E_AddressWrap);
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, GLI_g_p_stCurrentWaterTexture);
        GLI_g_p_stD3DDevice->lpVtbl->SetCurrentTexturePalette(GLI_g_p_stD3DDevice, GLI_C_ulWaterLightPalette);
        GLI_M_vSetTextureBlendState(0, GLI_E_StageAlphaOp, GLI_E_OpModulate);
        GLI_M_vSetTextureBlendState(0, GLI_E_StageAlphaArg1, GLI_E_ArgTexture);
        GLI_M_vSetTextureBlendState(0, GLI_E_StageAlphaArg2, GLI_E_ArgDiffuse);
        GLI_M_vSetTextureBlendState(0, GLI_E_StageColorOp, GLI_E_OpSelectArg1);
        GLI_M_vSetTextureBlendState(0, GLI_E_StageColorArg1, GLI_E_ArgTexture);
        GLI_M_vSetTextureBlendState(0, GLI_E_StageColorArg2, GLI_E_ArgDiffuse);
        GLI_M_vSetTextureBlendState(1, GLI_E_StageAlphaOp, GLI_E_OpDisable);
        GLI_M_vSetTextureBlendState(1, GLI_E_StageAlphaArg1, GLI_E_ArgTexture);
        GLI_M_vSetTextureBlendState(1, GLI_E_StageAlphaArg2, GLI_E_ArgDiffuse);
        GLI_M_vSetTextureBlendState(1, GLI_E_StageColorOp, GLI_E_OpDisable);
        GLI_M_vSetTextureBlendState(1, GLI_E_StageColorArg1, GLI_E_ArgTexture);
        GLI_M_vSetTextureBlendState(1, GLI_E_StageColorArg2, GLI_E_ArgDiffuse);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, GLI_E_StateSrcBlend, GLI_E_BlendOne);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, GLI_E_StateDestBlend, GLI_E_BlendOne);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stWaterVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, GLI_g_ulWaterFVF);
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stWaterIndexBuffer, 0);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, GLI_g_ulWaterPrimitiveType, 0, GLI_g_ulNbWaterVertices, 0, GLI_g_ulNbWaterPrimitives);

        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateBlendOp, GLI_E_BlendOpRevSubtract);
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, GLI_g_p_stCurrentWaterTexture);
        GLI_g_p_stD3DDevice->lpVtbl->SetCurrentTexturePalette(GLI_g_p_stD3DDevice, GLI_C_ulWaterDarkPalette);
        GLI_M_vSetTextureBlendState(0, GLI_E_StageAlphaOp, GLI_E_OpModulate);
        GLI_M_vSetTextureBlendState(0, GLI_E_StageAlphaArg1, GLI_E_ArgTexture);
        GLI_M_vSetTextureBlendState(0, GLI_E_StageAlphaArg2, GLI_E_ArgDiffuse);
        GLI_M_vSetTextureBlendState(0, GLI_E_StageColorOp, GLI_E_OpSelectArg1);
        GLI_M_vSetTextureBlendState(0, GLI_E_StageColorArg1, GLI_E_ArgTexture);
        GLI_M_vSetTextureBlendState(0, GLI_E_StageColorArg2, GLI_E_ArgDiffuse);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, GLI_E_StateSrcBlend, GLI_E_BlendOne);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, GLI_E_StateDestBlend, GLI_E_BlendOne);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stWaterVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, GLI_g_ulWaterFVF);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, GLI_g_ulWaterPrimitiveType, 0, GLI_g_ulNbWaterVertices, 0, GLI_g_ulNbWaterPrimitives);
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateBlendOp, GLI_E_BlendOpAdd);
    }
}

long GLI_lIsWaterEffectElement(struct GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    ACP_tdxHandleOfMaterial hMaterial = p_stElement->hVisualMaterial;
    BOOL bFound = FALSE;
    unsigned long i;
    char *p_szName;

    for (i = 0; i < 4; i++)
    {
        if (hMaterial->a_stMultiMaterial[i].pst_Texture)
        {
            p_szName = hMaterial->a_stMultiMaterial[i].pst_Texture->szFileName;
            if (p_szName && *p_szName && strstr(p_szName, "watereffect"))
            {
                bFound = TRUE;
                GLI_g_ulWaterEffectStage = i;
            }
        }
    }
    return bFound;
}
