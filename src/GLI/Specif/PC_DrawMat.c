#include <stddef.h>
#include "GLI.h"
#include "GEO.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/GLI_Drivers.h"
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

MTH_tdxReal                    GLI_g_xAddedBrightness;
struct GLI_tdstMatrix_ GLI_g_stTextureMatrix =
{
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f
};

#define GLI_M_ulColor(_A, _R, _G, _B) \
    ((((((((unsigned long)(_A) << 8) | ((unsigned long)(long)(_R) & 0xFF)) << 8) | ((unsigned long)(long)(_G) & 0xFF)) << 8) | ((unsigned long)(long)(_B) & 0xFF)))

#define GLI_C_xOpaqueAlpha 0.98f

ACP_tdxBool GLI_g_bTextureTransformIsOff = FALSE;
static ACP_tdxBool gs_bZFuncIsEqual = FALSE;

void GLI_vSetFog(struct tdstFogParams_ *p_stFog)
{
    MTH_tdxReal xDepthStart, xStart, xEnd, xBlendStart, xBlendEnd;
    struct GEO_tdstColor_ stColor;
    unsigned long ulFogColor;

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
    if (GLI_ucGetActorIsDrawn() && GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator != GLI_C_ucOperatorChromaKey)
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
        ulFogColor = GLI_M_ulColor(0, stColor.xR * 255.0f, stColor.xG * 255.0f, stColor.xB * 255.0f);
    }
    else
        ulFogColor = GLI_M_ulColor(0, p_stFog->stColor.xR * 255.0f, p_stFog->stColor.xG * 255.0f, p_stFog->stColor.xB * 255.0f);
    if (GLI_g_stRenderStates.xFogStart != xStart)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateFogStart, *(unsigned long *)&xStart);
        GLI_g_stRenderStates.xFogStart = xStart;
    }
    if (GLI_g_stRenderStates.xFogEnd != xEnd)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateFogEnd, *(unsigned long *)&xEnd);
        GLI_g_stRenderStates.xFogEnd = xEnd;
    }
    if (GLI_g_stRenderStates.ulFogColor != ulFogColor)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateFogColor, ulFogColor);
        GLI_g_stRenderStates.ulFogColor = ulFogColor;
    }
}

static void GLI_vSetTextureTransform(long _lStage, struct GLI_tdstMultiMaterial_ *p_stMulti)
{
    if (p_stMulti->c_UVSource < GLI_C_ucUVSourceEnvironment)
    {
        if (GLI_g_a_stTextureStages[_lStage].xTexCoordIndex != (float)p_stMulti->c_UVSource)
        {
            GLI_g_p_stDriver->vSetStageState(_lStage, GLI_E_StageTexCoordIndex, p_stMulti->c_UVSource);
            GLI_g_a_stTextureStages[_lStage].xTexCoordIndex = (float)p_stMulti->c_UVSource;
        }
    }
    else if (p_stMulti->c_UVSource == GLI_C_ucUVSourceEnvironment)
    {
        if (GLI_g_a_stTextureStages[_lStage].xTexCoordIndex != (float)GLI_C_ulCameraSpaceNormal)
        {
            GLI_g_p_stDriver->vSetStageState(_lStage, GLI_E_StageTexCoordIndex, GLI_C_ulCameraSpaceNormal);
            GLI_g_a_stTextureStages[_lStage].xTexCoordIndex = (float)GLI_C_ulCameraSpaceNormal;
        }
    }
    if (p_stMulti->c_UVSource == GLI_C_ucUVSourceEnvironment)
    {
        GLI_g_stTextureMatrix.a4_a4_x[0][0] = 0.5f;
        GLI_g_stTextureMatrix.a4_a4_x[1][0] = 0.0f;
        GLI_g_stTextureMatrix.a4_a4_x[0][1] = 0.0f;
        GLI_g_stTextureMatrix.a4_a4_x[1][1] = 0.5f;
        GLI_g_stTextureMatrix.a4_a4_x[2][0] = 0.0f;
        GLI_g_stTextureMatrix.a4_a4_x[2][1] = 0.0f;
        GLI_g_stTextureMatrix.a4_a4_x[3][0] = 0.5f;
        GLI_g_stTextureMatrix.a4_a4_x[3][1] = 0.5f;
    }
    else
    {
        GLI_g_stTextureMatrix.a4_a4_x[0][0] = p_stMulti->a2_fDynamicRot[0] * p_stMulti->fScaleU;
        GLI_g_stTextureMatrix.a4_a4_x[1][0] = p_stMulti->a2_fDynamicRot[1] * p_stMulti->fScaleU;
        GLI_g_stTextureMatrix.a4_a4_x[0][1] = -(MTH_M_xMul(p_stMulti->a2_fDynamicRot[1], p_stMulti->fScaleV));
        GLI_g_stTextureMatrix.a4_a4_x[1][1] = MTH_M_xMul(p_stMulti->a2_fDynamicRot[0], p_stMulti->fScaleV);
        GLI_g_stTextureMatrix.a4_a4_x[2][0] = p_stMulti->a2_fDynamicTrans[0];
        GLI_g_stTextureMatrix.a4_a4_x[2][1] = p_stMulti->a2_fDynamicTrans[1];
    }
    if (GLI_g_a_stTextureStages[_lStage].xTextureTransformFlags != (float)GLI_E_TextureTransformCount2)
    {
        GLI_g_p_stDriver->vSetStageState(_lStage, GLI_E_StageTextureTransformFlags, GLI_E_TextureTransformCount2);
        GLI_g_a_stTextureStages[_lStage].xTextureTransformFlags = (float)GLI_E_TextureTransformCount2;
    }
    GLI_g_p_stDriver->vSetTransform(GLI_E_TransformTexture0 + _lStage, &GLI_g_stTextureMatrix);
}

