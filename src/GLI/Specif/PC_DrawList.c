#include "GLI.h"
#include "HMU.h"
#include "GAM.h"
#include "SPO.h"
#include "GLD.h"
#include <string.h>
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Specif/PC_DrawBuf.h"
#include <stdlib.h>
#include "AI.h"
#include "Erm/Specif/ErmBreak.h"

#include "MTH.h"
#include "GLI/Specif/PC_DeviceCaps.h"
#include "GEO.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/PC_DrawMat.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_HatchLines.h"
#include "GLI/Specif/PC_Quads.h"
#include "GLI/Specif/PC_ShadowVol.h"
#include "GLI/Specif/PC_Stencil.h"
#include "GLI/Specif/PC_WaterEffect.h"
#include "ago/AGO.h"
#include "GLI/Specif/PC_HeatFx.h"
#include "GLI/Specif/PC_FireFx.h"
#include "GLI/Specif/PC_GrassFx.h"
#include "GLI/Specif/PC_WaterFx.h"

#define GLI_M_vDrawElement(_p_stBuffers, _lStage, _eType, _lFirstIndex, _lNbPrimitives) \
    if ((_p_stBuffers)->a5_p_stColorBuffer[_lStage]) \
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, GLI_g_ulVertexShader); \
    else \
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, (_p_stBuffers)->ulFVF); \
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, (_p_stBuffers)->p_stVertexBuffer, (_p_stBuffers)->ulVertexSize); \
    if ((_p_stBuffers)->a5_p_stColorBuffer[_lStage]) \
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 1, (_p_stBuffers)->a5_p_stColorBuffer[_lStage], 4); \
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, (_p_stBuffers)->p_stIndexBuffer, (_p_stBuffers)->ulFirstVertex); \
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, (_eType), 0, (_p_stBuffers)->ulNbPoints, (_lFirstIndex), (_lNbPrimitives))
#define GLI_M_vLockElement(_p_stBuffers, _p_ulVertex, _ucSize) \
{ \
    unsigned long ulFVF = (_p_stBuffers)->ulFVF; \
    if (FAILED((_p_stBuffers)->p_stVertexBuffer->lpVtbl->Lock((_p_stBuffers)->p_stVertexBuffer, 0, 0, (BYTE **)&(_p_ulVertex), 0))) \
        return; \
    if ((ulFVF & D3DFVF_TEXCOUNT_MASK) == 0x100) \
        (_ucSize) = 9; \
    else if ((ulFVF & D3DFVF_TEXCOUNT_MASK) == 0x200) \
        (_ucSize) = 11; \
    else if ((ulFVF & D3DFVF_TEXCOUNT_MASK) == 0x300) \
        (_ucSize) = 13; \
    else if ((ulFVF & D3DFVF_TEXCOUNT_MASK) == 0x400) \
        (_ucSize) = 15; \
    if (!(ulFVF & D3DFVF_NORMAL)) \
        (_ucSize) -= 3; \
}


unsigned char            GLI_g_ucActorIsDrawn;
IDirect3DVertexBuffer8  *GLI_g_p_stShadowVolumePoints;
IDirect3DIndexBuffer8   *GLI_g_p_stShadowVolumeFaces;


long GLI_lSetProjectionMatrix(struct GLI_tdstCamera_ *p_stCam);
void GLI_vSendIndexedTriangles(ACP_tdxIndex xElement);
void GLI_vAddElementToDrawList(void *p_vElement, long lType, struct GLI_tdstDrawList_ *p_stList, long lActorIsDrawn);
void GLI_vAddElementToSortedDrawList(void *p_vElement, long lType, long lActorIsDrawn);
void GLI_vAddMatrixToDrawList(D3DMATRIX *p_stMatrix);
void GLI_vKeepDrawState(void);
void GLI_vResetDrawStates(void);

D3DMATRIX GLI_g_stIdentityMatrix =
{
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f
};
struct MTH3D_tdstVector_ GLI_g_a50_stSavedLightDirections[50];
long GLI_g_a50_lSavedLightIsPainting[50];
long GLI_g_a50_lSavedLightTypes[50];
struct GEO_tdstColor_ GLI_g_a50_stSavedLightColors[50];
struct MAT_tdstTransformation_ GLI_g_stInvertedCameraMatrix;
struct GLI_tdstMultiMaterial_ *GLI_g_p_stCurrentMultiMaterial;
struct ISI_tdstColor_ *GLI_g_p_stCurrentRLI;
struct IPO_tdstInstanciatedPhysicalObject_ *GLI_g_hCurrentIPO;

void GLI_vDrawAurasOfCheapCharacters(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    struct _tdstCheapCharacterList *p_stList;
    struct _tdstCheapCharacter     *p_stCharacter;
    unsigned long                   i, j;
    float                           fSizeX, fSizeY, fMin;

    if (SCT_g_DrawingMirrored)
        return;
    for (i = 0; i < g_lNbListOfCheapCharacterList; i++)
    {
        p_stList = &g_aListOfCheapCharacterList[i];
        if (p_stList->hAuraVisualMaterial && p_stList->bAurasNeedToBeDrawn)
        {
            p_stList->bAurasNeedToBeDrawn = 0;
            for (j = 0; j < p_stList->NumberOfCheapCharacter; j++)
            {
                p_stCharacter = &p_stList->List[j];
                if (p_stCharacter->cActivity)
                {
                    fMin = -p_stList->fAuraSizeBlinkRange;
                    fSizeX = p_stList->p_fAuraSizes[0] + (fMin + rand() * (p_stList->fAuraSizeBlinkRange - fMin) * (1.0f / RAND_MAX));
                    fMin = -p_stList->fAuraSizeBlinkRange;
                    fSizeY = p_stList->p_fAuraSizes[1] + (fMin + rand() * (p_stList->fAuraSizeBlinkRange - fMin) * (1.0f / RAND_MAX));
                    fMin = -p_stList->fAuraTransparencyBlinkRange;
                    GLI_vSetGlobalAlpha((p_stList->fAuraTransparencyMidLevel + (fMin + rand() * (p_stList->fAuraTransparencyBlinkRange - fMin) * (1.0f / RAND_MAX))) * 255.0f);
                    GLI_vDrawWorldSpriteOpt(&p_stCharacter->stPosition, p_stList->hAuraVisualMaterial, fSizeX, fSizeY, p_stVpt, 1);
                }
            }
        }
    }
}

void GLI_vSetActorIsDrawn(unsigned char ucActor)
{
    GLI_g_ucActorIsDrawn = ucActor;
}

unsigned char GLI_ucGetActorIsDrawn(void)
{
    return GLI_g_ucActorIsDrawn;
}

long GLI_lSetViewMatrix(struct GLI_tdstCamera_ *p_stCam)
{
    D3DMATRIX stView;
    struct MAT_tdstTransformation_ *p_stMatrix = &p_stCam->stMatrix;

    GLI_vEndWorldSprites();
    stView.m[0][0] = -p_stMatrix->stTransformMatrix.stCol_0.xX;
    stView.m[1][0] = -p_stMatrix->stTransformMatrix.stCol_1.xX;
    stView.m[2][0] = -p_stMatrix->stTransformMatrix.stCol_2.xX;
    stView.m[0][1] = p_stMatrix->stTransformMatrix.stCol_0.xY;
    stView.m[1][1] = p_stMatrix->stTransformMatrix.stCol_1.xY;
    stView.m[2][1] = p_stMatrix->stTransformMatrix.stCol_2.xY;
    stView.m[0][2] = p_stMatrix->stTransformMatrix.stCol_0.xZ;
    stView.m[1][2] = p_stMatrix->stTransformMatrix.stCol_1.xZ;
    stView.m[2][2] = p_stMatrix->stTransformMatrix.stCol_2.xZ;
    if (!p_stCam->bCameraIsMirrored)
    {
        stView.m[3][0] = -p_stMatrix->stTransformMatrix.stCol_3.xX;
        GLI_M_vSetCullMode(D3DCULL_CW);
    }
    else
    {
        stView.m[3][0] = p_stMatrix->stTransformMatrix.stCol_3.xX;
        stView.m[0][0] = p_stMatrix->stTransformMatrix.stCol_0.xX;
        stView.m[1][0] = p_stMatrix->stTransformMatrix.stCol_1.xX;
        stView.m[2][0] = p_stMatrix->stTransformMatrix.stCol_2.xX;
        GLI_M_vSetCullMode(D3DCULL_CCW);
    }
    stView.m[3][1] = p_stMatrix->stTransformMatrix.stCol_3.xY;
    stView.m[3][2] = p_stMatrix->stTransformMatrix.stCol_3.xZ;
    stView.m[0][3] = stView.m[1][3] = stView.m[2][3] = 0.0f;
    stView.m[3][3] = 1.0f;
    MAT_fn_vInvert(&GLI_g_stInvertedCameraMatrix, p_stMatrix);
    if (SUCCEEDED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_VIEW, &stView)))
        return GLI_lSetProjectionMatrix(p_stCam);
    return FALSE;
}

