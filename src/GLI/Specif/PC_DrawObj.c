#include "GLI.h"
#include "IPO.h"
#include "PO.h"
#include "HMU.h"
#include "SPO.h"
#include <string.h>
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Specif/PC_DrawMat.h"
#include "GLI/Specif/PC_DrawBuf.h"
#include "GLI/Specif/PC_DrawAGO2.h"
#include "GLI/Specif/PC_DrawList.h"
#include "TXT.h"
#include "GLI/camera.h"
#include "MTH.h"
#include "GLI/Specif/PC_DeviceCaps.h"
#include "GAM.h"
#include "GEO.h"
#include "COL.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Quads.h"
#include "ago/AGO_pub.h"
#include "ago/AGO.h"
#include "Erm/Specif/ErmBreak.h"

unsigned char            GLI_g_a2_bVertexBufferLocked[2];
long                     GLI_g_lCurrentVertexBuffer;
IDirect3DVertexBuffer8  *GLI_g_p_stDynamicVertexBuffer;
unsigned long            GLI_g_ulSavedZEnable = 1;

unsigned long            GLI_g_ulNbDelayedSprites;
unsigned long            GLI_g_LifeBarIsInit;
unsigned long            GLI_g_BigBossLifeBarIsInit;
float                    GLI_g_xFadeFirstAlpha;
float                    GLI_g_xFadeStartTime;
float                    GLI_g_xFadeAlpha;
float                    GLI_g_xFadeSpeed;
unsigned long            GLI_g_ulFadeColor;
float                    g_BaseTimeForParticleAnimation;
unsigned char            g_bHasTextureAnimationFinished;
unsigned char            g_bTakeCareOfAnimationCoordination;
unsigned char            g_bOneShotAnim;

#define C_SpriteVertices 4000
#define C_ScreenVertices 1000
typedef struct GLI_tdstScreenVertex_ {
    float xX;
    float xY;
    float xZ;
    float xRHW;
    unsigned long ulColor;
    float xU;
    float xV;
} GLI_tdstScreenVertex;
struct GLI_tdstMaterial_ *GLI_g_hWorldSpriteMaterial;
struct GLI_tdstTexture_  *GLI_g_hWorldSpriteTexture;
unsigned long            GLI_g_ulFirstSpriteVertex;
GLI_tdstSpriteVertex    *GLI_g_d_stSpriteVertices;
unsigned long            GLI_g_ulNextSpriteVertex;
IDirect3DVertexBuffer8  *GLI_g_a2_p_stScreenVertexBuffers[2];
void                    *GLI_g_d_vLifeBarVertices;
GLI_tdstScreenVertex    *GLI_g_d_stScreenVertices;
unsigned long            GLI_g_ulNextLifeBarVertex;
unsigned long            GLI_g_ulNextScreenVertex;

BOOL                     GLI_g_bCinemascopeMaterialIsInit;
struct GLI_tdstMaterial_ GLI_g_stCinemascopeMaterial;

#define GLI_M_vTestSpriteVertices(_lNb) \
    if (((GLI_g_ulNextSpriteVertex + (_lNb)) & ~3) >= C_SpriteVertices) \
    { \
        GLI_g_ulNextSpriteVertex = 0; \
        GLI_g_ulFirstSpriteVertex = 0; \
    }

#define GLI_M_vLockSpriteVertices(_lNb) \
    if (((GLI_g_ulNextSpriteVertex + (_lNb)) & ~3) <= C_SpriteVertices) \
    { \
        if (FAILED(GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, (BYTE **)&GLI_g_d_stSpriteVertices, D3DLOCK_NOOVERWRITE))) \
        { \
            GLI_g_d_stSpriteVertices = NULL; \
            return; \
        } \
    } \
    else \
    { \
        GLI_g_lCurrentVertexBuffer = 1 - GLI_g_lCurrentVertexBuffer; \
        if (FAILED(GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, (BYTE **)&GLI_g_d_stSpriteVertices, D3DLOCK_DISCARD))) \
        { \
            GLI_g_d_stSpriteVertices = NULL; \
            return; \
        } \
        GLI_g_ulNextSpriteVertex = 0; \
        GLI_g_ulFirstSpriteVertex = 0; \
    }

#define GLI_M_vResetTextureTransform() \
    if (GLI_g_bTextureTransformIsOff) \
    { \
        if (GLI_g_a_stTextureStages[0].xTextureTransformFlags != 0.0f) \
        { \
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE); \
            GLI_g_a_stTextureStages[0].xTextureTransformFlags = 0.0f; \
        } \
        GLI_g_bTextureTransformIsOff = FALSE; \
    }

#define GLI_M_vDrawSpriteQuad() \
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, GLI_g_ulNextSpriteVertex); \
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, sizeof(GLI_tdstSpriteVertex)); \
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1); \
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, 4, 0, 2); \
    GLI_g_ulNextSpriteVertex += 4; \
    GLI_g_ulFirstSpriteVertex += 4

#define GLI_M_vLockScreenVertices(_lNb) \
    if (GLI_g_ulNextScreenVertex + (_lNb) <= C_ScreenVertices) \
    { \
        if (FAILED(GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Lock(GLI_g_a2_p_stScreenVertexBuffers[0], 0, 0, (BYTE **)&GLI_g_d_stScreenVertices, D3DLOCK_NOOVERWRITE))) \
        { \
            GLI_g_d_stScreenVertices = NULL; \
            return; \
        } \
    } \
    else \
    { \
        long lVertex; \
        if (FAILED(GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Lock(GLI_g_a2_p_stScreenVertexBuffers[0], 0, 0, (BYTE **)&GLI_g_d_stScreenVertices, D3DLOCK_DISCARD))) \
        { \
            GLI_g_d_stScreenVertices = NULL; \
            return; \
        } \
        for (lVertex = 0; lVertex < C_ScreenVertices; lVertex++) \
        { \
            GLI_g_d_stScreenVertices[lVertex].xZ = 0.0f; \
            GLI_g_d_stScreenVertices[lVertex].xRHW = 0.99999f; \
        } \
        GLI_g_ulNextScreenVertex = 0; \
    }

#define GLI_M_vDrawScreenQuad() \
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, GLI_g_ulNextScreenVertex); \
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_a2_p_stScreenVertexBuffers[0], sizeof(GLI_tdstScreenVertex)); \
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1); \
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, 4, 0, 2); \
    GLI_g_ulNextScreenVertex += 4

typedef struct LifeBarStruct_ {
    float PosRightX;
    float PosBottomY;
    float CirclePerCent;
    float CurrentLife;
    float MaxLife;
    float CenterIcon;
    struct GLI_tdstMaterial_ *pMat;
} LifeBarStruct;
typedef struct BigBossLifeBarStruct_ {
    float PosRightX;
    float PosBottomY;
    float CurrentLife;
    float MaxLife;
    float CenterIcon;
    struct GLI_tdstMaterial_ *pMat;
} BigBossLifeBarStruct;
BigBossLifeBarStruct GLI_g_BigBossLifeBar;
LifeBarStruct GLI_g_TheLifeBar;


float BBLB_BarLeft[4] = { 0.1015625f, 0.58203125f, 0.15625f, 0.51953125f };
float BBLB_BarMiddle[4] = { 0.1796875f, 0.58203125f, 0.234375f, 0.51953125f };
float BBLB_BarRight[4] = { 0.2578125f, 0.58203125f, 0.296875f, 0.51953125f };
float BBLB_Horizontal[4] = { 0.39453125f, 0.65625f, 0.41796875f, 0.53515625f };
float BBLB_IconPosition[4] = { 0.84375f, 0.78515625f, 0.98046875f, 0.65234375f };
float BBLB_Icones[5][4] =
{
    { 0.0f, 0.99609375f, 0.125f, 0.87109375f },
    { 0.12890625f, 0.99609375f, 0.25390625f, 0.87109375f },
    { 0.2578125f, 0.99609375f, 0.3828125f, 0.87109375f },
    { 0.38671875f, 0.99609375f, 0.51171875f, 0.87109375f },
    { 0.0f, 0.85546875f, 0.125f, 0.73046875f },
};
float BBLB_LifePosLeft[4] = { 0.453125f, 0.625f, 0.5078125f, 0.5625f };
float BBLB_LifePosition[4] = { 0.91015625f, 0.625f, 0.94921875f, 0.5625f };
float BBLB_LowerCorner[4] = { 0.390625f, 0.8046875f, 0.55078125f, 0.68359375f };
float BBLB_MainPart[4] = { 0.57421875f, 0.80078125f, 0.99609375f, 0.53515625f };
float LB_MainPart[4] = { 0.57421875f, 0.5078125f, 0.99609375f, 0.0078125f };

float LB_BarLeft[4] = { 0.1015625f, 0.07421875f, 0.15625f, 0.01171875f };
float LB_BarMiddle[4] = { 0.1796875f, 0.07421875f, 0.234375f, 0.01171875f };
float LB_BarRight[4] = { 0.2578125f, 0.07421875f, 0.296875f, 0.01171875f };
float LB_Circle[4] = { 0.01171875f, 0.34375f, 0.26171875f, 0.09375f };
float LB_CircleCenter[2] = { 0.13671875f, 0.21875f };
float LB_CirclePos[4] = { 0.734375f, 0.37890625f, 0.984375f, 0.12890625f };
float LB_Horizontal[4] = { 0.39453125f, 0.14453125f, 0.41796875f, 0.0078125f };
float LB_Icon[4] = { 0.5234375f, 0.99609375f, 0.65625f, 0.86328125f };
float LB_IconPosition[4] = { 0.80078125f, 0.3203125f, 0.93359375f, 0.1875f };
float LB_LifePosLeft[4] = { 0.48046875f, 0.11328125f, 0.53515625f, 0.05078125f };
float LB_LifePosition[4] = { 0.875f, 0.11328125f, 0.9140625f, 0.05078125f };
float LB_LowerCorner[4] = { 0.390625f, 0.29296875f, 0.55078125f, 0.15625f };

void GLI_vEndWorldSprites(void);
void GLI_vAddLookatSprite(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor);
void GLI_vAddLookatSpriteWithColor(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor);
void GLI_vDrawPlanarSprite(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor);
void GLI_vDrawOrientedSprite(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor, struct MTH3D_tdstVector_ *p_stAxisX, struct MTH3D_tdstVector_ *p_stAxisZ);
void GLI_vDrawQuad(struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, long lColor);

unsigned char GLI_g_a3_ucForcedColor[3];
unsigned char GLI_g_bLightingIsOff;
unsigned long GLI_g_a2_ulVertexCopySizes[2];

void GLI_vDisableDepthTest(void)
{
    GLI_vEndWorldSprites();
    GLI_g_p_stD3DDevice->lpVtbl->GetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZENABLE, &GLI_g_ulSavedZEnable);
    if (GLI_g_stRenderStates.ulZEnable != 0)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZENABLE, 0);
        GLI_g_stRenderStates.ulZEnable = 0;
    }
}

void GLI_vEnableDepthTest(void)
{
    GLI_vEndWorldSprites();
    if (GLI_g_stRenderStates.ulZEnable != GLI_g_ulSavedZEnable)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZENABLE, GLI_g_ulSavedZEnable);
        GLI_g_stRenderStates.ulZEnable = GLI_g_ulSavedZEnable;
    }
}

void GLI_vLockSpriteVertices(unsigned long ulNbVertices)
{
    if (GLI_g_ulNextSpriteVertex + ulNbVertices < C_SpriteVertices)
    {
        if (GLI_g_hWorldSpriteTexture == GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture)
            return;
        GLI_vEndWorldSprites();
        GLI_g_hWorldSpriteMaterial = GLI_BIG_GLOBALS->hCurrentMaterial;
        GLI_g_hWorldSpriteTexture = GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture;
        if (FAILED(GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, (BYTE **)&GLI_g_d_stSpriteVertices, D3DLOCK_NOOVERWRITE)))
        {
            GLI_g_d_stSpriteVertices = NULL;
            return;
        }
        GLI_g_a2_bVertexBufferLocked[GLI_g_lCurrentVertexBuffer] = TRUE;
    }
    else
    {
        GLI_vEndWorldSprites();
        if (FAILED(GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, (BYTE **)&GLI_g_d_stSpriteVertices, D3DLOCK_DISCARD)))
        {
            GLI_g_d_stSpriteVertices = NULL;
            return;
        }
        GLI_g_ulNextSpriteVertex = 0;
        GLI_g_ulFirstSpriteVertex = 0;
        GLI_g_a2_bVertexBufferLocked[GLI_g_lCurrentVertexBuffer] = TRUE;
    }
}

void GLI_vUnlockSpriteVertices(void)
{
    if (GLI_g_a2_bVertexBufferLocked[GLI_g_lCurrentVertexBuffer])
        GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_g_a2_bVertexBufferLocked[GLI_g_lCurrentVertexBuffer] = 0;
}

void GLI_vResetDelayedSprites(void)
{
    GLI_g_ulNbDelayedSprites = 0;
}

void GLI_vCreateDynamicBuffers(void)
{
    DWORD   ulUsage = D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY;
    HRESULT hr;
    unsigned long i;

    if (!GLI_bIsTnL())
    ulUsage = D3DUSAGE_DYNAMIC | D3DUSAGE_SOFTWAREPROCESSING | D3DUSAGE_WRITEONLY;
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, C_SpriteVertices * sizeof(struct GLI_tdstSpriteVertex_), ulUsage, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, D3DPOOL_DEFAULT, &GLI_g_p_stDynamicVertexBuffer);
    if (FAILED(hr))
    {
        GLI_vReportD3DError(hr);
        return;
    }
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, 4 * C_ScreenVertices * sizeof(struct GLI_tdstScreenVertex_), ulUsage, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1, D3DPOOL_DEFAULT, &GLI_g_a2_p_stScreenVertexBuffers[0]);
    if (FAILED(hr))
    {
        GLI_vReportD3DError(hr);
        return;
    }
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, 64 * sizeof(struct GLI_tdstScreenVertex_), ulUsage, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1, D3DPOOL_DEFAULT, &GLI_g_a2_p_stScreenVertexBuffers[1]);
    if (FAILED(hr))
    {
        GLI_vReportD3DError(hr);
        return;
    }
    GLI_g_ulNextSpriteVertex = 0;
    GLI_g_ulNextScreenVertex = 0;
    GLI_g_ulNextLifeBarVertex = 0;
    GLI_g_ulFirstSpriteVertex = 0;
    if (GLI_g_a2_p_stScreenVertexBuffers[0] != NULL && SUCCEEDED(GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Lock(GLI_g_a2_p_stScreenVertexBuffers[0], 0, 0, (BYTE **)&GLI_g_d_stScreenVertices, D3DLOCK_NOOVERWRITE)))
    {
        for (i = 0; i < C_ScreenVertices; i++)
        {
            GLI_g_d_stScreenVertices[i].xZ = 0.0f;
            GLI_g_d_stScreenVertices[i].xRHW = 0.99999f;
        }
        GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Unlock(GLI_g_a2_p_stScreenVertexBuffers[0]);
        if (GLI_g_a2_p_stScreenVertexBuffers[1] != NULL)
        {
            if (FAILED(GLI_g_a2_p_stScreenVertexBuffers[1]->lpVtbl->Lock(GLI_g_a2_p_stScreenVertexBuffers[1], 0, 0, (BYTE **)&GLI_g_d_vLifeBarVertices, D3DLOCK_DISCARD)))
            {
                GLI_g_d_vLifeBarVertices = NULL;
                return;
            }
            GLI_g_a2_p_stScreenVertexBuffers[1]->lpVtbl->Unlock(GLI_g_a2_p_stScreenVertexBuffers[1]);
        }
        else
        {
            GLI_g_d_vLifeBarVertices = NULL;
            return;
        }
        if (GLI_g_p_stQuadIndexBuffer == NULL)
            GLI_g_p_stQuadIndexBuffer = GLI_p_stCreateQuadIndexBuffer(C_SpriteVertices / 4);

        return;
    }
    GLI_g_d_stScreenVertices = NULL;
}

void GLI_vReleaseDynamicBuffers(void)
{
    GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Release(GLI_g_a2_p_stScreenVertexBuffers[0]);
    GLI_g_d_stScreenVertices = NULL;
    GLI_g_a2_p_stScreenVertexBuffers[1]->lpVtbl->Release(GLI_g_a2_p_stScreenVertexBuffers[1]);
    GLI_g_d_vLifeBarVertices = NULL;
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Release(GLI_g_p_stDynamicVertexBuffer);
    GLI_g_d_stSpriteVertices = NULL;
    if (GLI_g_p_stQuadVertexBuffer != NULL)
    {
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Release(GLI_g_p_stQuadVertexBuffer);
        GLI_g_p_stQuadVertexBuffer = NULL;
    }
    if (GLI_g_p_stQuadIndexBuffer != NULL)
    {
        while (GLI_g_p_stQuadIndexBuffer->lpVtbl->Release(GLI_g_p_stQuadIndexBuffer) != 0)
            ;
        GLI_g_p_stQuadIndexBuffer = NULL;
    }
    GLI_g_ulNextSpriteVertex = 0;
    GLI_g_ulNextScreenVertex = 0;
    GLI_g_ulFirstSpriteVertex = 0;
    GLI_g_ulNbQuadVertices = 0;
    GLI_g_hWorldSpriteMaterial = NULL;
    GLI_g_hWorldSpriteTexture = NULL;
}