static void GLI_vSetTexture(unsigned long ulStage, struct GLI_tdstTexture_ *p_stTexture)
{
    struct GLI_tdstDriverTexture_ *p_stDriverTexture = p_stTexture ? p_stTexture->p_stSpecParam : NULL;

    if (GLI_g_a_stTextureStages[ulStage].p_stTexture != p_stDriverTexture)
    {
        GLI_g_p_stDriver->vSetTexture(ulStage, p_stDriverTexture);
        GLI_g_a_stTextureStages[ulStage].p_stTexture = p_stDriverTexture;
    }
}

/* the current layer of the material */
static void GLI_vSetTextureOfLayer(unsigned long ulStage)
{
    GLI_vSetTexture(ulStage, GLI_g_p_stCurrentMultiMaterial->pst_Texture);
    GLI_vSetTextureTransform(ulStage, GLI_g_p_stCurrentMultiMaterial);
}

/* color and alpha of a stage are made of the same two */
static void GLI_vSetTextureStage(unsigned long ulStage, unsigned long eColorOp, unsigned long eAlphaOp, unsigned long ulArg1, unsigned long ulArg2)
{
    GLI_M_vSetTextureBlendState(ulStage, GLI_E_StageColorOp, eColorOp);
    GLI_M_vSetTextureBlendState(ulStage, GLI_E_StageColorArg1, ulArg1);
    GLI_M_vSetTextureBlendState(ulStage, GLI_E_StageColorArg2, ulArg2);
    GLI_M_vSetTextureBlendState(ulStage, GLI_E_StageAlphaOp, eAlphaOp);
    GLI_M_vSetTextureBlendState(ulStage, GLI_E_StageAlphaArg1, ulArg1);
    GLI_M_vSetTextureBlendState(ulStage, GLI_E_StageAlphaArg2, ulArg2);
}

static void GLI_vSetBlending(ACP_tdxBool bAlphaTest, ACP_tdxBool bAlphaBlend, unsigned long eColorOp, unsigned long eAlphaOp, unsigned long eSrcBlend, unsigned long eDestBlend)
{
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, GLI_E_StateAlphaTestEnable, (unsigned long)bAlphaTest);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, GLI_E_StateAlphaBlendEnable, (unsigned long)bAlphaBlend);
    GLI_vSetTextureStage(0, eColorOp, eAlphaOp, GLI_E_ArgTexture, GLI_E_ArgDiffuse);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, GLI_E_StateSrcBlend, eSrcBlend);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, GLI_E_StateDestBlend, eDestBlend);
}

/* bLit: the color of the vertices counts */
static void GLI_vSetOperator(unsigned char ucOperator, ACP_tdxBool bLit)
{
    switch (ucOperator)
    {
    case GLI_C_ucOperatorMultiply:
        GLI_vSetBlending(FALSE, TRUE, GLI_E_OpSelectArg1, GLI_E_OpSelectArg1, GLI_E_BlendDestColor, GLI_E_BlendZero);
        break;
    case GLI_C_ucOperatorAdd:
        GLI_vSetBlending(FALSE, TRUE, GLI_E_OpSelectArg1, GLI_E_OpModulate, GLI_E_BlendSrcAlpha, GLI_E_BlendOne);
        break;
    case GLI_C_ucOperatorOpaque:
        GLI_vSetBlending(FALSE, FALSE, bLit ? GLI_E_OpModulate : GLI_E_OpSelectArg1, bLit ? GLI_E_OpModulate : GLI_E_OpSelectArg1, GLI_E_BlendOne, GLI_E_BlendZero);
        break;
    case GLI_C_ucOperatorTransparent:
        GLI_vSetBlending(FALSE, TRUE, bLit ? GLI_E_OpModulate : GLI_E_OpSelectArg1, GLI_E_OpModulate, GLI_E_BlendSrcAlpha, GLI_E_BlendInvSrcAlpha);
        break;
    case GLI_C_ucOperatorMultiply2X:
        GLI_vSetBlending(FALSE, TRUE, GLI_E_OpSelectArg1, GLI_E_OpSelectArg1, GLI_E_BlendDestColor, GLI_E_BlendSrcColor);
        break;
    case GLI_C_ucOperatorChromaKey:
        GLI_vSetBlending(TRUE, FALSE, bLit ? GLI_E_OpModulate : GLI_E_OpSelectArg1, bLit ? GLI_E_OpModulate : GLI_E_OpSelectArg1, GLI_E_BlendOne, GLI_E_BlendZero);
        break;
    case GLI_C_ucOperatorAddLit:
        GLI_vSetBlending(FALSE, TRUE, GLI_E_OpModulate, GLI_E_OpModulate, GLI_E_BlendSrcAlpha, GLI_E_BlendOne);
        break;
    }
}

