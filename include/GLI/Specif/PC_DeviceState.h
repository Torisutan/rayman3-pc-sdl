#ifndef __GLI_SPECIF_PC_DEVICESTATE_H__
#define __GLI_SPECIF_PC_DEVICESTATE_H__

#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DrawList.h"

#define GLI_C_lNbTextureStages	8

typedef struct GLI_tdstRenderStates_
{
    unsigned long ulSrcBlend;
    unsigned long ulDestBlend;
    float xCullMode;
    unsigned long ulAmbient;
    float xFogStart;
    float xFogEnd;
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
    float xTextureTransformFlags;
    float xTexCoordIndex;
    IDirect3DTexture8 *p_stTexture;
} GLI_tdstTextureStage;

extern GLI_tdstRenderStates GLI_g_stRenderStates;
extern GLI_tdstTextureStage GLI_g_a_stTextureStages[GLI_C_lNbTextureStages];

#define GLI_M_vSetTextureBlendState( _ulStage, _eState, _ulValue ) \
    GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[_ulStage].a6_ulState[(_eState) - 1], _ulStage, _eState, _ulValue)

#define GLI_M_vSetAddress(_lStage, _ulTextureProperties) \
    if (((_ulTextureProperties) & 3) == 0) \
    { \
        GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[_lStage].ulAddressU, (_lStage), D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP); \
        GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[_lStage].ulAddressV, (_lStage), D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP); \
    } \
    else if (((_ulTextureProperties) & 3) == 1) \
    { \
        GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[_lStage].ulAddressU, (_lStage), D3DTSS_ADDRESSU, D3DTADDRESS_WRAP); \
        GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[_lStage].ulAddressV, (_lStage), D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP); \
    } \
    else if (((_ulTextureProperties) & 3) == 2) \
    { \
        GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[_lStage].ulAddressU, (_lStage), D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP); \
        GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[_lStage].ulAddressV, (_lStage), D3DTSS_ADDRESSV, D3DTADDRESS_WRAP); \
    } \
    else if (((_ulTextureProperties) & 3) == 3) \
    { \
        GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[_lStage].ulAddressU, (_lStage), D3DTSS_ADDRESSU, D3DTADDRESS_WRAP); \
        GLI_M_vSetTextureStageState(GLI_g_a_stTextureStages[_lStage].ulAddressV, (_lStage), D3DTSS_ADDRESSV, D3DTADDRESS_WRAP); \
    }

#define GLI_M_vSetCullMode( _eMode ) \
    if (GLI_g_stRenderStates.xCullMode != (float)(_eMode)) \
    { \
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_CULLMODE, (_eMode)); \
        GLI_g_stRenderStates.xCullMode = (float)(_eMode); \
    }

#endif