long GLI_lSetProjectionMatrix(struct GLI_tdstCamera_ *p_stCam)
{
    D3DMATRIX stProjection;
    float xOffset;

    memset(&stProjection, 0, sizeof(stProjection));
    stProjection.m[0][0] = p_stCam->xXProjectionRatio;
    stProjection.m[1][1] = p_stCam->xYProjectionRatio;
    stProjection.m[2][2] = MTH_M_xDiv(p_stCam->xFar, MTH_M_xSub(p_stCam->xFar, p_stCam->xNear));
    stProjection.m[2][3] = 1.0f;
    xOffset = p_stCam->xNear;
    xOffset *= stProjection.m[2][2];
    xOffset = MTH_M_xNegOpt(xOffset);
    stProjection.m[3][2] = xOffset;
    return SUCCEEDED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_PROJECTION, &stProjection));
}

void GLI_xSetRLIForNextObjectToDraw(struct ISI_tdstColor_ *p_ListOfRLI, struct GEO_tdstGeometricObject_ *p_stObj)
{
    GLI_g_p_stCurrentRLI = p_ListOfRLI;
}

void GLI_vSetLightMapForNextObjectToDraw(void *p_vCoordinates)
{
    GLI_BIG_GLOBALS->p_vLightMapCoordinates = p_vCoordinates;
}

void GLI_vSendElementToViewport(ACP_tdxIndex xElement, void *p_vNotUsed, struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    GLI_g_p_stCurrentViewport = p_stVpt;
    GLI_vSendIndexedTriangles(xElement);
}

static __inline unsigned char GLI_fn_bIsScaledMatrix(struct MAT_tdstTransformation_ *p_stMatrix)
{
    return p_stMatrix->eType == MAT_eTransform_Scale || p_stMatrix->eType == MAT_eTransform_Zoom || p_stMatrix->eType == MAT_eTransform_RotationScale || p_stMatrix->eType == MAT_eTransform_RotationZoom || p_stMatrix->eType == MAT_eTransform_ComplexRotationScale;
}

void GLI_vSendIndexedTriangles(ACP_tdxIndex xElement)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GEO_tdstElementIndexedTriangles_ *p_stElement;

    GEO_vGetVisualMaterialOfIndexedTriangles(p_stGlobals->p_stObj, xElement, &p_stGlobals->hCurrentMaterial);
    if (p_stGlobals->hCurrentMaterial->uwFlags & GLI_C_uwMaterialOnlyShadow)
        return;
    p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)p_stGlobals->p_stObj->d_stListOfElements[xElement];
    if ((~p_stGlobals->lDrawModeMask & GLI_C_lIsNotVisibleInSymetricWorld) && !p_stElement->bVisibleInPortal)
        return;
    if (g_cDrawAModifier)
    {
        GLI_ucAddShadowVolume(p_stElement, 0);
        return;
    }
    GLI_g_p_stCurrentMultiMaterial = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    if (GLI_lIsHatchedMaterial(GLI_BIG_GLOBALS->hCurrentMaterial))
    {
        GLI_vPrepareHatchedMaterial();
        if (p_stGlobals->lClippingModeMask & GLI_C_lIsSorted)
            GLI_vAddElementToSortedDrawList(p_stElement, GEO_C_xElementIndexedTriangles, 0);
        else
            GLI_vDrawHatchedTriangles(p_stGlobals->p_stObj->d_stListOfElements[xElement]);
        return;
    }
    p_stGlobals->xCurrentElement = xElement;
    if (((struct GEO_tdstElementIndexedTriangles_ *)p_stGlobals->p_stObj->d_stListOfElements[xElement])->ulMultiTextureFunction)
        GLI_vPrepareMultiTextureMaterial(((struct GEO_tdstElementIndexedTriangles_ *)p_stGlobals->p_stObj->d_stListOfElements[xElement])->ulMultiTextureFunction);
    else
        GLI_vPrepareMaterial();
    if (GLI_ucGetActorIsDrawn())
    {
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE2X);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    }
    if (p_stGlobals->p_stObj->ulSpecialDrawFlags & GEO_C_ulDrawReflection)
    {
        if (GLI_g_lDeviceIsFullScreen && GLI_g_lDeviceBPP == 32 && GLI_M_bIsEffectActive(GLI_C_lEffectLightReflection))
            GLI_vAddElementToDrawList(p_stElement, GEO_C_xElementIndexedTriangles, GLI_BIG_GLOBALS->p_stReflectionDrawList, 0);
    }
    else if (p_stGlobals->p_stObj->ulSpecialDrawFlags & GEO_C_ulDrawHeat)
    {
        if (GLI_g_lDeviceBPP == 32 && GLI_M_bIsEffectActive(GLI_C_lEffectHeat))
        {
            GLI_vAddElementToDrawList(p_stElement, GEO_C_xElementIndexedTriangles, GLI_BIG_GLOBALS->p_stReflectionMaskDrawList, 0);
            GLI_vAddElementToDrawList(p_stElement, GEO_C_xElementIndexedTriangles, GLI_BIG_GLOBALS->p_stReflectionDrawList, 0);
        }
    }
    else if (p_stGlobals->lClippingModeMask & GLI_C_lIsSorted)
        GLI_vAddElementToSortedDrawList(p_stElement, GEO_C_xElementIndexedTriangles, GLI_ucGetActorIsDrawn());
    else
    {
        GLI_vDrawIndexedTriangles(p_stGlobals->p_stObj->d_stListOfElements[xElement]);
        if ((p_stGlobals->p_stObj->ulSpecialDrawFlags & GEO_C_ulDrawReflectionMask) && GLI_g_lDeviceIsFullScreen && GLI_g_lDeviceBPP == 32 && GLI_M_bIsEffectActive(GLI_C_lEffectLightReflection))
            GLI_vAddElementToDrawList(p_stElement, GEO_C_xElementIndexedTriangles, GLI_BIG_GLOBALS->p_stReflectionMaskDrawList, 0);
    }
}

