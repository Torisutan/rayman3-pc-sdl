#ifndef __GLI_SPECIF_LIGHT_ST_H__
#define __GLI_SPECIF_LIGHT_ST_H__

#include "acp_base.h"
#include "GEO/color.h"
#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"

struct GLI_tdstZBufferForLight_ {
    int lSizeX;
    int lSizeY;
    float fCoefX;
    float fCoefY;
    int p_stZBufferMap;
    int p_stMiddleZBufferMap;
};

/* ucIsAlpha: what the light changes */
enum {
    GLI_C_ucLightColorAndAlpha = 0,
    GLI_C_ucLightAlphaOnly = 1,
    GLI_C_ucLightColorOnly = 2
};

struct GLI_tdstLight_ {
    signed char b_lOnOff;
    long bThisLightIsZBuffered;
    unsigned short lTypeOfLight;
    MTH_tdxReal xFar;
    MTH_tdxReal xNear;
    MTH_tdxReal xLittleAlpha;
    MTH_tdxReal xBigAlpha;
    MTH_tdxReal xLittleTangent;
    MTH_tdxReal xBigTangent;
    MTH_tdxReal a3_xAttenuation[3];
    struct MAT_tdstTransformation_ stMatrix;
    struct GLI_tdstZBufferForLight_ stZBuffer;
    struct GEO_tdstColor_ stColor;
    long lUnknown_AC;
    ACP_tdxBool bValid;
    unsigned char ucObjectLighted;
    ACP_tdxBool bIsPainting;
    unsigned char ucIsAlpha;
    struct MTH3D_tdstVector_ xInter_Min_Pos;
    struct MTH3D_tdstVector_ xExter_Min_Pos;
    struct MTH3D_tdstVector_ xInter_Max_Pos;
    struct MTH3D_tdstVector_ xExter_Max_Pos;
    struct MTH3D_tdstVector_ xCenterBox;
    MTH_tdxReal xRadius;
    MTH_tdxReal xIntensity_Min;
    MTH_tdxReal xIntensity_Max;
    struct GEO_tdstColor_ stBackgroundColor;
    long bCreatesShadows;
};

#endif
