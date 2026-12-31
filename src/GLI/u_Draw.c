#include "GLI.h"

#include "ago.h"
#include "GAM.h"
#include "SCT.h"
#include "HIE.h"
#include "MAT.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DrawList.h"
#include <math.h>

#include "MTH.h"
#include "SPO.h"
#include "GLI/Specif/PC_DrawMat.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/Init_Gli.h"

signed char g_GLI_bForceAAAColor = 0;


ACP_tdxBool fn_bDisplaySky(void *hCamSector, void *hCamera, void *p_stVpt)
{
    struct GLD_tdstViewportAttributes_ *p_stVptAttr;
    struct SECT_tdstSector_ *hSectorObject;
    struct MTH3D_tdstVector_ a3_stVector[3];
    MTH_tdxReal a4_a4_xCorner[4][4];
    MTH_tdxReal a4_a2_xUV[4][2];
    MTH_tdxReal xAlpha;
    long lSavedFog;

    p_stVptAttr = (struct GLD_tdstViewportAttributes_ *)p_stVpt;
    hSectorObject = (struct SECT_tdstSector_ *)HIE_fn_hGetSuperObjectObject((struct HIE_tdstSuperObject_ *)hCamSector);
    if (hSectorObject->pSkyVisualMaterial == NULL)
        return 0;

    MTH3D_M_vCopyVector(&a3_stVector[0], &((struct MAT_tdstTransformation_ *)hCamera)->stTransformMatrix.stCol_0);
    MTH3D_M_vCopyVector(&a3_stVector[1], &((struct MAT_tdstTransformation_ *)hCamera)->stTransformMatrix.stCol_1);
    MTH3D_M_vCopyVector(&a3_stVector[2], &((struct MAT_tdstTransformation_ *)hCamera)->stTransformMatrix.stCol_2);

    if (MTH3D_M_xGetZofVector(&a3_stVector[0]) > 0.9f)
        xAlpha = 0.0f;
    else
        xAlpha = (float)-(atan2(MTH3D_M_xGetYofVector(&a3_stVector[0]), MTH3D_M_xGetXofVector(&a3_stVector[0])) * 0.3183098861837907);

    a4_a4_xCorner[0][0] = (float)p_stVptAttr->dwClipLeftInPix;
    a4_a4_xCorner[0][1] = (float)p_stVptAttr->dwClipTopInPix;
    a4_a4_xCorner[1][0] = (float)p_stVptAttr->dwClipRightInPix;
    a4_a4_xCorner[1][1] = (float)p_stVptAttr->dwClipTopInPix;
    a4_a4_xCorner[2][0] = (float)p_stVptAttr->dwClipRightInPix;
    a4_a4_xCorner[2][1] = (float)p_stVptAttr->dwClipBottomInPix;
    a4_a4_xCorner[3][0] = (float)p_stVptAttr->dwClipLeftInPix;
    a4_a4_xCorner[3][1] = (float)p_stVptAttr->dwClipBottomInPix;

    a4_a2_xUV[0][0] = xAlpha;
    a4_a2_xUV[0][1] = MTH3D_M_xGetZofVector(&a3_stVector[2]);
    a4_a2_xUV[1][0] = xAlpha + 1.0f;
    a4_a2_xUV[1][1] = MTH3D_M_xGetZofVector(&a3_stVector[2]);
    a4_a2_xUV[2][0] = xAlpha + 1.0f;
    a4_a2_xUV[2][1] = MTH3D_M_xGetZofVector(&a3_stVector[2]) + 1.0f;
    a4_a2_xUV[3][0] = xAlpha;
    a4_a2_xUV[3][1] = MTH3D_M_xGetZofVector(&a3_stVector[2]) + 1.0f;

    GLI_vSetGlobalAlphaRatio(1.0f);

    GLI_BIG_GLOBALS->hCurrentMaterial = hSectorObject->pSkyVisualMaterial;
    GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = ~GLI_C_lIsTestingBackface;
    GLI_BIG_GLOBALS->lDrawModeMask = ~GLI_C_lIsTestingBackface;
    GLI_BIG_GLOBALS->lCurrentDrawMask = ~GLI_C_lIsTestingBackface;
    lSavedFog = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_BIG_GLOBALS->xFogIsOn = GLI_C_lFogForSky;
    GLI_vPrepareMaterial();
    GLI_vDrawScreenQuadWithUVs(a4_a4_xCorner, a4_a2_xUV);
    GLI_BIG_GLOBALS->xFogIsOn = lSavedFog;
    return 1;
}

void GLI_vDisplayFrame(struct MTH3D_tdstVector_ *pPosition,
                       struct MTH3D_tdstVector_ *pDirection,
                       MTH_tdxReal Transparency,
                       struct GLD_tdstViewportAttributes_ *_p_stViewport)
{
    MTH_tdxReal xSavedAlpha;

    xSavedAlpha = GLI_xGetGlobalAlpha();
    GLI_vSetGlobalAlpha(Transparency);

    gs_hDefaultMaterial->stAmbient.xB = 0.0f;
    gs_hDefaultMaterial->stAmbient.xG = 0.0f;
    gs_hDefaultMaterial->stAmbient.xR = 0.0f;

    GLI_vDraw2DSpriteWithPercent(
        _p_stViewport,
        pPosition->xX,  pPosition->xY,
        pDirection->xX, pDirection->xY,
        gs_hDefaultMaterial);

    GLI_vSetGlobalAlphaRatio(xSavedAlpha);
}