void GLI_vDrawDelayedSprite(GLI_tdstSpriteToDraw *p_stSprite)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    unsigned long ulMaterialType;

    p_stGlobals->hCurrentMaterial = p_stSprite->hMaterial;
    ulMaterialType = p_stGlobals->hCurrentMaterial->ulMaterialType;
    p_stGlobals->hCurrentMaterial->ulMaterialType = ulMaterialType & ~0x400;
    GLI_vPrepareMaterial();
    GLI_vBeginDrawState();
    GLI_vSetMaterialStatesOfSortedElement();
    switch (p_stSprite->cType)
    {
        case GLI_C_cSpriteLookat:
            GLI_vAddLookatSprite(&p_stSprite->stCenter, p_stSprite->u.stSize.xSizeX, p_stSprite->u.stSize.xSizeY, p_stGlobals->p_stVpt, p_stSprite->lColor);
            break;
        case GLI_C_cSpritePlanar:
            GLI_vDrawPlanarSprite(&p_stSprite->stCenter, p_stSprite->u.stSize.xSizeX, p_stSprite->u.stSize.xSizeY, p_stGlobals->p_stVpt, p_stSprite->lColor);
            break;
        case GLI_C_cSpriteOriented:
            GLI_vDrawOrientedSprite(&p_stSprite->stCenter, p_stSprite->u.stSize.xSizeX, p_stSprite->u.stSize.xSizeY, p_stGlobals->p_stVpt, p_stSprite->lColor, &p_stSprite->u.stSize.stAxisX, &p_stSprite->u.stSize.stAxisZ);
            break;
        case GLI_C_cSpriteQuad:
            GLI_vDrawQuad(&p_stSprite->stCenter, &p_stSprite->u.a3_stCorner[0], &p_stSprite->u.a3_stCorner[1], &p_stSprite->u.a3_stCorner[2], p_stSprite->lColor);
            break;
    }
    p_stGlobals->hCurrentMaterial->ulMaterialType = ulMaterialType;
}

static __inline void GLI_fn_vTransformSpriteCenter(struct MTH3D_tdstVector_ *_p_stVertex, struct MTH4D_tdstMatrix_ *_p_stMatrix, struct MTH3D_tdstVector_ *_p_stDest)
{
    _p_stDest->xX = MTH_M_xAdd(MTH_M_xMulAddMulAddMul(_p_stVertex->xX, _p_stMatrix->stCol_0.xX, _p_stVertex->xY, _p_stMatrix->stCol_1.xX, _p_stVertex->xZ, _p_stMatrix->stCol_2.xX), _p_stMatrix->stCol_3.xX);
    _p_stDest->xY = MTH_M_xAdd(MTH_M_xMulAddMulAddMul(_p_stVertex->xX, _p_stMatrix->stCol_0.xY, _p_stVertex->xY, _p_stMatrix->stCol_1.xY, _p_stVertex->xZ, _p_stMatrix->stCol_2.xY), _p_stMatrix->stCol_3.xY);
    _p_stDest->xZ = MTH_M_xAdd(MTH_M_xMulAddMulAddMul(_p_stVertex->xX, _p_stMatrix->stCol_0.xZ, _p_stVertex->xY, _p_stMatrix->stCol_1.xZ, _p_stVertex->xZ, _p_stMatrix->stCol_2.xZ), _p_stMatrix->stCol_3.xZ);
}

void GLI_vDrawSpriteOfObject(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, struct GEO_tdstIndexedSprite_ *p_stSprite, struct GLI_tdstDrawMatrix_ *p_stMatrix)
{
    struct MTH4D_tdstMatrix_ *p_stWorld = (struct MTH4D_tdstMatrix_ *)GLI_BIG_GLOBALS->a4_a4_fSpriteWorldMatrix;

    if (p_stSprite->hSprite != NULL && !(p_stSprite->hSprite->d_xSpriteDrawMode[0] & GEO_C_lSpriteDrawDisable))
    {
        GLI_vEndWorldSprites();
        GLI_vSetMaterialStatesOfSortedElement();
        GLI_M_vTestSpriteVertices(4);
        GLI_fn_vTransformSpriteCenter(&p_stObj->d_stListOfPoints[p_stSprite->xCenterPoint], p_stWorld, (struct MTH3D_tdstVector_ *)p_stMatrix->a4_a4_f[3]);
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, (D3DMATRIX *)p_stMatrix);
        GLI_M_vLockSpriteVertices(4);
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xX = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xX = -(GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xX = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xX = p_stSprite->hSprite->d_xSizeOfSprite->xX);
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xZ = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xZ = -(GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xZ = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xZ = p_stSprite->hSprite->d_xSizeOfSprite->xY);
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xY = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xY = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xY = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xY = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = 1.0f;
        if (p_stSprite->hSprite->d_xSpriteDrawMode[0] & GEO_C_lSpriteDrawMode2DScaled)
            GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = 0xFFFFFFFF;
        else
            GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = GLI_BIG_GLOBALS->ulColorInitForSprite;
        GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
        GLI_M_vResetTextureTransform();
        GLI_M_vDrawSpriteQuad();
    }
}

void GLI_vDrawWorldTriangleWithUVs(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *a3_stPoint, struct GLI_tdst2DUVValues_ *a3_stUV, struct GLI_tdstMaterial_ *hMaterial)
{
    long lDrawModeMask;
    long i;

    GLI_vEndWorldSprites();
    GLI_M_vTestSpriteVertices(4);
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask & 0xFFFFFBF7;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_vPrepareMaterial();
    if (GLI_BIG_GLOBALS->lClippingModeMask & GLI_C_lIsSorted)
        GLI_vSetMaterialStatesOfSortedElement();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_M_vResetTextureTransform();
    GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &GLI_g_stIdentityMatrix);
    GLI_M_vLockSpriteVertices(3);
    for (i = 0; i < 3; i++)
    {
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + i].stPosition.xX = a3_stPoint[i].xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + i].stPosition.xY = a3_stPoint[i].xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + i].stPosition.xZ = a3_stPoint[i].xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + i].ulColor = 0xFFFFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + i].xU = a3_stUV[i].xU;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + i].xV = a3_stUV[i].xV;
    }
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    GLI_g_p_stD3DDevice->lpVtbl->DrawPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, GLI_g_ulNextSpriteVertex, 1);
    GLI_M_vResetTextureTransform();
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    GLI_g_ulNextSpriteVertex += 3;
    GLI_g_ulFirstSpriteVertex += 3;
}

GLI_tdstSpriteToDraw GLI_g_a_stDelayedSprites[GLI_C_ulNbDelayedSprites];
static __inline void GLI_fn_vAddWorldQuad(struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor)
{
    GLI_tdstSpriteToDraw *p_stSprite;

    if (GLI_g_ulNbDelayedSprites == GLI_C_ulNbDelayedSprites)
    {
        Erm_M_vBreak();
    }
    else
    {
        p_stSprite = &GLI_g_a_stDelayedSprites[GLI_g_ulNbDelayedSprites++];
        p_stSprite->cType = GLI_C_cSpriteQuad;
        p_stSprite->stCenter = *p_stA;
        p_stSprite->u.a3_stCorner[0] = *p_stB;
        p_stSprite->u.a3_stCorner[1] = *p_stC;
        p_stSprite->u.a3_stCorner[2] = *p_stD;
        p_stSprite->hMaterial = hMaterial;
        p_stSprite->lColor = ulColor;
        GLI_vAddElementToSortedDrawList(p_stSprite, GLI_C_lElementDelayedSprite, 0);    /* FIX(BUGS.md#16) */
    }
}

void GLI_vDrawWorldQuadOpt(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, struct GLI_tdstMaterial_ *hMaterial)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;

    p_stGlobals->p_stObj = NULL;
    g_bTakeCareOfAnimationCoordination = 1;
    g_BaseTimeForParticleAnimation = 1.0f;
    g_bOneShotAnim = 1;
    g_bHasTextureAnimationFinished = 0;
    p_stGlobals->hCurrentMaterial = hMaterial;
    p_stGlobals->lDrawModeMask = 0xFFFFFBF7;
    GLI_vPrepareMaterial();
    if (p_stGlobals->lClippingModeMask & GLI_C_lIsSorted)
    {
        if (SCT_g_ulDisplayingAgos == 0)
            GLI_fn_vAddWorldQuad(p_stA, p_stB, p_stC, p_stD, hMaterial, p_stGlobals->ulColorInitForSprite);
        else
        {
            GLI_vBeginDrawState();
            GLI_vSetMaterialStatesOfSortedElement();
            GLI_vDrawQuad(p_stA, p_stB, p_stC, p_stD, p_stGlobals->ulColorInitForSprite);
        }
    }
    else
        GLI_vDrawQuad(p_stA, p_stB, p_stC, p_stD, p_stGlobals->ulColorInitForSprite);
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
}

long GLI_vDrawWorldSpriteOpt(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulDepth)
{
    long lDrawModeMask;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = (float)ulDepth;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask = 0xFFFFFBF7;
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & GLI_C_lIsSorted)
        GLI_vAddLookatSprite(p_stCenter, xSizeX, xSizeY, p_stVpt, -1);
    else
        GLI_vAddLookatSprite(p_stCenter, xSizeX, xSizeY, p_stVpt, -1);
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    return g_bHasTextureAnimationFinished;
}

long GLI_vDrawWorldSpriteColor(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, void *p_vViewport, unsigned long ulDepth, long lColor)
{
    long lDrawModeMask;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = (float)ulDepth;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType;
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & GLI_C_lIsSorted)
        GLI_vAddLookatSpriteWithColor(p_stCenter, xSizeX, xSizeY, p_vViewport, lColor);
    else
        GLI_vAddLookatSpriteWithColor(p_stCenter, xSizeX, xSizeY, p_vViewport, lColor);
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    return g_bHasTextureAnimationFinished;
}

void GLI_vEndWorldSprites(void)
{
    struct GLI_tdstMaterial_ *hSavedMaterial;
    unsigned long ulNbVertices;

    if (GLI_g_hWorldSpriteMaterial == NULL)
    {
        GLI_vUnlockSpriteVertices();
        GLI_g_ulFirstSpriteVertex = GLI_g_ulNextSpriteVertex;
        return;
    }
    if (GLI_g_ulNextSpriteVertex - GLI_g_ulFirstSpriteVertex != 0)
    {
        hSavedMaterial = GLI_BIG_GLOBALS->hCurrentMaterial;
        GLI_BIG_GLOBALS->hCurrentMaterial = GLI_g_hWorldSpriteMaterial;
        GLI_g_bLightingIsOff = TRUE;
        GLI_xRefreshAnimatedTexture(GLI_g_hWorldSpriteMaterial);
        GLI_vBeginDrawState();
        GLI_vSetMaterialStatesOfWorldSprites();
        GLI_BIG_GLOBALS->hCurrentMaterial = hSavedMaterial;
        if (SUCCEEDED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &GLI_g_stIdentityMatrix)))
        {
            GLI_vUnlockSpriteVertices();
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, GLI_g_ulFirstSpriteVertex);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, 24);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
            ulNbVertices = GLI_g_ulNextSpriteVertex - GLI_g_ulFirstSpriteVertex;
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, ulNbVertices, 0, ulNbVertices / 2);
            GLI_g_bLightingIsOff = FALSE;
            GLI_g_ulFirstSpriteVertex = GLI_g_ulNextSpriteVertex;
            if (((GLI_g_ulNextSpriteVertex + 4) & ~3) >= C_SpriteVertices)
            {
                GLI_g_ulNextSpriteVertex = 0;
                GLI_g_ulFirstSpriteVertex = 0;
            }
        }
    }
}

void GLI_vAddLookatSprite(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor)
{
    struct MTH3D_tdstVector_ stX;
    struct MTH3D_tdstVector_ stY;
    unsigned long ulColor = ((unsigned long)(unsigned char)(long)(GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;

    stX.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xX * xSizeX;
    stX.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xY * xSizeX;
    stX.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xZ * xSizeX;
    stY.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xX * xSizeY;
    stY.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xY * xSizeY;
    stY.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xZ * xSizeY;
    GLI_vLockSpriteVertices(4);
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xX = stY.xX + p_stCenter->xX + stX.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xX = p_stCenter->xX + stX.xX - stY.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xX = p_stCenter->xX - stX.xX + stY.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xX = p_stCenter->xX - stX.xX - stY.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xZ = p_stCenter->xZ + stX.xZ - stY.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xZ = p_stCenter->xZ - stX.xZ - stY.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xZ = p_stCenter->xZ - stX.xZ + stY.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xZ = stY.xZ + p_stCenter->xZ + stX.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xY = p_stCenter->xY - stX.xY + stY.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xY = stY.xY + stX.xY + p_stCenter->xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xY = p_stCenter->xY + stX.xY - stY.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xY = p_stCenter->xY - stX.xY - stY.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = ulColor;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = 0.0f;
    GLI_g_ulNextSpriteVertex += 4;
}

void GLI_vAddLookatSpriteWithColor(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor)
{
    struct MTH3D_tdstVector_ stX;
    struct MTH3D_tdstVector_ stY;

    stX.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xX * xSizeX;
    stX.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xY * xSizeX;
    stX.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xZ * xSizeX;
    stY.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xX * xSizeY;
    stY.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xY * xSizeY;
    stY.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xZ * xSizeY;
    GLI_vLockSpriteVertices(4);
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xX = stY.xX + p_stCenter->xX + stX.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xX = p_stCenter->xX + stX.xX - stY.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xX = p_stCenter->xX - stX.xX + stY.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xX = p_stCenter->xX - stX.xX - stY.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xZ = p_stCenter->xZ + stX.xZ - stY.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xZ = p_stCenter->xZ - stX.xZ - stY.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xZ = p_stCenter->xZ - stX.xZ + stY.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xZ = stY.xZ + p_stCenter->xZ + stX.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xY = p_stCenter->xY - stX.xY + stY.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xY = stY.xY + stX.xY + p_stCenter->xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xY = p_stCenter->xY + stX.xY - stY.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xY = p_stCenter->xY - stX.xY - stY.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = lColor;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = 0.0f;
    GLI_g_ulNextSpriteVertex += 4;
}

static __inline void GLI_fn_vAddPlanarSprite(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor)
{
    GLI_tdstSpriteToDraw *p_stSprite;

    if (GLI_g_ulNbDelayedSprites == GLI_C_ulNbDelayedSprites)
    {
        Erm_M_vBreak();
    }
    else
    {
        p_stSprite = &GLI_g_a_stDelayedSprites[GLI_g_ulNbDelayedSprites++];
        p_stSprite->cType = GLI_C_cSpritePlanar;
        p_stSprite->stCenter = *p_stCenter;
        p_stSprite->hMaterial = hMaterial;
        p_stSprite->u.stSize.xSizeX = xSizeX;
        p_stSprite->u.stSize.xSizeY = xSizeY;
        p_stSprite->lColor = ulColor;
        GLI_vAddElementToSortedDrawList(p_stSprite, GLI_C_lElementDelayedSprite, 0);    /* FIX(BUGS.md#16) */
    }
}

long GLI_vDrawWorldPlanarSprite(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulDepth)
{
    long lDrawModeMask;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = (float)ulDepth;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask &= 0xFFFFFBF7;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 1;
    GLI_vPrepareMaterial();
    if (GLI_BIG_GLOBALS->lClippingModeMask & GLI_C_lIsSorted)
    {
        if (SCT_g_ulDisplayingAgos == 0)
            GLI_fn_vAddPlanarSprite(p_stCenter, xSizeX, xSizeY, hMaterial, GLI_BIG_GLOBALS->ulColorInitForSprite);
        else
        {
            GLI_vBeginDrawState();
            GLI_vSetMaterialStatesOfSortedElement();
            GLI_vDrawPlanarSprite(p_stCenter, xSizeX, xSizeY, p_stVpt, GLI_BIG_GLOBALS->ulColorInitForSprite);
        }
    }
    else
        GLI_vDrawPlanarSprite(p_stCenter, xSizeX, xSizeY, p_stVpt, GLI_BIG_GLOBALS->ulColorInitForSprite);
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    return g_bHasTextureAnimationFinished;
}

void GLI_vDrawPlanarSprite(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor)
{
    GLI_BIG_GLOBALS->p_stObj = NULL;
    if (GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &GLI_g_stIdentityMatrix) < 0)
        return;
    GLI_vEndWorldSprites();
    GLI_vSetZWriteOfMaterial();
    GLI_vSetMaterialStatesOfSortedElement();
    GLI_M_vTestSpriteVertices(4);
    GLI_M_vLockSpriteVertices(4);
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xX = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xX = MTH_M_xAdd(p_stCenter->xX, xSizeX);
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xX = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xX = MTH_M_xSub(p_stCenter->xX, xSizeX);
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xY = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xY = MTH_M_xAdd(p_stCenter->xY, xSizeY);
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xY = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xY = MTH_M_xSub(p_stCenter->xY, xSizeY);
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xZ = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xZ = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xZ = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xZ = p_stCenter->xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = lColor;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = 1.0f;
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
}

static __inline void GLI_fn_vAddOrthoPlanarSprite(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, struct MTH3D_tdstVector_ *p_stAxisX, struct MTH3D_tdstVector_ *p_stAxisZ, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor)
{
    GLI_tdstSpriteToDraw *p_stSprite;

    if (GLI_g_ulNbDelayedSprites == GLI_C_ulNbDelayedSprites)
    {
        Erm_M_vBreak();
    }
    else
    {
        p_stSprite = &GLI_g_a_stDelayedSprites[GLI_g_ulNbDelayedSprites++];
        p_stSprite->cType = GLI_C_cSpriteOriented;
        p_stSprite->stCenter = *p_stCenter;
        p_stSprite->hMaterial = hMaterial;
        p_stSprite->u.stSize.xSizeX = xSizeX;
        p_stSprite->u.stSize.xSizeY = xSizeY;
        p_stSprite->u.stSize.stAxisX = *p_stAxisX;
        p_stSprite->u.stSize.stAxisZ = *p_stAxisZ;
        p_stSprite->lColor = ulColor;
        GLI_vAddElementToSortedDrawList(p_stSprite, GLI_C_lElementDelayedSprite, 0);    /* FIX(BUGS.md#16) */
    }
}

long GLI_vDrawWorldOrthoPlanarSprite(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulDepth, struct MTH3D_tdstVector_ *p_stAxisX, struct MTH3D_tdstVector_ *p_stAxisZ)
{
    long lDrawModeMask;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = (float)ulDepth;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_vPrepareMaterial();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & GLI_C_lIsSorted)
    {
        if (SCT_g_ulDisplayingAgos == 0)
            GLI_fn_vAddOrthoPlanarSprite(p_stCenter, xSizeX, xSizeY, p_stAxisX, p_stAxisZ, hMaterial, GLI_BIG_GLOBALS->ulColorInitForSprite);
        else
        {
            GLI_vBeginDrawState();
            GLI_vSetZWriteOfMaterial();
            GLI_vSetMaterialStatesOfSortedElement();
            GLI_vDrawOrientedSprite(p_stCenter, xSizeX, xSizeY, p_stVpt, GLI_BIG_GLOBALS->ulColorInitForSprite, p_stAxisX, p_stAxisZ);
        }
    }
    else
        GLI_vDrawOrientedSprite(p_stCenter, xSizeX, xSizeY, p_stVpt, GLI_BIG_GLOBALS->ulColorInitForSprite, p_stAxisX, p_stAxisZ);
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    return g_bHasTextureAnimationFinished;
}