static void GLI_vSetFogStates(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;

    if (!p_stGlobals->xFogIsOn)
    {
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, GLI_E_StateFogEnable, FALSE);
    }
    else if (p_stGlobals->p_stActiveFog)
    {
        GLI_vSetFog(p_stGlobals->p_stActiveFog);
        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, GLI_E_StateFogEnable, TRUE);
    }
}

static void GLI_vSetCullModeOfMaterial(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    unsigned long eCullMode = GLI_E_CullNone;
    ACP_tdxBool bClockwise;

    if (p_stGlobals->lCurrentDrawMask & GLI_C_lIsTestingBackface)
    {
        bClockwise = !(p_stGlobals->lDrawModeMask & GLI_C_lIsNotDrawingInMirror) == !(p_stGlobals->lCurrentDrawMask & GLI_C_lNotInvertBackfaces);
        if (p_stGlobals->p_stCurrentCamera != NULL && p_stGlobals->p_stCurrentCamera->bCameraIsMirrored)
            bClockwise = !bClockwise;
        eCullMode = bClockwise ? GLI_E_CullClockwise : GLI_E_CullCounterClockwise;
    }
    GLI_M_vSetCullMode(eCullMode);
}

static ACP_tdxBool GLI_bIsTextured(struct GLI_tdstMaterial_ *p_stMaterial)
{
    return p_stMaterial->a_stMultiMaterial[0].pst_Texture && p_stMaterial->a_stMultiMaterial[0].pst_Texture->ucIsLoaded;
}

/* what is behind the material shows through */
static ACP_tdxBool GLI_bIsMaterialTransparent(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;

    if (GLI_bIsTextured(p_stGlobals->hCurrentMaterial))
    {
        switch (p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].c_Operator)
        {
        case GLI_C_ucOperatorMultiply:
        case GLI_C_ucOperatorAdd:
        case GLI_C_ucOperatorTransparent:
        case GLI_C_ucOperatorMultiply2X:
            return TRUE;
        }
    }
    return !(p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotGrided) && p_stGlobals->xGlobalAlpha < GLI_C_xOpaqueAlpha;
}

/* the points of the object have an alpha of their own for the current layer */
static ACP_tdxBool GLI_bHasVertexTransparency(void)
{
    struct GEO_tdstGeometricObject_ *p_stObj = GLI_BIG_GLOBALS->p_stObj;

    return p_stObj && p_stObj->d_dfVertexTransparency && !p_stObj->ucTransparencyIsDeformed && p_stObj->d_dfVertexTransparency[GLI_g_p_stCurrentMultiMaterial->ulSetMaterialFunction];
}

static void GLI_vSortMaterial(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;

    p_stGlobals->lClippingModeMask |= GLI_C_lIsSorted;
    if (GLI_bIsTextured(p_stGlobals->hCurrentMaterial) && !(p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & GLI_C_ulTextureIsTransparent))
        p_stGlobals->xTextureDontAcceptFog = TRUE;
}

/* FALSE: the element is drawn later, with the sorted ones */
static ACP_tdxBool GLI_bSetCommonStates(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;

    p_stGlobals->xTextureDontAcceptFog = FALSE;
    if (GLI_bIsMaterialTransparent() || (GLI_bHasVertexTransparency() && p_stGlobals->p_stObj->d_xListOfElementsTypes[0] == GEO_C_xElementIndexedTriangles))
    {
        GLI_vSortMaterial();
        return FALSE;
    }
    GLI_vApplyDrawState();
    p_stGlobals->lClippingModeMask &= ~GLI_C_lIsSorted;
    GLI_vSetFogStates();
    GLI_vSetCullModeOfMaterial();
    return TRUE;
}