static __inline void GLI_vDrawSprites(ACP_tdxIndex xElement)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GLI_tdstDrawSpriteList_ *p_stList;
    struct GEO_tdstIndexedSprite_ *p_stSprite, *p_stEnd;
    D3DMATRIX stMatrix;
    struct MAT_tdstTransformation_ *p_stCamMatrix;
    unsigned char bFirst = 1;
    unsigned char bFirstInList = 1;
    long lSavedMask;
    float xScale;

    p_stList = (struct GLI_tdstDrawSpriteList_ *)p_stGlobals->p_stObj->d_stListOfElements[xElement];
    lSavedMask = p_stGlobals->lDrawModeMask;
    p_stGlobals->lDrawModeMask &= ~GLI_C_lIsTestingBackface;
    p_stSprite = p_stList->d_stSprite;
    p_stEnd = p_stSprite + p_stList->xNbSprites;
    for (; p_stSprite != p_stEnd; p_stSprite++)
    {
        p_stGlobals->hCurrentMaterial = *p_stSprite->hSprite->d_hVisualMaterial;
        GLI_vPrepareMaterial();
        if (p_stGlobals->lClippingModeMask & GLI_C_lIsSorted)
        {
            if (bFirstInList)
            {
                GLI_vAddMatrixToDrawList((D3DMATRIX *)&g_p_stCurrentMatrix->stTransformMatrix);
                p_stList->p_stObj = p_stGlobals->p_stObj;
                GLI_vAddElementToSortedDrawList(p_stList, GEO_C_xElementSprites, 0);
                bFirstInList = 0;
            }
        }
        else
        {
            if (bFirst)
            {
                p_stCamMatrix = &(*(struct GLI_tdstCamera_ **)p_stGlobals->p_stVpt->p_vSpecificToXD)->stMatrix;
                *(D3DMATRIX *)p_stGlobals->a4_a4_fSpriteWorldMatrix = *(D3DMATRIX *)&g_p_stCurrentMatrix->stTransformMatrix;
                if (GLI_fn_bIsScaledMatrix(g_p_stCurrentMatrix))
                {
                    xScale = MAT_fn_xGetXScale(g_p_stCurrentMatrix);
                    stMatrix.m[0][0] = xScale * p_stCamMatrix->stTransformMatrix.stCol_0.xX;
                    stMatrix.m[0][1] = xScale * p_stCamMatrix->stTransformMatrix.stCol_1.xX;
                    stMatrix.m[0][2] = xScale * p_stCamMatrix->stTransformMatrix.stCol_2.xX;
                    stMatrix.m[1][0] = stMatrix.m[1][1] = stMatrix.m[1][2] = 0.0f;
                    stMatrix.m[2][0] = xScale * p_stCamMatrix->stTransformMatrix.stCol_0.xY;
                    stMatrix.m[2][1] = xScale * p_stCamMatrix->stTransformMatrix.stCol_1.xY;
                    stMatrix.m[2][2] = xScale * p_stCamMatrix->stTransformMatrix.stCol_2.xY;
                }
                else
                {
                    stMatrix.m[0][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xX;
                    stMatrix.m[2][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xY;
                    stMatrix.m[1][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xZ;
                    stMatrix.m[0][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xX;
                    stMatrix.m[2][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xY;
                    stMatrix.m[1][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xZ;
                    stMatrix.m[0][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xX;
                    stMatrix.m[2][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xY;
                    stMatrix.m[1][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xZ;
                }
                stMatrix.m[0][3] = stMatrix.m[1][3] = stMatrix.m[2][3] = 0.0f;
                stMatrix.m[3][3] = 1.0f;
                bFirst = 0;
            }
            GLI_vDrawSpriteOfObject(p_stGlobals->p_stVpt, p_stGlobals->p_stObj, p_stSprite, (struct GLI_tdstDrawMatrix_ *)&stMatrix);
        }
    }
    p_stGlobals->lDrawModeMask = lSavedMask;
}

void GLI_vSendElementsToViewport(void *p_vNotUsed, struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GEO_tdstGeometricObject_ *p_stSavedObj = p_stGlobals->p_stObj;
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < p_stGlobals->p_stObj->xNbElements; xElement++)
    {
        switch (p_stGlobals->p_stObj->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            GLI_vSendElementToViewport(xElement, p_vNotUsed, p_stVpt);
            break;
        case GEO_C_xElementSprites:
            GLI_vDrawSprites(xElement);
            p_stGlobals->p_stObj = p_stSavedObj;
            break;
        }
    }
}

void GLI_vSaveLights(struct GLI_tdstLight_ **d_p_stLights, long lNbLights)
{
    long i;

    for (i = 0; i < lNbLights; i++, d_p_stLights++)
    {
        GLI_g_a50_lSavedLightTypes[i] = (*d_p_stLights)->lTypeOfLight;
        GLI_g_a50_lSavedLightIsPainting[i] = (*d_p_stLights)->bIsPainting;
        GLI_g_a50_stSavedLightColors[i].xR = (*d_p_stLights)->stColor.xR;
        GLI_g_a50_stSavedLightColors[i].xG = (*d_p_stLights)->stColor.xG;
        GLI_g_a50_stSavedLightColors[i].xB = (*d_p_stLights)->stColor.xB;
        GLI_g_a50_stSavedLightColors[i].xA = (*d_p_stLights)->stColor.xA;
        GLI_g_a50_stSavedLightDirections[i].xX = (*d_p_stLights)->stMatrix.stTransformMatrix.stCol_2.xX;
        GLI_g_a50_stSavedLightDirections[i].xY = (*d_p_stLights)->stMatrix.stTransformMatrix.stCol_2.xY;
        GLI_g_a50_stSavedLightDirections[i].xZ = (*d_p_stLights)->stMatrix.stTransformMatrix.stCol_2.xZ;
    }
}

void GLI_vRestoreLights(struct GLI_tdstLight_ **d_p_stLights, long lNbLights)
{
    long i;

    for (i = 0; i < lNbLights; i++, d_p_stLights++)
    {
        (*d_p_stLights)->lTypeOfLight = GLI_g_a50_lSavedLightTypes[i];
        (*d_p_stLights)->bIsPainting = GLI_g_a50_lSavedLightIsPainting[i];
        (*d_p_stLights)->stColor.xR = GLI_g_a50_stSavedLightColors[i].xR;
        (*d_p_stLights)->stColor.xG = GLI_g_a50_stSavedLightColors[i].xG;
        (*d_p_stLights)->stColor.xB = GLI_g_a50_stSavedLightColors[i].xB;
        (*d_p_stLights)->stColor.xA = GLI_g_a50_stSavedLightColors[i].xA;
        (*d_p_stLights)->stMatrix.stTransformMatrix.stCol_2.xX = GLI_g_a50_stSavedLightDirections[i].xX;
        (*d_p_stLights)->stMatrix.stTransformMatrix.stCol_2.xY = GLI_g_a50_stSavedLightDirections[i].xY;
        (*d_p_stLights)->stMatrix.stTransformMatrix.stCol_2.xZ = GLI_g_a50_stSavedLightDirections[i].xZ;
    }
}

void GLI_xSendObjectToViewportWithLights(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, int lDrawModeMask)
{
    struct MAT_tdstTransformation_ stSavedMatrix = { 0 };
    struct GLI_tdstSpecificAttributesFor3D_ *p_stSpecific;

    if (p_stObj->xNbPoints > GLI_C_lMaxVertexPerObject)
        return;
    p_stSpecific = (struct GLI_tdstSpecificAttributesFor3D_ *)p_stVpt->p_vSpecificToXD;
    GLI_BIG_GLOBALS->p_stVpt = p_stVpt;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    GLI_BIG_GLOBALS->lClippingModeMask = 0;
    GLI_BIG_GLOBALS->p_stObj = p_stObj;
    GLI_BIG_GLOBALS->gs_st_CurrentMatrix = g_p_stCurrentMatrix;
    GLI_BIG_GLOBALS->gs_st_CameraMatrix = &p_stSpecific->p_stCam->stMatrix;
    GLI_BIG_GLOBALS->p_stCurrentCamera = p_stSpecific->p_stCam;
    if (GEO_bIsLookAt(p_stObj))
    {
        stSavedMatrix = *g_p_stCurrentMatrix;
        GEO_vTurnLookAt(p_stObj, p_stVpt, NULL, g_p_stCurrentMatrix);
    }
    GLI_vAddMatrixToDrawList((D3DMATRIX *)&g_p_stCurrentMatrix->stTransformMatrix);
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, (D3DMATRIX *)&g_p_stCurrentMatrix->stTransformMatrix)))
        return;
    GLI_vRefreshFog();
    GLI_vSaveLights(gs_aDEF_p_CurrentListOfLight, gs_CurrentNumberOfLightInViewport);
    GLI_vSelectLightsOfObject(gs_aDEF_p_CurrentListOfLight, GLI_BIG_GLOBALS->p_stObj, gs_CurrentNumberOfLightInViewport);
    if (GLI_g_bDynShadowIsOn)
        GLI_vBeginStencilOfObject();
    if ((g_cSinusEffectState == 1 && !(GLI_BIG_GLOBALS->lDrawModeMask & GLI_C_lHasNotSinusEffect)) || (g_cSinusEffectState == 2 && (GLI_BIG_GLOBALS->lDrawModeMask & GLI_C_lHasNotSinusEffect)) || g_cSinusEffectState == 3)
        GLI_vApplySinusEffect(p_stObj);
    GLI_vSendElementsToViewport(0, p_stVpt);
    GLI_vPrepareOutlineOfObject();
    if (GLI_g_bDynShadowIsOn && (lDrawModeMask & GLI_C_lIsNotVisibleInSymetricWorld))
    {
        GLI_vEndStencilOfObject();
        GLI_vComputeShadowVolumeOfObject();
    }
    if (GEO_bIsLookAt(p_stObj))
        *g_p_stCurrentMatrix = stSavedMatrix;
    GLI_vRestoreLights(gs_aDEF_p_CurrentListOfLight, gs_CurrentNumberOfLightInViewport);
}

void GLI_xSendObjectToViewportWithLightsFlag(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, long lDrawModeMask, unsigned int ulSuperObjectFlag)
{
    GLI_xSendObjectToViewportWithLights(p_stVpt, p_stObj, lDrawModeMask);
}

#define GLI_M_vSetSkin() \
    if (p_stElement->hSkinMaterial) \
    { \
        GLI_vSetCurrentAnimatedTextureNumber((struct GLI_tdstMaterial_ *)p_stElement->hSkinMaterial, p_stElement->xSkinIndex); \
        GLI_vLockAnimatedTexture((struct GLI_tdstMaterial_ *)p_stElement->hSkinMaterial); \
    }
#define GLI_M_vSetTexture() \
    if (GLI_g_a_stTextureStages[0].p_stTexture != (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam) \
    { \
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam); \
        GLI_g_a_stTextureStages[0].p_stTexture = (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam; \
    }
#define GLI_M_vSetWorldMatrix() \
    if (p_stMatrix != p_stElement->p_stMatrix && p_stElement->p_stMatrix != NULL) \
    { \
        p_stMatrix = p_stElement->p_stMatrix; \
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, p_stMatrix); \
    }
#define GLI_M_vSetTransformFlags(_lStage) \
    if (GLI_g_a_stTextureStages[_lStage].xTextureTransformFlags != (float)D3DTTFF_COUNT2) \
    { \
        GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, (_lStage), D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2); \
        GLI_g_a_stTextureStages[_lStage].xTextureTransformFlags = (float)D3DTTFF_COUNT2; \
    }
static __inline void GLI_vSetTextureMapping(unsigned long ulStage, struct GLI_tdstMultiMaterial_ *p_stMaterial)
{
    unsigned long eTransform;

    if (p_stMaterial->c_UVSource < GLI_C_ucUVSourceEnvironment)
    {
        if (GLI_g_a_stTextureStages[ulStage].xTexCoordIndex != (float)p_stMaterial->c_UVSource)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, ulStage, D3DTSS_TEXCOORDINDEX, p_stMaterial->c_UVSource);
            GLI_g_a_stTextureStages[ulStage].xTexCoordIndex = (float)p_stMaterial->c_UVSource;
        }
    }
    else if (p_stMaterial->c_UVSource == GLI_C_ucUVSourceEnvironment)
    {
        if (GLI_g_a_stTextureStages[ulStage].xTexCoordIndex != (float)D3DTSS_TCI_CAMERASPACENORMAL)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, ulStage, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACENORMAL);
            GLI_g_a_stTextureStages[ulStage].xTexCoordIndex = (float)D3DTSS_TCI_CAMERASPACENORMAL;
        }
    }
    switch (ulStage)
    {
    case 0:
        eTransform = D3DTS_TEXTURE0;
        break;
    case 1:
        eTransform = D3DTS_TEXTURE1;
        break;
    case 2:
        eTransform = D3DTS_TEXTURE2;
        break;
    case 3:
        eTransform = D3DTS_TEXTURE3;
        break;
    default:
        eTransform = D3DTS_TEXTURE0;
        break;
    }
    if (p_stMaterial->c_UVSource == GLI_C_ucUVSourceEnvironment)
    {
        GLI_g_stTextureMatrix.m[0][0] = 0.5f;
        GLI_g_stTextureMatrix.m[1][0] = 0.0f;
        GLI_g_stTextureMatrix.m[0][1] = 0.0f;
        GLI_g_stTextureMatrix.m[1][1] = 0.5f;
        GLI_g_stTextureMatrix.m[2][0] = 0.0f;
        GLI_g_stTextureMatrix.m[2][1] = 0.0f;
        GLI_g_stTextureMatrix.m[3][0] = 0.5f;
        GLI_g_stTextureMatrix.m[3][1] = 0.5f;
        GLI_M_vSetTransformFlags(ulStage);
        if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, eTransform, &GLI_g_stTextureMatrix)))
            return;
    }
    else
    {
        GLI_g_stTextureMatrix.m[0][0] = p_stMaterial->a2_fDynamicRot[0] * p_stMaterial->fScaleU;
        GLI_g_stTextureMatrix.m[1][0] = p_stMaterial->a2_fDynamicRot[1] * p_stMaterial->fScaleU;
        GLI_g_stTextureMatrix.m[0][1] = -(p_stMaterial->a2_fDynamicRot[1] * p_stMaterial->fScaleV);
        GLI_g_stTextureMatrix.m[1][1] = p_stMaterial->a2_fDynamicRot[0] * p_stMaterial->fScaleV;
        GLI_g_stTextureMatrix.m[2][0] = p_stMaterial->a2_fDynamicTrans[0];
        GLI_g_stTextureMatrix.m[2][1] = p_stMaterial->a2_fDynamicTrans[1];
        GLI_M_vSetTransformFlags(ulStage);
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, eTransform, &GLI_g_stTextureMatrix);
    }
}