long GLI_vDrawWorldOrthoPlanarSpriteColor(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulDepth, struct MTH3D_tdstVector_ *p_stAxisX, struct MTH3D_tdstVector_ *p_stAxisZ, unsigned long ulColor)
{
    long lDrawModeMask;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = (float)ulDepth;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask &= 0xFFFFFBF7;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_vPrepareMaterial();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & GLI_C_lIsSorted)
    {
        if (SCT_g_ulDisplayingAgos == 0)
            GLI_fn_vAddOrthoPlanarSprite(p_stCenter, xSizeX, xSizeY, p_stAxisX, p_stAxisZ, hMaterial, ulColor);
        else
        {
            GLI_vBeginDrawState();
            GLI_vSetZWriteOfMaterial();
            GLI_vSetMaterialStatesOfSortedElement();
            GLI_vDrawOrientedSprite(p_stCenter, xSizeX, xSizeY, p_stVpt, ulColor, p_stAxisX, p_stAxisZ);
        }
    }
    else
        GLI_vDrawOrientedSprite(p_stCenter, xSizeX, xSizeY, p_stVpt, ulColor, p_stAxisX, p_stAxisZ);
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    return g_bHasTextureAnimationFinished;
}

void GLI_vDrawOrientedSprite(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor, struct MTH3D_tdstVector_ *p_stAxisX, struct MTH3D_tdstVector_ *p_stAxisZ)
{
    D3DMATRIX *p_stMatrix = (D3DMATRIX *)GLI_BIG_GLOBALS->a4_a4_fSpriteWorldMatrix;
    struct MTH3D_tdstVector_ stAxisY;

    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_vEndWorldSprites();
    GLI_g_bLightingIsOff = TRUE;
    GLI_vSetMaterialStatesOfSortedElement();
    GLI_M_vTestSpriteVertices(4);
    GLI_M_vResetTextureTransform();
    MTH3D_M_vCrossProductVectorWithoutBuffer(&stAxisY, p_stAxisX, p_stAxisZ);
    p_stMatrix->m[0][0] = p_stAxisX->xX;
    p_stMatrix->m[0][1] = p_stAxisX->xY;
    p_stMatrix->m[0][2] = p_stAxisX->xZ;
    p_stMatrix->m[1][0] = p_stAxisZ->xX;
    p_stMatrix->m[1][1] = p_stAxisZ->xY;
    p_stMatrix->m[1][2] = p_stAxisZ->xZ;
    p_stMatrix->m[2][0] = stAxisY.xX;
    p_stMatrix->m[2][1] = stAxisY.xY;
    p_stMatrix->m[2][2] = stAxisY.xZ;
    p_stMatrix->m[0][3] = p_stMatrix->m[1][3] = p_stMatrix->m[2][3] = 0.0f;
    p_stMatrix->m[3][0] = p_stCenter->xX;
    p_stMatrix->m[3][1] = p_stCenter->xY;
    p_stMatrix->m[3][2] = p_stCenter->xZ;
    p_stMatrix->m[3][3] = 1.0f;
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, (D3DMATRIX *)p_stMatrix)))
        return;
    GLI_M_vLockSpriteVertices(4);
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xX = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xX = -xSizeX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xX = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xX = xSizeX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xY = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xY = -xSizeY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xY = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xY = xSizeY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xZ = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xZ = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xZ = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xZ = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = lColor;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = 1.0f;
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
    GLI_g_bLightingIsOff = FALSE;
}

void GLI_vDrawQuad(struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, long lColor)
{
    GLI_vEndWorldSprites();
    GLI_vSetMaterialStatesOfSortedElement();
    GLI_M_vTestSpriteVertices(4);
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &GLI_g_stIdentityMatrix)))
        return;
    GLI_M_vLockSpriteVertices(4);
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition = *p_stA;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition = *p_stB;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition = *p_stC;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition = *p_stD;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = lColor;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = 1.0f;
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
}

void GLI_vDrawWorldQuadWithUVsOpt(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, float xU0, float xV0, float xU1, float xV1, struct GLI_tdstMaterial_ *hMaterial)
{
    long lDrawModeMask;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    GLI_vLockSpriteVertices(4);
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition = *p_stA;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition = *p_stB;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition = *p_stC;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition = *p_stD;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = ((unsigned long)(long)(GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = xV1;
    GLI_g_ulNextSpriteVertex += 4;
    GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = lDrawModeMask;
}

void GLI_vDrawWorldQuadWithUVsAndAlpha(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, float xU0, float xV0, float xU1, float xV1, float xAlphaA, float xAlphaB, float xAlphaC, float xAlphaD, struct GLI_tdstMaterial_ *hMaterial)
{
    long lDrawModeMask;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    GLI_vLockSpriteVertices(4);
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition = *p_stA;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition = *p_stB;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition = *p_stC;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition = *p_stD;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = ((unsigned long)(long)(xAlphaA * 255.0f) << 24) | 0xFFFFFF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = ((unsigned long)(long)(xAlphaB * 255.0f) << 24) | 0xFFFFFF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = ((unsigned long)(long)(xAlphaC * 255.0f) << 24) | 0xFFFFFF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = ((unsigned long)(long)(xAlphaD * 255.0f) << 24) | 0xFFFFFF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = xV1;
    GLI_g_ulNextSpriteVertex += 4;
    GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = lDrawModeMask;
}

void GLI_vDrawWorldQuadWithUVsAndFade(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, float xU0, float xV0, float xU1, float xV1, struct GLI_tdstMaterial_ *hMaterial, float xAlpha, float xFade)
{
    struct MTH3D_tdstVector_ stDelta, stE, stF, stG, stH;
    unsigned long ulColor = ((unsigned long)(long)(xAlpha * 255.0f) << 24) | 0xFFFFFF;
    long lDrawModeMask;
    float xDelta, xV2, xV3;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    stDelta.xX = (p_stC->xX - p_stB->xX) * xFade;
    stDelta.xY = (p_stC->xY - p_stB->xY) * xFade;
    stDelta.xZ = (p_stC->xZ - p_stB->xZ) * xFade;
    stE.xX = p_stB->xX + stDelta.xX;
    stE.xY = p_stB->xY + stDelta.xY;
    stE.xZ = p_stB->xZ + stDelta.xZ;
    stF.xX = p_stC->xX - stDelta.xX;
    stF.xY = p_stC->xY - stDelta.xY;
    stF.xZ = p_stC->xZ - stDelta.xZ;
    stDelta.xX = (p_stD->xX - p_stA->xX) * xFade;
    stDelta.xY = (p_stD->xY - p_stA->xY) * xFade;
    stDelta.xZ = (p_stD->xZ - p_stA->xZ) * xFade;
    stH.xX = p_stD->xX - stDelta.xX;
    stH.xY = p_stD->xY - stDelta.xY;
    stH.xZ = p_stD->xZ - stDelta.xZ;
    stG.xX = p_stA->xX + stDelta.xX;
    stG.xY = p_stA->xY + stDelta.xY;
    stG.xZ = p_stA->xZ + stDelta.xZ;
    xDelta = (xV1 - xV0) * xFade;
    xV2 = xV0 + xDelta;
    xV3 = xV1 - xDelta;
    GLI_vLockSpriteVertices(12);
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition = *p_stA;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition = *p_stB;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition = stE;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition = stG;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].stPosition = stG;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].stPosition = stE;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 6].stPosition = stF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 7].stPosition = stH;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 8].stPosition = stH;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 9].stPosition = stF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 10].stPosition = *p_stC;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 11].stPosition = *p_stD;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = 0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = ulColor;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 6].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 7].ulColor = ulColor;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 8].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 9].ulColor = ulColor;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 10].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 11].ulColor = 0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 6].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 7].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 8].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 9].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 10].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 11].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = xV2;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = xV2;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].xV = xV2;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].xV = xV2;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 6].xV = xV3;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 7].xV = xV3;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 8].xV = xV3;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 9].xV = xV3;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 10].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 11].xV = xV1;
    GLI_g_ulNextSpriteVertex += 12;
    GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = lDrawModeMask;
}

void GLI_vDrawWorldTwoTrianglesWithUVs(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, float xU0, float xV0, float xU1, float xV1, struct MTH3D_tdstVector_ *p_stD, struct MTH3D_tdstVector_ *p_stE, struct MTH3D_tdstVector_ *p_stF, float xU2, float xV2, float xU3, float xV3, struct GLI_tdstMaterial_ *hMaterial)
{
    GLI_vEndWorldSprites();
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    GLI_vBeginDrawState();
    GLI_vPrepareMaterial();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & GLI_C_lIsSorted)
    {
        GLI_vSetZWriteOfMaterial();
        GLI_vSetMaterialStatesOfSortedElement();
    }
    GLI_M_vTestSpriteVertices(12);
    if (GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &GLI_g_stIdentityMatrix) < 0)
        return;
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_M_vLockSpriteVertices(6);
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition = *p_stA;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition = *p_stB;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition = *p_stC;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition = *p_stD;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].stPosition = *p_stE;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].stPosition = *p_stF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].ulColor = ((unsigned long)(long)(GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = xU2;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].xU = xU3;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].xU = xU3;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = xV2;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].xV = xV2;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].xV = xV3;
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_M_vResetTextureTransform();
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    GLI_g_p_stD3DDevice->lpVtbl->DrawPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, GLI_g_ulNextSpriteVertex, 2);
    GLI_g_ulNextSpriteVertex += 6;
    GLI_g_ulFirstSpriteVertex += 6;
}

void GLI_vDraw2DSpriteWithUVWithOptimization(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xRight, float xTop, float xBottom, float xU0, float xU1, float xV0, float xV1, struct GLI_tdstMaterial_ *hMaterial)
{
    long lFogIsOn;

    xLeft += (float)p_stVpt->iOffsetPosX;
    xTop += (float)p_stVpt->iOffsetPosY;
    xRight += (float)p_stVpt->iOffsetPosX;
    xBottom += (float)p_stVpt->iOffsetPosY;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_vBeginDrawState();
    GLI_vPrepareMaterial();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & GLI_C_lIsSorted)
    {
        GLI_vSetZWriteOfMaterial();
        GLI_vSetMaterialStatesOfSortedElement();
    }
    GLI_M_vLockScreenVertices(4);
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xX = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xX = xRight;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xX = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xX = xLeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xY = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xY = xTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xY = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xY = xBottom;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].ulColor = GLI_M_ulColorOfBytes((unsigned char)(MTH_tdllInteger)(GLI_xGetGlobalAlpha() * hMaterial->stAmbient.xA * 255.0f), hMaterial->stAmbient.xR * 255.0f, hMaterial->stAmbient.xG * 255.0f, hMaterial->stAmbient.xB * 255.0f);
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xU = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xU = xU1;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xU = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xU = xU0;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xV = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xV = xV1;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xV = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xV = xV0;
    GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Unlock(GLI_g_a2_p_stScreenVertexBuffers[0]);
    GLI_M_vResetTextureTransform();
    lFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vDrawScreenQuad();
    if (lFogIsOn == 1)
        GLI_vFogOn();
}

void GLI_vDrawWorldSemiLookatSprite(struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct GLI_tdstMaterial_ *hMaterial, float xSize, struct GLD_tdstViewportAttributes_ *p_stVpt, float xAnimTime, long bFading, float xAlphaA, float xAlphaB)
{
    struct MAT_tdstTransformation_ stInverse;
    struct MTH3D_tdstVector_ stDelta, stAxisX, stCentre, stAxisZ;
    float xLength;
    long lSavedMask;

    GLI_BIG_GLOBALS->p_stObj = NULL;
    g_bTakeCareOfAnimationCoordination = 1;
    g_BaseTimeForParticleAnimation = xAnimTime;
    g_bOneShotAnim = 1;
    g_bHasTextureAnimationFinished = 0;
    GLI_vEndWorldSprites();
    GLI_M_vTestSpriteVertices(12);
    MAT_fn_vInvert(&stInverse, &(*(struct GLI_tdstCamera_ **)p_stVpt->p_vSpecificToXD)->stMatrix);
    stDelta.xX = p_stB->xX - p_stA->xX;
    stDelta.xY = p_stB->xY - p_stA->xY;
    stDelta.xZ = p_stB->xZ - p_stA->xZ;
    stCentre.xX = p_stA->xX + stDelta.xX * 0.5f;
    stCentre.xY = p_stA->xY + stDelta.xY * 0.5f;
    stCentre.xZ = p_stA->xZ + stDelta.xZ * 0.5f;
    xLength = MTH3D_M_xNormVector(&stDelta) * 0.5f;
    GLI_v_CalculateVectorsFor3DRain(&stInverse, &stDelta, xSize, xLength);
    stAxisX = GLI_g_stXVect;
    stAxisZ = GLI_g_stYVect;
    g_bTakeCareOfAnimationCoordination = 1;
    g_BaseTimeForParticleAnimation = xAnimTime;
    g_bOneShotAnim = 1;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    lSavedMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->lDrawModeMask = 0xFFFFFBF7;
    GLI_BIG_GLOBALS->lCurrentDrawMask = 0xFFFFFBF7;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = GLI_BIG_GLOBALS->lCurrentDrawMask;
    GLI_vBeginDrawState();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_vPrepareMaterial();
    if (GLI_BIG_GLOBALS->lClippingModeMask & GLI_C_lIsSorted)
    {
        GLI_vSetZWriteOfMaterial();
        GLI_vSetMaterialStatesOfSortedElement();
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &GLI_g_stIdentityMatrix);
    if (bFading)
    {
        GLI_M_vLockSpriteVertices(12);
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xX = stCentre.xX - stAxisX.xX - stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xY = stCentre.xY - stAxisX.xY - stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xZ = stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = 0x00FFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xX = stCentre.xX + stAxisX.xX - stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xY = stCentre.xY + stAxisX.xY - stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xZ = stCentre.xZ + stAxisX.xZ - stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = 0x00FFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xX = stCentre.xX + stAxisX.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xY = stCentre.xY + stAxisX.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xZ = stCentre.xZ + stAxisX.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = 0.5f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = 0xFFFFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xX = stCentre.xX - stAxisX.xX - stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xY = stCentre.xY - stAxisX.xY - stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xZ = stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = 0x00FFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].stPosition.xX = stCentre.xX + stAxisX.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].stPosition.xY = stCentre.xY + stAxisX.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].stPosition.xZ = stCentre.xZ + stAxisX.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].xV = 0.5f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].ulColor = 0xFFFFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].stPosition.xX = stCentre.xX - stAxisX.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].stPosition.xY = stCentre.xY - stAxisX.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].stPosition.xZ = stCentre.xZ - stAxisX.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].xV = 0.5f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].ulColor = 0xFFFFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 6].stPosition.xX = stCentre.xX - stAxisX.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 6].stPosition.xY = stCentre.xY - stAxisX.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 6].stPosition.xZ = stCentre.xZ - stAxisX.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 6].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 6].xV = 0.5f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 6].ulColor = 0xFFFFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 7].stPosition.xX = stCentre.xX + stAxisX.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 7].stPosition.xY = stCentre.xY + stAxisX.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 7].stPosition.xZ = stCentre.xZ + stAxisX.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 7].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 7].xV = 0.5f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 7].ulColor = 0xFFFFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 8].stPosition.xX = stCentre.xX + stAxisX.xX + stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 8].stPosition.xY = stCentre.xY + stAxisX.xY + stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 8].stPosition.xZ = stCentre.xZ + stAxisX.xZ + stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 8].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 8].xV = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 8].ulColor = 0x00FFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 9].stPosition.xX = stCentre.xX - stAxisX.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 9].stPosition.xY = stCentre.xY - stAxisX.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 9].stPosition.xZ = stCentre.xZ - stAxisX.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 9].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 9].xV = 0.5f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 9].ulColor = 0xFFFFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 10].stPosition.xX = stCentre.xX + stAxisX.xX + stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 10].stPosition.xY = stCentre.xY + stAxisX.xY + stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 10].stPosition.xZ = stCentre.xZ + stAxisX.xZ + stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 10].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 10].xV = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 10].ulColor = 0x00FFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 11].stPosition.xX = stCentre.xX - stAxisX.xX + stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 11].stPosition.xY = stCentre.xY - stAxisX.xY + stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 11].stPosition.xZ = stCentre.xZ - stAxisX.xZ + stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 11].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 11].xV = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 11].ulColor = 0x00FFFFFF;
        GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        GLI_g_p_stD3DDevice->lpVtbl->DrawPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, GLI_g_ulNextSpriteVertex, 4);
        GLI_g_ulNextSpriteVertex += 12;
        GLI_g_ulFirstSpriteVertex += 12;
    }
    else
    {
        xAlphaA *= 1.0f / 255.0f;
        xAlphaB *= 1.0f / 255.0f;
        GLI_M_vLockSpriteVertices(6);
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xX = stCentre.xX - stAxisX.xX - stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xY = stCentre.xY - stAxisX.xY - stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xZ = stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)(xAlphaA * 255.0f), 255, 255, 255);
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xX = stCentre.xX + stAxisX.xX - stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xY = stCentre.xY + stAxisX.xY - stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xZ = stCentre.xZ + stAxisX.xZ - stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)(xAlphaA * 255.0f), 255, 255, 255);
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xX = stCentre.xX + stAxisX.xX + stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xY = stCentre.xY + stAxisX.xY + stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xZ = stCentre.xZ + stAxisX.xZ + stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)(xAlphaB * 255.0f), 255, 255, 255);
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xX = stCentre.xX - stAxisX.xX - stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xY = stCentre.xY - stAxisX.xY - stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xZ = stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)(xAlphaA * 255.0f), 255, 255, 255);
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].stPosition.xX = stCentre.xX + stAxisX.xX + stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].stPosition.xY = stCentre.xY + stAxisX.xY + stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].stPosition.xZ = stCentre.xZ + stAxisX.xZ + stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].xV = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)(xAlphaB * 255.0f), 255, 255, 255);
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].stPosition.xX = stCentre.xX - stAxisX.xX + stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].stPosition.xY = stCentre.xY - stAxisX.xY + stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].stPosition.xZ = stCentre.xZ - stAxisX.xZ + stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].xV = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)(xAlphaB * 255.0f), 255, 255, 255);
        GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        GLI_g_p_stD3DDevice->lpVtbl->DrawPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, GLI_g_ulNextSpriteVertex, 2);
        GLI_g_ulNextSpriteVertex += 6;
        GLI_g_ulFirstSpriteVertex += 6;
    }
    GLI_BIG_GLOBALS->lDrawModeMask = lSavedMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
}

