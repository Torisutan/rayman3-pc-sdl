#include "GLI.h"
#include "GEO.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Specif/PC_DrawBuf.h"
#include "GLI/camera.h"
#include "MAT.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/PC_DrawMat.h"
#include "GLI/Specif/PC_WaterEffect.h"
#include "GLI/Specif/Init_Gli.h"
#include "GLI/Specif/PC_GrassFx.h"
#include "Erm/Specif/ErmBreak.h"

static __inline void GLI_vUnknownSetTexture(long _lStage);


float                    GLI_g_xAddedBrightness;
unsigned long            DAT_005f5e2c;
D3DMATRIX GLI_g_stTextureMatrix =
{
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f
};
unsigned char            DAT_005bfa11 = 0xFF;

#define GLI_M_ulColor(_A, _R, _G, _B) \
    ((((((((unsigned long)(_A) << 8) | ((unsigned long)(long)(_R) & 0xFF)) << 8) | ((unsigned long)(long)(_G) & 0xFF)) << 8) | ((unsigned long)(long)(_B) & 0xFF)))


void GLI_vSetMaterialStates(void);

BOOL GLI_g_bTextureTransformIsOff = 0;
unsigned char DAT_005f5e3a = 0;

void GLI_vPrepareHatchedMaterial(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    long bAlpha;

    if (!(p_stGlobals->lDrawModeMask & GLI_C_lIsNotForceDefaultMaterial) || p_stGlobals->hCurrentMaterial == NULL)
        p_stGlobals->hCurrentMaterial = gs_hDefaultMaterial;
    p_stGlobals->lCurrentDrawMask = p_stGlobals->lDrawModeMask & p_stGlobals->hCurrentMaterial->ulMaterialType;
    GLI_xRefreshAnimatedTexture(p_stGlobals->hCurrentMaterial);
    if (p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture && p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture->ucIsLoaded)
        bAlpha = TRUE;
    else
        bAlpha = FALSE;
    if ((bAlpha && (GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 3 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 1
        || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 0 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 5))
        || (!(p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotGrided) && p_stGlobals->xGlobalAlpha < 0.98f))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & GLI_C_ulTextureIsTransparent))
            p_stGlobals->xTextureDontAcceptFog = TRUE;
    }
}

