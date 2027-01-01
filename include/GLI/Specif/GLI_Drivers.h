#ifndef __GLI_SPECIF_GLI_DRIVERS_H__
#define __GLI_SPECIF_GLI_DRIVERS_H__

#include "acp_base.h"
#include "GEO/color.h"
#include "MTH/MTH3d.h"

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

enum GLI_tdeTransform_
{
    GLI_E_TransformView = 2,
    GLI_E_TransformProjection = 3,
    GLI_E_TransformTexture0 = 16,       /* the coordinates of stage 0, then the other stages */
    GLI_E_TransformWorld = 256
};

/* row by row, a point is multiplied from the left: the move stands in the last row */
struct GLI_tdstMatrix_
{
    MTH_tdxReal a4_a4_x[4][4];
};

enum GLI_tdeLight_
{
    GLI_E_LightPoint = 1,
    GLI_E_LightSpot = 2,
    GLI_E_LightDirectional = 3
};

struct GLI_tdstDriverLight_
{
    enum GLI_tdeLight_ eType;
    struct GEO_tdstColor_ stDiffuse;
    struct GEO_tdstColor_ stSpecular;
    struct GEO_tdstColor_ stAmbient;
    struct MTH3D_tdstVector_ stPosition;
    struct MTH3D_tdstVector_ stDirection;
    MTH_tdxReal xRange;
    MTH_tdxReal xFalloff;
    MTH_tdxReal a3_xAttenuation[3];     /* constant, with the distance, with its square */
    MTH_tdxReal xTheta;                 /* a spot is full inside this angle */
    MTH_tdxReal xPhi;                   /* and dark outside this one */
};

struct GLI_tdstDriverMaterial_
{
    struct GEO_tdstColor_ stDiffuse;
    struct GEO_tdstColor_ stAmbient;
    struct GEO_tdstColor_ stSpecular;
    struct GEO_tdstColor_ stEmissive;
    MTH_tdxReal xPower;
};

/* formats of textures and of the screen; the digits are the bits of alpha, red, green and blue */
enum GLI_tdeTextureFormat_
{
    GLI_E_FormatNone = 0,
    GLI_E_Format888 = 20,
    GLI_E_Format8888 = 21,
    GLI_E_FormatX888 = 22,                      /* 32 bits, 8 of them without a use */
    GLI_E_Format565 = 23,
    GLI_E_Format1555 = 25,
    GLI_E_Format4444 = 26,
    GLI_E_FormatPalette = 41,                   /* 8 bits, a colour of the palette selected */
    GLI_E_FormatDXT1 = 0x31545844,
    GLI_E_FormatDXT3 = 0x33545844
};

#define GLI_C_ulNbColorsOfPalette 256

struct GLI_tdstPaletteColor_
{
    unsigned char ucRed, ucGreen, ucBlue, ucAlpha;
};

/* a picture of the engine's own, line by line from the top without gaps: loading screens, the picture a fade begins with, shots */
struct GLI_tdstPicture_
{
    unsigned int ulWidth, ulHeight;
    enum GLI_tdeTextureFormat_ eFormat;         /* GLI_E_Format565 or GLI_E_Format8888 */
    unsigned char ucBitsPerPixel;
    unsigned char *p_ucPixels;
};

/* what a vertex holds, one after the other in this order; the pairs of texture coordinates are counted from bit 8 on */
enum GLI_tdeVertexFormat_
{
    GLI_E_VertexPosition = 0x002,
    GLI_E_VertexScreenPosition = 0x004,         /* on the screen already: x, y, z and 1/w */
    GLI_E_VertexNormal = 0x010,
    GLI_E_VertexColor = 0x040,
    GLI_E_VertexTex1 = 0x100,
    GLI_E_VertexTex2 = 0x200,
    GLI_E_VertexTex3 = 0x300,
    GLI_E_VertexTex4 = 0x400,
    GLI_E_VertexTex5 = 0x500,
    /* only for ulCreateVertexFormat */
    GLI_E_VertexColorInStream1 = 0x10000,
    GLI_E_VertexTexInStream1 = 0x20000
};
#define GLI_C_ulVertexTexCountMask 0xf00
#define GLI_C_ulVertexTexCountShift 8

enum GLI_tdePrimitive_
{
    GLI_E_TriangleList = 4,
    GLI_E_TriangleStrip = 5,
    GLI_E_TriangleFan = 6
};