void GLI_vDrawWorldSemiLookatSpriteWithUVs(struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct GLI_tdstMaterial_ *hMaterial, float xSize, struct GLD_tdstViewportAttributes_ *p_stVpt, float xU0, float xV0, float xU1, float xV1)
{
    struct MAT_tdstTransformation_ stInverse;
    struct MTH3D_tdstVector_ stDelta, stAxisX, stCentre, stAxisZ;
    float xLength;
    long lSavedMask;

    GLI_BIG_GLOBALS->p_stObj = NULL;
    g_bTakeCareOfAnimationCoordination = 1;
    g_BaseTimeForParticleAnimation = 1.0f;
    g_bOneShotAnim = 1;
    g_bHasTextureAnimationFinished = 0;
    GLI_vEndWorldSprites();
    GLI_M_vTestSpriteVertices(12);
    MAT_fn_vInvert(&stInverse, &(*(struct GLI_tdstCamera_ **)p_stVpt->p_vSpecificToXD)->stMatrix);
    stDelta.xX = p_stB->xX - p_stA->xX;
    stDelta.xY = p_stB->xY - p_stA->xY;
    stDelta.xZ = p_stB->xZ - p_stA->xZ;
    stCentre.xX = p_stA->xX + stDelta.xX * 0.5f;
    stCentre.xY = p_stA->xY + stDelta.xY * 0.5f;
    stCentre.xZ = p_stA->xZ + stDelta.xZ * 0.5f;
    xLength = MTH3D_M_xNormVector(&stDelta) * 0.5f;
    GLI_v_CalculateVectorsFor3DRain(&stInverse, &stDelta, xSize, xLength);
    stAxisX = GLI_g_stXVect;
    stAxisZ = GLI_g_stYVect;
    g_bTakeCareOfAnimationCoordination = 1;
    g_BaseTimeForParticleAnimation = 1.0f;
    g_bOneShotAnim = 1;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    lSavedMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->lDrawModeMask = 0xFFFFFBF7;
    GLI_BIG_GLOBALS->lCurrentDrawMask = 0xFFFFFBF7;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = GLI_BIG_GLOBALS->lCurrentDrawMask;
    GLI_vBeginDrawState();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_vPrepareMaterial();
    if (GLI_BIG_GLOBALS->lClippingModeMask & GLI_C_lIsSorted)
    {
        GLI_vSetZWriteOfMaterial();
        GLI_vSetMaterialStatesOfSortedElement();
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &GLI_g_stIdentityMatrix);
    GLI_M_vLockSpriteVertices(6);
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xX = stCentre.xX - stAxisX.xX - stAxisZ.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xY = stCentre.xY - stAxisX.xY - stAxisZ.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xZ = stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = 0xFFFFFFFF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xX = stCentre.xX + stAxisX.xX - stAxisZ.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xY = stCentre.xY + stAxisX.xY - stAxisZ.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xZ = stCentre.xZ + stAxisX.xZ - stAxisZ.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = 0xFFFFFFFF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xX = stCentre.xX + stAxisX.xX + stAxisZ.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xY = stCentre.xY + stAxisX.xY + stAxisZ.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xZ = stCentre.xZ + stAxisX.xZ + stAxisZ.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = 0xFFFFFFFF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xX = stCentre.xX - stAxisX.xX - stAxisZ.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xY = stCentre.xY - stAxisX.xY - stAxisZ.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xZ = stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = 0xFFFFFFFF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].stPosition.xX = stCentre.xX + stAxisX.xX + stAxisZ.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].stPosition.xY = stCentre.xY + stAxisX.xY + stAxisZ.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].stPosition.xZ = stCentre.xZ + stAxisX.xZ + stAxisZ.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 4].ulColor = 0xFFFFFFFF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].stPosition.xX = stCentre.xX - stAxisX.xX + stAxisZ.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].stPosition.xY = stCentre.xY - stAxisX.xY + stAxisZ.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].stPosition.xZ = stCentre.xZ - stAxisX.xZ + stAxisZ.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 5].ulColor = 0xFFFFFFFF;
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    GLI_g_p_stD3DDevice->lpVtbl->DrawPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, GLI_g_ulNextSpriteVertex, 2);
    GLI_g_ulNextSpriteVertex += 6;
    GLI_g_ulFirstSpriteVertex += 6;
    GLI_BIG_GLOBALS->lDrawModeMask = lSavedMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
}

void GLI_vBegin2DSpriteWithPercent(struct GLD_tdstViewportAttributes_ *p_stVpt, float *p_xLeft, float *p_xTop, float *p_xRight, float *p_xBottom, struct GLI_tdstMaterial_ *hMaterial)
{
    float xRatio;

    xRatio = (float)p_stVpt->dwWidth / (float)p_stVpt->dwHeight * 0.75f;
    *p_xRight = MTH_M_xMul(MTH_M_xMul(*p_xRight, 0.01f), (float)p_stVpt->dwWidth) + (float)p_stVpt->iOffsetPosX;
    *p_xTop = MTH_M_xMul(MTH_M_xMul(*p_xTop, 0.01f), (float)p_stVpt->dwHeight) + (float)p_stVpt->iOffsetPosY;
    *p_xLeft = MTH_M_xMul(MTH_M_xMul(*p_xLeft, 0.01f), (float)p_stVpt->dwWidth) + (float)p_stVpt->iOffsetPosX;
    *p_xBottom = MTH_M_xMul(MTH_M_xMul(*p_xBottom, 0.01f), (float)p_stVpt->dwHeight) + (float)p_stVpt->iOffsetPosY;
    *p_xTop *= xRatio;
    *p_xBottom *= xRatio;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBF7;
    GLI_vBeginDrawState();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_vPrepareMaterial();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_M_vLockScreenVertices(4);
    if (GLI_BIG_GLOBALS->lClippingModeMask & GLI_C_lIsSorted)
    {
        GLI_vSetZWriteOfMaterial();
        GLI_vSetMaterialStatesOfSortedElement();
    }
    if (g_GLI_bForceAAAColor)
    {
        unsigned long ulAlpha = GLI_BIG_GLOBALS->ulColorInitForSprite & 0xFF000000;
        unsigned long ulColor = (((GLI_g_a3_ucForcedColor[0] << 8) | GLI_g_a3_ucForcedColor[1]) << 8) | GLI_g_a3_ucForcedColor[2] | ulAlpha;

        GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].ulColor = ulAlpha | 0xFFFFFF;
        GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].ulColor = ulColor;
    }
    else
        GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].ulColor = GLI_BIG_GLOBALS->ulColorInitForSprite;
}

void GLI_vDraw2DSpriteWithPercent(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xTop, float xRight, float xBottom, struct GLI_tdstMaterial_ *hMaterial)
{
    long xFogIsOn;

    GLI_vBegin2DSpriteWithPercent(p_stVpt, &xLeft, &xTop, &xRight, &xBottom, hMaterial);
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xX = xRight;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xX = xRight;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xX = xLeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xX = xLeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xY = xTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xY = xTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xY = xBottom;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xY = xBottom;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xU = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xU = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xU = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xU = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xV = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xV = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xV = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xV = 0.0f;
    GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Unlock(GLI_g_a2_p_stScreenVertexBuffers[0]);
    xFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, GLI_g_ulNextScreenVertex);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_a2_p_stScreenVertexBuffers[0], sizeof(struct GLI_tdstScreenVertex_));
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    GLI_g_ulNextScreenVertex += 4;
    if (xFogIsOn == 1)
        GLI_vFogOn();
}

void GLI_vDraw2DSpriteWithPercentAndUVs(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xTop, float xRight, float xBottom, float xULeft, float xURight, float xVTop, float xVBottom, struct GLI_tdstMaterial_ *hMaterial)
{
    long xFogIsOn;

    GLI_vBegin2DSpriteWithPercent(p_stVpt, &xLeft, &xTop, &xRight, &xBottom, hMaterial);
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xX = xRight;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xX = xRight;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xX = xLeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xX = xLeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xY = xTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xY = xTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xY = xBottom;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xY = xBottom;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xU = xULeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xU = xURight;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xU = xURight;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xU = xULeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xV = 1.0f - xVTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xV = 1.0f - xVTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xV = 1.0f - xVBottom;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xV = 1.0f - xVBottom;
    GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Unlock(GLI_g_a2_p_stScreenVertexBuffers[0]);
    xFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, GLI_g_ulNextScreenVertex);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_a2_p_stScreenVertexBuffers[0], sizeof(struct GLI_tdstScreenVertex_));
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    GLI_g_ulNextScreenVertex += 4;
    if (xFogIsOn == 1)
        GLI_vFogOn();
}

void GLI_vDraw2DSpriteAndRotateWithPercentAndUVs(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xTop, float xRight, float xBottom, float xULeft, float xURight, float xVTop, float xVBottom, float xAngle, struct GLI_tdstMaterial_ *hMaterial)
{
    long xFogIsOn;
    float xWidth, xHeight, xCorner;
    double xDiagonal;

    GLI_vBegin2DSpriteWithPercent(p_stVpt, &xLeft, &xTop, &xRight, &xBottom, hMaterial);
    xWidth = xRight - xLeft;
    xHeight = xBottom - xTop;
    xRight = MTH_M_xSqrt(xWidth * xWidth + xHeight * xHeight) * 0.5f;
    xLeft = xLeft + xWidth * 0.5f;
    xTop = xTop + xHeight * 0.5f;
    xDiagonal = atan(xHeight / xWidth);
    xAngle = -xAngle;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xX = (float)(xRight * MTH_M_xCos((float)(MTH_M_xAdd(xAngle, 3.1416f) - xDiagonal))) + xLeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xY = (float)(xRight * MTH_M_xSin((float)(MTH_M_xAdd(xAngle, 3.1416f) - xDiagonal))) + xTop;
    xBottom = xAngle + xDiagonal;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xX = (float)(xRight * MTH_M_xCos(xBottom)) + xLeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xY = (float)(xRight * MTH_M_xSin(xBottom)) + xTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xX = (float)(xRight * MTH_M_xCos((float)(xAngle - xDiagonal))) + xLeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xY = (float)(xRight * MTH_M_xSin((float)(xAngle - xDiagonal))) + xTop;
    xCorner = MTH_M_xAdd(xBottom, 3.1416f);
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xX = (float)(xRight * MTH_M_xCos(xCorner)) + xLeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xY = (float)(xRight * MTH_M_xSin(xCorner)) + xTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xU = xULeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xU = xURight;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xU = xURight;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xU = xULeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xV = 1.0f - xVTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xV = 1.0f - xVTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xV = 1.0f - xVBottom;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xV = 1.0f - xVBottom;
    GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Unlock(GLI_g_a2_p_stScreenVertexBuffers[0]);
    xFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vDrawScreenQuad();
    if (xFogIsOn == 1)
        GLI_vFogOn();
}

void GLI_vDraw2DRectangleWithColor(float xLeft, float xRight, float xTop, float xBottom, struct GLI_tdstMaterial_ *hMaterial, unsigned int ulColor)
{
    long lFogIsOn;

    GLI_M_vLockScreenVertices(4);
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].ulColor = ulColor;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xX = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xX = (float)(long)xLeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xY = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xY = (float)(long)xTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xX = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xX = (float)(long)xRight;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xY = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xY = (float)(long)xBottom;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xU = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xU = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xU = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xU = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xV = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xV = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xV = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xV = 1.0f;
    GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Unlock(GLI_g_a2_p_stScreenVertexBuffers[0]);
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_vBeginDrawState();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (hMaterial == NULL)
    {
        if (GLI_g_a_stTextureStages[0].p_stTexture != NULL)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
            GLI_g_a_stTextureStages[0].p_stTexture = NULL;
        }
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    }
    else
    {
        GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
        GLI_vPrepareMaterial();
        GLI_vSetMaterialStatesOfSortedElement();
    }
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, FALSE);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZFunc, D3DRS_ZFUNC, D3DCMP_ALWAYS);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZEnable, D3DRS_ZENABLE, FALSE);
    lFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
    GLI_M_vDrawScreenQuad();
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZFunc, D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZEnable, D3DRS_ZENABLE, TRUE);
    if (lFogIsOn == 1)
        GLI_vFogOn();
}

void GLI_vDrawScreenQuadWithUVs(float (*d_a4_xCorner)[4], float (*d_a2_xUV)[2])
{
    GLI_M_vLockScreenVertices(4);
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].ulColor = 0xFFFFFFFF;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xX = d_a4_xCorner[0][0];
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xY = d_a4_xCorner[0][1];
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xX = d_a4_xCorner[1][0];
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xY = d_a4_xCorner[1][1];
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xX = d_a4_xCorner[2][0];
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xY = d_a4_xCorner[2][1];
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xX = d_a4_xCorner[3][0];
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xY = d_a4_xCorner[3][1];
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xZ = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xZ = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xZ = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xZ = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xU = d_a2_xUV[0][0];
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xV = d_a2_xUV[0][1];
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xU = d_a2_xUV[1][0];
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xV = d_a2_xUV[1][1];
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xU = d_a2_xUV[2][0];
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xV = d_a2_xUV[2][1];
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xU = d_a2_xUV[3][0];
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xV = d_a2_xUV[3][1];
    GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Unlock(GLI_g_a2_p_stScreenVertexBuffers[0]);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, FALSE);
    GLI_M_vDrawScreenQuad();
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
    GLI_M_vLockScreenVertices(0);
    GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex].xZ = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 1].xZ = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 2].xZ = GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex + 3].xZ = 0.0f;
    GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Unlock(GLI_g_a2_p_stScreenVertexBuffers[0]);
}