static void GLI_vSelectMaterial(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;

    if (!(p_stGlobals->lDrawModeMask & GLI_C_lIsNotForceDefaultMaterial) || p_stGlobals->hCurrentMaterial == NULL)
        p_stGlobals->hCurrentMaterial = gs_hDefaultMaterial;
    p_stGlobals->lCurrentDrawMask = p_stGlobals->lDrawModeMask & p_stGlobals->hCurrentMaterial->ulMaterialType;
    GLI_xRefreshAnimatedTexture(p_stGlobals->hCurrentMaterial);
}

static void GLI_vSetMaterialColors(unsigned long ulColor, MTH_tdxReal xAlpha)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    ACP_tdxHandleOfMaterial hMaterial = p_stGlobals->hCurrentMaterial;
    ACP_tdxHandleOfTexture hTexture = hMaterial->a_stMultiMaterial[0].pst_Texture;

    if (hTexture && (hTexture->ulTextureCaps & GLI_C_ulTextureUsesAmbient))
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
    if (hTexture && (hTexture->ulTextureCaps & GLI_C_ulTextureIsAdditive) && (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotLightAlphaSensitive))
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

void GLI_vPrepareHatchedMaterial(void)
{
    GLI_vSelectMaterial();
    if (GLI_bIsMaterialTransparent())
        GLI_vSortMaterial();
}

void GLI_vPrepareMaterial(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    unsigned long ulColor;
    MTH_tdxReal xAlpha;

    GLI_vSelectMaterial();
    GLI_vSetMaterialStates();
    if (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotGrided)
    {
        xAlpha = 1.0f;
        ulColor = 0xFFFFFFFF;
    }
    else if (p_stGlobals->xGlobalAlpha >= GLI_C_xOpaqueAlpha)
    {
        xAlpha = 0.5f;
        ulColor = (p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture != NULL) ? 0xFFFFFFFF : 0xFF000000;
    }
    else
    {
        ulColor = GLI_M_ulColor((long)(p_stGlobals->xGlobalAlpha * 255.0f), p_stGlobals->hCurrentMaterial->stAmbient.xR * 255.0f, p_stGlobals->hCurrentMaterial->stAmbient.xG * 255.0f, p_stGlobals->hCurrentMaterial->stAmbient.xB * 255.0f);
        xAlpha = p_stGlobals->xGlobalAlpha * 0.5f;
    }
    GLI_vSetMaterialColors(ulColor, xAlpha);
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

long GLI_DRV_bBeginScene(void)
{
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, GLI_E_StateZWriteEnable, TRUE);
    return TRUE;
}

void GLI_vSetMaterialStates(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;

    switch (g_p_stCurrentMatrix->eType)
    {
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulNormalizeNormals, GLI_E_StateNormalizeNormals, TRUE);
        break;
    default:
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulNormalizeNormals, GLI_E_StateNormalizeNormals, FALSE);
        break;
    }
    GLI_g_p_stCurrentMultiMaterial = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    p_stGlobals->lLightMapIsDrawn = FALSE;
    GLI_vSetTextureStage(1, GLI_E_OpDisable, GLI_E_OpDisable, GLI_E_ArgTexture, GLI_E_ArgDiffuse);
    if (!GLI_bSetCommonStates())
        return;
    if (GLI_bIsTextured(p_stGlobals->hCurrentMaterial))
    {
        switch (GLI_g_p_stCurrentMultiMaterial->c_Operator)
        {
        case GLI_C_ucOperatorAddLit:
            GLI_vSetOperator(GLI_C_ucOperatorAdd, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, GLI_E_StateFogEnable, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, GLI_E_StateZWriteEnable, FALSE);
            break;
        case GLI_C_ucOperatorNotDrawn:
        case GLI_C_ucOperatorNone:
            break;
        default:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, GLI_E_StateZWriteEnable, TRUE);
            GLI_vSetOperator(GLI_g_p_stCurrentMultiMaterial->c_Operator, GLI_g_p_stCurrentMultiMaterial->c_ColorOperator == GLI_C_ucColorOperatorLit);
            if (GLI_g_p_stCurrentMultiMaterial->c_Operator == GLI_C_ucOperatorChromaKey)
            {
                GLI_M_vSetCullMode(GLI_E_CullNone);
            }
            break;
        }
        if (GLI_bHasVertexTransparency())
        {
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, GLI_E_StateZWriteEnable, FALSE);
            GLI_vSetOperator(GLI_C_ucOperatorTransparent, TRUE);
        }
        GLI_M_vSetAddress(0, GLI_g_p_stCurrentMultiMaterial->ulTextureProperties);
        GLI_vSetTextureOfLayer(0);
    }
    else
    {
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, GLI_E_StateZWriteEnable, TRUE);
        GLI_vSetBlending(FALSE, FALSE, GLI_E_OpSelectArg2, GLI_E_OpSelectArg2, GLI_E_BlendOne, GLI_E_BlendZero);
        GLI_vSetTexture(0, NULL);
    }
}

