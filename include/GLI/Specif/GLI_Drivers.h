#ifndef __GLI_SPECIF_GLI_DRIVERS_H__
#define __GLI_SPECIF_GLI_DRIVERS_H__

/* What the engine asks of a renderer: one table of entry points for each driver (docs/RENDERER.md). The numbers are those of
   Direct3D 8, so the engine's copy of the states and the calls of the first driver are retail's. */

/* states of the driver */
enum GLI_tdeRenderState_
{
    GLI_E_StateZEnable = 7,
    GLI_E_StateShadeMode = 9,
    GLI_E_StateZWriteEnable = 14,
    GLI_E_StateAlphaTestEnable = 15,
    GLI_E_StateSrcBlend = 19,
    GLI_E_StateDestBlend = 20,
    GLI_E_StateCullMode = 22,
    GLI_E_StateZFunc = 23,
    GLI_E_StateAlphaRef = 24,
    GLI_E_StateAlphaFunc = 25,
    GLI_E_StateDitherEnable = 26,
    GLI_E_StateAlphaBlendEnable = 27,
    GLI_E_StateFogEnable = 28,
    GLI_E_StateSpecularEnable = 29,
    GLI_E_StateFogColor = 34,
    GLI_E_StateFogStart = 36,
    GLI_E_StateFogEnd = 37,
    GLI_E_StateStencilEnable = 52,
    GLI_E_StateStencilFail = 53,
    GLI_E_StateStencilZFail = 54,
    GLI_E_StateStencilPass = 55,
    GLI_E_StateStencilFunc = 56,
    GLI_E_StateStencilRef = 57,
    GLI_E_StateStencilMask = 58,
    GLI_E_StateStencilWriteMask = 59,
    GLI_E_StateClipping = 136,
    GLI_E_StateLighting = 137,
    GLI_E_StateAmbient = 139,
    GLI_E_StateFogVertexMode = 140,
    GLI_E_StateNormalizeNormals = 143,
    GLI_E_StateDiffuseMaterialSource = 145,
    GLI_E_StateAmbientMaterialSource = 147,
    GLI_E_StateEmissiveMaterialSource = 148,
    GLI_E_StateColorWriteEnable = 168,
    GLI_E_StateBlendOp = 171
};

/* states of a texture stage */
enum GLI_tdeStageState_
{
    GLI_E_StageColorOp = 1,
    GLI_E_StageColorArg1 = 2,
    GLI_E_StageColorArg2 = 3,
    GLI_E_StageAlphaOp = 4,
    GLI_E_StageAlphaArg1 = 5,
    GLI_E_StageAlphaArg2 = 6,
    GLI_E_StageTexCoordIndex = 11,
    GLI_E_StageAddressU = 13,
    GLI_E_StageAddressV = 14,
    GLI_E_StageMagFilter = 16,
    GLI_E_StageMinFilter = 17,
    GLI_E_StageMipFilter = 18,
    GLI_E_StageTextureTransformFlags = 24
};

/* GLI_E_StateSrcBlend, GLI_E_StateDestBlend */
enum GLI_tdeBlend_
{
    GLI_E_BlendZero = 1,
    GLI_E_BlendOne = 2,
    GLI_E_BlendSrcColor = 3,
    GLI_E_BlendSrcAlpha = 5,
    GLI_E_BlendInvSrcAlpha = 6,
    GLI_E_BlendDestAlpha = 7,
    GLI_E_BlendDestColor = 9
};

/* GLI_E_StateBlendOp; RevSubtract: what is there less the new */
enum GLI_tdeBlendOp_
{
    GLI_E_BlendOpAdd = 1,
    GLI_E_BlendOpRevSubtract = 3
};

/* GLI_E_StateZFunc, GLI_E_StateAlphaFunc, GLI_E_StateStencilFunc */
enum GLI_tdeCompare_
{
    GLI_E_CompareEqual = 3,
    GLI_E_CompareLessEqual = 4,
    GLI_E_CompareGreaterEqual = 7,
    GLI_E_CompareAlways = 8
};

/* GLI_E_StateCullMode: the triangles left out */
enum GLI_tdeCull_
{
    GLI_E_CullNone = 1,
    GLI_E_CullClockwise = 2,
    GLI_E_CullCounterClockwise = 3
};

/* GLI_E_StateShadeMode */
enum GLI_tdeShade_
{
    GLI_E_ShadeFlat = 1,
    GLI_E_ShadeGouraud = 2
};

/* GLI_E_StateStencilPass, GLI_E_StateStencilFail, GLI_E_StateStencilZFail */
enum GLI_tdeStencilOp_
{
    GLI_E_StencilOpKeep = 1,
    GLI_E_StencilOpReplace = 3,
    GLI_E_StencilOpIncrease = 7,
    GLI_E_StencilOpDecrease = 8
};

/* GLI_E_StateFogVertexMode */
enum GLI_tdeFog_
{
    GLI_E_FogLinear = 3
};

/* where a colour of the material comes from */
enum GLI_tdeColorSource_
{
    GLI_E_ColorSourceMaterial = 0,
    GLI_E_ColorSourceVertex = 1
};

/* GLI_E_StateColorWriteEnable, bits */
enum GLI_tdeColorWrite_
{
    GLI_E_ColorWriteRed = 1,
    GLI_E_ColorWriteGreen = 2,
    GLI_E_ColorWriteBlue = 4,
    GLI_E_ColorWriteAlpha = 8
};

/* GLI_E_StageColorOp, GLI_E_StageAlphaOp */
enum GLI_tdeTextureOp_
{
    GLI_E_OpDisable = 1,
    GLI_E_OpSelectArg1 = 2,
    GLI_E_OpSelectArg2 = 3,
    GLI_E_OpModulate = 4,
    GLI_E_OpModulate2X = 5,
    GLI_E_OpAdd = 7,
    GLI_E_OpBlendCurrentAlpha = 16
};

/* GLI_E_StageColorArg1 to GLI_E_StageAlphaArg2; Current: what the stage before made */
enum GLI_tdeTextureArg_
{
    GLI_E_ArgDiffuse = 0,
    GLI_E_ArgCurrent = 1,
    GLI_E_ArgTexture = 2
};

/* GLI_E_StageAddressU, GLI_E_StageAddressV */
enum GLI_tdeAddress_
{
    GLI_E_AddressWrap = 1,
    GLI_E_AddressClamp = 3
};

/* GLI_E_StageMinFilter, GLI_E_StageMagFilter, GLI_E_StageMipFilter */
enum GLI_tdeFilter_
{
    GLI_E_FilterNone = 0,
    GLI_E_FilterPoint = 1,
    GLI_E_FilterLinear = 2
};

/* GLI_E_StageTextureTransformFlags: coordinates behind the matrix */
enum GLI_tdeTextureTransform_
{
    GLI_E_TextureTransformDisable = 0,
    GLI_E_TextureTransformCount2 = 2
};

/* GLI_E_StageTexCoordIndex: a number of coordinates of the vertex, or made from its normal in the space of the camera */
#define GLI_C_ulCameraSpaceNormal 0x00010000

typedef struct GLI_tdstDriver_
{
    void (*vSetRenderState)(enum GLI_tdeRenderState_ eState, unsigned long ulValue);
    void (*vSetStageState)(unsigned long ulStage, enum GLI_tdeStageState_ eState, unsigned long ulValue);
} GLI_tdstDriver;

extern const GLI_tdstDriver GLI_g_stDriverD3D8;
extern const GLI_tdstDriver *GLI_g_p_stDriver;      /* the one in use */

#endif