void GLI_xSendListToViewport(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GLI_tdstDrawList_ *p_stList;
    struct GLI_tdstDrawElement_ *p_stElement;
    D3DMATRIX *p_stMatrix;
    BOOL bHeat = FALSE;
    unsigned long i;

    p_stList = p_stGlobals->p_stReflectionMaskDrawList;
    p_stElement = p_stList->p_stFirstSorted;
    p_stMatrix = (D3DMATRIX *)1;
    if (p_stList->p_stFirstSorted != NULL)
    {
        p_stList->stStates.p_stCurrent = (struct GLI_tdstDrawState_ *)1;
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulColorWriteEnable, D3DRS_COLORWRITEENABLE, D3DCOLORWRITEENABLE_ALPHA);
        do
        {
            struct GEO_tdstElementIndexedTriangles_ *p_stTriangles;
            struct GLI_tdstElementBuffers_ *p_stBuffers;
            struct GLI_tdstMaterial_ *hMaterial;

            p_stGlobals->lCurrentDrawMask = p_stElement->lCurrentDrawMask;
            p_stList->stStates.lFlags = 0;
            p_stList->stStates.p_stCurrent = p_stElement->p_stState;
            GLI_DRAW_LIST->stStates.p_stCurrent = p_stElement->p_stState;
            p_stGlobals->p_stObj = p_stElement->p_stObj;
            GLI_g_hCurrentIPO = p_stElement->hIPO;
            GLI_g_p_stCurrentRLI = p_stElement->p_stRLI;
            GLI_M_vSetSkin();
            GLI_vFogOff();
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            p_stGlobals->p_stActiveFog = NULL;
            GLI_M_vSetWorldMatrix();
            p_stGlobals->lCurrentDrawMask = p_stElement->lCurrentDrawMask;
            p_stTriangles = (struct GEO_tdstElementIndexedTriangles_ *)p_stElement->p_vElement;

            p_stBuffers = (struct GLI_tdstElementBuffers_ *)((struct GEO_tdstElementIndexedTriangles_ *)p_stElement)->p_xSpecialValue;
            hMaterial = p_stTriangles->hVisualMaterial;
            GLI_vSetMaterialStates();
            for (i = 0; i < 4; i++)
            {
                GLI_g_p_stCurrentMultiMaterial = hMaterial->a_stMultiMaterial;
                if (GLI_g_p_stCurrentMultiMaterial[i].c_Operator == GLI_C_ucOperatorNotDrawn)
                {
                    long lStage = 0;

                    GLI_vSetTextureMapping(i, GLI_g_p_stCurrentMultiMaterial);
                    GLI_M_vSetTexture();
                    if (i != 0)
                    {
                        GLI_g_p_stCurrentMultiMaterial[i].c_Operator = GLI_C_ucOperatorOpaque;
                        GLI_g_p_stCurrentMultiMaterial->c_ColorOperator = 0;
                        GLI_lSetNextTextureStage(&lStage, p_stBuffers, hMaterial->ulMultiTextureType);
                        GLI_g_p_stCurrentMultiMaterial->c_ColorOperator = GLI_C_ucColorOperatorLit;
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
                    GLI_M_vSetAddress(i, GLI_g_p_stCurrentMultiMaterial->ulTextureProperties);
                    p_stTriangles->lOnlyTextureStage = i;
                    GLI_vDrawIndexedTriangles(p_stTriangles);
                    p_stTriangles->lOnlyTextureStage = -1;
                    hMaterial->a_stMultiMaterial[i].c_Operator = GLI_C_ucOperatorNotDrawn;
                    if (p_stElement->p_stObj->ulSpecialDrawFlags & GEO_C_ulDrawHeat)
                        bHeat = TRUE;
                    break;
                }
            }
            p_stElement = p_stElement->p_stNext;
        } while (p_stElement != NULL);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulColorWriteEnable, D3DRS_COLORWRITEENABLE, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE);
    }

    p_stList = p_stGlobals->p_stSortedDrawList;
    if (p_stList != NULL)
    {
        p_stElement = p_stList->p_stFirstSorted;
        p_stMatrix = (D3DMATRIX *)1;
        p_stList->stStates.p_stCurrent = (struct GLI_tdstDrawState_ *)1;
        while (p_stElement != NULL)
        {
            p_stGlobals->lCurrentDrawMask = p_stElement->lCurrentDrawMask;
            GLI_vSetZWriteOfMaterial();
            if (p_stElement->p_stState != p_stList->stStates.p_stCurrent)
            {
                p_stList->stStates.lFlags = 0;
                p_stList->stStates.p_stCurrent = p_stElement->p_stState;
            }
            p_stGlobals->p_stObj = p_stElement->p_stObj;
            if (p_stElement->lActorIsDrawn)
                GLI_vApplyChangesToObjectVertices(p_stGlobals->p_stObj, FALSE);
            GLI_g_hCurrentIPO = p_stElement->hIPO;
            GLI_g_p_stCurrentRLI = p_stElement->p_stRLI;
            GLI_M_vSetSkin();
            if (p_stElement->stFog.stColor.xR < -9000.0f)
            {
                GLI_vFogOff();
                p_stGlobals->p_stActiveFog = NULL;
            }
            else
            {
                GLI_vFogOn();
                p_stGlobals->p_stActiveFog = &p_stElement->stFog;
            }
            switch (p_stElement->lType)
            {
            case GLI_C_lElementDelayedSprite:
                GLI_vDrawDelayedSprite(p_stElement->p_vElement);
                break;
            case GEO_C_xElementSprites:
                *(D3DMATRIX *)p_stGlobals->a4_a4_fSpriteWorldMatrix = *p_stElement->p_stMatrix;
                GLI_vDrawSpriteList((struct GLI_tdstDrawSpriteList_ *)p_stElement->p_vElement);
                break;
            case GEO_C_xElementIndexedTriangles:
                GLI_BIG_GLOBALS->hCurrentMaterial = ((struct GEO_tdstElementIndexedTriangles_ *)p_stElement->p_vElement)->hVisualMaterial;
                GLI_BIG_GLOBALS->p_vLightMapCoordinates = NULL;
                GLI_vSetMaterialStatesOfSortedElement();
                GLI_M_vSetWorldMatrix();
                GLI_BIG_GLOBALS->gs_st_CurrentMatrix = &p_stElement->stMatrix;
                if (GLI_lIsHatchedMaterial(GLI_BIG_GLOBALS->hCurrentMaterial))
                    GLI_vDrawHatchedTriangles(p_stElement->p_vElement);
                else
                    GLI_vDrawIndexedTriangles((struct GEO_tdstElementIndexedTriangles_ *)p_stElement->p_vElement);
                break;
            }
            p_stElement = p_stElement->p_stNext;
        }
    }

    p_stList = p_stGlobals->p_stReflectionDrawList;
    p_stElement = p_stList->p_stFirstSorted;
    if (p_stList->p_stFirstSorted != NULL)
    {
        p_stGlobals->p_stSortedDrawList->stStates.p_stCurrent = NULL;
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulColorWriteEnable, D3DRS_COLORWRITEENABLE, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZEnable, D3DRS_ZENABLE, FALSE);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, FALSE);
        if (GLI_g_stRenderStates.ulAlphaTestEnable == TRUE)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_g_stRenderStates.ulAlphaTestEnable = FALSE;
        }
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
        GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
        GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTALPHA);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
        if (bHeat)
            GLI_vAnimateHeatTexture();
        do
        {
            struct GEO_tdstElementIndexedTriangles_ *p_stTriangles;

            p_stGlobals->lCurrentDrawMask = p_stElement->lCurrentDrawMask;
            if (p_stElement->p_stState != p_stList->stStates.p_stCurrent)
            {
                p_stList->stStates.lFlags = 0;
                p_stList->stStates.p_stCurrent = p_stElement->p_stState;
            }
            p_stGlobals->p_stObj = p_stElement->p_stObj;
            GLI_g_hCurrentIPO = p_stElement->hIPO;
            GLI_g_p_stCurrentRLI = p_stElement->p_stRLI;
            GLI_M_vSetSkin();
            GLI_vFogOff();
            GLI_M_vSetRenderState(GLI_g_stRenderStates.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            GLI_M_vSetWorldMatrix();
            p_stGlobals->lCurrentDrawMask = p_stElement->lCurrentDrawMask;
            p_stTriangles = (struct GEO_tdstElementIndexedTriangles_ *)p_stElement->p_vElement;
            GLI_g_p_stCurrentMultiMaterial = p_stTriangles->hVisualMaterial->a_stMultiMaterial;
            GLI_vSetTextureMapping(0, GLI_g_p_stCurrentMultiMaterial);
            if (p_stElement->p_stObj->ulSpecialDrawFlags & GEO_C_ulDrawHeat)
                GLI_vSetHeatTexture();
            else
            {
                GLI_M_vSetTexture();
            }
            GLI_M_vSetAddress(0, GLI_g_p_stCurrentMultiMaterial->ulTextureProperties);
            switch (p_stElement->lType)
            {
            case GLI_C_lElementDelayedSprite:
                GLI_vDrawDelayedSprite(p_stElement->p_vElement);
                break;
            case GEO_C_xElementSprites:
                *(D3DMATRIX *)p_stGlobals->a4_a4_fSpriteWorldMatrix = *p_stElement->p_stMatrix;
                GLI_vDrawSpriteList((struct GLI_tdstDrawSpriteList_ *)p_stElement->p_vElement);
                break;
            case GEO_C_xElementIndexedTriangles:
                GLI_vDrawIndexedTriangles(p_stTriangles);
                break;
            }
            p_stElement = p_stElement->p_stNext;
        } while (p_stElement != NULL);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZEnable, D3DRS_ZENABLE, TRUE);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
    }
    GLI_vResetDrawLists();
}

