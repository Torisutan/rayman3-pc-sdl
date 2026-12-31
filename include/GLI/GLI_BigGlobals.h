#ifndef __GLI_GLI_BIGGLOBALS_H__
#define __GLI_GLI_BIGGLOBALS_H__

#include "HDL.h"
#include "GEO/color.h"
#include "GLI/proj.h"
#include "MTH/MTH3d.h"
#include "MAT/matsprot.h"

struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstCamera_;
struct GLI_tdstMaterial_;
struct tdstFogParams_;

#define GLI_C_lMaxVertexPerObject 5000

struct GLI_tdstAligned2DVector_ {
    MTH_tdxReal xX;
    MTH_tdxReal xY;
    MTH_tdxReal xOoZ;
    unsigned int ulPackedColor;
};

struct GLI_tdst2DUVValues_ {
    MTH_tdxReal xU;
    MTH_tdxReal xV;
};

struct GLI_tdstInternalGlobalValuesFor3dEngine_ {
    struct GLD_tdstViewportAttributes_* p_stVpt;
    struct GEO_tdstGeometricObject_* p_stObj;
    int lDrawModeMask;
    int lCurrentDrawMask;
    int GLD_RenderingCounter;
    int lClippingModeMask;
    struct MTH3D_tdstVector_ stCenterOfCurrentBoundingSphere;
    float stRadiusOfCurrentBoundingSphere;

    struct GLI_tdstAligned3DVector_ GLI_TurnedScaledDisplecedPoint[GLI_C_lMaxVertexPerObject];
    struct GLI_tdstAligned2DVector_ GLI_ScreenPoint[GLI_C_lMaxVertexPerObject];
    MTH_tdxReal GLI_aDEF_xWaterPlaneDepth[(GLI_C_lMaxVertexPerObject >> 1) - 8];
    struct GEO_tdstColor_ GLI_aDEF_stColorsRLID[GLI_C_lMaxVertexPerObject];
    struct GEO_tdstColor_ GLI_aDEF_stColorsRLIS[GLI_C_lMaxVertexPerObject];
    struct GEO_tdstColor_ GLI_aDEF_stColorsRLIA;
    struct GLI_tdst2DUVValues_ GLI_aDEF_stEnvUV[GLI_C_lMaxVertexPerObject];

    struct GEO_tdstColor_ GLI_stColorsAdd;
    struct GEO_tdstColor_ GLI_stColorsMul;
    void* p_vLightMapCoordinates;
    struct GLI_tdstTexture_* p_stLightMapTexture;
    int lLightMapIsDrawn;
    struct GLI_tdstTexture_* p_stOverLightTexture;
    struct MAT_tdstTransformation_* gs_st_CameraMatrix;
    struct MAT_tdstTransformation_* gs_st_CurrentMatrix;
    struct MAT_tdstTransformation_ gs_st_CurrentMatrixInverted;
    struct MAT_tdstTransformation_ gs_st_CurrentMatrixMultiplyedWithCameraMatrix;

    ACP_tdxHandleOfMaterial hCurrentMaterial;
    struct GLI_tdstCamera_* p_stCurrentCamera;
    int xWaterPlaneDistance;
    struct GLI_tdstAligned3DVector_ stWaterPlanNormale;
    unsigned int ulColorInitForSprite;
    struct GLI_tdstDrawList_* p_stSortedDrawList;
    struct GLI_tdstDrawList_* p_stReflectionMaskDrawList;
    struct GLI_tdstDrawList_* p_stReflectionDrawList;
    float a4_a4_fSpriteWorldMatrix[4][4];

    struct tdstFogParams_* p_stActiveFog;
    struct tdstFogParams_* p_stLastComputedFog;
    int xFogIsOn;
    int xTextureDontAcceptFog;

    int lAMirrorIsDetected;
    int bDrawMirrorSymetric;
    int lDisplayMenuIsDetected;

    MTH_tdxReal xGlobalAlpha;
    int lModifierIntensity1;
    int lModifierIntensity2;
    short xCurrentElement;
    int lActiveEffects;
    int lAllowedEffects;
};

extern struct GLI_tdstInternalGlobalValuesFor3dEngine_* GLI_BIG_GLOBALS;

/* lActiveEffects, lAllowedEffects */
#define GLI_C_lEffectLightReflection 0x01
#define GLI_C_lEffectWaterCircles    0x02
#define GLI_C_lEffectHeat            0x04
#define GLI_C_lEffectMirror          0x08
#define GLI_C_lEffectSinus           0x10
#define GLI_C_lAllEffects            0xFFFFFFFF

#define GLI_M_bIsEffectActive(_lEffect) \
    ((GLI_BIG_GLOBALS->lActiveEffects & (_lEffect)) == (_lEffect) && (GLI_BIG_GLOBALS->lAllowedEffects & (_lEffect)) == (_lEffect))

#endif