void GLI_vAddLifeBars(float PosRightX, float PosBottomY, float CirclePerCent, float CurrentLife, float MaxLife, float CenterIcon, struct GLI_tdstMaterial_ *pMat, float fAlpha)
{
    GLI_g_TheLifeBar.PosRightX = PosRightX;
    GLI_g_TheLifeBar.PosBottomY = PosBottomY;
    GLI_g_TheLifeBar.CirclePerCent = CirclePerCent;
    GLI_g_TheLifeBar.CurrentLife = CurrentLife;
    GLI_g_TheLifeBar.MaxLife = MaxLife;
    GLI_g_TheLifeBar.CenterIcon = CenterIcon;
    GLI_g_TheLifeBar.pMat = pMat;
    GLI_g_LifeBarIsInit = (unsigned long)(long)(fAlpha * 255.0f) << 24;
}

void GLI_vDesinitLifeBars(void)
{
    GLI_g_LifeBarIsInit = 0;
}

void GLI_vAddBigBossLifeBars(float PosRightX, float PosBottomY, float CurrentLife, float MaxLife, float CenterIcon, struct GLI_tdstMaterial_ *pMat, float fAlpha)
{
    GLI_g_BigBossLifeBar.PosRightX = PosRightX;
    GLI_g_BigBossLifeBar.PosBottomY = PosBottomY;
    GLI_g_BigBossLifeBar.CurrentLife = CurrentLife;
    GLI_g_BigBossLifeBar.MaxLife = MaxLife;
    GLI_g_BigBossLifeBar.CenterIcon = CenterIcon;
    GLI_g_BigBossLifeBar.pMat = pMat;
    GLI_g_BigBossLifeBarIsInit = (unsigned long)(long)(fAlpha * 255.0f) << 24;
}

void GLI_vDesinitBigBossLifeBars(void)
{
    GLI_g_BigBossLifeBarIsInit = 0;
}

void GLI_vDisplayLifeBars(void)
{
    unsigned long ulColor = GLI_g_LifeBarIsInit | 0x00FFFFFF;
    float MaxLife = GLI_g_TheLifeBar.MaxLife, CurrentLife = GLI_g_TheLifeBar.CurrentLife;
    struct GLD_tdstDeviceAttributes_ stDevAttrib;
    struct GLI_tdstScreenVertex_ *p_stVertex;
    float fWidth, fHeight, fPercentX, fPercentY, fSizeX;
    float fXLeft, fXRight, fYTop, fYBottom, fYTopNew, fX2, fX3, fX4a, fX4b, fY4a, fY4b;
    float fTexToScreenX, fTexToScreenY, fXtender, fExtendScreenSize;
    float Life_fX4a, Life_fX4b, Life_fY4a, Life_fY4b, Life_fX5a, Life_fX6a, Life_fXCurrent;
    float fAngle, fCurrAngle, fCenterX, fCenterY, fRadiusX, fRadiusY, fTexRadiusX, fTexRadiusY, fCos1, fSin1;
    double dCos, dSin;
    float a3_fX[3], a3_fU[3];
    unsigned long i, ulNbVertices, ulNbTriangles, iCurrentIcon;
    unsigned long ulNbLifeVertices;
    long a3_b[3], bFogIsOn;

    if (GLI_g_LifeBarIsInit == 0)
        return;
    GLD_bGetDeviceAttributes(g_stEngineStructure.hGLDDevice, &stDevAttrib);
    fWidth = (float)stDevAttrib.dwWidth;
    fHeight = (float)stDevAttrib.dwHeight;
    fPercentX = fWidth * 0.01f;
    fPercentY = fHeight * 0.01f;
    iCurrentIcon = (unsigned long)(long)GLI_g_TheLifeBar.CenterIcon;
    bFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_BIG_GLOBALS->hCurrentMaterial = GLI_g_TheLifeBar.pMat;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
    GLI_vPrepareMaterial();
    GLI_vSetZWriteOfMaterial();
    GLI_vSetMaterialStatesOfSortedElement();

    fSizeX = 20.0f / (fWidth / fHeight) * (LB_MainPart[2] - LB_MainPart[0]) / (LB_MainPart[1] - LB_MainPart[3]);
    fTexToScreenX = fSizeX / (LB_MainPart[2] - LB_MainPart[0]) * fPercentX;
    fTexToScreenY = 20.0f / (LB_MainPart[1] - LB_MainPart[3]) * fPercentY;
    fXRight = GLI_g_TheLifeBar.PosRightX;
    fYBottom = GLI_g_TheLifeBar.PosBottomY;
    fXLeft = (fXRight - fSizeX) * fPercentX;
    fXRight *= fPercentX;
    fYTop = (fYBottom - 20.0f) * fPercentY;
    fYBottom *= fPercentY;
    Life_fX4a = (LB_LifePosition[0] - LB_MainPart[0]) * fTexToScreenX + fXLeft;
    Life_fX4b = (LB_LifePosition[2] - LB_MainPart[0]) * fTexToScreenX + fXLeft;
    Life_fY4a = (LB_MainPart[1] - LB_LifePosition[1]) * fTexToScreenY + fYTop;
    Life_fY4b = (LB_MainPart[1] - LB_LifePosition[3]) * fTexToScreenY + fYTop;
    Life_fX5a = (LB_LifePosLeft[2] - LB_MainPart[0]) * fTexToScreenX + fXLeft;
    Life_fX6a = (LB_LifePosLeft[0] - LB_MainPart[0]) * fTexToScreenX + fXLeft;
    fXtender = (fWidth * 0.8f - ((LB_LifePosLeft[0] - LB_LowerCorner[0]) + (LB_MainPart[2] - LB_LifePosition[2])) * fTexToScreenX) * MaxLife * (1.0f / 120.0f)
        - (LB_LifePosition[2] - LB_MainPart[0]) * fTexToScreenY;
    if (fXtender > 0.0f)
    {
        fExtendScreenSize = fXtender - (LB_LowerCorner[2] - LB_LifePosLeft[2]) * fTexToScreenX;
        Life_fX6a -= fExtendScreenSize;
        Life_fX5a -= fExtendScreenSize;
        ulNbVertices = 16;
    }
    else
    {
        fExtendScreenSize = 0.0f;
        ulNbVertices = 12;
    }
    if (iCurrentIcon == 0)
        ulNbVertices -= 4;
    Life_fXCurrent = Life_fX4b - (Life_fX4b - Life_fX6a) * (CurrentLife / MaxLife);

    if (GLI_g_TheLifeBar.CirclePerCent > 0.0f)
    {
        fX4b = (LB_CirclePos[2] - LB_MainPart[0]) * fTexToScreenX + fXLeft;
        fY4b = (LB_MainPart[1] - LB_CirclePos[3]) * fTexToScreenY + fYTop;
        fCurrAngle = 1.9634954f;
        fAngle = GLI_g_TheLifeBar.CirclePerCent * 0.05890486f + 1.9634954f;
        fX4a = (LB_CirclePos[0] - LB_MainPart[0]) * fTexToScreenX + fXLeft;
        fY4a = (LB_MainPart[1] - LB_CirclePos[1]) * fTexToScreenY + fYTop;
        fCenterX = (fX4a + fX4b) * 0.5f;
        fCenterY = (fY4a + fY4b) * 0.5f;
        fRadiusX = fX4b - fCenterX;
        fRadiusY = fY4b - fCenterY;
        fTexRadiusX = LB_Circle[2] - LB_CircleCenter[0];
        fTexRadiusY = LB_CircleCenter[1] - LB_Circle[3];
        fCos1 = (float)cos(fCurrAngle);
        fSin1 = (float)sin(fCurrAngle);
        p_stVertex = (struct GLI_tdstScreenVertex_ *)GLI_g_d_vLifeBarVertices;
        if (FAILED(GLI_g_a2_p_stScreenVertexBuffers[1]->lpVtbl->Lock(GLI_g_a2_p_stScreenVertexBuffers[1], 0, 0, (BYTE **)&GLI_g_d_vLifeBarVertices, D3DLOCK_DISCARD)))
        {
            GLI_g_d_vLifeBarVertices = NULL;
            return;
        }
        p_stVertex->xX = fCenterX;
        p_stVertex->xY = fCenterY + 1.0f;
        p_stVertex->xZ = 0.0f;
        p_stVertex->xRHW = 0.99999f;
        p_stVertex->ulColor = ulColor;
        p_stVertex->xU = LB_CircleCenter[0];
        p_stVertex->xV = LB_CircleCenter[1];
        p_stVertex++;
        p_stVertex->xX = fCos1 * fRadiusX + fCenterX;
        p_stVertex->xY = fCenterY - fSin1 * fRadiusY;
        p_stVertex->xZ = 0.0f;
        p_stVertex->xRHW = 0.99999f;
        p_stVertex->ulColor = ulColor;
        p_stVertex->xU = fCos1 * fTexRadiusX + LB_CircleCenter[0];
        p_stVertex->xV = fSin1 * fTexRadiusY + LB_CircleCenter[1];
        p_stVertex++;
        ulNbTriangles = 0;
        for (i = 0; i < 12; i++)
        {
            fCurrAngle += 0.49087384f;
            if (fAngle <= fCurrAngle)
            {
                dCos = cos(fAngle);
                dSin = sin(fAngle);
                i = 14;
            }
            else
            {
                dCos = cos(fCurrAngle);
                dSin = sin(fCurrAngle);
            }
            p_stVertex->xX = (float)(dCos * fRadiusX) + fCenterX;
            p_stVertex->xY = fCenterY - (float)(dSin * fRadiusY);
            p_stVertex->xZ = 0.0f;
            p_stVertex->xRHW = 0.99999f;
            p_stVertex->ulColor = ulColor;
            p_stVertex->xU = (float)(dCos * fTexRadiusX) + LB_CircleCenter[0];
            p_stVertex->xV = (float)(dSin * fTexRadiusY) + LB_CircleCenter[1];
            p_stVertex++;
            ulNbTriangles++;
        }
        GLI_g_a2_p_stScreenVertexBuffers[1]->lpVtbl->Unlock(GLI_g_a2_p_stScreenVertexBuffers[1]);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_a2_p_stScreenVertexBuffers[1], sizeof(struct GLI_tdstScreenVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        GLI_g_p_stD3DDevice->lpVtbl->DrawPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLEFAN, 0, ulNbTriangles);
    }

    GLI_M_vLockScreenVertices(ulNbVertices);
    GLI_M_vResetTextureTransform();
    p_stVertex = &GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex];
    for (i = 0; i < ulNbVertices; i++)
        p_stVertex[i].ulColor = ulColor;
    p_stVertex = &GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex];
    p_stVertex->xX = fXLeft;
    p_stVertex->xY = fYTop;
    p_stVertex->xU = LB_MainPart[0];
    p_stVertex->xV = LB_MainPart[1];
    p_stVertex++;
    p_stVertex->xX = fXLeft;
    p_stVertex->xY = fYBottom;
    p_stVertex->xU = LB_MainPart[0];
    p_stVertex->xV = LB_MainPart[3];
    p_stVertex++;
    p_stVertex->xX = fXRight;
    p_stVertex->xY = fYBottom;
    p_stVertex->xU = LB_MainPart[2];
    p_stVertex->xV = LB_MainPart[3];
    p_stVertex++;
    p_stVertex->xX = fXRight;
    p_stVertex->xY = fYTop;
    p_stVertex->xU = LB_MainPart[2];
    p_stVertex->xV = LB_MainPart[1];
    p_stVertex++;
    fYTopNew = fYBottom - (LB_Horizontal[3] - LB_Horizontal[1]) * 20.0f / (LB_MainPart[3] - LB_MainPart[1]) * fPercentY;
    if (fXtender > 0.0f)
    {
        fX2 = fXLeft - fExtendScreenSize;
        p_stVertex->xX = fX2;
        p_stVertex->xY = fYTopNew;
        p_stVertex->xU = LB_Horizontal[0];
        p_stVertex->xV = LB_Horizontal[1];
        p_stVertex++;
        p_stVertex->xX = fX2;
        p_stVertex->xY = fYBottom;
        p_stVertex->xU = LB_Horizontal[0];
        p_stVertex->xV = LB_Horizontal[3];
        p_stVertex++;
        p_stVertex->xX = fXLeft;
        p_stVertex->xY = fYBottom;
        p_stVertex->xU = LB_Horizontal[2];
        p_stVertex->xV = LB_Horizontal[3];
        p_stVertex++;
        p_stVertex->xX = fXLeft;
        p_stVertex->xY = fYTopNew;
        p_stVertex->xU = LB_Horizontal[2];
        p_stVertex->xV = LB_Horizontal[1];
        p_stVertex++;
    }
    else
        fX2 = fXLeft;
    fX3 = fX2 - (LB_LowerCorner[2] - LB_LowerCorner[0]) * fSizeX / (LB_MainPart[2] - LB_MainPart[0]) * fPercentX;
    p_stVertex->xX = fX3;
    p_stVertex->xY = fYTopNew;
    p_stVertex->xU = LB_LowerCorner[0];
    p_stVertex->xV = LB_LowerCorner[1];
    p_stVertex++;
    p_stVertex->xX = fX3;
    p_stVertex->xY = fYBottom;
    p_stVertex->xU = LB_LowerCorner[0];
    p_stVertex->xV = LB_LowerCorner[3];
    p_stVertex++;
    p_stVertex->xX = fX2;
    p_stVertex->xY = fYBottom;
    p_stVertex->xU = LB_LowerCorner[2];
    p_stVertex->xV = LB_LowerCorner[3];
    p_stVertex++;
    p_stVertex->xX = fX2;
    p_stVertex->xY = fYTopNew;
    p_stVertex->xU = LB_LowerCorner[2];
    p_stVertex->xV = LB_LowerCorner[1];
    p_stVertex++;
    if (iCurrentIcon)
    {
        fX4a = (LB_IconPosition[0] - LB_MainPart[0]) * fTexToScreenX + fXLeft;
        fX4b = (LB_IconPosition[2] - LB_MainPart[0]) * fTexToScreenX + fXLeft;
        fY4a = (LB_MainPart[1] - LB_IconPosition[1]) * fTexToScreenY + fYTop;
        fY4b = (LB_MainPart[1] - LB_IconPosition[3]) * fTexToScreenY + fYTop;
        p_stVertex->xX = fX4a;
        p_stVertex->xY = fY4a;
        p_stVertex->xU = LB_Icon[0];
        p_stVertex->xV = LB_Icon[1];
        p_stVertex++;
        p_stVertex->xX = fX4a;
        p_stVertex->xY = fY4b;
        p_stVertex->xU = LB_Icon[0];
        p_stVertex->xV = LB_Icon[3];
        p_stVertex++;
        p_stVertex->xX = fX4b;
        p_stVertex->xY = fY4b;
        p_stVertex->xU = LB_Icon[2];
        p_stVertex->xV = LB_Icon[3];
        p_stVertex++;
        p_stVertex->xX = fX4b;
        p_stVertex->xY = fY4a;
        p_stVertex->xU = LB_Icon[2];
        p_stVertex->xV = LB_Icon[1];
        p_stVertex++;
    }
    GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Unlock(GLI_g_a2_p_stScreenVertexBuffers[0]);
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, GLI_g_ulNextScreenVertex);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_a2_p_stScreenVertexBuffers[0], sizeof(struct GLI_tdstScreenVertex_));
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, ulNbVertices, 0, ulNbVertices / 2);
    GLI_g_ulNextScreenVertex += 16;

    ulNbLifeVertices = 0;
    a3_b[0] = FALSE;
    a3_b[1] = FALSE;
    a3_b[2] = FALSE;
    if (Life_fXCurrent < Life_fX4b)
    {
        a3_fU[0] = LB_BarRight[2] - (LB_BarRight[2] - LB_BarRight[0]) * (Life_fX4b - Life_fXCurrent) / (Life_fX4b - Life_fX4a);
        ulNbLifeVertices = 4;
        a3_b[0] = TRUE;
        a3_fX[0] = Life_fXCurrent;
    }
    if (Life_fXCurrent < Life_fX4a)
    {
        a3_fU[1] = LB_BarMiddle[2] - (LB_BarMiddle[2] - LB_BarMiddle[0]) * (Life_fX4a - Life_fXCurrent) / (Life_fX4a - Life_fX5a);
        ulNbLifeVertices += 4;
        a3_b[1] = TRUE;
        a3_fX[0] = Life_fX4a;
        a3_fX[1] = Life_fXCurrent;
        a3_fU[0] = LB_BarRight[0];
    }
    if (Life_fXCurrent < Life_fX5a)
    {
        a3_fU[2] = LB_BarLeft[2] - (LB_BarLeft[2] - LB_BarLeft[0]) * (Life_fX5a - Life_fXCurrent) / (Life_fX5a - Life_fX6a);
        ulNbLifeVertices += 4;
        a3_b[2] = TRUE;
        a3_fX[1] = Life_fX5a;
        a3_fX[2] = Life_fXCurrent;
        a3_fU[1] = LB_BarMiddle[0];
    }
    GLI_M_vLockScreenVertices(ulNbLifeVertices);
    p_stVertex = &GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex];
    for (i = 0; i < ulNbLifeVertices; i++)
        p_stVertex[i].ulColor = ulColor;
    p_stVertex = &GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex];
    if (a3_b[0])
    {
        p_stVertex->xX = a3_fX[0];
        p_stVertex->xY = Life_fY4a;
        p_stVertex->xU = a3_fU[0];
        p_stVertex->xV = LB_BarRight[1];
        p_stVertex++;
        p_stVertex->xX = a3_fX[0];
        p_stVertex->xY = Life_fY4b;
        p_stVertex->xU = a3_fU[0];
        p_stVertex->xV = LB_BarRight[3];
        p_stVertex++;
        p_stVertex->xX = Life_fX4b;
        p_stVertex->xY = Life_fY4b;
        p_stVertex->xU = LB_BarRight[2];
        p_stVertex->xV = LB_BarRight[3];
        p_stVertex++;
        p_stVertex->xX = Life_fX4b;
        p_stVertex->xY = Life_fY4a;
        p_stVertex->xU = LB_BarRight[2];
        p_stVertex->xV = LB_BarRight[1];
        p_stVertex++;
    }
    if (a3_b[1])
    {
        p_stVertex->xX = a3_fX[1];
        p_stVertex->xY = Life_fY4a;
        p_stVertex->xU = a3_fU[1];
        p_stVertex->xV = LB_BarMiddle[1];
        p_stVertex++;
        p_stVertex->xX = a3_fX[1];
        p_stVertex->xY = Life_fY4b;
        p_stVertex->xU = a3_fU[1];
        p_stVertex->xV = LB_BarMiddle[3];
        p_stVertex++;
        p_stVertex->xX = Life_fX4a;
        p_stVertex->xY = Life_fY4b;
        p_stVertex->xU = LB_BarMiddle[2];
        p_stVertex->xV = LB_BarMiddle[3];
        p_stVertex++;
        p_stVertex->xX = Life_fX4a;
        p_stVertex->xY = Life_fY4a;
        p_stVertex->xU = LB_BarMiddle[2];
        p_stVertex->xV = LB_BarMiddle[1];
        p_stVertex++;
    }
    if (a3_b[2])
    {
        p_stVertex->xX = a3_fX[2];
        p_stVertex->xY = Life_fY4a;
        p_stVertex->xU = a3_fU[2];
        p_stVertex->xV = LB_BarLeft[1];
        p_stVertex++;
        p_stVertex->xX = a3_fX[2];
        p_stVertex->xY = Life_fY4b;
        p_stVertex->xU = a3_fU[2];
        p_stVertex->xV = LB_BarLeft[3];
        p_stVertex++;
        p_stVertex->xX = Life_fX5a;
        p_stVertex->xY = Life_fY4b;
        p_stVertex->xU = LB_BarLeft[2];
        p_stVertex->xV = LB_BarLeft[3];
        p_stVertex++;
        p_stVertex->xX = Life_fX5a;
        p_stVertex->xY = Life_fY4a;
        p_stVertex->xU = LB_BarLeft[2];
        p_stVertex->xV = LB_BarLeft[1];
        p_stVertex++;
    }
    GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Unlock(GLI_g_a2_p_stScreenVertexBuffers[0]);
    if (ulNbLifeVertices)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, GLI_g_ulNextScreenVertex);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_a2_p_stScreenVertexBuffers[0], sizeof(struct GLI_tdstScreenVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, ulNbLifeVertices, 0, ulNbLifeVertices / 2);
    }
    GLI_g_ulNextScreenVertex += ulNbLifeVertices;
    if (bFogIsOn == TRUE)
        GLI_vFogOn();
}