void GLI_vDrawIndexedTriangles(struct GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    struct GLI_tdstElementBuffers_ *p_stBuffers = (struct GLI_tdstElementBuffers_ *)p_stElement->p_xSpecialValue;
    long lStage;
    long bOpaque;

    if ((p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties & GLI_C_ulTextureGrassFx) == GLI_C_ulTextureGrassFx)
        GLI_vSelectGrass(p_stElement);
    if (p_stElement->hVisualMaterial->ulMultiTextureType == GLI_C_ulMultiTextureTypeNotDrawn)
        return;
    lStage = p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureBlend ? 1 : 0;
    if (p_stElement->lOnlyTextureStage != -1)
        lStage = p_stElement->lOnlyTextureStage;
    if (GLI_BIG_GLOBALS->hCurrentMaterial->ulCoefChangeCounter > p_stBuffers->ulLastCoefChangeCounter)
    {
        p_stBuffers->ulLastCoefChangeCounter = GLI_BIG_GLOBALS->hCurrentMaterial->ulCoefChangeCounter;
        if (GLI_g_hCurrentIPO)
            GLI_vResetVertexColorsForIPO(GLI_g_hCurrentIPO);
    }
    bOpaque = TRUE;
    do
    {
        if ((p_stElement->hVisualMaterial->a_stMultiMaterial[lStage].ulTextureProperties & GLI_C_ulTextureWaterEffect) == GLI_C_ulTextureWaterEffect)
            GLI_vDrawWaterCircles();
        else
        {
            if (!GLI_g_stCaps.ulMaxStreams && GLI_BIG_GLOBALS->p_stObj && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && !GLI_BIG_GLOBALS->p_stObj->ucTransparencyIsDeformed)
            {
                if (p_stBuffers->ulFVF & D3DFVF_DIFFUSE)
                {
                    float **d_dfTransparency = GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency;

                    if (bOpaque == TRUE && (d_dfTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[lStage].ulSetMaterialFunction] == NULL || GLI_BIG_GLOBALS->lLightMapIsDrawn != FALSE))
                    {
                        unsigned long *p_ulVertex;
                        unsigned char ucSize;
                        unsigned long i;

                        bOpaque = FALSE;
                        ucSize = 7;
                        GLI_M_vLockElement(p_stBuffers, p_ulVertex, ucSize);
                        i = p_stBuffers->ulNbPoints;
                        do
                        {
                            p_ulVertex[6] |= 0xFF000000;
                            p_ulVertex += ucSize;
                        } while (--i);
                        p_stBuffers->p_stVertexBuffer->lpVtbl->Unlock(p_stBuffers->p_stVertexBuffer);
                    }
                    if (GLI_BIG_GLOBALS->lLightMapIsDrawn == FALSE && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[lStage].ulSetMaterialFunction] != NULL)
                    {
                        unsigned long *p_ulVertex;
                        unsigned char ucSize = 7;
                        unsigned long i;
                        short *p_xIndex;

                        bOpaque = TRUE;
                        p_xIndex = p_stBuffers->a_xIndex;
                        GLI_M_vLockElement(p_stBuffers, p_ulVertex, ucSize);
                        i = p_stBuffers->ulNbPoints;
                        do
                        {
                            p_ulVertex[6] = (p_ulVertex[6] & 0xFFFFFF) | ((long)(GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[lStage].ulSetMaterialFunction][*p_xIndex] * 255.0f) << 24);
                            p_xIndex += p_stElement->xNbUVStages + 1;
                            p_ulVertex += ucSize;
                        } while (--i);
                        p_stBuffers->p_stVertexBuffer->lpVtbl->Unlock(p_stBuffers->p_stVertexBuffer);
                    }
                }
            }
            if ((p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties & GLI_C_ulTextureWaterFx) == GLI_C_ulTextureWaterFx)
            {
                if (lStage == 0)
                    GLI_vDrawWater(p_stElement, (D3DMATRIX *)&GLI_BIG_GLOBALS->gs_st_CurrentMatrix->stTransformMatrix);
            }
            else if ((p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties & GLI_C_ulTextureFireFx) == GLI_C_ulTextureFireFx)
            {
                if (lStage == 0)
                    GLI_vDrawFire(GLI_g_p_stCurrentViewport, (struct MTH3D_tdstVector_ *)&GLI_BIG_GLOBALS->gs_st_CurrentMatrix->stTransformMatrix.stCol_3, p_stElement, p_stElement->hVisualMaterial);
            }
            else
            {
                GLI_vBeginGrass((D3DMATRIX *)&g_p_stCurrentMatrix->stTransformMatrix);
                do
                {
                    if (p_stElement->xNbOptimizedVertices == 0)
                    {
                        GLI_M_vDrawElement(p_stBuffers, lStage, D3DPT_TRIANGLELIST, 0, p_stElement->xNbFaces);
                    }
                    else
                    {
                        if (p_stElement->xNbStripIndices != 0)
                        {
                            GLI_M_vDrawElement(p_stBuffers, lStage, D3DPT_TRIANGLESTRIP, 0, p_stElement->xNbStripIndices - 2);
                        }
                        if (p_stElement->xNbListTriangles != 0)
                        {
                            GLI_M_vDrawElement(p_stBuffers, lStage, D3DPT_TRIANGLELIST, p_stElement->xNbStripIndices, p_stElement->xNbListTriangles);
                        }
                    }
                } while (GLI_bNextGrassPass());
            }
            if (p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureBlend || p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureMultiply || p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureAdd || p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureLightMap || p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureLit)
            {
                if (p_stElement->ulMultiTextureFunction != GLI_C_ulMultiTextureBlend && lStage == 0)
                    lStage = 1;
                GLI_M_vSetTextureBlendState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
                GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
                GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            }
            if (p_stElement->lOnlyTextureStage != -1)
                break;
        }
        lStage++;
    } while (GLI_lSetNextTextureStage(&lStage, p_stBuffers, p_stElement->ulMultiTextureFunction));
    GLI_vEndGrass();
}