/* what becomes of the contents of a buffer that is locked */
enum GLI_tdeLock_
{
    GLI_E_LockKeep = 0,
    GLI_E_LockReadOnly = 0x10,
    GLI_E_LockNoOverwrite = 0x1000,             /* nothing is changed that has been drawn */
    GLI_E_LockDiscard = 0x2000                  /* all of it is written anew */
};

/* what vClear makes empty */
enum GLI_tdeClear_
{
    GLI_E_ClearTarget = 1,
    GLI_E_ClearZBuffer = 2,
    GLI_E_ClearStencil = 4
};

/* what the game asks for and what it gets */
struct GLI_tdstDriverDevice_
{
    unsigned int ulAdapter;                    /* number of the graphics card */
    unsigned int ulWidth;
    unsigned int ulHeight;
    int lBitsPerPixel;                         /* in a window the driver replaces it by that of the desktop */
    ACP_tdxBool bFullScreen;
    ACP_tdxBool bTnL;                           /* the card transforms and lights the vertices */
    ACP_tdxBool bHasStencil;                    /* set by the driver */
};

struct GLI_tdstDriverCaps_
{
    unsigned int ulRefreshRate;                /* of the monitor, 0: not known */
    unsigned int ulMaxStreams;
    ACP_tdxBool bMipMapping;
    ACP_tdxBool bCanEndStages;                  /* GLI_E_OpDisable; the reflections of light and the heat ask for it */
    ACP_tdxBool bCanAddSignedAndSubtract;       /* for the water circles */
};

/* only the driver knows what is in them */
struct GLI_tdstDriverTexture_;
struct GLI_tdstDriverBuffer_;                   /* vertices or indices of 16 bits */

/* what the window has to be made for */
enum GLI_tdeWindow_
{
    GLI_E_WindowAny,
    GLI_E_WindowOpenGL,
    GLI_E_WindowVulkan
};