void GLI_vPrepareMaterial(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GLI_tdstMaterial_ *hMaterial;
    struct GLI_tdstTexture_ *hTexture;
    unsigned long ulColor;
    float xAlpha;

    if (!(p_stGlobals->lDrawModeMask & GLI_C_lIsNotForceDefaultMaterial) || p_stGlobals->hCurrentMaterial == NULL)
        p_stGlobals->hCurrentMaterial = gs_hDefaultMaterial;
    p_stGlobals->lCurrentDrawMask = p_stGlobals->lDrawModeMask & p_stGlobals->hCurrentMaterial->ulMaterialType;
    GLI_xRefreshAnimatedTexture(p_stGlobals->hCurrentMaterial);
    GLI_vSetMaterialStates();
    if (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotGrided)
    {
        xAlpha = 1.0f;
        ulColor = 0xFFFFFFFF;
    }
    else if (p_stGlobals->xGlobalAlpha >= 0.98f)
    {
        xAlpha = 0.5f;
        ulColor = (p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture != NULL) ? 0xFFFFFFFF : 0xFF000000;
    }
    else
    {
        ulColor = GLI_M_ulColor((long)(p_stGlobals->xGlobalAlpha * 255.0f), p_stGlobals->hCurrentMaterial->stAmbient.xR * 255.0f, p_stGlobals->hCurrentMaterial->stAmbient.xG * 255.0f, p_stGlobals->hCurrentMaterial->stAmbient.xB * 255.0f);
        xAlpha = p_stGlobals->xGlobalAlpha * 0.5f;
    }
    hMaterial = p_stGlobals->hCurrentMaterial;
    if (hMaterial->a_stMultiMaterial[0].pst_Texture && (hMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & 0x200))
        ulColor = (ulColor & 0xFF000000) | GLI_M_ulColor(0, hMaterial->stAmbient.xR * 255.0f, hMaterial->stAmbient.xG * 255.0f, hMaterial->stAmbient.xB * 255.0f);
    p_stGlobals->ulColorInitForSprite = ulColor;
    p_stGlobals->GLI_stColorsAdd = hMaterial->stAmbient;
    p_stGlobals->GLI_stColorsMul = hMaterial->stDiffuse;
    p_stGlobals->GLI_stColorsAdd.xR += p_stGlobals->GLI_aDEF_stColorsRLIA.xR * p_stGlobals->GLI_stColorsMul.xR;
    p_stGlobals->GLI_stColorsAdd.xG += p_stGlobals->GLI_aDEF_stColorsRLIA.xG * p_stGlobals->GLI_stColorsMul.xG;
    p_stGlobals->GLI_stColorsAdd.xB += p_stGlobals->GLI_aDEF_stColorsRLIA.xB * p_stGlobals->GLI_stColorsMul.xB;
    p_stGlobals->GLI_stColorsAdd.xA += p_stGlobals->GLI_aDEF_stColorsRLIA.xA * p_stGlobals->GLI_stColorsMul.xA;
    if (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotGrided)
    {
        p_stGlobals->GLI_stColorsAdd.xA = 1.0f;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    else if (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotLightAlphaSensitive)
    {
        p_stGlobals->GLI_stColorsAdd.xA = xAlpha;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    hTexture = hMaterial->a_stMultiMaterial[0].pst_Texture;
    if (hTexture != (struct GLI_tdstTexture_ *)1 && hTexture != NULL && (hTexture->ulTextureCaps & 0x20) && (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotLightAlphaSensitive))
    {
        p_stGlobals->GLI_stColorsAdd.xR = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xG = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xB = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xA = xAlpha;
        p_stGlobals->GLI_stColorsMul.xR = 0.0f;
        p_stGlobals->GLI_stColorsMul.xG = 0.0f;
        p_stGlobals->GLI_stColorsMul.xB = 0.0f;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    p_stGlobals->GLI_stColorsAdd.xR += GLI_g_xAddedBrightness;
    p_stGlobals->GLI_stColorsAdd.xG += GLI_g_xAddedBrightness;
    p_stGlobals->GLI_stColorsAdd.xB += GLI_g_xAddedBrightness;
    p_stGlobals->GLI_stColorsMul.xR += GLI_g_xAddedBrightness;
    p_stGlobals->GLI_stColorsMul.xG += GLI_g_xAddedBrightness;
    p_stGlobals->GLI_stColorsMul.xB += GLI_g_xAddedBrightness;
}

void GLI_vSetFog(struct tdstFogParams_ *p_stFog)
{
    float xDepthStart, xStart, xEnd, xBlendStart, xBlendEnd;
    struct GEO_tdstColor_ stColor;

    xBlendStart = p_stFog->xBlendStart * (1.0f / 255.0f);
    xBlendEnd = p_stFog->xBlendEnd * (1.0f / 255.0f);
    xEnd = p_stFog->xDepthEnd;
    xDepthStart = p_stFog->xDepthStart;
    if (xEnd - xDepthStart != 0.0f)
    {
        if (xBlendStart == 0.0f)
            xStart = xDepthStart;
        else
            xStart = (xDepthStart * xBlendEnd - xEnd * xBlendStart) / (xBlendEnd - xBlendStart);
    }
    else
        xStart = 0.0f;
    if (p_stFog->stColor.xR < 0.0f)
        p_stFog->stColor.xR = 0.0f;
    else if (p_stFog->stColor.xR > 1.0f)
        p_stFog->stColor.xR = 1.0f;
    if (p_stFog->stColor.xG < 0.0f)
        p_stFog->stColor.xG = 0.0f;
    else if (p_stFog->stColor.xG > 1.0f)
        p_stFog->stColor.xG = 1.0f;
    if (p_stFog->stColor.xB < 0.0f)
        p_stFog->stColor.xB = 0.0f;
    else if (p_stFog->stColor.xB > 1.0f)
        p_stFog->stColor.xB = 1.0f;
    if (GLI_ucGetActorIsDrawn() && GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator != 8)
    {
        stColor.xR = p_stFog->stColor.xR * 0.5f;
        stColor.xG = p_stFog->stColor.xG * 0.5f;
        stColor.xB = p_stFog->stColor.xB * 0.5f;
        if (stColor.xR > 1.0f)
            stColor.xR = 1.0f;
        if (stColor.xG > 1.0f)
            stColor.xG = 1.0f;
        if (stColor.xB > 1.0f)
            stColor.xB = 1.0f;
        DAT_005f5e2c = GLI_M_ulColor(0, stColor.xR * 255.0f, stColor.xG * 255.0f, stColor.xB * 255.0f);
    }
    else
        DAT_005f5e2c = GLI_M_ulColor(0, p_stFog->stColor.xR * 255.0f, p_stFog->stColor.xG * 255.0f, p_stFog->stColor.xB * 255.0f);
    if (GLI_g_stRenderStates.xFogStart != xStart)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_FOGSTART, *(DWORD *)&xStart);
        GLI_g_stRenderStates.xFogStart = xStart;
    }
    if (GLI_g_stRenderStates.xFogEnd != xEnd)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_FOGEND, *(DWORD *)&xEnd);
        GLI_g_stRenderStates.xFogEnd = xEnd;
    }
    if (GLI_g_stRenderStates.ulFogColor != DAT_005f5e2c)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_FOGCOLOR, DAT_005f5e2c);
        GLI_g_stRenderStates.ulFogColor = DAT_005f5e2c;
    }
}

void GLI_vRefreshFog(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;

    if (p_stGlobals->xFogIsOn && p_stGlobals->p_stLastComputedFog != p_stGlobals->p_stActiveFog)
    {
        GLI_vSetFog(p_stGlobals->p_stActiveFog);
        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
    }
}

void FUN_0047d360(void)
{
    if (GLI_g_stRenderStates.ulZWriteEnable != TRUE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, TRUE);
        GLI_g_stRenderStates.ulZWriteEnable = TRUE;
    }
    DAT_005bfa11 = 0xFF;
}