void GLI_vResetDrawLists(void)
{
    struct GLI_tdstDrawList_ *p_stList = NULL;
    unsigned long ulList;

    for (ulList = 0; ulList < GLI_C_lNbDrawLists; ulList++)
    {
        switch (ulList)
        {
        case GLI_C_lSortedDrawList:
            p_stList = GLI_BIG_GLOBALS->p_stSortedDrawList;
            break;
        case GLI_C_lReflectionMaskDrawList:
            p_stList = GLI_BIG_GLOBALS->p_stReflectionMaskDrawList;
            break;
        case GLI_C_lReflectionDrawList:
            p_stList = GLI_BIG_GLOBALS->p_stReflectionDrawList;
            break;
        }
        if (p_stList == NULL)
            return;
        p_stList->stElements.lNbInBlock = 0;
        p_stList->stElements.lCurrentBlock = 0;
        p_stList->stElements.p_stCurrentBlock = &p_stList->stElements.stFirstBlock;
        p_stList->stElements.p_stCurrent = p_stList->stElements.stFirstBlock.a_stElement;
        p_stList->stMatrices.lNbInBlock = 0;
        p_stList->stMatrices.lCurrentBlock = 0;
        p_stList->stMatrices.p_stCurrentBlock = &p_stList->stMatrices.stFirstBlock;
        p_stList->stMatrices.p_stCurrent = p_stList->stMatrices.stFirstBlock.a_stMatrix - 1;
        p_stList->p_stFirstSorted = NULL;
    }
    GLI_vResetDrawStates();
    GLI_vResetDelayedSprites();
}

void GLI_vAddElementToDrawList(void *p_vElement, long lType, struct GLI_tdstDrawList_ *p_stList, long lActorIsDrawn)
{
    struct GLI_tdstDrawElement_ *p_stElement, *p_stPrevious, *p_stNext;

    if (p_stList->stElements.lNbInBlock == GLI_C_lNbDrawElementsPerBlock)
    {
        if (p_stList->stElements.lCurrentBlock == p_stList->stElements.lNbBlocks)
        {
            GAM_fn_vPushAllocMode(0);
            p_stList->stElements.p_stCurrentBlock->p_stNext = (struct GLI_tdstDrawElementBlock_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstDrawElementBlock_), 1);
            GAM_fn_vPopAllocMode();
            p_stList->stElements.p_stCurrentBlock->p_stNext->p_stNext = NULL;
            p_stList->stElements.lNbBlocks++;
        }
        p_stList->stElements.p_stCurrentBlock = p_stList->stElements.p_stCurrentBlock->p_stNext;
        p_stList->stElements.lCurrentBlock++;
        p_stList->stElements.p_stCurrent = p_stList->stElements.p_stCurrentBlock->a_stElement;
        p_stList->stElements.lNbInBlock = 0;
    }
    p_stList->stElements.p_stCurrent->p_vElement = p_vElement;
    p_stList->stElements.p_stCurrent->hIPO = GLI_g_hCurrentIPO;
    p_stList->stElements.p_stCurrent->p_stObj = GLI_BIG_GLOBALS->p_stObj;
    p_stList->stElements.p_stCurrent->lType = lType;
    p_stList->stElements.p_stCurrent->p_stRLI = GLI_g_p_stCurrentRLI;
    p_stList->stElements.p_stCurrent->p_stMatrix = GLI_DRAW_LIST->stMatrices.p_stCurrent;
    p_stList->stElements.p_stCurrent->stMatrix = *GLI_BIG_GLOBALS->gs_st_CurrentMatrix;
    GLI_vKeepDrawState();
    p_stList->stElements.p_stCurrent->p_stState = GLI_DRAW_LIST->stStates.p_stCurrent;
    if (GLI_BIG_GLOBALS->p_stActiveFog)
        p_stList->stElements.p_stCurrent->stFog = *GLI_BIG_GLOBALS->p_stActiveFog;
    else
        p_stList->stElements.p_stCurrent->stFog.stColor.xR = -10001.0f;
    p_stList->stElements.p_stCurrent->lCurrentDrawMask = GLI_BIG_GLOBALS->lCurrentDrawMask;
    p_stList->stElements.p_stCurrent->xSkinIndex = GLI_g_CurrentSkinIndex;
    p_stList->stElements.p_stCurrent->hSkinMaterial = GLI_g_CurrentSkinMaterial;
    p_stList->stElements.p_stCurrent->lActorIsDrawn = lActorIsDrawn;
    p_stList->stElements.p_stCurrent->lPriority = g_lDisplayPriority;
    p_stElement = p_stList->stElements.p_stCurrent++;
    p_stList->stElements.lNbInBlock++;
    p_stNext = p_stList->p_stFirstSorted;
    if (p_stNext == NULL)
    {
        p_stElement->p_stNext = NULL;
        p_stList->p_stFirstSorted = p_stElement;
    }
    else if (p_stNext->lPriority > p_stElement->lPriority)
    {
        p_stElement->p_stNext = p_stNext;
        p_stList->p_stFirstSorted = p_stElement;
    }
    else
    {
        p_stPrevious = p_stNext;
        p_stNext = p_stNext->p_stNext;
        while (p_stNext != NULL)
        {
            if (p_stElement->lPriority < p_stNext->lPriority)
            {
                p_stElement->p_stNext = p_stNext;
                p_stPrevious->p_stNext = p_stElement;
                return;
            }
            p_stPrevious = p_stNext;
            p_stNext = p_stNext->p_stNext;
        }
        p_stElement->p_stNext = NULL;
        p_stPrevious->p_stNext = p_stElement;
    }
}

void GLI_vAddElementToSortedDrawList(void *p_vElement, long lType, long lActorIsDrawn)
{
    GLI_vAddElementToDrawList(p_vElement, lType, GLI_DRAW_LIST, lActorIsDrawn);
}

void GLI_vAddMatrixToDrawList(D3DMATRIX *p_stMatrix)
{
    struct GLI_tdstDrawMatrixList_ *p_stList = &GLI_DRAW_LIST->stMatrices;

    if (p_stMatrix == NULL)
        p_stMatrix = &GLI_g_stIdentityMatrix;
    if (p_stList->lNbInBlock == GLI_C_lNbDrawMatricesPerBlock)
    {
        if (p_stList->lCurrentBlock == p_stList->lNbBlocks)
        {
            p_stList->p_stCurrentBlock->p_stNext = (struct GLI_tdstDrawMatrixBlock_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstDrawMatrixBlock_), 1);
            p_stList->p_stCurrentBlock->p_stNext->p_stNext = NULL;
            p_stList->lNbBlocks++;
        }
        p_stList->p_stCurrentBlock = p_stList->p_stCurrentBlock->p_stNext;
        p_stList->lNbInBlock = 0;
        p_stList->lCurrentBlock++;
        p_stList->p_stCurrent = p_stList->p_stCurrentBlock->a_stMatrix;
    }
    else
        p_stList->p_stCurrent++;
    *p_stList->p_stCurrent = *p_stMatrix;
    p_stList->lNbInBlock++;
}

void GLI_vBeginDrawState(void)
{
    struct GLI_tdstDrawStateList_ *p_stList = &GLI_DRAW_LIST->stStates;

    if (p_stList->lFlags & GLI_C_lDrawStateIsKept)
    {
        if (p_stList->lNbInBlock == GLI_C_lNbDrawStatesPerBlock)
        {
            if (p_stList->lCurrentBlock == p_stList->lNbBlocks)
            {
                p_stList->p_stCurrentBlock->p_stNext = (struct GLI_tdstDrawStateBlock_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstDrawStateBlock_), 1);
                p_stList->p_stCurrentBlock->p_stNext->p_stNext = NULL;
                p_stList->lNbBlocks++;
            }
            p_stList->p_stCurrentBlock = p_stList->p_stCurrentBlock->p_stNext;
            p_stList->lNbInBlock = 0;
            p_stList->lCurrentBlock++;
            p_stList->p_stCurrent = p_stList->p_stCurrentBlock->a_stState;
        }
        else
            p_stList->p_stCurrent++;
    }
    p_stList->p_stCurrent->ucNbLights = 0;
    p_stList->p_stCurrent->ulAmbientColor = 0;
    p_stList->lFlags = 0;
    if (GLI_BIG_GLOBALS->lDrawModeMask & GLI_C_lIsNotGrided)
        p_stList->p_stCurrent->xGlobalAlpha = 1.0f;
    else
        p_stList->p_stCurrent->xGlobalAlpha = GLI_BIG_GLOBALS->xGlobalAlpha;
    p_stList->p_stCurrent->lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
}

