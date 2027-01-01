/* GLI_FixedFunction.h : what the OpenGL and the Vulkan driver share: the states as the engine set them, and the two blocks of
   data the shaders (GliShared/shaders) read. The functions of the first part stand in the tables of both drivers. */
#ifndef __GLISHARED_GLI_FIXEDFUNCTION_H__
#define __GLISHARED_GLI_FIXEDFUNCTION_H__

#include <SDL3/SDL_surface.h>
#include "GLI/Specif/GLI_Drivers.h"

#define GLI_SHR_C_ulNbStates 256
#define GLI_SHR_C_ulNbStages 4                  /* the engine never sets more */
#define GLI_SHR_C_ulNbStageStates 32
#define GLI_SHR_C_ulNbStreams 2
#define GLI_SHR_C_ulNbLightsInShader 8

/* parts of a vertex, by their places in the shader */
enum GLI_SHR_tdeAttribute_
{
    GLI_SHR_E_Position,
    GLI_SHR_E_Normal,
    GLI_SHR_E_Color,
    GLI_SHR_E_TexCoord0,
    GLI_SHR_E_NbAttributes = GLI_SHR_E_TexCoord0 + 5
};

struct GLI_SHR_tdstAttribute_
{
    ACP_tdxBool bUsed;
    unsigned char ucNbFloats;                   /* 0: a colour, four bytes */
    unsigned int ulStream;
    unsigned int ulOffset;
};

/* what has changed since the last draw; the driver takes away what it has dealt with */
enum GLI_SHR_tdeChanged_
{
    GLI_SHR_E_ChangedStates = 1,
    GLI_SHR_E_ChangedStages = 2,
    GLI_SHR_E_ChangedTextures = 4,
    GLI_SHR_E_ChangedMatrices = 8,
    GLI_SHR_E_ChangedLights = 16,
    GLI_SHR_E_ChangedVertices = 32,
    GLI_SHR_E_ChangedViewport = 64,
    GLI_SHR_E_ChangedAll = 127
};

struct GLI_SHR_tdstStates_
{
    unsigned int ulChanged;                    /* GLI_SHR_tdeChanged_ */
    unsigned int a_ulStates[GLI_SHR_C_ulNbStates];             /* by GLI_tdeRenderState_ */
    unsigned int a_a_ulStageStates[GLI_SHR_C_ulNbStages][GLI_SHR_C_ulNbStageStates];   /* by GLI_tdeStageState_ */
    struct GLI_tdstDriverTexture_ *a_p_stTextures[GLI_SHR_C_ulNbStages];
    unsigned int a4_ulViewport[4];             /* left, top, width, height */
    unsigned int ulVertexFormat;
    struct
    {
        struct GLI_tdstDriverBuffer_ *p_stBuffer;
        unsigned int ulVertexSize;
    } a_stStreams[GLI_SHR_C_ulNbStreams];
    struct GLI_tdstDriverBuffer_ *p_stIndices;
    unsigned int ulFirstVertex;
};

/* std140, as in GLI_FixedFunction.glsl */
struct GLI_SHR_tdstDrawBlock_
{
    struct GLI_tdstMatrix_ stWorldView;
    struct GLI_tdstMatrix_ stProjection;
    struct GLI_tdstMatrix_ stNormals;           /* inverse and transposed stWorldView */
    struct GLI_tdstMatrix_ a_stTexture[GLI_SHR_C_ulNbStages];
    float a4_fViewport[4];
    int lOnScreen, lHasColor, lNormalize, lLighting;
    int lAmbientSource, lDiffuseSource, lEmissiveSource, lUnused;
    struct GEO_tdstColor_ stMaterialAmbient;
    struct GEO_tdstColor_ stMaterialDiffuse;
    struct GEO_tdstColor_ stMaterialEmissive;
    struct GEO_tdstColor_ stAmbient;
    struct GEO_tdstColor_ stFogColor;
    float fFogStart, fFogEnd, fAlphaRef, fUnused;
    int lFog, lAlphaTest, lAlphaCompare, lUnused2;
    int a_a4_lStageCoord[GLI_SHR_C_ulNbStages][4];
    int a_a4_lStageColor[GLI_SHR_C_ulNbStages][4];
    int a_a4_lStageAlpha[GLI_SHR_C_ulNbStages][4];
};