void GLI_vSetZWriteOfMaterial(void)
{
    unsigned long bZWrite = (GLI_BIG_GLOBALS->lCurrentDrawMask & GLI_C_lIsWriteZBuffer) ? FALSE : TRUE;

    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, GLI_E_StateZWriteEnable, bZWrite);
}

void GLI_vSetMaterialStatesOfSortedElement(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    ACP_tdxBool bLit;

    GLI_g_p_stCurrentMultiMaterial = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_vSetTextureStage(1, GLI_E_OpDisable, GLI_E_OpDisable, GLI_E_ArgTexture, GLI_E_ArgDiffuse);
    p_stGlobals->lLightMapIsDrawn = FALSE;
    GLI_vApplyDrawState();
    GLI_M_vSetCullMode(GLI_E_CullNone);
    if (GLI_g_p_stCurrentMultiMaterial->c_Operator == GLI_C_ucOperatorNone)
        return;
    if (!GLI_bIsTextured(p_stGlobals->hCurrentMaterial))
    {
        GLI_vSetFogStates();
        GLI_vSetBlending(FALSE, TRUE, GLI_E_OpSelectArg2, GLI_E_OpSelectArg2, GLI_E_BlendSrcAlpha, GLI_E_BlendInvSrcAlpha);
        return;
    }
    bLit = GLI_g_p_stCurrentMultiMaterial->c_ColorOperator == GLI_C_ucColorOperatorLit;
    switch (GLI_g_p_stCurrentMultiMaterial->c_Operator)
    {
    case GLI_C_ucOperatorTransparent:
        GLI_vSetFogStates();
        GLI_vSetOperator(GLI_C_ucOperatorTransparent, bLit);
        break;
    case GLI_C_ucOperatorChromaKey:
    case GLI_C_ucOperatorMultiply:
    case GLI_C_ucOperatorMultiply2X:
        GLI_vSetOperator(GLI_g_p_stCurrentMultiMaterial->c_Operator, bLit);
        break;
    case GLI_C_ucOperatorAdd:
    case GLI_C_ucOperatorAddLit:
        GLI_vSetOperator(GLI_g_p_stCurrentMultiMaterial->c_Operator, bLit);
        if (p_stGlobals->p_stActiveFog)
        {
            GLI_vSetFog(p_stGlobals->p_stActiveFog);
            p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
        }
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, GLI_E_StateFogEnable, FALSE);
        break;
    default:
        GLI_vSetFogStates();
        GLI_vSetOperator(GLI_C_ucOperatorTransparent, TRUE);
        break;
    }
    GLI_M_vSetAddress(0, GLI_g_p_stCurrentMultiMaterial->ulTextureProperties);
    GLI_vSetTextureOfLayer(0);
    if ((GLI_g_p_stCurrentMultiMaterial->c_Operator == GLI_C_ucOperatorMultiply || GLI_g_p_stCurrentMultiMaterial->c_Operator == GLI_C_ucOperatorMultiply2X) && GLI_bHasVertexTransparency())
        GLI_vSetOperator(GLI_C_ucOperatorTransparent, TRUE);
}

void GLI_vSetMaterialStatesOfWorldSprites(void)
{
    GLI_g_p_stCurrentMultiMaterial = GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial;
    GLI_M_vSetCullMode(GLI_E_CullNone);
    if (GLI_g_p_stCurrentMultiMaterial->pst_Texture)
    {
        GLI_M_vSetAddress(0, GLI_g_p_stCurrentMultiMaterial->ulTextureProperties);
        GLI_vSetFogStates();
        GLI_vApplyDrawState();
        GLI_vSetOperator(GLI_g_p_stCurrentMultiMaterial->c_Operator, TRUE);
        switch (GLI_g_p_stCurrentMultiMaterial->c_Operator)
        {
        case GLI_C_ucOperatorOpaque:
        case GLI_C_ucOperatorChromaKey:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, GLI_E_StateZWriteEnable, TRUE);
            break;
        case GLI_C_ucOperatorTransparent:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, GLI_E_StateZWriteEnable, FALSE);
            break;
        case GLI_C_ucOperatorAdd:
        case GLI_C_ucOperatorAddLit:
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, GLI_E_StateZWriteEnable, FALSE);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, GLI_E_StateFogEnable, FALSE);
            break;
        }
        GLI_vSetTextureTransform(0, GLI_g_p_stCurrentMultiMaterial);
        GLI_vSetTexture(0, GLI_g_p_stCurrentMultiMaterial->pst_Texture);
    }
    else
    {
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, GLI_E_StateZWriteEnable, TRUE);
        GLI_vSetBlending(FALSE, TRUE, GLI_E_OpSelectArg2, GLI_E_OpSelectArg2, GLI_E_BlendSrcAlpha, GLI_E_BlendInvSrcAlpha);
        GLI_vSetTexture(0, NULL);
    }
}