void GLI_vAddLightToDrawState(struct GLI_tdstLight_ *p_stLight)
{
    struct GLI_tdstDrawList_ *p_stList = GLI_DRAW_LIST;

    if (p_stList->stStates.p_stCurrent->ucNbLights < GLI_C_lNbLightsPerDrawState)
    {
        p_stList->stStates.p_stCurrent->a8_p_stLight[p_stList->stStates.p_stCurrent->ucNbLights] = p_stLight;
        p_stList->stStates.p_stCurrent->ucNbLights++;
    }
}

void GLI_vSetAmbientColorOfDrawState(unsigned long ulColor)
{
    GLI_DRAW_LIST->stStates.p_stCurrent->ulAmbientColor = ulColor;
}

#include <math.h>
#include <float.h>
#include "GLI/Specif/light_st.h"
#define D3DCOLOR_RGBA(r,g,b,a) D3DCOLOR_ARGB(a,r,g,b)
#define D3DCOLOR_COLORVALUE(r,g,b,a) \
    D3DCOLOR_RGBA((DWORD)(MTH_tdllInteger)((r)*255.f),(DWORD)(MTH_tdllInteger)((g)*255.f),(DWORD)(MTH_tdllInteger)((b)*255.f),(DWORD)(MTH_tdllInteger)((a)*255.f))
#define D3DLIGHT_POINT          1
#define D3DLIGHT_SPOT           2
#define D3DLIGHT_DIRECTIONAL    3
#define D3DRS_AMBIENT           139
#define D3DRS_DIFFUSEMATERIALSOURCE 145
#define D3DRS_AMBIENTMATERIALSOURCE 147
#define D3DRS_EMISSIVEMATERIALSOURCE 148
#define D3DMCS_MATERIAL         0
#define D3DMCS_COLOR1           1
struct GEO_tdstColor_    GLI_g_stHalvedLightColor;

void GLI_vApplyDrawState(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GLI_tdstDrawList_ **p_p_stList = &GLI_BIG_GLOBALS->p_stSortedDrawList;
    struct GLI_tdstDrawState_ *p_stState = (*p_p_stList)->stStates.p_stCurrent;
    struct GLI_tdstLight_ *p_stLight;
    struct GEO_tdstColor_ *p_stColor;
    D3DLIGHT8 stLight;
    struct GLI_tdstLight_ **d_p_stLight;
    unsigned char i, ucLight;
    long bLights = GLI_ucGetActorIsDrawn();

    GLI_BIG_GLOBALS->lDrawModeMask = p_stState->lDrawModeMask;
    GLI_BIG_GLOBALS->lCurrentDrawMask = p_stGlobals->hCurrentMaterial->ulMaterialType & p_stState->lDrawModeMask;
    if (GLI_g_p_stCurrentRLI == NULL && !GLI_g_bLightingIsOff)
    {
        if (GLI_g_ucOutlineIsOn)
        {
            GLI_g_stD3DMaterial.Diffuse.r = 0.2f;
            GLI_g_stD3DMaterial.Diffuse.g = 0.2f;
            GLI_g_stD3DMaterial.Diffuse.b = 0.2f;
            GLI_g_stD3DMaterial.Emissive.r = ((GLI_g_ulOutlineColor >> 16) & 0xff) * 0.0039f;
            GLI_g_stD3DMaterial.Emissive.g = ((GLI_g_ulOutlineColor >> 8) & 0xff) * 0.0039f;
            GLI_g_stD3DMaterial.Emissive.b = (GLI_g_ulOutlineColor & 0xff) * 0.0039f;
        }
        else
        {
            GLI_g_stD3DMaterial.Diffuse.r = p_stGlobals->hCurrentMaterial->stDiffuse.xR;
            GLI_g_stD3DMaterial.Diffuse.g = p_stGlobals->hCurrentMaterial->stDiffuse.xG;
            GLI_g_stD3DMaterial.Diffuse.b = p_stGlobals->hCurrentMaterial->stDiffuse.xB;
            GLI_g_stD3DMaterial.Emissive.r = p_stGlobals->hCurrentMaterial->stAmbient.xR + GLI_g_xAddedBrightness;
            GLI_g_stD3DMaterial.Emissive.g = p_stGlobals->hCurrentMaterial->stAmbient.xG + GLI_g_xAddedBrightness;
            GLI_g_stD3DMaterial.Emissive.b = p_stGlobals->hCurrentMaterial->stAmbient.xB + GLI_g_xAddedBrightness;
        }
    }
    else
    {
        GLI_g_stD3DMaterial.Diffuse.r = 1.0f;
        GLI_g_stD3DMaterial.Diffuse.g = 1.0f;
        GLI_g_stD3DMaterial.Diffuse.b = 1.0f;
        GLI_g_stD3DMaterial.Emissive.r = 0.0f;
        GLI_g_stD3DMaterial.Emissive.g = 0.0f;
        GLI_g_stD3DMaterial.Emissive.b = 0.0f;
    }
    GLI_g_stD3DMaterial.Emissive.a = GLI_g_stD3DMaterial.Diffuse.a = p_stState->xGlobalAlpha;
    GLI_g_stD3DMaterial.Ambient = GLI_g_stD3DMaterial.Diffuse;
    if (GLI_ucGetActorIsDrawn())
    {
        short xElement = 0;

        while (p_stGlobals->p_stObj->d_xListOfElementsTypes[xElement] != GEO_C_xElementIndexedTriangles && xElement < p_stGlobals->p_stObj->xNbElements)
            xElement++;
        if (xElement < p_stGlobals->p_stObj->xNbElements && ((struct GEO_tdstElementIndexedTriangles_ *)p_stGlobals->p_stObj->d_stListOfElements[xElement])->ulMultiTextureFunction == GLI_C_ulMultiTextureLit)
        {
            GLI_g_stD3DMaterial.Diffuse.r *= 0.75f;
            GLI_g_stD3DMaterial.Diffuse.g *= 0.75f;
            GLI_g_stD3DMaterial.Diffuse.b *= 0.75f;
        }
        else
        {
            GLI_g_stD3DMaterial.Diffuse.r *= 0.5f;
            GLI_g_stD3DMaterial.Diffuse.g *= 0.5f;
            GLI_g_stD3DMaterial.Diffuse.b *= 0.5f;
        }
        GLI_g_stD3DMaterial.Emissive.r *= 0.5f;
        GLI_g_stD3DMaterial.Emissive.g *= 0.5f;
        GLI_g_stD3DMaterial.Emissive.b *= 0.5f;
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetMaterial(GLI_g_p_stD3DDevice, &GLI_g_stD3DMaterial);
    if (((*p_p_stList)->stStates.lFlags & GLI_C_lDrawStateIsApplied) && !GLI_g_bLightingIsOff)
        return;
    if ((GLI_g_p_stCurrentRLI != NULL && p_stState->ucNbLights == 0 && p_stState->ulAmbientColor == 0) || GLI_g_bLightingIsOff)
    {
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulLighting, D3DRS_LIGHTING, FALSE);
        return;
    }
    GLI_M_vSetRenderState(GLI_g_stRenderStates.ulLighting, D3DRS_LIGHTING, TRUE);
    if (GLI_g_p_stCurrentRLI != NULL)
    {
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAmbientMaterialSource, D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_COLOR1);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDiffuseMaterialSource, D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_COLOR1);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulEmissiveMaterialSource, D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAmbient, D3DRS_AMBIENT, D3DCOLOR_COLORVALUE(GLI_g_stD3DMaterial.Ambient.r, GLI_g_stD3DMaterial.Ambient.g, GLI_g_stD3DMaterial.Ambient.b, GLI_g_stD3DMaterial.Ambient.a));
    }
    else
    {
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAmbientMaterialSource, D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulDiffuseMaterialSource, D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_MATERIAL);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulEmissiveMaterialSource, D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);
        GLI_M_vSetRenderState(GLI_g_stRenderStates.ulAmbient, D3DRS_AMBIENT, p_stState->ulAmbientColor);
    }
    for (ucLight = p_stState->ucNbLights; ucLight < (unsigned long)(*p_p_stList)->stStates.lNbLightsEnabled; ucLight++)
        GLI_g_p_stD3DDevice->lpVtbl->LightEnable(GLI_g_p_stD3DDevice, ucLight, FALSE);
    memset(&stLight, 0, sizeof(stLight));   /* FIX(BUGS.md#18) */
    for (i = 0, ucLight = 0, d_p_stLight = p_stState->a8_p_stLight; i < p_stState->ucNbLights; i++, d_p_stLight++)
    {
        p_stLight = *d_p_stLight;
        p_stColor = &p_stLight->stColor;
        switch (p_stLight->lTypeOfLight)
        {
        case GLI_C_lSphericalLight:
            if (bLights)
                continue;
            stLight.Type = D3DLIGHT_POINT;
            stLight.Range = p_stLight->xFar;
            stLight.Attenuation0 = 1.0f;
            if (p_stLight->xFar > 0.0f)
            {
                stLight.Attenuation1 = 9.0f / p_stLight->xFar;
            }
            else
            {
                stLight.Attenuation1 = 0.0f;
            }
            stLight.Attenuation2 = 0.0f;
            break;
        case GLI_C_lSphericalLightNotOnActors:
            if (bLights)
            {
                GLI_g_stHalvedLightColor.xR = p_stColor->xR * 0.5f;
                GLI_g_stHalvedLightColor.xG = p_stColor->xG * 0.5f;
                GLI_g_stHalvedLightColor.xB = p_stColor->xB * 0.5f;
                p_stColor = &GLI_g_stHalvedLightColor;
            }
            p_stLight = *d_p_stLight;
            stLight.Type = D3DLIGHT_POINT;
            stLight.Range = p_stLight->xFar * 1.5f;
            stLight.Attenuation0 = 1.0f;
            stLight.Attenuation1 = 0.0f;
            stLight.Attenuation2 = 10.0f / p_stLight->xFar;
            break;
        case GLI_C_lSphericalLightByObject:
            stLight.Type = D3DLIGHT_DIRECTIONAL;
            stLight.Direction.x = p_stLight->stMatrix.stTransformMatrix.stCol_2.xX;
            stLight.Direction.y = p_stLight->stMatrix.stTransformMatrix.stCol_2.xY;
            stLight.Direction.z = p_stLight->stMatrix.stTransformMatrix.stCol_2.xZ;
            stLight.Range = (float)sqrt(FLT_MAX);
            p_stColor = &p_stLight->stBackgroundColor;
            break;
        case GLI_C_lParallelLight:
            stLight.Type = D3DLIGHT_DIRECTIONAL;
            stLight.Direction.x = p_stLight->stMatrix.stTransformMatrix.stCol_2.xX;
            stLight.Direction.y = p_stLight->stMatrix.stTransformMatrix.stCol_2.xY;
            stLight.Direction.z = p_stLight->stMatrix.stTransformMatrix.stCol_2.xZ;
            stLight.Range = (float)sqrt(FLT_MAX);
            break;
        case GLI_C_lHotSpotLight:
            stLight.Type = D3DLIGHT_SPOT;
            stLight.Falloff = 1.0f;
            stLight.Theta = p_stLight->xLittleAlpha;
            stLight.Phi = p_stLight->xBigAlpha;
            stLight.Range = p_stLight->xFar;
            stLight.Attenuation0 = p_stLight->a3_xAttenuation[0];
            stLight.Attenuation1 = p_stLight->a3_xAttenuation[1];
            stLight.Attenuation2 = p_stLight->a3_xAttenuation[2];
            stLight.Direction.x = -p_stLight->stMatrix.stTransformMatrix.stCol_0.xX;
            stLight.Direction.y = -p_stLight->stMatrix.stTransformMatrix.stCol_0.xY;
            stLight.Direction.z = -p_stLight->stMatrix.stTransformMatrix.stCol_0.xZ;
            break;
        }
        if (p_stLight->bIsPainting)
        {
            stLight.Ambient = *(D3DCOLORVALUE *)p_stColor;
            stLight.Diffuse.r = 1.0f;
            stLight.Diffuse.g = 1.0f;
            stLight.Diffuse.b = 1.0f;
            stLight.Specular.r = 1.0f;
            stLight.Specular.g = 1.0f;
            stLight.Specular.b = 1.0f;
        }
        else
        {
            memset(&stLight.Ambient, 0, sizeof(stLight.Ambient));
            stLight.Diffuse.r = p_stColor->xR * 0.5f;
            stLight.Diffuse.g = p_stColor->xG * 0.5f;
            stLight.Diffuse.b = p_stColor->xB * 0.5f;
        }
        stLight.Position.x = p_stLight->stMatrix.stTransformMatrix.stCol_3.xX;
        stLight.Position.y = p_stLight->stMatrix.stTransformMatrix.stCol_3.xY;
        stLight.Position.z = p_stLight->stMatrix.stTransformMatrix.stCol_3.xZ;
        if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetLight(GLI_g_p_stD3DDevice, ucLight, &stLight)))
        {
            Erm_M_vBreak();
        }
        if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->LightEnable(GLI_g_p_stD3DDevice, ucLight, TRUE)))
        {
            Erm_M_vBreak();
        }
        ucLight++;
    }
    GLI_DRAW_LIST->stStates.lNbLightsEnabled = p_stState->ucNbLights;
    GLI_DRAW_LIST->stStates.lFlags |= GLI_C_lDrawStateIsApplied;
}