static __inline void GLI_vSetTextureTransform(long _lStage, struct GLI_tdstMultiMaterial_ *p_stMulti)
{
    if (p_stMulti->c_UVSource < 4)
    {
        if (GLI_g_a_stTextureStages[_lStage].xTexCoordIndex != (float)p_stMulti->c_UVSource)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, D3DTSS_TEXCOORDINDEX, p_stMulti->c_UVSource);
            GLI_g_a_stTextureStages[_lStage].xTexCoordIndex = (float)p_stMulti->c_UVSource;
        }
    }
    else if (p_stMulti->c_UVSource == 4)
    {
        if (GLI_g_a_stTextureStages[_lStage].xTexCoordIndex != 65536.0f)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACENORMAL);
            GLI_g_a_stTextureStages[_lStage].xTexCoordIndex = 65536.0f;
        }
    }
    if (p_stMulti->c_UVSource == 4)
    {
        GLI_g_stTextureMatrix.m[0][0] = 0.5f;
        GLI_g_stTextureMatrix.m[1][0] = 0.0f;
        GLI_g_stTextureMatrix.m[0][1] = 0.0f;
        GLI_g_stTextureMatrix.m[1][1] = 0.5f;
        GLI_g_stTextureMatrix.m[2][0] = 0.0f;
        GLI_g_stTextureMatrix.m[2][1] = 0.0f;
        GLI_g_stTextureMatrix.m[3][0] = 0.5f;
        GLI_g_stTextureMatrix.m[3][1] = 0.5f;
        if (GLI_g_a_stTextureStages[_lStage].xTextureTransformFlags != 2.0f)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
            GLI_g_a_stTextureStages[_lStage].xTextureTransformFlags = 2.0f;
        }
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_TEXTURE0 + _lStage, &GLI_g_stTextureMatrix);
    }
    else
    {
        GLI_g_stTextureMatrix.m[0][0] = p_stMulti->a2_fDynamicRot[0] * p_stMulti->fScaleU;
        GLI_g_stTextureMatrix.m[1][0] = p_stMulti->a2_fDynamicRot[1] * p_stMulti->fScaleU;
        GLI_g_stTextureMatrix.m[0][1] = -(MTH_M_xMul(p_stMulti->a2_fDynamicRot[1], p_stMulti->fScaleV));
        GLI_g_stTextureMatrix.m[1][1] = MTH_M_xMul(p_stMulti->a2_fDynamicRot[0], p_stMulti->fScaleV);
        GLI_g_stTextureMatrix.m[2][0] = p_stMulti->a2_fDynamicTrans[0];
        GLI_g_stTextureMatrix.m[2][1] = p_stMulti->a2_fDynamicTrans[1];
        if (GLI_g_a_stTextureStages[_lStage].xTextureTransformFlags != 2.0f)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
            GLI_g_a_stTextureStages[_lStage].xTextureTransformFlags = 2.0f;
        }
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_TEXTURE0 + _lStage, &GLI_g_stTextureMatrix);
    }
}

long GLI_DRV_bBeginScene(void)
{
    FUN_0047d360();
    return 1;
}

static __inline void GLI_vUnknownSetTexture(long _lStage)
{
    if (GLI_g_a_stTextureStages[_lStage].p_stTexture != (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, _lStage, (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam);
        GLI_g_a_stTextureStages[_lStage].p_stTexture = (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam;
    }
    GLI_vSetTextureTransform(_lStage, GLI_g_p_stCurrentMultiMaterial);
}

void GLI_vSetMaterialStates(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    long bAlpha;

    switch (g_p_stCurrentMatrix->eType)
    {
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulNormalizeNormals, D3DRS_NORMALIZENORMALS, TRUE);
        break;
    default:
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulNormalizeNormals, D3DRS_NORMALIZENORMALS, FALSE);
        break;
    }
    GLI_g_p_stCurrentMultiMaterial = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_BIG_GLOBALS->lLightMapIsDrawn = FALSE;
    if (GLI_g_p_stCurrentMultiMaterial->pst_Texture && GLI_g_p_stCurrentMultiMaterial->pst_Texture->ucIsLoaded)
        bAlpha = 1;
    else
        bAlpha = 0;
    p_stGlobals->xTextureDontAcceptFog = 0;
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    if (p_stGlobals->lAMirrorIsDetected)
        p_stGlobals->lAMirrorIsDetected = 3;
    if ((bAlpha && (GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 3 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 1
        || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 0 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 5))
        || (!(p_stGlobals->lCurrentDrawMask & 8) && p_stGlobals->xGlobalAlpha < 0.98f))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(GLI_g_p_stCurrentMultiMaterial->pst_Texture->ulTextureCaps & GLI_C_ulTextureIsTransparent))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    if (p_stGlobals->p_stObj && p_stGlobals->p_stObj->d_dfVertexTransparency && !p_stGlobals->p_stObj->ucTransparencyIsDeformed && p_stGlobals->p_stObj->d_dfVertexTransparency[GLI_g_p_stCurrentMultiMaterial->ulSetMaterialFunction]
        && p_stGlobals->p_stObj->d_xListOfElementsTypes[0] == GEO_C_xElementIndexedTriangles)
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(GLI_g_p_stCurrentMultiMaterial->pst_Texture->ulTextureCaps & GLI_C_ulTextureIsTransparent))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    GLI_vApplyDrawState();
    p_stGlobals->lClippingModeMask &= ~0x8000;
    if (p_stGlobals->xFogIsOn)
    {
        if (p_stGlobals->p_stActiveFog)
        {
            GLI_vSetFog(p_stGlobals->p_stActiveFog);
            p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, TRUE);
        }
    }
    else
    {
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
    }
    if (p_stGlobals->p_stCurrentCamera != NULL && p_stGlobals->p_stCurrentCamera->bCameraIsMirrored)
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                GLI_M_vSetCullMode(D3DCULL_CCW);
            }
            else
            {
                GLI_M_vSetCullMode(D3DCULL_CW);
            }
        }
        else
        {
            GLI_M_vSetCullMode(D3DCULL_NONE);
        }
    }
    else
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                GLI_M_vSetCullMode(D3DCULL_CW);
            }
            else
            {
                GLI_M_vSetCullMode(D3DCULL_CCW);
            }
        }
        else
        {
            GLI_M_vSetCullMode(D3DCULL_NONE);
        }
    }
    if (bAlpha)
    {
        switch (GLI_g_p_stCurrentMultiMaterial->c_Operator)
        {
        case 2:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
            if (GLI_g_p_stCurrentMultiMaterial->c_ColorOperator == 2)
            {
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            }
            else
            {
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            }
            break;
        case 0:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            break;
        case 5:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR);
            break;
        case 1:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            break;
        case 11:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, FALSE);
            break;
        case 8:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
            if (GLI_g_p_stCurrentMultiMaterial->c_ColorOperator == 2)
            {
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, TRUE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            }
            else
            {
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, TRUE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            }
            GLI_M_vSetCullMode(D3DCULL_NONE);
            break;
        case 9:
        case 255:
            break;
        default:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
            break;
        }
        if (GLI_BIG_GLOBALS->p_stObj && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && !GLI_BIG_GLOBALS->p_stObj->ucTransparencyIsDeformed && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[GLI_g_p_stCurrentMultiMaterial->ulSetMaterialFunction])
        {
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        }
        if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 0)
        {
            GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
            GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
        }
        else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 1)
        {
            GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
            GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
        }
        else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 2)
        {
            GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
            GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
        }
        else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 3)
        {
            GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
            GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
        }
        if (GLI_g_a_stTextureStages[0].p_stTexture != (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam);
            GLI_g_a_stTextureStages[0].p_stTexture = (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam;
        }
        GLI_vSetTextureTransform(0, GLI_g_p_stCurrentMultiMaterial);
    }
    else
    {
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
        if (p_stGlobals->xFogIsOn)
        {
            if (p_stGlobals->p_stActiveFog)
            {
                GLI_vSetFog(p_stGlobals->p_stActiveFog);
                p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, TRUE);
            }
        }
        else
        {
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
        }
        if (GLI_g_a_stTextureStages[0].p_stTexture != NULL)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
            GLI_g_a_stTextureStages[0].p_stTexture = NULL;
        }
    }
}