typedef struct GLI_tdstDriver_
{
    const char *szName;                         /* in Ubi.ini: Renderer */
    enum GLI_tdeWindow_ eWindow;

    ACP_tdxBool (*bCreateDevice)(struct GLI_tdstDriverDevice_ *p_stDevice);
    void (*vReleaseDevice)(void);
    void (*vGetCaps)(struct GLI_tdstDriverCaps_ *p_stCaps);
    void (*vClear)(unsigned int ulClear, unsigned int ulColor, MTH_tdxReal xZ, unsigned int ulStencil);     /* ulClear: GLI_tdeClear_, ulColor: 0xAARRGGBB */
    void (*vShowPicture)(void);                 /* the picture is finished, the next one begins */

    void (*vSetRenderState)(enum GLI_tdeRenderState_ eState, unsigned int ulValue);
    void (*vSetStageState)(unsigned int ulStage, enum GLI_tdeStageState_ eState, unsigned int ulValue);
    void (*vSetTransform)(unsigned int eTransform, const struct GLI_tdstMatrix_ *p_stMatrix);
    void (*vSetMaterial)(const struct GLI_tdstDriverMaterial_ *p_stMaterial);
    void (*vSetLight)(unsigned int ulLight, const struct GLI_tdstDriverLight_ *p_stLight);
    void (*vEnableLight)(unsigned int ulLight, ACP_tdxBool bOn);
    void (*vSetViewport)(unsigned int ulLeft, unsigned int ulTop, unsigned int ulWidth, unsigned int ulHeight);

    enum GLI_tdeTextureFormat_ (*eGetScreenFormat)(void);
    ACP_tdxBool (*bIsTextureFormatSupported)(enum GLI_tdeTextureFormat_ eFormat);
    /* these three give NULL when it does not work */
    struct GLI_tdstDriverTexture_ *(*p_stCreateTexture)(unsigned int ulWidth, unsigned int ulHeight, unsigned int ulNbLevels, enum GLI_tdeTextureFormat_ eFormat);
    struct GLI_tdstDriverTexture_ *(*p_stCreateRenderTexture)(unsigned int ulWidth, unsigned int ulHeight);     /* as the screen, with depth; one at a time */
    struct GLI_tdstDriverTexture_ *(*p_stLoadTextureFromFile)(const char *p_szFileName, unsigned int *p_ulWidth, unsigned int *p_ulHeight);
    void (*vReleaseTexture)(struct GLI_tdstDriverTexture_ *p_stTexture);
    /* one level, converted to the format of the texture; ulPitch: bytes of a line */
    void (*vCopyInTexture)(struct GLI_tdstDriverTexture_ *p_stTexture, unsigned int ulLevel, const void *p_vPixels, unsigned int ulPitch, enum GLI_tdeTextureFormat_ eFormat);
    /* the first level, what was in it is still there; NULL when it does not work */
    void *(*p_vLockTexture)(struct GLI_tdstDriverTexture_ *p_stTexture, int *p_lPitch);
    void (*vUnlockTexture)(struct GLI_tdstDriverTexture_ *p_stTexture);
    void (*vSetTexture)(unsigned int ulStage, struct GLI_tdstDriverTexture_ *p_stTexture);
    void (*vSetPalette)(unsigned int ulPalette, const struct GLI_tdstPaletteColor_ *a_stColors);
    void (*vSelectPalette)(unsigned int ulPalette);
    ACP_tdxBool (*bBeginRenderInTexture)(struct GLI_tdstDriverTexture_ *p_stTexture);
    void (*vEndRenderInTexture)(void);

    /* bCanBeRead: the game reads it again. Both give NULL when it does not work. */
    struct GLI_tdstDriverBuffer_ *(*p_stCreateVertexBuffer)(unsigned int ulSize, unsigned int ulFormat, ACP_tdxBool bCanBeRead);
    struct GLI_tdstDriverBuffer_ *(*p_stCreateIndexBuffer)(unsigned int ulSize, ACP_tdxBool bCanBeRead);
    void (*vReleaseBuffer)(struct GLI_tdstDriverBuffer_ *p_stBuffer);
    unsigned int (*ulGetBufferSize)(struct GLI_tdstDriverBuffer_ *p_stBuffer);
    /* ulSize 0: up to the end; NULL when it does not work */
    void *(*p_vLockBuffer)(struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned int ulOffset, unsigned int ulSize, enum GLI_tdeLock_ eLock);
    ACP_tdxBool (*bUnlockBuffer)(struct GLI_tdstDriverBuffer_ *p_stBuffer);

    /* a format that takes something from the second stream; 0 when it does not work */
    unsigned int (*ulCreateVertexFormat)(unsigned int ulFormat);
    void (*vDeleteVertexFormat)(unsigned int ulFormat);
    void (*vSetVertexFormat)(unsigned int ulFormat);       /* GLI_tdeVertexFormat_ or one from ulCreateVertexFormat */
    void (*vSetVertexStream)(unsigned int ulStream, struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned int ulVertexSize);
    void (*vSetIndices)(struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned int ulFirstVertex);     /* the vertex that index 0 means */
    void (*vDrawPrimitives)(enum GLI_tdePrimitive_ ePrimitive, unsigned int ulFirstVertex, unsigned int ulNbPrimitives);
    void (*vDrawIndexedPrimitives)(enum GLI_tdePrimitive_ ePrimitive, unsigned int ulNbVertices, unsigned int ulFirstIndex, unsigned int ulNbPrimitives);

    /* stretched into a rectangle of the picture being drawn */
    void (*vDrawPicture)(const struct GLI_tdstPicture_ *p_stPicture, int lLeft, int lTop, int lRight, int lBottom);
    /* the picture being drawn, stretched into a rectangle of p_stPicture */
    ACP_tdxBool (*bReadDrawnPicture)(struct GLI_tdstPicture_ *p_stPicture, int lLeft, int lTop, int lRight, int lBottom);
    /* a new picture of what the player sees; NULL when it does not work */
    struct GLI_tdstPicture_ *(*p_stGetShownPicture)(void);
} GLI_tdstDriver;

/* the colours of vertices and states: 0xAARRGGBB */
#define GLI_M_ulDriverColor(ulAlpha, ulRed, ulGreen, ulBlue) \
    ((((unsigned int)(ulAlpha) & 0xFF) << 24) | (((ulRed) & 0xFF) << 16) | (((ulGreen) & 0xFF) << 8) | ((ulBlue) & 0xFF))

extern const GLI_tdstDriver GLI_g_stDriverD3D8;
extern const GLI_tdstDriver GLI_g_stDriverGL3;      /* GliGL3vf.dll/ */
#ifdef GLI_VULKAN
extern const GLI_tdstDriver GLI_g_stDriverVK;       /* GliVKvf.dll/ */
#endif
extern const GLI_tdstDriver *GLI_g_p_stDriver;      /* the one in use */
void GLI_fn_vSelectDriver(const char *szName);      /* before the window is made; a name nobody has changes nothing */
const GLI_tdstDriver *GLI_fn_p_stGetDriverAfter(const GLI_tdstDriver *p_stDriver);      /* the first after the last */
const GLI_tdstDriver *GLI_fn_p_stGetNextDriver(void);       /* the one after the one in use */

#endif