void GLI_vDisplayBigBossLifeBars(void)
{
    unsigned long ulColor = GLI_g_BigBossLifeBarIsInit | 0x00FFFFFF;
    struct GLD_tdstDeviceAttributes_ stDevAttrib;
    struct GLI_tdstScreenVertex_ *p_stVertex;
    float fWidth, fHeight, fPercentX, fPercentY, fSizeX;
    float fXLeft, fXRight, fYTop, fYBottom, fYTopNew, fX2, fX3, fX4a, fX4b, fY4a, fY4b;
    float fTexToScreenX, fTexToScreenY, fExtendScreenSize;
    float Life_fX4a, Life_fX4b, Life_fY4a, Life_fY4b, Life_fX5a, Life_fX6a, Life_fXCurrent;
    float a3_fX[3], a3_fU[3];
    unsigned long i, ulNbVertices, ulNbLifeVertices, iCurrentIcon;
    long a3_b[3], bFogIsOn;

    if (GLI_g_BigBossLifeBarIsInit == 0)
        return;
    GLD_bGetDeviceAttributes(g_stEngineStructure.hGLDDevice, &stDevAttrib);
    fWidth = (float)stDevAttrib.dwWidth;
    fHeight = (float)stDevAttrib.dwHeight;
    fPercentX = fWidth * 0.01f;
    fPercentY = fHeight * 0.01f;
    bFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_BIG_GLOBALS->hCurrentMaterial = GLI_g_BigBossLifeBar.pMat;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
    GLI_vPrepareMaterial();
    GLI_vSetZWriteOfMaterial();
    GLI_vSetMaterialStatesOfSortedElement();

    fSizeX = 20.0f / (fWidth / fHeight) * (LB_MainPart[2] - LB_MainPart[0]) / (LB_MainPart[1] - LB_MainPart[3]);
    fTexToScreenX = fSizeX / (LB_MainPart[2] - LB_MainPart[0]) * fPercentX;
    fTexToScreenY = 20.0f / (LB_MainPart[1] - LB_MainPart[3]) * fPercentY;
    fXRight = GLI_g_BigBossLifeBar.PosRightX * fPercentX;
    fXLeft = fXRight - (BBLB_MainPart[2] - BBLB_MainPart[0]) * fTexToScreenX;
    fYBottom = GLI_g_BigBossLifeBar.PosBottomY * fPercentY;
    fYTop = fYBottom - (BBLB_MainPart[1] - BBLB_MainPart[3]) * fTexToScreenY;
    Life_fX4a = (BBLB_LifePosition[0] - BBLB_MainPart[0]) * fTexToScreenX + fXLeft;
    Life_fX4b = (BBLB_LifePosition[2] - BBLB_MainPart[0]) * fTexToScreenX + fXLeft;
    Life_fY4a = (BBLB_MainPart[1] - BBLB_LifePosition[1]) * fTexToScreenY + fYTop;
    Life_fY4b = (BBLB_MainPart[1] - BBLB_LifePosition[3]) * fTexToScreenY + fYTop;
    fX3 = (100.0f - GLI_g_TheLifeBar.PosRightX) * fPercentX;
    Life_fX6a = (BBLB_LifePosLeft[0] - BBLB_LowerCorner[0]) * fTexToScreenX + fX3;
    Life_fX5a = (BBLB_BarLeft[2] - BBLB_BarLeft[0]) * fTexToScreenX + Life_fX6a;
    iCurrentIcon = (unsigned long)(long)GLI_g_BigBossLifeBar.CenterIcon;
    ulNbVertices = 16;
    if (iCurrentIcon <= 5 && iCurrentIcon != 0)
        iCurrentIcon--;
    else
        ulNbVertices = 12;
    fExtendScreenSize = fXLeft - fX3 - (BBLB_LowerCorner[2] - BBLB_LowerCorner[0]) * fTexToScreenX;
    Life_fXCurrent = Life_fX4b - (Life_fX4b - Life_fX6a) * (GLI_g_BigBossLifeBar.CurrentLife / GLI_g_BigBossLifeBar.MaxLife);

    GLI_M_vLockScreenVertices(ulNbVertices);
    GLI_M_vResetTextureTransform();
    p_stVertex = &GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex];
    for (i = 0; i < ulNbVertices; i++)
        p_stVertex[i].ulColor = ulColor;
    p_stVertex = &GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex];
    p_stVertex->xX = fXLeft;
    p_stVertex->xY = fYTop;
    p_stVertex->xU = BBLB_MainPart[0];
    p_stVertex->xV = BBLB_MainPart[1];
    p_stVertex++;
    p_stVertex->xX = fXLeft;
    p_stVertex->xY = fYBottom;
    p_stVertex->xU = BBLB_MainPart[0];
    p_stVertex->xV = BBLB_MainPart[3];
    p_stVertex++;
    p_stVertex->xX = fXRight;
    p_stVertex->xY = fYBottom;
    p_stVertex->xU = BBLB_MainPart[2];
    p_stVertex->xV = BBLB_MainPart[3];
    p_stVertex++;
    p_stVertex->xX = fXRight;
    p_stVertex->xY = fYTop;
    p_stVertex->xU = BBLB_MainPart[2];
    p_stVertex->xV = BBLB_MainPart[1];
    p_stVertex++;
    fYTopNew = fYBottom - (BBLB_Horizontal[3] - BBLB_Horizontal[1]) * 20.0f / (LB_MainPart[3] - LB_MainPart[1]) * fPercentY;
    fX2 = fXLeft - fExtendScreenSize;
    p_stVertex->xX = fX2;
    p_stVertex->xY = fYTopNew;
    p_stVertex->xU = BBLB_Horizontal[0];
    p_stVertex->xV = BBLB_Horizontal[1];
    p_stVertex++;
    p_stVertex->xX = fX2;
    p_stVertex->xY = fYBottom;
    p_stVertex->xU = BBLB_Horizontal[0];
    p_stVertex->xV = BBLB_Horizontal[3];
    p_stVertex++;
    p_stVertex->xX = fXLeft;
    p_stVertex->xY = fYBottom;
    p_stVertex->xU = BBLB_Horizontal[2];
    p_stVertex->xV = BBLB_Horizontal[3];
    p_stVertex++;
    p_stVertex->xX = fXLeft;
    p_stVertex->xY = fYTopNew;
    p_stVertex->xU = BBLB_Horizontal[2];
    p_stVertex->xV = BBLB_Horizontal[1];
    p_stVertex++;
    fX3 = fX2 - (BBLB_LowerCorner[2] - BBLB_LowerCorner[0]) * fSizeX / (BBLB_MainPart[2] - BBLB_MainPart[0]) * fPercentX;
    p_stVertex->xX = fX3;
    p_stVertex->xY = fYTopNew;
    p_stVertex->xU = BBLB_LowerCorner[0];
    p_stVertex->xV = BBLB_LowerCorner[1];
    p_stVertex++;
    p_stVertex->xX = fX3;
    p_stVertex->xY = fYBottom;
    p_stVertex->xU = BBLB_LowerCorner[0];
    p_stVertex->xV = BBLB_LowerCorner[3];
    p_stVertex++;
    p_stVertex->xX = fX2;
    p_stVertex->xY = fYBottom;
    p_stVertex->xU = BBLB_LowerCorner[2];
    p_stVertex->xV = BBLB_LowerCorner[3];
    p_stVertex++;
    p_stVertex->xX = fX2;
    p_stVertex->xY = fYTopNew;
    p_stVertex->xU = BBLB_LowerCorner[2];
    p_stVertex->xV = BBLB_LowerCorner[1];
    p_stVertex++;
    if (iCurrentIcon < 5)
    {
        fX4a = (BBLB_IconPosition[0] - BBLB_MainPart[0]) * fTexToScreenX + fXLeft;
        fX4b = (BBLB_IconPosition[2] - BBLB_MainPart[0]) * fTexToScreenX + fXLeft;
        fY4a = (BBLB_MainPart[1] - BBLB_IconPosition[1]) * fTexToScreenY + fYTop;
        fY4b = (BBLB_MainPart[1] - BBLB_IconPosition[3]) * fTexToScreenY + fYTop;
        p_stVertex->xX = fX4a;
        p_stVertex->xY = fY4a;
        p_stVertex->xU = BBLB_Icones[iCurrentIcon][0];
        p_stVertex->xV = BBLB_Icones[iCurrentIcon][1];
        p_stVertex++;
        p_stVertex->xX = fX4a;
        p_stVertex->xY = fY4b;
        p_stVertex->xU = BBLB_Icones[iCurrentIcon][0];
        p_stVertex->xV = BBLB_Icones[iCurrentIcon][3];
        p_stVertex++;
        p_stVertex->xX = fX4b;
        p_stVertex->xY = fY4b;
        p_stVertex->xU = BBLB_Icones[iCurrentIcon][2];
        p_stVertex->xV = BBLB_Icones[iCurrentIcon][3];
        p_stVertex++;
        p_stVertex->xX = fX4b;
        p_stVertex->xY = fY4a;
        p_stVertex->xU = BBLB_Icones[iCurrentIcon][2];
        p_stVertex->xV = BBLB_Icones[iCurrentIcon][1];
        p_stVertex++;
    }
    GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Unlock(GLI_g_a2_p_stScreenVertexBuffers[0]);
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, GLI_g_ulNextScreenVertex);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_a2_p_stScreenVertexBuffers[0], sizeof(struct GLI_tdstScreenVertex_));
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, ulNbVertices, 0, ulNbVertices / 2);
    GLI_g_ulNextScreenVertex += ulNbVertices;

    ulNbLifeVertices = 0;
    a3_b[0] = FALSE;
    a3_b[1] = FALSE;
    a3_b[2] = FALSE;
    if (Life_fXCurrent < Life_fX4b)
    {
        a3_fU[0] = BBLB_BarRight[2] - (BBLB_BarRight[2] - BBLB_BarRight[0]) * (Life_fX4b - Life_fXCurrent) / (Life_fX4b - Life_fX4a);
        ulNbLifeVertices = 4;
        a3_b[0] = TRUE;
        a3_fX[0] = Life_fXCurrent;
    }
    if (Life_fXCurrent < Life_fX4a)
    {
        a3_fU[1] = BBLB_BarMiddle[2] - (BBLB_BarMiddle[2] - BBLB_BarMiddle[0]) * (Life_fX4a - Life_fXCurrent) / (Life_fX4a - Life_fX5a);
        ulNbLifeVertices += 4;
        a3_b[1] = TRUE;
        a3_fX[0] = Life_fX4a;
        a3_fX[1] = Life_fXCurrent;
        a3_fU[0] = BBLB_BarRight[0];
    }
    if (Life_fXCurrent < Life_fX5a)
    {
        a3_fU[2] = BBLB_BarLeft[2] - (BBLB_BarLeft[2] - BBLB_BarLeft[0]) * (Life_fX5a - Life_fXCurrent) / (Life_fX5a - Life_fX6a);
        ulNbLifeVertices += 4;
        a3_b[2] = TRUE;
        a3_fX[1] = Life_fX5a;
        a3_fX[2] = Life_fXCurrent;
        a3_fU[1] = BBLB_BarMiddle[0];
    }
    GLI_M_vLockScreenVertices(ulNbLifeVertices);
    p_stVertex = &GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex];
    for (i = 0; i < ulNbLifeVertices; i++)
        p_stVertex[i].ulColor = ulColor;
    p_stVertex = &GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex];
    if (a3_b[0])
    {
        p_stVertex->xX = a3_fX[0];
        p_stVertex->xY = Life_fY4a;
        p_stVertex->xU = a3_fU[0];
        p_stVertex->xV = BBLB_BarRight[1];
        p_stVertex++;
        p_stVertex->xX = a3_fX[0];
        p_stVertex->xY = Life_fY4b;
        p_stVertex->xU = a3_fU[0];
        p_stVertex->xV = BBLB_BarRight[3];
        p_stVertex++;
        p_stVertex->xX = Life_fX4b;
        p_stVertex->xY = Life_fY4b;
        p_stVertex->xU = BBLB_BarRight[2];
        p_stVertex->xV = BBLB_BarRight[3];
        p_stVertex++;
        p_stVertex->xX = Life_fX4b;
        p_stVertex->xY = Life_fY4a;
        p_stVertex->xU = BBLB_BarRight[2];
        p_stVertex->xV = BBLB_BarRight[1];
        p_stVertex++;
    }
    if (a3_b[1])
    {
        p_stVertex->xX = a3_fX[1];
        p_stVertex->xY = Life_fY4a;
        p_stVertex->xU = a3_fU[1];
        p_stVertex->xV = BBLB_BarMiddle[1];
        p_stVertex++;
        p_stVertex->xX = a3_fX[1];
        p_stVertex->xY = Life_fY4b;
        p_stVertex->xU = a3_fU[1];
        p_stVertex->xV = BBLB_BarMiddle[3];
        p_stVertex++;
        p_stVertex->xX = Life_fX4a;
        p_stVertex->xY = Life_fY4b;
        p_stVertex->xU = BBLB_BarMiddle[2];
        p_stVertex->xV = BBLB_BarMiddle[3];
        p_stVertex++;
        p_stVertex->xX = Life_fX4a;
        p_stVertex->xY = Life_fY4a;
        p_stVertex->xU = BBLB_BarMiddle[2];
        p_stVertex->xV = BBLB_BarMiddle[1];
        p_stVertex++;
    }
    if (a3_b[2])
    {
        p_stVertex->xX = a3_fX[2];
        p_stVertex->xY = Life_fY4a;
        p_stVertex->xU = a3_fU[2];
        p_stVertex->xV = BBLB_BarLeft[1];
        p_stVertex++;
        p_stVertex->xX = a3_fX[2];
        p_stVertex->xY = Life_fY4b;
        p_stVertex->xU = a3_fU[2];
        p_stVertex->xV = BBLB_BarLeft[3];
        p_stVertex++;
        p_stVertex->xX = Life_fX5a;
        p_stVertex->xY = Life_fY4b;
        p_stVertex->xU = BBLB_BarLeft[2];
        p_stVertex->xV = BBLB_BarLeft[3];
        p_stVertex++;
        p_stVertex->xX = Life_fX5a;
        p_stVertex->xY = Life_fY4a;
        p_stVertex->xU = BBLB_BarLeft[2];
        p_stVertex->xV = BBLB_BarLeft[1];
        p_stVertex++;
    }
    GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Unlock(GLI_g_a2_p_stScreenVertexBuffers[0]);
    if (ulNbLifeVertices)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, GLI_g_ulNextScreenVertex);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_a2_p_stScreenVertexBuffers[0], sizeof(struct GLI_tdstScreenVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, ulNbLifeVertices, 0, ulNbLifeVertices / 2);
    }
    GLI_g_ulNextScreenVertex += ulNbLifeVertices;
    if (bFogIsOn == TRUE)
        GLI_vFogOn();
}