void GLI_vSetZWriteOfMaterial(void)
{
    if (GLI_BIG_GLOBALS->lCurrentDrawMask & GLI_C_lIsWriteZBuffer)
    {
        if (GLI_g_stRenderStates.ulZWriteEnable != FALSE)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, FALSE);
            GLI_g_stRenderStates.ulZWriteEnable = FALSE;
        }
    }
    else
    {
        if (GLI_g_stRenderStates.ulZWriteEnable != TRUE)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, TRUE);
            GLI_g_stRenderStates.ulZWriteEnable = TRUE;
        }
    }
}

void GLI_vSetMaterialStatesOfSortedElement(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    unsigned char ucAdditive = 0;
    long bFog;

    GLI_g_p_stCurrentMultiMaterial = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    GLI_BIG_GLOBALS->lLightMapIsDrawn = FALSE;
    GLI_vApplyDrawState();
    GLI_M_vSetCullMode(D3DCULL_NONE);
    if (GLI_g_p_stCurrentMultiMaterial->c_Operator != 0xFF)
    {
        if (GLI_g_p_stCurrentMultiMaterial->pst_Texture && GLI_g_p_stCurrentMultiMaterial->pst_Texture->ucIsLoaded)
        {
            switch (GLI_g_p_stCurrentMultiMaterial->c_Operator)
            {
            case 3:
                if (p_stGlobals->xFogIsOn)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        GLI_vSetFog(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, TRUE);
                    }
                }
                else
                {
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
                }
                if (GLI_g_p_stCurrentMultiMaterial->c_ColorOperator == 2)
                {
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
                }
                else
                {
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
                }
                break;
            case 8:
                if (GLI_g_p_stCurrentMultiMaterial->c_ColorOperator == 2)
                {
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, TRUE);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
                }
                else
                {
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, TRUE);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
                }
                break;
            case 0:
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
                ucAdditive = 1;
                break;
            case 5:
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR);
                ucAdditive = 1;
                break;
            case 1:
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
                bFog = p_stGlobals->p_stLastComputedFog != p_stGlobals->p_stActiveFog || p_stGlobals->p_stActiveFog;
                if (bFog)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        GLI_vSetFog(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                    }
                }
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
                break;
            case 11:
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
                bFog = p_stGlobals->p_stLastComputedFog != p_stGlobals->p_stActiveFog || p_stGlobals->p_stActiveFog;
                if (bFog)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        GLI_vSetFog(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                    }
                }
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
                break;
            case 255:
                break;
            default:
                if (p_stGlobals->xFogIsOn)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        GLI_vSetFog(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, TRUE);
                    }
                }
                else
                {
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
                }
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
                break;
            }
            if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 0)
            {
                GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
                GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
            }
            else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 1)
            {
                GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
                GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
            }
            else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 2)
            {
                GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
                GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
            }
            else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 3)
            {
                GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
                GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
            }
            if (GLI_g_a_stTextureStages[0].p_stTexture != (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam)
            {
                GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam);
                GLI_g_a_stTextureStages[0].p_stTexture = (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam;
            }
            GLI_vSetTextureTransform(0, GLI_g_p_stCurrentMultiMaterial);
            if (ucAdditive && GLI_BIG_GLOBALS->p_stObj && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && !GLI_BIG_GLOBALS->p_stObj->ucTransparencyIsDeformed && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[GLI_g_p_stCurrentMultiMaterial->ulSetMaterialFunction])
            {
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            }
        }
        else
        {
            if (p_stGlobals->xFogIsOn)
            {
                if (p_stGlobals->p_stActiveFog)
                {
                    GLI_vSetFog(p_stGlobals->p_stActiveFog);
                    p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, TRUE);
                }
            }
            else
            {
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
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
    }
}