struct GLI_SHR_tdstLightBlock_
{
    int lNbLights, a3_lUnused[3];
    float a_a4_fDiffuse[GLI_SHR_C_ulNbLightsInShader][4];       /* 3: kind */
    float a_a4_fAmbient[GLI_SHR_C_ulNbLightsInShader][4];       /* 3: range */
    float a_a4_fPosition[GLI_SHR_C_ulNbLightsInShader][4];      /* 3: falloff */
    float a_a4_fDirection[GLI_SHR_C_ulNbLightsInShader][4];     /* 3: cos(theta / 2) */
    float a_a4_fShape[GLI_SHR_C_ulNbLightsInShader][4];         /* the attenuation, cos(phi / 2) */
};

extern struct GLI_SHR_tdstStates_ GLI_SHR_g_stStates;
extern struct GLI_SHR_tdstDrawBlock_ GLI_SHR_g_stDrawBlock;
extern struct GLI_SHR_tdstLightBlock_ GLI_SHR_g_stLightBlock;

/* entries of the tables */
void GLI_SHR_fn_vSetRenderState(enum GLI_tdeRenderState_ eState, unsigned int ulValue);
void GLI_SHR_fn_vSetStageState(unsigned int ulStage, enum GLI_tdeStageState_ eState, unsigned int ulValue);
void GLI_SHR_fn_vSetTransform(unsigned int eTransform, const struct GLI_tdstMatrix_ *p_stMatrix);
void GLI_SHR_fn_vSetMaterial(const struct GLI_tdstDriverMaterial_ *p_stMaterial);
void GLI_SHR_fn_vSetLight(unsigned int ulLight, const struct GLI_tdstDriverLight_ *p_stLight);
void GLI_SHR_fn_vEnableLight(unsigned int ulLight, ACP_tdxBool bOn);
void GLI_SHR_fn_vSetViewport(unsigned int ulLeft, unsigned int ulTop, unsigned int ulWidth, unsigned int ulHeight);
void GLI_SHR_fn_vSetTexture(unsigned int ulStage, struct GLI_tdstDriverTexture_ *p_stTexture);
unsigned int GLI_SHR_fn_ulCreateVertexFormat(unsigned int ulFormat);
void GLI_SHR_fn_vDeleteVertexFormat(unsigned int ulFormat);
void GLI_SHR_fn_vSetVertexFormat(unsigned int ulFormat);
void GLI_SHR_fn_vSetVertexStream(unsigned int ulStream, struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned int ulVertexSize);
void GLI_SHR_fn_vSetIndices(struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned int ulFirstVertex);

void GLI_SHR_fn_vSetPalette(unsigned int ulPalette, const struct GLI_tdstPaletteColor_ *a_stColors);
void GLI_SHR_fn_vSelectPalette(unsigned int ulPalette);
void GLI_SHR_fn_vGetCaps(struct GLI_tdstDriverCaps_ *p_stCaps);

/* for the drivers */
void GLI_SHR_fn_vSay(const char *szWhat, unsigned int ulValue);        /* into the log, not without end */
void GLI_SHR_fn_vResetStates(void);                                     /* to what Direct3D begins with */
void GLI_SHR_fn_vForgetTexture(const struct GLI_tdstDriverTexture_ *p_stTexture);       /* they are released */
void GLI_SHR_fn_vForgetBuffer(const struct GLI_tdstDriverBuffer_ *p_stBuffer);
void GLI_SHR_fn_vGetVertexParts(unsigned int ulFormat, struct GLI_SHR_tdstAttribute_ a_stParts[GLI_SHR_E_NbAttributes]);
unsigned int GLI_SHR_fn_ulGetNbVertices(enum GLI_tdePrimitive_ ePrimitive, unsigned int ulNbPrimitives);
/* brings the blocks up to date with GLI_SHR_g_stStates.ulChanged, which stays; whether something of each may be another now */
void GLI_SHR_fn_vUpdateBlocks(ACP_tdxBool *p_bDrawBlock, ACP_tdxBool *p_bLightBlock);

/* shr_textures.c */
extern unsigned int GLI_SHR_g_ulPaletteState;                          /* another number for every change, never 0 */
const struct GLI_tdstPaletteColor_ *GLI_SHR_fn_a_stGetPalette(void);    /* the one selected */
/* where a picture goes in a window: as large as possible without another shape */
void GLI_SHR_fn_vFitPicture(int iPictureWidth, int iPictureHeight, int iWidth, int iHeight, SDL_Rect *p_stPlace);
SDL_Surface *GLI_SHR_fn_p_stLoadPicture(const char *p_szFileName);      /* bmp or png -> 0xAARRGGBB; NULL when it does not work */
struct GLI_tdstPicture_ *GLI_SHR_fn_p_stReadPicture(unsigned int ulWidth, unsigned int ulHeight);    /* of the screen; NULL when it does not work */

#endif