void GLI_vDrawCinemascopeBands(struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulTopInPercent, unsigned long ulHeightInPercent)
{
    long lTop, lBottom;

    if (!GLI_g_bCinemascopeMaterialIsInit)
    {
        memset(&GLI_g_stCinemascopeMaterial, 0, sizeof(GLI_g_stCinemascopeMaterial));
        GLI_Material_fn_vInitMultiTexturePart(&GLI_g_stCinemascopeMaterial);
        GLI_g_bCinemascopeMaterialIsInit = TRUE;
    }
    lTop = p_stVpt->dwInitialHeight * ulTopInPercent / 100 + 1;
    lBottom = p_stVpt->dwInitialHeight * ulHeightInPercent / 100 + lTop - 1;
    GLI_vDraw2DRectangleWithColor(0.0f, (float)p_stVpt->dwWidth, 0.0f, (float)lTop, &GLI_g_stCinemascopeMaterial, 0);
    GLI_vDraw2DRectangleWithColor(0.0f, (float)p_stVpt->dwWidth, (float)lBottom, (float)p_stVpt->dwInitialHeight, &GLI_g_stCinemascopeMaterial, 0);
}

void GLI_vDrawWorldOrthoPlanarOrientedSprite(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stAxisX, struct MTH3D_tdstVector_ *p_stAxisZ, float xAngle)
{
    D3DMATRIX *p_stMatrix;
    struct MTH3D_tdstVector_ stAxisY;
    long lDrawModeMask;
    struct MTH3D_tdstVector_ stCorner;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 1;
    g_BaseTimeForParticleAnimation = 1.0f;
    g_bOneShotAnim = 1;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType;
    GLI_vPrepareMaterial();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 1;
    GLI_vBeginDrawState();
    GLI_vSetZWriteOfMaterial();
    GLI_vSetMaterialStatesOfSortedElement();
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    p_stMatrix = (D3DMATRIX *)GLI_BIG_GLOBALS->a4_a4_fSpriteWorldMatrix;
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_vEndWorldSprites();
    GLI_vSetMaterialStatesOfSortedElement();
    GLI_M_vTestSpriteVertices(4);
    GLI_M_vResetTextureTransform();
    MTH3D_M_vCrossProductVectorWithoutBuffer(&stAxisY, p_stAxisX, p_stAxisZ);
    p_stMatrix->m[0][0] = p_stAxisX->xX;
    p_stMatrix->m[0][1] = p_stAxisX->xY;
    p_stMatrix->m[0][2] = p_stAxisX->xZ;
    p_stMatrix->m[1][0] = p_stAxisZ->xX;
    p_stMatrix->m[1][1] = p_stAxisZ->xY;
    p_stMatrix->m[1][2] = p_stAxisZ->xZ;
    p_stMatrix->m[2][0] = stAxisY.xX;
    p_stMatrix->m[2][1] = stAxisY.xY;
    p_stMatrix->m[2][2] = stAxisY.xZ;
    p_stMatrix->m[0][3] = p_stMatrix->m[1][3] = p_stMatrix->m[2][3] = 0.0f;
    p_stMatrix->m[3][0] = p_stCenter->xX;
    p_stMatrix->m[3][1] = p_stCenter->xY;
    p_stMatrix->m[3][2] = p_stCenter->xZ;
    p_stMatrix->m[3][3] = 1.0f;
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, (D3DMATRIX *)p_stMatrix)))
        return;
    stCorner.xX = MTH_M_xCos(xAngle) * xSizeX;
    stCorner.xY = MTH_M_xSin(xAngle) * xSizeY;
    GLI_M_vLockSpriteVertices(4);
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xX = stCorner.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xY = stCorner.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xX = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xY = -stCorner.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xY = stCorner.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xX = stCorner.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xX = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xY = -stCorner.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xZ = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xZ = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xZ = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xZ = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = ((unsigned long)(unsigned char)(long)(GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = 1.0f;
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
}

void GLI_vBeginFade(BOOL bInvert, struct GEO_tdstColor_ *p_stColor, float xDepth)
{
    if (bInvert)
    {
        GLI_g_xFadeAlpha = 0.0f;
        GLI_g_xFadeSpeed = 1.0f / xDepth;
    }
    else
    {
        GLI_g_xFadeAlpha = 1.0f;
        GLI_g_xFadeSpeed = -1.0f / xDepth;
    }
    GLI_g_xFadeFirstAlpha = GLI_g_xFadeAlpha;
    GLI_g_xFadeStartTime = g_ffFrameTime;
    GLI_g_ulFadeColor = D3DCOLOR_ARGB((unsigned char)(long)(GLI_g_xFadeAlpha * 255.0f), (unsigned char)(long)(p_stColor->xR * 255.0f), (unsigned char)(long)(p_stColor->xG * 255.0f), (unsigned char)(long)(p_stColor->xB * 255.0f));
}

__inline unsigned char GLI_fn_bIsScaledMatrix(struct MAT_tdstTransformation_ *p)
{
    return (unsigned char)((p->eType == 4 || p->eType == 3 || p->eType == 7 || p->eType == 6 || p->eType == 8) ? 1 : 0);
}

void GLI_vDrawFade(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    BOOL bEndOfFade;
    struct GLI_tdstScreenVertex_ *p_stVertex;

    if (g_InGameMenu2DActivated != 0)
        return;
    bEndOfFade = g_stEngineStructure.stEngineTimer.ulTrameNumber < 3;
    if (GLI_g_xFadeAlpha >= 0.0f || bEndOfFade)
    {
        if (GLI_g_xFadeStartTime > g_ffFrameTime)
            GLI_g_xFadeStartTime = g_ffFrameTime;
        if (bEndOfFade)
            GLI_g_xFadeAlpha = 1.0f;
        else
        {
            GLI_g_xFadeAlpha = (g_ffFrameTime - GLI_g_xFadeStartTime) * GLI_g_xFadeSpeed + GLI_g_xFadeFirstAlpha;
            if (GLI_g_xFadeAlpha > 1.0f && GLI_g_xFadeSpeed > 0.0f)
                GLI_g_xFadeAlpha = 1.0f;
        }
        if (GLI_g_xFadeAlpha <= 1.0f && GLI_g_xFadeAlpha > 0.0f)
        {
            GLI_g_ulFadeColor = ((unsigned long)(unsigned char)(long)(GLI_g_xFadeAlpha * 255.0f) << 24) | (GLI_g_ulFadeColor & 0xFFFFFF);
            GLI_M_vLockScreenVertices(4);
            p_stVertex = &GLI_g_d_stScreenVertices[GLI_g_ulNextScreenVertex];
            p_stVertex->xX = 0.0f;
            p_stVertex->xY = (float)p_stVpt->dwHeight;
            p_stVertex->xZ = 0.0f;
            p_stVertex->ulColor = GLI_g_ulFadeColor;
            p_stVertex++;
            p_stVertex->xX = 0.0f;
            p_stVertex->xY = 0.0f;
            p_stVertex->xZ = 0.0f;
            p_stVertex->ulColor = GLI_g_ulFadeColor;
            p_stVertex++;
            p_stVertex->xX = (float)p_stVpt->dwWidth;
            p_stVertex->xY = 0.0f;
            p_stVertex->xZ = 0.0f;
            p_stVertex->ulColor = GLI_g_ulFadeColor;
            p_stVertex++;
            p_stVertex->xX = (float)p_stVpt->dwWidth;
            p_stVertex->xY = (float)p_stVpt->dwHeight;
            p_stVertex->xZ = 0.0f;
            p_stVertex->ulColor = GLI_g_ulFadeColor;
            GLI_g_a2_p_stScreenVertexBuffers[0]->lpVtbl->Unlock(GLI_g_a2_p_stScreenVertexBuffers[0]);
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stQuadIndexBuffer, GLI_g_ulNextScreenVertex);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_a2_p_stScreenVertexBuffers[0], sizeof(struct GLI_tdstScreenVertex_));
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
            GLI_vFogOff();
            if (GLI_g_a_stTextureStages[0].p_stTexture != NULL)
            {
                GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
                GLI_g_a_stTextureStages[0].p_stTexture = NULL;
            }
            if (GLI_g_stRenderStates.xCullMode != (float)D3DCULL_NONE)
            {
                GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_CULLMODE, D3DCULL_NONE);
                GLI_g_stRenderStates.xCullMode = (float)D3DCULL_NONE;
            }
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            GLI_M_vResetTextureTransform();
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, 4, 0, 2);
            GLI_g_ulNextScreenVertex += 4;
        }
        else if (GLI_g_xFadeAlpha != 0.0f)
            bEndOfFade = TRUE;
        if (bEndOfFade)
            GLI_g_xFadeAlpha = -1.0f;
    }
    AGO3_DisplayTransitionMessage(p_stVpt);
}

void GLI_vReleaseColorBuffers(void)
{
    long i;

    if (!GLI_g_lColorsHaveOwnStream)
        return;
    for (i = 0; i < GLI_g_lNbColorBuffers; i++)        /* FIX(BUGS.md#44) */
    {
        while (GLI_g_a5_a2_p_stColorBuffers[i][GLI_g_cCurrentVertexBuffers]->lpVtbl->Release(GLI_g_a5_a2_p_stColorBuffers[i][GLI_g_cCurrentVertexBuffers]) != 0)
            ;
    }
}

void GLI_vCreateVertexShader(DWORD *d_ulDeclaration, long lNb)
{
    DWORD a10_ulDeclaration[10];
    HRESULT hResult;
    long i;

    if (GLI_g_ulVertexShader == 0)
    {
        a10_ulDeclaration[0] = D3DVSD_STREAM(0);
        for (i = 1; i < lNb + 1; i++)
            a10_ulDeclaration[i] = d_ulDeclaration[i - 1];
        a10_ulDeclaration[lNb + 1] = D3DVSD_STREAM(1);
        a10_ulDeclaration[lNb + 2] = D3DVSD_REG(D3DVSDE_DIFFUSE, D3DVSDT_D3DCOLOR);
        a10_ulDeclaration[lNb + 3] = D3DVSD_END();
        hResult = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexShader(GLI_g_p_stD3DDevice, a10_ulDeclaration, NULL, &GLI_g_ulVertexShader, 0);
        if (hResult < 0)
            GLI_vReportD3DError(hResult);
    }
}

void GLI_vDeleteVertexShader(void)
{
    if (GLI_g_ulVertexShader)
    {
        GLI_g_p_stD3DDevice->lpVtbl->DeleteVertexShader(GLI_g_p_stD3DDevice, GLI_g_ulVertexShader);
        GLI_g_ulVertexShader = 0;
    }
}

unsigned long GLI_ulComputeNbVerticesOfElement(struct GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    short *d_xPoints = (short *)p_stElement->d_stListOfFacesTripled;
    short *d_xUVs = (short *)p_stElement->d_stListOfFacesTripledIndexUV;
    short *d_xVertices;
    unsigned long ulNbVertices, i, j, k;
    long bFound;

    d_xVertices = (short *)HMU_fn_p_vMalloc((p_stElement->xNbUVStages + 1) * p_stElement->xNbFaces * 3 * sizeof(short), 1);
    ulNbVertices = 0;
    for (i = 0; i < (unsigned long)(p_stElement->xNbFaces * 3); i++)
    {
        bFound = 0;
        for (j = 0; j < ulNbVertices; j++)
        {
            if (d_xVertices[j * (p_stElement->xNbUVStages + 1)] == d_xPoints[i])
            {
                bFound = 1;
                for (k = 0; k < (unsigned long)p_stElement->xNbUVStages; k++)
                {
                    if (d_xVertices[j * (p_stElement->xNbUVStages + 1) + k + 1] != d_xUVs[k * p_stElement->xNbFaces * 3 + i])
                        bFound = 0;
                }
                if (bFound == 1)
                    break;
            }
        }
        if (!bFound)
        {
            if (ulNbVertices >= (unsigned long)(p_stElement->xNbFaces * 3))
            {
                Erm_M_vBreak();
            }
            d_xVertices[ulNbVertices * (p_stElement->xNbUVStages + 1)] = d_xPoints[i];
            for (k = 0; k < (unsigned long)p_stElement->xNbUVStages; k++)
                d_xVertices[ulNbVertices * (p_stElement->xNbUVStages + 1) + k + 1] = d_xUVs[k * p_stElement->xNbFaces * 3 + i];
            ulNbVertices++;
        }
    }
    HMU_fn_vFree((void **)&d_xVertices, 1);
    return ulNbVertices;
}

BOOL GLI_bHaveObjectsVertexTransparency(struct GEO_tdstGeometricObject_ **d_hObjects, long lNbObjects)
{
    long i;

    for (i = 0; i < lNbObjects; i++)
    {
        if (d_hObjects[i] != NULL && d_hObjects[i]->d_dfVertexTransparency != NULL && !d_hObjects[i]->ucTransparencyIsDeformed)
            return TRUE;
    }
    return FALSE;
}

long GLI_lHasObjectOnlyTriangles(struct GEO_tdstGeometricObject_ *p_stObj)
{
    long i;

    for (i = 0; i < p_stObj->xNbElements; i++)
    {
        if (p_stObj->d_xListOfElementsTypes[i] != GEO_C_xElementIndexedTriangles && p_stObj->d_xListOfElementsTypes[i] != 13)
            return 0;
    }
    return 1;
}

#define D3DVSDT_FLOAT2      0x01
#define D3DVSDT_FLOAT3      0x02
#define D3DVSDE_POSITION    0
#define D3DVSDE_NORMAL      3
#define D3DVSDE_TEXCOORD0   7
#define D3DVSDE_TEXCOORD1   8
#define D3DVSDE_TEXCOORD2   9
#define D3DVSDE_TEXCOORD3   10
unsigned long GLI_ulComputeNbVerticesOfElement(struct GEO_tdstElementIndexedTriangles_ *p_stElement);