void GLI_vSetMaterialStatesOfWorldSprites(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;

    GLI_g_p_stCurrentMultiMaterial = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_M_vSetCullMode(D3DCULL_NONE);
    if (GLI_g_p_stCurrentMultiMaterial->pst_Texture)
    {
        if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 0)
        {
            GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
            GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
        }
        else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 1)
        {
            GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
            GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
        }
        else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 2)
        {
            GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
            GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
        }
        else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 3)
        {
            GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
            GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
        }
        if (p_stGlobals->xFogIsOn)
        {
            if (p_stGlobals->p_stActiveFog)
            {
                GLI_vSetFog(p_stGlobals->p_stActiveFog);
                p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, TRUE);
            }
        }
        else
        {
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
        }
        GLI_vApplyDrawState();
        switch (GLI_g_p_stCurrentMultiMaterial->c_Operator)
        {
        case 2:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
            break;
        case 3:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, FALSE);
            break;
        case 1:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            break;
        case 11:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            break;
        case 0:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            break;
        case 5:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR);
            break;
        case 8:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, TRUE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
            break;
        default:
            break;
        }
        GLI_vSetTextureTransform(0, GLI_g_p_stCurrentMultiMaterial);
        if (GLI_g_a_stTextureStages[0].p_stTexture != (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam);
            GLI_g_a_stTextureStages[0].p_stTexture = (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam;
        }
    }
    else
    {
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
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
        if (GLI_g_a_stTextureStages[0].p_stTexture != NULL)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
            GLI_g_a_stTextureStages[0].p_stTexture = NULL;
        }
    }
}

void GLI_vSelectMultiTextureFunctionWithRLI(struct GEO_tdstElementIndexedTriangles_ *p_stElement, float **d_dfVertexTransparency)
{
    if (p_stElement->hVisualMaterial->ulNbTextureStages < 2
        && (d_dfVertexTransparency == NULL || d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulSetMaterialFunction] == NULL)
        && p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Operator != 3
        && p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Operator != 8
        && p_stElement->hVisualMaterial->a_stMultiMaterial[0].pst_Texture
        && !(p_stElement->hVisualMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & GLI_C_ulTextureIsChromaKeyed))
        p_stElement->ulMultiTextureFunction = 6;
    else
        p_stElement->ulMultiTextureFunction = 0;
}

void GLI_vSelectMultiTextureFunctionWithoutRLI(struct GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    if (p_stElement->hVisualMaterial->ulNbTextureStages < 2)
    {
        if (p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Operator != 3
            && p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Operator != 8
            && p_stElement->hVisualMaterial->a_stMultiMaterial[0].pst_Texture
            && !(p_stElement->hVisualMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & GLI_C_ulTextureIsChromaKeyed))
            p_stElement->ulMultiTextureFunction = 7;
        else
            p_stElement->ulMultiTextureFunction = 0;
    }
}

void FUN_00480c60(void)
{
    if (GLI_g_stRenderStates.ulAlphaTestEnable == TRUE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHATESTENABLE, FALSE);
        GLI_g_stRenderStates.ulAlphaTestEnable = FALSE;
    }
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
    GLI_M_vSetAddress(0, GLI_g_p_stCurrentMultiMaterial->ulTextureProperties);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    GLI_vUnknownSetTexture(0);
    GLI_g_p_stCurrentMultiMaterial++;
    GLI_M_vSetAddress(1, GLI_g_p_stCurrentMultiMaterial->ulTextureProperties);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLOROP, D3DTOP_BLENDCURRENTALPHA);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAOP, D3DTOP_BLENDCURRENTALPHA);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
    GLI_vUnknownSetTexture(1);
}

void FUN_00481450(void)
{
    if (GLI_g_stRenderStates.ulAlphaTestEnable == TRUE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHATESTENABLE, FALSE);
        GLI_g_stRenderStates.ulAlphaTestEnable = FALSE;
    }
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
    GLI_M_vSetAddress(0, GLI_g_p_stCurrentMultiMaterial->ulTextureProperties);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    GLI_vUnknownSetTexture(0);
    GLI_g_p_stCurrentMultiMaterial++;
    GLI_M_vSetAddress(1, GLI_g_p_stCurrentMultiMaterial->ulTextureProperties);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLOROP, D3DTOP_ADD);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG2, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG1, D3DTA_CURRENT);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG2, D3DTA_TEXTURE);
    GLI_vUnknownSetTexture(1);
}

void FUN_00481c40(void)
{
    if (GLI_g_stRenderStates.ulAlphaTestEnable == TRUE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHATESTENABLE, FALSE);
        GLI_g_stRenderStates.ulAlphaTestEnable = FALSE;
    }
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
    GLI_M_vSetAddress(0, GLI_g_p_stCurrentMultiMaterial->ulTextureProperties);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    GLI_vUnknownSetTexture(0);
    GLI_g_p_stCurrentMultiMaterial++;
    GLI_M_vSetAddress(1, GLI_g_p_stCurrentMultiMaterial->ulTextureProperties);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG2, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG1, D3DTA_CURRENT);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG2, D3DTA_TEXTURE);
    GLI_vUnknownSetTexture(1);
}