void GLI_vKeepDrawState(void)
{
    if (!(GLI_DRAW_LIST->stStates.lFlags & GLI_C_lDrawStateIsKept))
    {
        GLI_DRAW_LIST->stStates.lNbInBlock++;
        GLI_DRAW_LIST->stStates.lFlags |= GLI_C_lDrawStateIsKept;
    }
}

void GLI_vResetDrawStates(void)
{
    struct GLI_tdstDrawList_ *p_stDrawList = GLI_DRAW_LIST;
    struct GLI_tdstDrawStateList_ *p_stList;

    p_stDrawList->stStates.lFlags = 0;
    p_stList = &p_stDrawList->stStates;
    p_stList->lCurrentBlock = 0;
    p_stList->lNbInBlock = 0;
    p_stList->p_stCurrentBlock = &p_stList->stFirstBlock;
    p_stList->p_stCurrent = p_stList->stFirstBlock.a_stState;
}

void GLI_vSetScissors(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    struct _D3DVIEWPORT8 stViewport;

    stViewport.MinZ = 0.0f;
    stViewport.MaxZ = 1.0f;
    stViewport.X = p_stVpt->dwLeftInPixForClip;
    stViewport.Y = p_stVpt->dwTopInPixForClip;
    stViewport.Width = p_stVpt->dwRightInPixForClip - p_stVpt->dwLeftInPixForClip + 1;
    stViewport.Height = p_stVpt->dwBottomInPixForClip - p_stVpt->dwTopInPixForClip + 1;
    GLI_g_p_stD3DDevice->lpVtbl->SetViewport(GLI_g_p_stD3DDevice, &stViewport);
}

void GLI_vResetCurrentElement(void)
{
    GLI_BIG_GLOBALS->xCurrentElement = 0;
}

void GLI_vDrawShadowVolume(struct MTH4D_tdstMatrix_ *p_stMatrix, struct MTH3D_tdstVector_ *d_stPoints, unsigned long ulNbPoints, struct GEO_tdstTripledIndex_ *d_stFaces, unsigned long ulNbFaces)
{
    if (GLI_g_p_stShadowVolumePoints == NULL)
        GLI_g_p_stShadowVolumePoints = GLI_p_stCreatePointBuffer(5000);
    if (ulNbPoints < 5000)
        GLI_vFillPointBuffer(GLI_g_p_stShadowVolumePoints, d_stPoints, ulNbPoints);
    else
    {
        Erm_M_vBreak();
    }
    if (GLI_g_p_stShadowVolumeFaces == NULL)
        GLI_g_p_stShadowVolumeFaces = GLI_p_stCreateFaceBuffer(5000);
    if (ulNbFaces < 5000)
        GLI_vFillFaceBuffer(GLI_g_p_stShadowVolumeFaces, (short *)d_stFaces, ulNbFaces);
    else
    {
        Erm_M_vBreak();
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, (D3DMATRIX *)p_stMatrix);
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stShadowVolumePoints, sizeof(struct MTH3D_tdstVector_));
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stShadowVolumeFaces, 0);
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, ulNbPoints, 0, ulNbFaces);
}

void GLI_vReleaseShadowVolumeBuffers(void)
{
    if (GLI_g_p_stShadowVolumePoints)
    {
        GLI_vReleaseBuffer(GLI_g_p_stShadowVolumePoints);
        GLI_g_p_stShadowVolumePoints = NULL;
    }
    if (GLI_g_p_stShadowVolumeFaces)
    {
        GLI_vReleaseBuffer((IDirect3DVertexBuffer8 *)GLI_g_p_stShadowVolumeFaces);
        GLI_g_p_stShadowVolumeFaces = NULL;
    }
}