static ACP_tdxBool GLI_bIsLightMapPossible(struct GLI_tdstMaterial_ *p_stMaterial)
{
    return p_stMaterial->a_stMultiMaterial[0].c_Operator != GLI_C_ucOperatorTransparent && p_stMaterial->a_stMultiMaterial[0].c_Operator != GLI_C_ucOperatorChromaKey
        && p_stMaterial->a_stMultiMaterial[0].pst_Texture && !(p_stMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & GLI_C_ulTextureIsChromaKeyed);
}

void GLI_vSelectMultiTextureFunctionWithRLI(struct GEO_tdstElementIndexedTriangles_ *p_stElement, float **d_dfVertexTransparency)
{
    struct GLI_tdstMaterial_ *p_stMaterial = p_stElement->hVisualMaterial;

    if (p_stMaterial->ulNbTextureStages < 2 && (d_dfVertexTransparency == NULL || d_dfVertexTransparency[p_stMaterial->a_stMultiMaterial[0].ulSetMaterialFunction] == NULL)
        && GLI_bIsLightMapPossible(p_stMaterial))
        p_stElement->ulMultiTextureFunction = GLI_C_ulMultiTextureLightMap;
    else
        p_stElement->ulMultiTextureFunction = GLI_C_ulMultiTextureNone;
}

void GLI_vSelectMultiTextureFunctionWithoutRLI(struct GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    if (p_stElement->hVisualMaterial->ulNbTextureStages < 2)
        p_stElement->ulMultiTextureFunction = GLI_bIsLightMapPossible(p_stElement->hVisualMaterial) ? GLI_C_ulMultiTextureLit : GLI_C_ulMultiTextureNone;
}

static void GLI_vSetOpaqueStates(void)
{
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaTestEnable, GLI_E_StateAlphaTestEnable, FALSE);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, GLI_E_StateAlphaBlendEnable, FALSE);
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, GLI_E_StateZWriteEnable, TRUE);
    GLI_M_vSetAddress(0, GLI_g_p_stCurrentMultiMaterial->ulTextureProperties);
}

static void GLI_vSetTwoLayers(unsigned long eColorOp1, unsigned long eAlphaOp1, unsigned long eColorOp2, unsigned long eAlphaOp2, unsigned long ulArg1, unsigned long ulArg2)
{
    GLI_vSetOpaqueStates();
    GLI_vSetTextureStage(0, eColorOp1, eAlphaOp1, GLI_E_ArgTexture, GLI_E_ArgDiffuse);
    GLI_vSetTextureOfLayer(0);
    GLI_g_p_stCurrentMultiMaterial++;
    GLI_M_vSetAddress(1, GLI_g_p_stCurrentMultiMaterial->ulTextureProperties);
    GLI_vSetTextureStage(1, eColorOp2, eAlphaOp2, ulArg1, ulArg2);
    GLI_vSetTextureOfLayer(1);
}

static void GLI_vSetLightMapTexture(unsigned long ulStage, struct GLI_tdstElementBuffers_ *p_stBuffers)
{
    GLI_vSetTexture(ulStage, GLI_BIG_GLOBALS->p_stLightMapTexture);
    if (GLI_g_a_stTextureStages[ulStage].xTexCoordIndex != (float)p_stBuffers->ulLightMapUVStage)
    {
        GLI_g_p_stDriver->vSetStageState(ulStage, GLI_E_StageTexCoordIndex, p_stBuffers->ulLightMapUVStage);
        GLI_g_a_stTextureStages[ulStage].xTexCoordIndex = (float)p_stBuffers->ulLightMapUVStage;
    }
}

static void GLI_vSetLightMapMapping(unsigned long ulStage)
{
    GLI_g_stTextureMatrix.a4_a4_x[0][0] = 1.0f;
    GLI_g_stTextureMatrix.a4_a4_x[1][1] = 1.0f;
    GLI_g_stTextureMatrix.a4_a4_x[2][0] = 0.0f;
    GLI_g_stTextureMatrix.a4_a4_x[2][1] = 0.0f;
    GLI_g_stTextureMatrix.a4_a4_x[0][1] = 0.0f;
    GLI_g_stTextureMatrix.a4_a4_x[1][0] = 0.0f;
    if (!GLI_g_bTextureTransformIsOff)
    {
        if (GLI_g_a_stTextureStages[ulStage].xTextureTransformFlags != (float)GLI_E_TextureTransformDisable)
        {
            GLI_g_p_stDriver->vSetStageState(ulStage, GLI_E_StageTextureTransformFlags, GLI_E_TextureTransformDisable);
            GLI_g_a_stTextureStages[ulStage].xTextureTransformFlags = (float)GLI_E_TextureTransformDisable;
        }
        GLI_g_bTextureTransformIsOff = TRUE;
    }
    GLI_g_p_stDriver->vSetTransform(GLI_E_TransformTexture0 + ulStage, &GLI_g_stTextureMatrix);
    GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[ulStage].ulAddressU, ulStage, GLI_E_StageAddressU, GLI_E_AddressClamp);
    GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[ulStage].ulAddressV, ulStage, GLI_E_StageAddressV, GLI_E_AddressClamp);
}