void FUN_00482420(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GLI_tdstElementBuffers_ *p_stBuffers = (struct GLI_tdstElementBuffers_ *)((struct GEO_tdstElementIndexedTriangles_ *)p_stGlobals->p_stObj->d_stListOfElements[p_stGlobals->xCurrentElement])->p_xSpecialValue;

    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
    GLI_M_vSetAddress(0, GLI_g_p_stCurrentMultiMaterial->ulTextureProperties);
    if ((GLI_BIG_GLOBALS->p_stObj->ulSpecialDrawFlags & GEO_C_ulDrawAllLights) != 0)
    {
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        GLI_vUnknownSetTexture(0);
    }
    else
    {
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        GLI_vUnknownSetTexture(0);
        GLI_M_vSetTextureBlendState(1, D3DTSS_COLOROP, D3DTOP_MODULATE2X);
        GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
        GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG2, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG1, D3DTA_CURRENT);
        GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG2, D3DTA_TEXTURE);
        if (GLI_g_a_stTextureStages[1].p_stTexture != (IDirect3DTexture8 *)GLI_BIG_GLOBALS->p_stLightMapTexture->p_stSpecParam)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 1, (IDirect3DTexture8 *)GLI_BIG_GLOBALS->p_stLightMapTexture->p_stSpecParam);
            GLI_g_a_stTextureStages[1].p_stTexture = (IDirect3DTexture8 *)GLI_BIG_GLOBALS->p_stLightMapTexture->p_stSpecParam;
        }
        if (GLI_g_a_stTextureStages[1].xTexCoordIndex != (float)p_stBuffers->ulLightMapUVStage)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 1, D3DTSS_TEXCOORDINDEX, p_stBuffers->ulLightMapUVStage);
            GLI_g_a_stTextureStages[1].xTexCoordIndex = (float)p_stBuffers->ulLightMapUVStage;
        }
    }
    GLI_g_stTextureMatrix.m[0][0] = 1.0f;
    GLI_g_stTextureMatrix.m[1][1] = 1.0f;
    GLI_g_stTextureMatrix.m[2][0] = 0.0f;
    GLI_g_stTextureMatrix.m[2][1] = 0.0f;
    GLI_g_stTextureMatrix.m[0][1] = 0.0f;
    GLI_g_stTextureMatrix.m[1][0] = 0.0f;
    if (!GLI_g_bTextureTransformIsOff)
    {
        if (GLI_g_a_stTextureStages[1].xTextureTransformFlags != 0.0f)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
            GLI_g_a_stTextureStages[1].xTextureTransformFlags = 0.0f;
        }
        GLI_g_bTextureTransformIsOff = TRUE;
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_TEXTURE1, &GLI_g_stTextureMatrix);
    GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[1].ulAddressU, 1, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
    GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[1].ulAddressV, 1, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
}

void FUN_00482d60(void)
{
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
    GLI_M_vSetAddress(0, GLI_g_p_stCurrentMultiMaterial->ulTextureProperties);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE2X);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    GLI_vUnknownSetTexture(0);
}

void GLI_vSetMultiTextureStates(unsigned long ulFunction)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    long bAlpha;

    GLI_g_p_stCurrentMultiMaterial = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_BIG_GLOBALS->lLightMapIsDrawn = FALSE;
    if (GLI_g_p_stCurrentMultiMaterial->pst_Texture && GLI_g_p_stCurrentMultiMaterial->pst_Texture->ucIsLoaded)
        bAlpha = 1;
    else
        bAlpha = 0;
    p_stGlobals->xTextureDontAcceptFog = 0;
    if (p_stGlobals->lAMirrorIsDetected)
        p_stGlobals->lAMirrorIsDetected = 3;
    if ((bAlpha && (GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 3 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 1
        || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 0 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 5))
        || (!(p_stGlobals->lCurrentDrawMask & 8) && p_stGlobals->xGlobalAlpha < 0.98f))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(GLI_g_p_stCurrentMultiMaterial->pst_Texture->ulTextureCaps & GLI_C_ulTextureIsTransparent))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    if (p_stGlobals->p_stObj && p_stGlobals->p_stObj->d_dfVertexTransparency && !p_stGlobals->p_stObj->ucTransparencyIsDeformed && p_stGlobals->p_stObj->d_dfVertexTransparency[GLI_g_p_stCurrentMultiMaterial->ulSetMaterialFunction]
        && p_stGlobals->p_stObj->d_xListOfElementsTypes[0] == GEO_C_xElementIndexedTriangles)
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(GLI_g_p_stCurrentMultiMaterial->pst_Texture->ulTextureCaps & GLI_C_ulTextureIsTransparent))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    GLI_vApplyDrawState();
    p_stGlobals->lClippingModeMask &= ~0x8000;
    if (p_stGlobals->xFogIsOn)
    {
        if (p_stGlobals->p_stActiveFog)
        {
            GLI_vSetFog(p_stGlobals->p_stActiveFog);
            p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, TRUE);
        }
    }
    else
    {
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
    }
    if (p_stGlobals->p_stCurrentCamera != NULL && p_stGlobals->p_stCurrentCamera->bCameraIsMirrored)
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                GLI_M_vSetCullMode(D3DCULL_CCW);
            }
            else
            {
                GLI_M_vSetCullMode(D3DCULL_CW);
            }
        }
        else
        {
            GLI_M_vSetCullMode(D3DCULL_NONE);
        }
    }
    else
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                GLI_M_vSetCullMode(D3DCULL_CW);
            }
            else
            {
                GLI_M_vSetCullMode(D3DCULL_CCW);
            }
        }
        else
        {
            GLI_M_vSetCullMode(D3DCULL_NONE);
        }
    }
    switch (ulFunction)
    {
    case 3:
        FUN_00480c60();
        break;
    case 4:
        FUN_00481450();
        break;
    case 5:
        FUN_00481c40();
        break;
    case 6:
        FUN_00482420();
        break;
    case 7:
        FUN_00482d60();
        break;
    default:
        Erm_M_vBreak();
        break;
    }
}