int GLI_vDrawWorldSpriteWithUVsOpt(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, MTH_tdxReal xSizeX, MTH_tdxReal xSizeY, MTH_tdxReal xU0, MTH_tdxReal xV0, MTH_tdxReal xU1, MTH_tdxReal xV1, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned int AnimTime)
{
    struct MTH3D_tdstVector_ stX;
    struct MTH3D_tdstVector_ stY;
    unsigned long ulColor;
    long lDrawModeMask;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = (float)AnimTime;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask = ~(GLI_C_lIsNotGrided | GLI_C_lIsTestingBackface);
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    ulColor = ((unsigned long)(unsigned char)(long)(GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;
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
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xZ = stY.xZ + stX.xZ + p_stCenter->xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xY = p_stCenter->xY - stX.xY + stY.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xY = stY.xY + p_stCenter->xY + stX.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xY = p_stCenter->xY + stX.xY - stY.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xY = p_stCenter->xY - stX.xY - stY.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = ulColor;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = xV0;
    GLI_g_ulNextSpriteVertex += 4;
    return g_bHasTextureAnimationFinished;
}

int GLI_vDrawWorldSpriteWithUVAnimation(struct GLI_tdstMaterial_ *hMaterial, struct MTH3D_tdstVector_ *p_stCenter, MTH_tdxReal xSizeX, MTH_tdxReal xSizeY, float AnimTime)
{
    struct MTH3D_tdstVector_ stX;
    struct MTH3D_tdstVector_ stY;
    unsigned long ulColor;
    long lDrawModeMask;
    unsigned long ulNbFrames, ulRow;
    MTH_tdxReal xFrame, xSpeed, xU0, xV0, xU1, xV1;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = AnimTime;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask = ~(GLI_C_lIsNotGrided | GLI_C_lIsTestingBackface);
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    ulColor = ((unsigned long)(unsigned char)(long)(GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;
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
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xY = stY.xY + p_stCenter->xY + stX.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xY = p_stCenter->xY + stX.xY - stY.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xY = p_stCenter->xY - stX.xY - stY.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = ulColor;
    ulNbFrames = (unsigned long)(MTH_tdllInteger)hMaterial->stDiffuse.xR;
    xSpeed = hMaterial->stDiffuse.xG;
    if (xSpeed == 0.0f)
        xSpeed = 0.05f;
    xFrame = (float)(unsigned long)(MTH_tdllInteger)((gs_fCoefOfMultiplicationForAnimatedTexture - AnimTime) / (g_AGO_AnimTimeScale * xSpeed) * 0.001f);
    if (xFrame >= (float)ulNbFrames)
        xFrame = (float)(ulNbFrames - 1);
    ulRow = (unsigned long)(MTH_tdllInteger)(xFrame * 0.25f);
    xV0 = ulRow * 0.25f;
    xV1 = xV0 + 0.25f;
    xU0 = ((unsigned long)(MTH_tdllInteger)xFrame - ulRow * 4) * 0.25f;
    xU1 = xU0 + 0.25f;
    xV0 = 1.0f - xV0;
    xV1 = 1.0f - xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = xV0;
    GLI_g_ulNextSpriteVertex += 4;
    return g_bHasTextureAnimationFinished;
}

int GLI_vDrawWorldSpriteWithUVsOrientedOpt(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, MTH_tdxReal xSizeX, MTH_tdxReal xSizeY, MTH_tdxReal xU0, MTH_tdxReal xV0, MTH_tdxReal xU1, MTH_tdxReal xV1, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned int AnimTime, MTH_tdxReal xAngle)
{
    struct MTH3D_tdstVector_ stX;
    struct MTH3D_tdstVector_ stY;
    unsigned long ulColor;
    long lDrawModeMask;
    struct MTH3D_tdstVector_ stRotX;
    struct MTH3D_tdstVector_ stRotY;
    MTH_tdxReal xCos, xSin;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = (float)AnimTime;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask = ~(GLI_C_lIsNotGrided | GLI_C_lIsTestingBackface);
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    ulColor = ((unsigned long)(unsigned char)(long)(GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;
    stX.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xX * xSizeX;
    stX.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xY * xSizeX;
    stX.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xZ * xSizeX;
    stY.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xX * xSizeY;
    stY.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xY * xSizeY;
    stY.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xZ * xSizeY;
    xCos = MTH_M_xCos(xAngle);
    xSin = MTH_M_xSin(xAngle);
    stRotX.xX = xCos * stX.xX - xSin * stY.xX;
    stRotX.xY = xCos * stX.xY - xSin * stY.xY;
    stRotX.xZ = xCos * stX.xZ - xSin * stY.xZ;
    stRotY.xX = xCos * stY.xX + xSin * stX.xX;
    stRotY.xY = xCos * stY.xY + xSin * stX.xY;
    stRotY.xZ = xCos * stY.xZ + xSin * stX.xZ;
    GLI_vLockSpriteVertices(4);
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xX = p_stCenter->xX + stRotY.xX + stRotX.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xX = p_stCenter->xX + stRotX.xX - stRotY.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xX = p_stCenter->xX - stRotX.xX + stRotY.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xX = p_stCenter->xX - stRotX.xX - stRotY.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xZ = p_stCenter->xZ + stRotX.xZ - stRotY.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xZ = p_stCenter->xZ - stRotX.xZ - stRotY.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xZ = p_stCenter->xZ - stRotX.xZ + stRotY.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xZ = p_stCenter->xZ + stRotY.xZ + stRotX.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].stPosition.xY = p_stCenter->xY - stRotX.xY + stRotY.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].stPosition.xY = p_stCenter->xY + stRotY.xY + stRotX.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].stPosition.xY = p_stCenter->xY + stRotX.xY - stRotY.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].stPosition.xY = p_stCenter->xY - stRotX.xY - stRotY.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].ulColor = ulColor;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 1].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 2].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNextSpriteVertex + 3].xV = xV0;
    GLI_g_ulNextSpriteVertex += 4;
    return g_bHasTextureAnimationFinished;
}