long GLI_lCreateObjectVertexBuffers(struct GEO_tdstGeometricObject_ **d_hObjects, void **d_hRadiosities, void **d_pvTransitions, long lNbObjects, void *pvTransition, long lDeformed)
{
    long lNbUV = 1;
    long lNbBuffers = 1;
    long lMaxStages = 1;
    long lMaxUV = 0;
    unsigned long a2_ulNbVertices[2] = { 0, 0 };
    long bRadiosity = FALSE;
    long lUVSize = 0;
    long lNbDeclarations = 0;
    long lSize, lNb;
    unsigned long ulNbPoints;
    long i, j;
    short xStage;
    HRESULT hr;
    D3DVERTEXBUFFER_DESC stDesc, stColorDesc;
    DWORD a7_ulDeclaration[7];
    struct GEO_tdstGeometricObject_ *p_stObj;
    struct GEO_tdstElementIndexedTriangles_ *p_stElement;

    if (!GLI_g_stCaps.ulMaxStreams)
        return 0;
    GLI_g_lNbFloatsPerVertex = 0;
    stDesc.Usage = D3DUSAGE_DYNAMIC;
    if (!GLI_bIsTnL())
        stDesc.Usage |= D3DUSAGE_SOFTWAREPROCESSING;
    stColorDesc.Usage = D3DUSAGE_DYNAMIC;
    if (!GLI_bIsTnL())
        stColorDesc.Usage |= D3DUSAGE_SOFTWAREPROCESSING;
    stColorDesc.Size = 0;
    stDesc.FVF = D3DFVF_XYZ | D3DFVF_NORMAL;
    GLI_g_lNbFloatsPerVertex += 6;
    if (g_ucCreatesBuffersOfFamilies)
        GLI_g_lColorsHaveOwnStream = FALSE;
    else
    {
        GLI_g_lColorsHaveOwnStream = GLI_bHaveObjectsVertexTransparency(d_hObjects, lNbObjects);
        if (GLI_g_lColorsHaveOwnStream)
        {
            a7_ulDeclaration[0] = D3DVSD_REG(D3DVSDE_POSITION, D3DVSDT_FLOAT3);
            a7_ulDeclaration[1] = D3DVSD_REG(D3DVSDE_NORMAL, D3DVSDT_FLOAT3);
            lNbDeclarations = 2;
        }
    }
    for (i = 0; i < lNbObjects; i++)
    {
        void *hRadiosity = d_hRadiosities[i];

        if (hRadiosity != NULL && !bRadiosity)
            bRadiosity = TRUE;
        if (d_pvTransitions[i] != pvTransition)
            continue;
        p_stObj = d_hObjects[i];
        if (lDeformed)
        {
            if (!p_stObj->ucTransparencyIsDeformed && !p_stObj->ucIsDeformed)
                continue;
        }
        else if (p_stObj->ucTransparencyIsDeformed || p_stObj->ucIsDeformed)
            continue;
        if (!GLI_lHasObjectOnlyTriangles(p_stObj))
            continue;
        for (j = 0; j < p_stObj->xNbElements; j++)
        {
            switch (p_stObj->d_xListOfElementsTypes[j])
            {
            case GEO_C_xElementIndexedTriangles:
                p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)p_stObj->d_stListOfElements[j];
                if (!GLI_lIsHatchedMaterial(p_stElement->hVisualMaterial))
                {
                    if (hRadiosity != NULL)
                        GLI_vSelectMultiTextureFunctionWithRLI(p_stElement, p_stObj->ucTransparencyIsDeformed ? NULL : p_stObj->d_dfVertexTransparency);
                    else
                        GLI_vSelectMultiTextureFunctionWithoutRLI(p_stElement);
                    lNb = -1;
                    do
                    {
                        lNb++;
                    } while (p_stElement->hVisualMaterial->a_stMultiMaterial[lNb].c_Flags & GLI_C_ucLayerIsFollowed);
                    lNb = p_stElement->xNbUVStages;
                    if (hRadiosity != NULL)
                        lNb++;
                    if (lMaxUV < lNb)
                        lMaxUV = lNb;
                    lNbUV = lMaxUV;
                    lNb = p_stElement->hVisualMaterial->ulNbTextureStages;
                    if (lNb == 0)
                        lNb = 1;
                    if (hRadiosity != NULL)
                        lNb++;
                    if (lMaxStages < lNb)
                        lMaxStages = lNb;
                }
            }
        }
    }
    GLI_g_lNbColorBuffers = lMaxStages;
    if (pvTransition == NULL && !lDeformed)
        GLI_g_lNbObjectUVLayers = lNbUV;
    else if (lNbUV <= GLI_g_lNbObjectUVLayers)
        lNbUV = GLI_g_lNbObjectUVLayers;
    else if (pvTransition != NULL)
        MessageBox(NULL, "The objects in transition have more uv layers than the objects of the map", "ERROR", MB_ICONHAND);
    else
        MessageBox(NULL, "The deformable objects have more uv layers than the objects of the map", "ERROR", MB_ICONHAND);
    switch (lNbUV)
    {
    case 0:
        stDesc.FVF |= D3DFVF_TEX0;
        break;
    case 1:
        stDesc.FVF |= D3DFVF_TEX1;
        a7_ulDeclaration[lNbDeclarations++] = D3DVSD_REG(D3DVSDE_TEXCOORD0, D3DVSDT_FLOAT2);
        break;
    case 2:
        stDesc.FVF |= D3DFVF_TEX2;
        a7_ulDeclaration[lNbDeclarations++] = D3DVSD_REG(D3DVSDE_TEXCOORD0, D3DVSDT_FLOAT2);
        a7_ulDeclaration[lNbDeclarations++] = D3DVSD_REG(D3DVSDE_TEXCOORD1, D3DVSDT_FLOAT2);
        break;
    case 3:
        stDesc.FVF |= D3DFVF_TEX3;
        a7_ulDeclaration[lNbDeclarations++] = D3DVSD_REG(D3DVSDE_TEXCOORD0, D3DVSDT_FLOAT2);
        a7_ulDeclaration[lNbDeclarations++] = D3DVSD_REG(D3DVSDE_TEXCOORD1, D3DVSDT_FLOAT2);
        a7_ulDeclaration[lNbDeclarations++] = D3DVSD_REG(D3DVSDE_TEXCOORD2, D3DVSDT_FLOAT2);
        break;
    case 4:
        stDesc.FVF |= D3DFVF_TEX4;
        a7_ulDeclaration[lNbDeclarations++] = D3DVSD_REG(D3DVSDE_TEXCOORD0, D3DVSDT_FLOAT2);
        a7_ulDeclaration[lNbDeclarations++] = D3DVSD_REG(D3DVSDE_TEXCOORD1, D3DVSDT_FLOAT2);
        a7_ulDeclaration[lNbDeclarations++] = D3DVSD_REG(D3DVSDE_TEXCOORD2, D3DVSDT_FLOAT2);
        a7_ulDeclaration[lNbDeclarations++] = D3DVSD_REG(D3DVSDE_TEXCOORD3, D3DVSDT_FLOAT2);
        break;
    }
    lSize = 0;
    for (xStage = 0; xStage < lNbUV; xStage++)
        lSize += 2;
    if (lSize > lUVSize)
        lUVSize = lSize;
    if (GLI_g_lColorsHaveOwnStream)
        GLI_g_lNbFloatsPerVertex += lUVSize;
    else
    {
        if (bRadiosity)
            stDesc.FVF |= D3DFVF_DIFFUSE;
        GLI_g_lNbFloatsPerVertex += lUVSize + bRadiosity;
    }
    for (i = 0; i < lNbObjects; i++)
    {
        p_stObj = d_hObjects[i];
        if (d_pvTransitions[i] != pvTransition)
            continue;
        if (lDeformed)
        {
            if (!p_stObj->ucTransparencyIsDeformed && !p_stObj->ucIsDeformed)
                continue;
        }
        else if (p_stObj->ucTransparencyIsDeformed || p_stObj->ucIsDeformed)
            continue;
        for (j = 0; j < p_stObj->xNbElements; j++)
        {
            switch (p_stObj->d_xListOfElementsTypes[j])
            {
            case GEO_C_xElementIndexedTriangles:
                p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)p_stObj->d_stListOfElements[j];
                if (!GLI_lIsHatchedMaterial(p_stElement->hVisualMaterial) && p_stElement->hVisualMaterial->ulMultiTextureType != 2)
                {
                    if (p_stElement->xNumberOfIndexsUsed == 0)
                        p_stElement->xNumberOfIndexsUsed = p_stObj->xNbPoints;
                    if (p_stElement->xNbOptimizedVertices != 0)
                        ulNbPoints = p_stElement->xNbOptimizedVertices;
                    else
                        ulNbPoints = GLI_ulComputeNbVerticesOfElement(p_stElement);
                    a2_ulNbVertices[lNbBuffers - 1] += ulNbPoints;
                    if (a2_ulNbVertices[lNbBuffers - 1] > 0xFFFF)
                    {
                        a2_ulNbVertices[lNbBuffers - 1] -= ulNbPoints;
                        lNbBuffers++;
                        if (lNbBuffers > 2)
                        {
                            Erm_M_vBreak();
                        }
                        a2_ulNbVertices[lNbBuffers - 1] += ulNbPoints;
                    }
                }
            }
        }
    }
    for (i = 0; i < lNbBuffers; i++)
    {
        stDesc.Size = a2_ulNbVertices[i] * GLI_g_lNbFloatsPerVertex * 4;
        if (stDesc.Size == 0)
            break;
        GLI_g_a2_ulMaxObjectVertices[i] = a2_ulNbVertices[i];
        if (GLI_g_lColorsHaveOwnStream)
            stColorDesc.Size = a2_ulNbVertices[i] * 4;
        while (GLI_g_ucVertexBufferLockFlags & GLI_C_ucBuffersWait)
            ;
        GLI_g_ucVertexBufferLockFlags |= GLI_C_ucBuffersInUse;
        hr = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, stDesc.Size, stDesc.Usage, stDesc.FVF, D3DPOOL_DEFAULT, &GLI_g_a2_p_stObjectVertexBuffers[i]);
        if (FAILED(hr))
        {
            GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
            GLI_vReportD3DError(hr);
            return 0;
        }
        if (g_ucCreatesBuffersOfFamilies)
        {
            if (pvTransition != NULL)
            {
                long bWasInLevelMode = FALSE;

                if (!GAM_fn_bIsEngineInFixMode())
                {
                    GAM_fn_vSetEngineInFixMode();
                    bWasInLevelMode = TRUE;
                }
                GLI_g_a2_p_vVertexCopies[i] = HMU_fn_p_vMalloc(stDesc.Size, 1);
                if (bWasInLevelMode)
                    GAM_fn_vSetEngineInLevelMode();
            }
            else
                GLI_g_a2_p_vVertexCopies[i] = HMU_fn_p_vMalloc(stDesc.Size, 1);
            GLI_g_a2_ulVertexCopySizes[i] = stDesc.Size;
        }
        else
            GLI_g_a2_p_vVertexCopies[i] = NULL;
        if (GLI_g_lColorsHaveOwnStream)
        {
            for (j = 0; j < GLI_g_lNbColorBuffers; j++)
            {
                hr = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, stColorDesc.Size, stColorDesc.Usage, 0, D3DPOOL_DEFAULT, &GLI_g_a5_a2_p_stColorBuffers[j][i]);
                if (FAILED(hr))
                {
                    GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
                    GLI_vReportD3DError(hr);
                    return 0;
                }
            }
            for (j = GLI_g_lNbColorBuffers; j < 5; j++)
                GLI_g_a5_a2_p_stColorBuffers[j][i] = NULL;
        }
    }
    GLI_g_ulObjectFVF = stDesc.FVF;
    GLI_g_lNbObjectFloats = 0;
    GLI_g_ulNbObjectVertices = 0;
    GLI_g_cCurrentVertexBuffers = 0;
    GLI_g_lNbObjectColors = 0;
    if (GLI_g_lColorsHaveOwnStream)
    {
        GLI_vDeleteVertexShader();
        GLI_vCreateVertexShader(a7_ulDeclaration, lNbDeclarations);
    }
    return 1;
}

void GLI_vCopyObjectVertexBuffers(void)
{
    long  i;
    BYTE *p_ucVertex;
    HRESULT hr;

    if (GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers])
    {
        for (i = 0; i < 2; i++)
        {
            if (GLI_g_a2_p_vVertexCopies[i])
            {
                hr = GLI_g_a2_p_stObjectVertexBuffers[i]->lpVtbl->Lock(GLI_g_a2_p_stObjectVertexBuffers[i], 0, 0, &p_ucVertex, D3DLOCK_DISCARD);
                if (FAILED(hr))
                    GLI_vReportD3DError(hr);
                memcpy(GLI_g_a2_p_vVertexCopies[i], p_ucVertex, GLI_g_a2_ulVertexCopySizes[i]);
                hr = GLI_g_a2_p_stObjectVertexBuffers[i]->lpVtbl->Unlock(GLI_g_a2_p_stObjectVertexBuffers[i]);
                if (FAILED(hr))
                    GLI_vReportD3DError(hr);
            }
        }
    }
}

void GLI_vDrawSpriteList(struct GLI_tdstDrawSpriteList_ *p_stList)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GEO_tdstIndexedSprite_ *p_stSprite, *p_stEnd;
    struct GLI_tdstDrawMatrix_ stMatrix;
    struct MAT_tdstTransformation_ *p_stCamMatrix;
    unsigned char bFirst = 1;
    long lSavedMask;
    float xScale;

    p_stGlobals->p_stObj = p_stList->p_stObj;
    lSavedMask = p_stGlobals->lDrawModeMask;
    p_stGlobals->lDrawModeMask &= ~GLI_C_lIsTestingBackface;
    p_stSprite = p_stList->d_stSprite;
    p_stEnd = p_stSprite + p_stList->xNbSprites;
    for (; p_stSprite != p_stEnd; p_stSprite++)
    {
        p_stGlobals->hCurrentMaterial = *p_stSprite->hSprite->d_hVisualMaterial;
        GLI_vBeginDrawState();
        GLI_vPrepareMaterial();
        if (p_stGlobals->lClippingModeMask & GLI_C_lIsSorted)
        {
            GLI_vSetMaterialStatesOfSortedElement();
            if (bFirst)
            {
                p_stCamMatrix = &(*(struct GLI_tdstCamera_ **)p_stGlobals->p_stVpt->p_vSpecificToXD)->stMatrix;
                if (GLI_fn_bIsScaledMatrix(g_p_stCurrentMatrix))
                {
                    xScale = MAT_fn_xGetXScale(g_p_stCurrentMatrix);
                    stMatrix.a4_a4_f[0][0] = xScale * p_stCamMatrix->stTransformMatrix.stCol_0.xX;
                    stMatrix.a4_a4_f[0][1] = xScale * p_stCamMatrix->stTransformMatrix.stCol_1.xX;
                    stMatrix.a4_a4_f[0][2] = xScale * p_stCamMatrix->stTransformMatrix.stCol_2.xX;
                    stMatrix.a4_a4_f[1][0] = stMatrix.a4_a4_f[1][1] = stMatrix.a4_a4_f[1][2] = 0.0f;
                    stMatrix.a4_a4_f[2][0] = xScale * p_stCamMatrix->stTransformMatrix.stCol_0.xY;
                    stMatrix.a4_a4_f[2][1] = xScale * p_stCamMatrix->stTransformMatrix.stCol_1.xY;
                    stMatrix.a4_a4_f[2][2] = xScale * p_stCamMatrix->stTransformMatrix.stCol_2.xY;
                }
                else
                {
                    stMatrix.a4_a4_f[0][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xX;
                    stMatrix.a4_a4_f[2][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xY;
                    stMatrix.a4_a4_f[1][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xZ;
                    stMatrix.a4_a4_f[0][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xX;
                    stMatrix.a4_a4_f[2][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xY;
                    stMatrix.a4_a4_f[1][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xZ;
                    stMatrix.a4_a4_f[0][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xX;
                    stMatrix.a4_a4_f[2][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xY;
                    stMatrix.a4_a4_f[1][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xZ;
                }
                stMatrix.a4_a4_f[0][3] = stMatrix.a4_a4_f[1][3] = stMatrix.a4_a4_f[2][3] = 0.0f;
                stMatrix.a4_a4_f[3][3] = 1.0f;
                bFirst = 0;
            }
            GLI_vDrawSpriteOfObject(p_stGlobals->p_stVpt, p_stGlobals->p_stObj, p_stSprite, &stMatrix);
        }
    }
    p_stGlobals->lDrawModeMask = lSavedMask;
}

void GLI_vAddObjectToTable(ACP_tdxHandleOfObject hObject, void *p_vNotUsed, ACP_tdxHandleOfObject *d_hObjects, void **d_pvTransitions, long *p_lNbObjects, long lMaxObjects)
{
    long i;

    if (hObject != NULL)
    {
        if (*p_lNbObjects == lMaxObjects)
        {
            Erm_M_vBreak();
        }
        for (i = 0; i < *p_lNbObjects; i++)
        {
            if (d_hObjects[i] == hObject)
                return;
        }
        d_hObjects[*p_lNbObjects] = hObject;
        if (d_pvTransitions != NULL)
            d_pvTransitions[*p_lNbObjects] = (void *)GLI_ulIsObjectInTransition(hObject);
        (*p_lNbObjects)++;
    }
}

void GLI_vAddObjectsOfFamilyToTable(struct tdstFamilyList_ *hFamily, void *p_vNotUsed, ACP_tdxHandleOfObject *d_hObjects, void **d_pvTransitions, long *p_lNbObjects, long lMaxObjects)
{
    struct tdstObjectsTablesList_* hList;
    struct PO_tdstPhysicalObject_* hPhysicalObject;
    long i;

    if (hFamily == NULL)
        return;
    for (hList = hFamily->hForObjectsTablesList.hFirstElementSLk; hList != NULL; hList = hList->hNextBrotherSLk)
    {
        for (i = 0; i < hList->wNumberOfElement; i++)
        {
            if (hList->d_stObjectsTable[i].wTypeOfTarget == C_wTdO_PhysicalObject || hList->d_stObjectsTable[i].wTypeOfTarget == C_wTdO_Mirror)
            {
                hPhysicalObject = hList->d_stObjectsTable[i].h_Target;
                GLI_vAddObjectToTable(GLI_hGetVisualSetGeometricForADistance(PO_fn_hGetVisualSet(hPhysicalObject), 0), p_vNotUsed, d_hObjects, d_pvTransitions, p_lNbObjects, lMaxObjects);
            }
        }
    }
}

void GLI_vAddObjectsOfHierarchyToTable(struct HIE_tdstSuperObject_ *hSprObj, ACP_tdxHandleOfObject *d_hObjects, void **d_hRadiosities, void **d_pvTransitions, long *p_lNbObjects, long lMaxObjects)
{
    struct HIE_tdstSuperObject_ *hChild;

    for (hChild = hSprObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        if (hChild->ulTypeOfLinkedObject & (HIE_C_ulIPO | HIE_C_ulIPO_Mirror))
        {
            d_hRadiosities[*p_lNbObjects] = IPO_fn_hGetRadiosity((struct IPO_tdstInstanciatedPhysicalObject_*)HIE_fn_hGetSuperObjectObject(hChild));
            GLI_vAddObjectToTable(GLI_hGetVisualSetGeometricForADistance(PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject((struct IPO_tdstInstanciatedPhysicalObject_*)HIE_fn_hGetSuperObjectObject(hChild))), 0), NULL, d_hObjects, d_pvTransitions, p_lNbObjects, lMaxObjects);
        }
        GLI_vAddObjectsOfHierarchyToTable(hChild, d_hObjects, d_hRadiosities, d_pvTransitions, p_lNbObjects, lMaxObjects);
    }
}