void GLI_vPrepareMultiTextureMaterial(unsigned long ulFunction)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GLI_tdstMaterial_ *hMaterial;
    struct GLI_tdstTexture_ *hTexture;
    unsigned long ulColor;
    float xAlpha;
    float xTmp;

    if (!(p_stGlobals->lDrawModeMask & GLI_C_lIsNotForceDefaultMaterial) || p_stGlobals->hCurrentMaterial == NULL)
        p_stGlobals->hCurrentMaterial = gs_hDefaultMaterial;
    p_stGlobals->lCurrentDrawMask = p_stGlobals->lDrawModeMask & p_stGlobals->hCurrentMaterial->ulMaterialType;
    GLI_xRefreshAnimatedTexture(p_stGlobals->hCurrentMaterial);
    GLI_vSetMultiTextureStates(ulFunction);
    if (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotGrided)
    {
        xAlpha = 1.0f;
        ulColor = 0xFFFFFFFF;
    }
    else if (p_stGlobals->xGlobalAlpha >= 0.98f)
    {
        xAlpha = 0.5f;
        ulColor = 0xFFFFFFFF;
    }
    else
    {
        xTmp = p_stGlobals->xGlobalAlpha + 49152.0f;
        ulColor = GLI_M_ulColor(*(long *)&xTmp, p_stGlobals->hCurrentMaterial->stAmbient.xR * 255.0f, p_stGlobals->hCurrentMaterial->stAmbient.xG * 255.0f, p_stGlobals->hCurrentMaterial->stAmbient.xB * 255.0f);
        xAlpha = p_stGlobals->xGlobalAlpha * 0.5f;
    }
    hMaterial = p_stGlobals->hCurrentMaterial;
    if (hMaterial->a_stMultiMaterial[0].pst_Texture && (hMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & 0x200))
        ulColor = (ulColor & 0xFF000000) | GLI_M_ulColor(0, hMaterial->stAmbient.xR * 255.0f, hMaterial->stAmbient.xG * 255.0f, hMaterial->stAmbient.xB * 255.0f);
    p_stGlobals->ulColorInitForSprite = ulColor;
    p_stGlobals->GLI_stColorsAdd = hMaterial->stAmbient;
    p_stGlobals->GLI_stColorsMul = hMaterial->stDiffuse;
    p_stGlobals->GLI_stColorsAdd.xR += p_stGlobals->GLI_aDEF_stColorsRLIA.xR * p_stGlobals->GLI_stColorsMul.xR;
    p_stGlobals->GLI_stColorsAdd.xG += p_stGlobals->GLI_aDEF_stColorsRLIA.xG * p_stGlobals->GLI_stColorsMul.xG;
    p_stGlobals->GLI_stColorsAdd.xB += p_stGlobals->GLI_aDEF_stColorsRLIA.xB * p_stGlobals->GLI_stColorsMul.xB;
    p_stGlobals->GLI_stColorsAdd.xA += p_stGlobals->GLI_aDEF_stColorsRLIA.xA * p_stGlobals->GLI_stColorsMul.xA;
    if (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotGrided)
    {
        p_stGlobals->GLI_stColorsAdd.xA = 1.0f;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    else if (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotLightAlphaSensitive)
    {
        p_stGlobals->GLI_stColorsAdd.xA = xAlpha;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    hTexture = hMaterial->a_stMultiMaterial[0].pst_Texture;
    if (hTexture != (struct GLI_tdstTexture_ *)1 && hTexture != NULL && (hTexture->ulTextureCaps & 0x20) && (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotLightAlphaSensitive))
    {
        p_stGlobals->GLI_stColorsAdd.xR = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xG = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xB = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xA = xAlpha;
        p_stGlobals->GLI_stColorsMul.xR = 0.0f;
        p_stGlobals->GLI_stColorsMul.xG = 0.0f;
        p_stGlobals->GLI_stColorsMul.xB = 0.0f;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    p_stGlobals->GLI_stColorsAdd.xR += GLI_g_xAddedBrightness;
    p_stGlobals->GLI_stColorsAdd.xG += GLI_g_xAddedBrightness;
    p_stGlobals->GLI_stColorsAdd.xB += GLI_g_xAddedBrightness;
    p_stGlobals->GLI_stColorsMul.xR += GLI_g_xAddedBrightness;
    p_stGlobals->GLI_stColorsMul.xG += GLI_g_xAddedBrightness;
    p_stGlobals->GLI_stColorsMul.xB += GLI_g_xAddedBrightness;
}

long GLI_lSetNextTextureStage(long *p_lStage, struct GLI_tdstElementBuffers_ *p_stBuffers, unsigned long ulFunction)
{
    long bTransparency;
    long bEqual;

    while (GLI_g_p_stCurrentMultiMaterial->c_Flags & 0x40)
    {
        bEqual = GLI_g_p_stCurrentMultiMaterial->c_Operator == 8 && !DAT_005f5e3a;
        if (bEqual)
        {
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZFunc, D3DRS_ZFUNC, D3DCMP_EQUAL);
            DAT_005f5e3a = TRUE;
        }
        GLI_g_p_stCurrentMultiMaterial++;
        if (GLI_g_p_stCurrentMultiMaterial->c_Operator != 255)
        {
            if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 0)
            {
                GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
                GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
            }
            else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 1)
            {
                GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
                GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
            }
            else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 2)
            {
                GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
                GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
            }
            else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 3)
            {
                GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
                GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
            }
        }
        if (GLI_BIG_GLOBALS->xFogIsOn)
        {
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, TRUE);
        }
        switch (GLI_g_p_stCurrentMultiMaterial->c_Operator)
        {
        case 9:
        case 255:
            (*p_lStage)++;
            continue;
        case 2:
            if (GLI_g_p_stCurrentMultiMaterial->c_ColorOperator == 2)
            {
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            }
            else
            {
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            }
            if (GLI_BIG_GLOBALS->p_stObj != NULL && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency != 0 && !GLI_BIG_GLOBALS->p_stObj->ucTransparencyIsDeformed
                && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[GLI_g_p_stCurrentMultiMaterial->ulSetMaterialFunction] != NULL)
                bTransparency = 1;
            else
                bTransparency = 0;
            if (bTransparency)
            {
                if (ulFunction)
                {
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
                }
                else
                {
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
                }
            }
            break;
        case 3:
            if (GLI_g_p_stCurrentMultiMaterial->c_ColorOperator == 2)
            {
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            }
            else
            {
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            }
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, FALSE);
            break;
        case 1:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            break;
        case 11:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            break;
        case 0:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            break;
        case 5:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR);
            break;
        case 8:
            if (GLI_g_p_stCurrentMultiMaterial->c_ColorOperator == 2)
            {
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, TRUE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            }
            else
            {
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, TRUE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            }
            break;
        case 10:
            if (GLI_M_bIsEffectActive(GLI_C_lEffectWaterCircles))
                GLI_vDrawWaterCircles();
            break;
        default:
            break;
        }
        GLI_vSetTextureTransform(0, GLI_g_p_stCurrentMultiMaterial);
        if (GLI_g_a_stTextureStages[0].p_stTexture != (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam);
            GLI_g_a_stTextureStages[0].p_stTexture = (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam;
        }
        return TRUE;
    }
    if (GLI_BIG_GLOBALS->p_vLightMapCoordinates && !GLI_BIG_GLOBALS->lLightMapIsDrawn && GLI_g_p_stCurrentMultiMaterial->pst_Texture && GLI_BIG_GLOBALS->p_stLightMapTexture
        && p_stBuffers->ulLightMapUVStage != -1 && ulFunction != 6)
    {
        if (GLI_g_p_stCurrentMultiMaterial->c_Operator == 8 && !DAT_005f5e3a)
        {
            if (GLI_bIsGrassDrawn())
            {
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZFunc, D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
                DAT_005f5e3a = FALSE;
            }
            else
            {
                GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZFunc, D3DRS_ZFUNC, D3DCMP_EQUAL);
                DAT_005f5e3a = TRUE;
            }
        }
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR);
        if (GLI_g_a_stTextureStages[0].p_stTexture != (IDirect3DTexture8 *)GLI_BIG_GLOBALS->p_stLightMapTexture->p_stSpecParam)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, (IDirect3DTexture8 *)GLI_BIG_GLOBALS->p_stLightMapTexture->p_stSpecParam);
            GLI_g_a_stTextureStages[0].p_stTexture = (IDirect3DTexture8 *)GLI_BIG_GLOBALS->p_stLightMapTexture->p_stSpecParam;
        }
        if (GLI_g_a_stTextureStages[0].xTexCoordIndex != (float)p_stBuffers->ulLightMapUVStage)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_TEXCOORDINDEX, p_stBuffers->ulLightMapUVStage);
            GLI_g_a_stTextureStages[0].xTexCoordIndex = (float)p_stBuffers->ulLightMapUVStage;
        }
        GLI_g_stTextureMatrix.m[0][0] = 1.0f;
        GLI_g_stTextureMatrix.m[1][1] = 1.0f;
        GLI_g_stTextureMatrix.m[2][0] = 0.0f;
        GLI_g_stTextureMatrix.m[2][1] = 0.0f;
        GLI_g_stTextureMatrix.m[0][1] = 0.0f;
        GLI_g_stTextureMatrix.m[1][0] = 0.0f;
        if (!GLI_g_bTextureTransformIsOff)
        {
            if (GLI_g_a_stTextureStages[0].xTextureTransformFlags != 0.0f)
            {
                GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
                GLI_g_a_stTextureStages[0].xTextureTransformFlags = 0.0f;
            }
            GLI_g_bTextureTransformIsOff = TRUE;
        }
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_TEXTURE0, &GLI_g_stTextureMatrix);
        GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
        GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
        GLI_BIG_GLOBALS->lLightMapIsDrawn = TRUE;
        return TRUE;
    }
    if (!GLI_ucGetActorIsDrawn() || GLI_BIG_GLOBALS->lLightMapIsDrawn || ulFunction == 7)
    {
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        if (DAT_005f5e3a)
        {
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZFunc, D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
            DAT_005f5e3a = FALSE;
        }
    }
    return FALSE;
}
