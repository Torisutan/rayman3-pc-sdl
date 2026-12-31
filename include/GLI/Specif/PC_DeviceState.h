#ifndef __GLI_SPECIF_PC_DEVICESTATE_H__
#define __GLI_SPECIF_PC_DEVICESTATE_H__

#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/GLI_Drivers.h"
#include "GLI/Specif/PC_DrawList.h"

#define GLI_C_lNbTextureStages	8

typedef struct GLI_tdstRenderStates_
{
    unsigned long ulSrcBlend;
    unsigned long ulDestBlend;
    MTH_tdxReal xCullMode;
    unsigned long ulAmbient;
    MTH_tdxReal xFogStart;
    MTH_tdxReal xFogEnd;
    unsigned long ulFogColor;
    unsigned long ulZFunc;
    unsigned long ulAmbientMaterialSource;
    unsigned long ulDiffuseMaterialSource;
    unsigned long ulEmissiveMaterialSource;
    unsigned long ulFogEnable;
    unsigned long ulAlphaTestEnable;
    unsigned long ulAlphaBlendEnable;
    unsigned long ulLighting;
    unsigned long ulZWriteEnable;
    unsigned long ulZEnable;
    unsigned long ulNormalizeNormals;
    unsigned long ulColorWriteEnable;
} GLI_tdstRenderStates;

typedef struct GLI_tdstTextureStage_
{
    unsigned long a6_ulState[6];
    unsigned long ulAddressU;
    unsigned long ulAddressV;
    MTH_tdxReal xTextureTransformFlags;
    MTH_tdxReal xTexCoordIndex;
    struct GLI_tdstDriverTexture_ *p_stTexture;
} GLI_tdstTextureStage;

extern GLI_tdstRenderStates GLI_g_stRenderStates;
extern GLI_tdstTextureStage GLI_g_a_stTextureStages[GLI_C_lNbTextureStages];

#define GLI_M_vSetTextureBlendState( _ulStage, _eState, _ulValue ) \
    GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[_ulStage].a6_ulState[(_eState) - 1], _ulStage, _eState, _ulValue)

#define GLI_M_vSetAddress(_lStage, _ulTextureProperties) \
    { \
        GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[_lStage].ulAddressU, (_lStage), GLI_E_StageAddressU, (unsigned long)(((_ulTextureProperties) & GLI_C_ulTextureTileU) ? GLI_E_AddressWrap : GLI_E_AddressClamp)); \
        GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[_lStage].ulAddressV, (_lStage), GLI_E_StageAddressV, (unsigned long)(((_ulTextureProperties) & GLI_C_ulTextureTileV) ? GLI_E_AddressWrap : GLI_E_AddressClamp)); \
    }

#define GLI_M_vSetCullMode( _eMode ) \
    if (GLI_g_stRenderStates.xCullMode != (float)(_eMode)) \
    { \
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateCullMode, (_eMode)); \
        GLI_g_stRenderStates.xCullMode = (float)(_eMode); \
    }

#endif