static void GLI_vSetLightMapLayers(void)
{
    struct GEO_tdstGeometricObject_ *p_stObj = GLI_BIG_GLOBALS->p_stObj;

    GLI_vSetOpaqueStates();
    if (p_stObj->ulSpecialDrawFlags & GEO_C_ulDrawAllLights)
    {
        GLI_vSetTextureStage(0, GLI_E_OpModulate, GLI_E_OpSelectArg1, GLI_E_ArgTexture, GLI_E_ArgDiffuse);
        GLI_vSetTextureOfLayer(0);
    }
    else
    {
        GLI_vSetTextureStage(0, GLI_E_OpModulate, GLI_E_OpModulate, GLI_E_ArgTexture, GLI_E_ArgDiffuse);
        GLI_vSetTextureOfLayer(0);
        GLI_vSetTextureStage(1, GLI_E_OpModulate2X, GLI_E_OpSelectArg1, GLI_E_ArgCurrent, GLI_E_ArgTexture);
        GLI_vSetLightMapTexture(1, (struct GLI_tdstElementBuffers_ *)((struct GEO_tdstElementIndexedTriangles_ *)p_stObj->d_stListOfElements[GLI_BIG_GLOBALS->xCurrentElement])->p_xSpecialValue);
    }
    GLI_vSetLightMapMapping(1);
}

static void GLI_vSetMultiTextureStates(unsigned long ulFunction)
{
    GLI_g_p_stCurrentMultiMaterial = GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial;
    GLI_BIG_GLOBALS->lLightMapIsDrawn = FALSE;
    if (!GLI_bSetCommonStates())
        return;
    switch (ulFunction)
    {
    case GLI_C_ulMultiTextureBlend:
        GLI_vSetTwoLayers(GLI_E_OpSelectArg1, GLI_E_OpModulate, GLI_E_OpBlendCurrentAlpha, GLI_E_OpBlendCurrentAlpha, GLI_E_ArgTexture, GLI_E_ArgCurrent);
        break;
    case GLI_C_ulMultiTextureAdd:
        GLI_vSetTwoLayers(GLI_E_OpModulate, GLI_E_OpModulate, GLI_E_OpAdd, GLI_E_OpModulate, GLI_E_ArgCurrent, GLI_E_ArgTexture);
        break;
    case GLI_C_ulMultiTextureMultiply:
        GLI_vSetTwoLayers(GLI_E_OpSelectArg1, GLI_E_OpSelectArg1, GLI_E_OpModulate, GLI_E_OpModulate, GLI_E_ArgCurrent, GLI_E_ArgTexture);
        break;
    case GLI_C_ulMultiTextureLightMap:
        GLI_vSetLightMapLayers();
        break;
    case GLI_C_ulMultiTextureLit:
        GLI_vSetOpaqueStates();
        GLI_vSetTextureStage(0, GLI_E_OpModulate2X, GLI_E_OpSelectArg1, GLI_E_ArgTexture, GLI_E_ArgDiffuse);
        GLI_vSetTextureOfLayer(0);
        break;
    default:
        Erm_M_vBreak();
        break;
    }
}

void GLI_vPrepareMultiTextureMaterial(unsigned long ulFunction)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    unsigned long ulColor;
    MTH_tdxReal xAlpha;
    MTH_tdxReal xTmp;

    GLI_vSelectMaterial();
    GLI_vSetMultiTextureStates(ulFunction);
    if (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotGrided)
    {
        xAlpha = 1.0f;
        ulColor = 0xFFFFFFFF;
    }
    else if (p_stGlobals->xGlobalAlpha >= GLI_C_xOpaqueAlpha)
    {
        xAlpha = 0.5f;
        ulColor = 0xFFFFFFFF;
    }
    else
    {
        /* the last byte of the float is then the alpha * 256 */
        xTmp = p_stGlobals->xGlobalAlpha + 49152.0f;
        ulColor = GLI_M_ulColor(*(long *)&xTmp, p_stGlobals->hCurrentMaterial->stAmbient.xR * 255.0f, p_stGlobals->hCurrentMaterial->stAmbient.xG * 255.0f, p_stGlobals->hCurrentMaterial->stAmbient.xB * 255.0f);
        xAlpha = p_stGlobals->xGlobalAlpha * 0.5f;
    }
    GLI_vSetMaterialColors(ulColor, xAlpha);
}

/* the depth is that of a first layer with holes: the others are drawn where it is, not in the holes */
static void GLI_vSetZFuncOfLayer(ACP_tdxBool bEqual)
{
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZFunc, GLI_E_StateZFunc, (unsigned long)(bEqual ? GLI_E_CompareEqual : GLI_E_CompareLessEqual));
    gs_bZFuncIsEqual = bEqual;
}

long GLI_lSetNextTextureStage(long *p_lStage, struct GLI_tdstElementBuffers_ *p_stBuffers, unsigned long ulFunction)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    ACP_tdxBool bLit;

    while (GLI_g_p_stCurrentMultiMaterial->c_Flags & GLI_C_ucLayerIsFollowed)
    {
        if (GLI_g_p_stCurrentMultiMaterial->c_Operator == GLI_C_ucOperatorChromaKey && !gs_bZFuncIsEqual)
            GLI_vSetZFuncOfLayer(TRUE);
        GLI_g_p_stCurrentMultiMaterial++;
        if (GLI_g_p_stCurrentMultiMaterial->c_Operator != GLI_C_ucOperatorNone)
        {
            GLI_M_vSetAddress(0, GLI_g_p_stCurrentMultiMaterial->ulTextureProperties);
        }
        if (p_stGlobals->xFogIsOn)
        {
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, GLI_E_StateFogEnable, TRUE);
        }
        bLit = GLI_g_p_stCurrentMultiMaterial->c_ColorOperator == GLI_C_ucColorOperatorLit;
        switch (GLI_g_p_stCurrentMultiMaterial->c_Operator)
        {
        case GLI_C_ucOperatorNotDrawn:
        case GLI_C_ucOperatorNone:
            (*p_lStage)++;
            continue;
        case GLI_C_ucOperatorOpaque:
            GLI_vSetOperator(GLI_C_ucOperatorOpaque, bLit);
            if (GLI_bHasVertexTransparency())
                GLI_vSetOperator(GLI_C_ucOperatorTransparent, ulFunction == GLI_C_ulMultiTextureNone);
            break;
        case GLI_C_ucOperatorTransparent:
            GLI_vSetOperator(GLI_C_ucOperatorTransparent, bLit);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, GLI_E_StateZWriteEnable, FALSE);
            break;
        case GLI_C_ucOperatorAdd:
        case GLI_C_ucOperatorAddLit:
            GLI_vSetOperator(GLI_g_p_stCurrentMultiMaterial->c_Operator, bLit);
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, GLI_E_StateFogEnable, FALSE);
            break;
        case GLI_C_ucOperatorMultiply:
        case GLI_C_ucOperatorMultiply2X:
        case GLI_C_ucOperatorChromaKey:
            GLI_vSetOperator(GLI_g_p_stCurrentMultiMaterial->c_Operator, bLit);
            break;
        case GLI_C_ucOperatorWaterCircles:
            if (GLI_M_bIsEffectActive(GLI_C_lEffectWaterCircles))
                GLI_vDrawWaterCircles();
            break;
        }
        GLI_vSetTextureTransform(0, GLI_g_p_stCurrentMultiMaterial);
        GLI_vSetTexture(0, GLI_g_p_stCurrentMultiMaterial->pst_Texture);
        return TRUE;
    }
    if (p_stGlobals->p_vLightMapCoordinates && !p_stGlobals->lLightMapIsDrawn && GLI_g_p_stCurrentMultiMaterial->pst_Texture && p_stGlobals->p_stLightMapTexture
        && p_stBuffers->ulLightMapUVStage != -1 && ulFunction != GLI_C_ulMultiTextureLightMap)
    {
        if (GLI_g_p_stCurrentMultiMaterial->c_Operator == GLI_C_ucOperatorChromaKey && !gs_bZFuncIsEqual)
            GLI_vSetZFuncOfLayer(!GLI_bIsGrassDrawn());
        GLI_vSetBlending(FALSE, TRUE, GLI_E_OpModulate, GLI_E_OpModulate, GLI_E_BlendDestColor, GLI_E_BlendSrcColor);
        GLI_vSetLightMapTexture(0, p_stBuffers);
        GLI_vSetLightMapMapping(0);
        p_stGlobals->lLightMapIsDrawn = TRUE;
        return TRUE;
    }
    if (!GLI_ucGetActorIsDrawn() || p_stGlobals->lLightMapIsDrawn || ulFunction == GLI_C_ulMultiTextureLit)
    {
        GLI_vSetTextureStage(0, GLI_E_OpModulate, GLI_E_OpModulate, GLI_E_ArgTexture, GLI_E_ArgDiffuse);
        if (gs_bZFuncIsEqual)
            GLI_vSetZFuncOfLayer(FALSE);
    }
    return FALSE;
}
