/* gl_draw.c : the states of Direct3D 8 without programs, brought to OpenGL before each draw */
#include <math.h>
#include <string.h>
#include "GliGL3vf/GliGL3vf.h"
#include "GliGL3vf/GLI_Shaders.h"

#define C_ulNbStates 256
#define C_ulNbStages 4                          /* the engine never sets more */
#define C_ulNbStageStates 32
#define C_ulNbStreams 2
#define C_ulNbLights 64                         /* numbers the engine may give */
#define C_ulNbLightsInShader 8

enum
{
    E_Position, E_Normal, E_Color, E_TexCoord0, E_NbAttributes = E_TexCoord0 + 5
};

/* what has changed since the last draw */
#define C_ulStates 1
#define C_ulStages 2
#define C_ulTextures 4
#define C_ulMatrices 8
#define C_ulLights 16
#define C_ulVertices 32
#define C_ulViewport 64
#define C_ulAll 127

#define GLI_GL3_M_UNIFORMS \
    M(OnScreen) M(HasColor) M(Viewport) M(WorldView) M(Projection) M(Normals) M(Normalize) M(Lighting) M(ColorSource) \
    M(MaterialAmbient) M(MaterialDiffuse) M(MaterialEmissive) M(Ambient) M(NbLights) M(LightDiffuse) M(LightAmbient) \
    M(LightPosition) M(LightDirection) M(LightShape) M(LightTheta) M(StageCoord) M(TextureMatrix) M(StageColor) M(StageAlpha) \
    M(Fog) M(FogColor) M(FogRange) M(AlphaTest) M(AlphaRef)

#define M(Name) GLint i##Name;
static struct
{
    GLI_GL3_M_UNIFORMS
} gs_stUniforms;
#undef M

static unsigned long gs_ulChanged;
static unsigned long gs_a_ulStates[C_ulNbStates];
static unsigned long gs_a_a_ulStageStates[C_ulNbStages][C_ulNbStageStates];
static struct GLI_tdstDriverTexture_ *gs_a_p_stTextures[C_ulNbStages];
static GLuint gs_a_uiSamplers[C_ulNbStages];
static struct GLI_tdstMatrix_ gs_stWorld, gs_stView, gs_stProjection, gs_a_stTextureMatrices[C_ulNbStages];
static struct GLI_tdstDriverMaterial_ gs_stMaterial;
static struct GLI_tdstDriverLight_ gs_a_stLights[C_ulNbLights];
static ACP_tdxBool gs_a_bLightIsOn[C_ulNbLights];
static unsigned long gs_a4_ulViewport[4];
static unsigned long gs_ulFormat;
static struct
{
    const struct GLI_tdstDriverBuffer_ *p_stBuffer;
    unsigned long ulVertexSize;
} gs_a_stStreams[C_ulNbStreams];
static const struct GLI_tdstDriverBuffer_ *gs_p_stIndices;
static unsigned long gs_ulFirstVertex;

static void fn_vSay(const char *szWhat, unsigned long ulValue)
{
    static int s_iNb = 0;

    if (s_iNb++ < 50)
        SDL_LogError(SDL_LOG_CATEGORY_RENDER, "OpenGL driver: %s %lu", szWhat, ulValue);
}

static GLuint fn_uiCompile(GLenum eType, const char *szShader)
{
    const char *a2_szSource[2];
    char szLog[1024];
    GLuint uiShader = M_GL(CreateShader)(eType);
    GLint iDone = 0;

    a2_szSource[0] = "#version 330 core\n";
    a2_szSource[1] = szShader;
    M_GL(ShaderSource)(uiShader, 2, a2_szSource, NULL);
    M_GL(CompileShader)(uiShader);
    M_GL(GetShaderiv)(uiShader, GL_COMPILE_STATUS, &iDone);
    if (iDone)
        return uiShader;
    M_GL(GetShaderInfoLog)(uiShader, sizeof(szLog), NULL, szLog);
    SDL_LogError(SDL_LOG_CATEGORY_RENDER, "shader: %s", szLog);
    return 0;
}

static void fn_vSetIdentity(struct GLI_tdstMatrix_ *p_stMatrix)
{
    int i;

    memset(p_stMatrix, 0, sizeof(*p_stMatrix));
    for (i = 0; i < 4; i++)
        p_stMatrix->a4_a4_x[i][i] = 1.0f;
}

/* what Direct3D begins with, as far as the engine relies on it */
static void fn_vResetStates(void)
{
    static const unsigned long a_a2_ulStates[][2] =
    {
        { GLI_E_StateZEnable, TRUE }, { GLI_E_StateShadeMode, GLI_E_ShadeGouraud }, { GLI_E_StateZWriteEnable, TRUE },
        { GLI_E_StateSrcBlend, GLI_E_BlendOne }, { GLI_E_StateDestBlend, GLI_E_BlendZero }, { GLI_E_StateCullMode, GLI_E_CullCounterClockwise },
        { GLI_E_StateZFunc, GLI_E_CompareLessEqual }, { GLI_E_StateAlphaFunc, GLI_E_CompareAlways }, { GLI_E_StateStencilFail, GLI_E_StencilOpKeep },
        { GLI_E_StateStencilZFail, GLI_E_StencilOpKeep }, { GLI_E_StateStencilPass, GLI_E_StencilOpKeep }, { GLI_E_StateStencilFunc, GLI_E_CompareAlways },
        { GLI_E_StateStencilMask, 0xFFFFFFFF }, { GLI_E_StateStencilWriteMask, 0xFFFFFFFF }, { GLI_E_StateLighting, TRUE },
        { GLI_E_StateDiffuseMaterialSource, GLI_E_ColorSourceVertex }, { GLI_E_StateColorWriteEnable, 0xF }, { GLI_E_StateBlendOp, GLI_E_BlendOpAdd }
    };
    unsigned long i;

    memset(gs_a_ulStates, 0, sizeof(gs_a_ulStates));
    for (i = 0; i < SDL_arraysize(a_a2_ulStates); i++)
        gs_a_ulStates[a_a2_ulStates[i][0]] = a_a2_ulStates[i][1];
    memset(gs_a_a_ulStageStates, 0, sizeof(gs_a_a_ulStageStates));
    for (i = 0; i < C_ulNbStages; i++)
    {
        unsigned long *a_ul = gs_a_a_ulStageStates[i];

        a_ul[GLI_E_StageColorOp] = i == 0 ? GLI_E_OpModulate : GLI_E_OpDisable;
        a_ul[GLI_E_StageAlphaOp] = i == 0 ? GLI_E_OpSelectArg1 : GLI_E_OpDisable;
        a_ul[GLI_E_StageColorArg1] = a_ul[GLI_E_StageAlphaArg1] = GLI_E_ArgTexture;
        a_ul[GLI_E_StageColorArg2] = a_ul[GLI_E_StageAlphaArg2] = GLI_E_ArgCurrent;
        a_ul[GLI_E_StageTexCoordIndex] = i;
        a_ul[GLI_E_StageAddressU] = a_ul[GLI_E_StageAddressV] = GLI_E_AddressWrap;
        a_ul[GLI_E_StageMagFilter] = a_ul[GLI_E_StageMinFilter] = GLI_E_FilterPoint;
        fn_vSetIdentity(&gs_a_stTextureMatrices[i]);
    }
    fn_vSetIdentity(&gs_stWorld);
    fn_vSetIdentity(&gs_stView);
    fn_vSetIdentity(&gs_stProjection);
    memset(gs_a_p_stTextures, 0, sizeof(gs_a_p_stTextures));
    memset(gs_a_bLightIsOn, 0, sizeof(gs_a_bLightIsOn));
    memset(gs_a_stStreams, 0, sizeof(gs_a_stStreams));
    gs_p_stIndices = NULL;
    gs_ulFormat = 0;
    gs_ulChanged = C_ulAll;
}

ACP_tdxBool GLI_GL3_fn_bInitDraw(void)
{
    static const char *const a_szAttributes[E_NbAttributes] =
    {
        "a_Position", "a_Normal", "a_Color", "a_TexCoord0", "a_TexCoord1", "a_TexCoord2", "a_TexCoord3", "a_TexCoord4"
    };
    GLuint uiProgram, uiVertices, uiPixels, uiArray;
    GLint iDone = 0;
    char szName[16], szLog[1024];
    int i;

    uiVertices = fn_uiCompile(GL_VERTEX_SHADER, gs_szVertexShader);
    uiPixels = fn_uiCompile(GL_FRAGMENT_SHADER, gs_szPixelShader);
    if (uiVertices == 0 || uiPixels == 0)
        return FALSE;
    uiProgram = M_GL(CreateProgram)();
    M_GL(AttachShader)(uiProgram, uiVertices);
    M_GL(AttachShader)(uiProgram, uiPixels);
    for (i = 0; i < E_NbAttributes; i++)
        M_GL(BindAttribLocation)(uiProgram, i, a_szAttributes[i]);
    M_GL(LinkProgram)(uiProgram);
    M_GL(DeleteShader)(uiVertices);
    M_GL(DeleteShader)(uiPixels);
    M_GL(GetProgramiv)(uiProgram, GL_LINK_STATUS, &iDone);
    if (!iDone)
    {
        M_GL(GetProgramInfoLog)(uiProgram, sizeof(szLog), NULL, szLog);
        SDL_LogError(SDL_LOG_CATEGORY_RENDER, "shaders: %s", szLog);
        return FALSE;
    }
    M_GL(UseProgram)(uiProgram);
#define M(Name) gs_stUniforms.i##Name = M_GL(GetUniformLocation)(uiProgram, "u_" #Name);
    GLI_GL3_M_UNIFORMS
#undef M
    M_GL(GenSamplers)(C_ulNbStages, gs_a_uiSamplers);
    for (i = 0; i < C_ulNbStages; i++)
    {
        SDL_snprintf(szName, sizeof(szName), "u_Texture%d", i);
        M_GL(Uniform1i)(M_GL(GetUniformLocation)(uiProgram, szName), i);
        M_GL(BindSampler)(i, gs_a_uiSamplers[i]);
    }
    M_GL(GenVertexArrays)(1, &uiArray);
    M_GL(BindVertexArray)(uiArray);
    M_GL(FrontFace)(GL_CCW);                    /* clockwise to the player: the first line is the top one */
    M_GL(Disable)(GL_DITHER);
    fn_vResetStates();
    return TRUE;
}

void GLI_GL3_fn_vSetRenderState(enum GLI_tdeRenderState_ eState, unsigned long ulValue)
{
    gs_a_ulStates[eState] = ulValue;
    gs_ulChanged |= C_ulStates;
}

void GLI_GL3_fn_vSetStageState(unsigned long ulStage, enum GLI_tdeStageState_ eState, unsigned long ulValue)
{
    if (ulStage < C_ulNbStages)
    {
        gs_a_a_ulStageStates[ulStage][eState] = ulValue;
        gs_ulChanged |= C_ulStages;
    }
    else if (eState == GLI_E_StageColorOp && ulValue != GLI_E_OpDisable)
        fn_vSay("no texture stage", ulStage);
}

void GLI_GL3_fn_vSetTransform(unsigned long eTransform, const struct GLI_tdstMatrix_ *p_stMatrix)
{
    gs_ulChanged |= C_ulMatrices;
    if (eTransform == GLI_E_TransformWorld)
        gs_stWorld = *p_stMatrix;
    else if (eTransform == GLI_E_TransformView)
    {
        gs_stView = *p_stMatrix;
        gs_ulChanged |= C_ulLights;
    }
    else if (eTransform == GLI_E_TransformProjection)
        gs_stProjection = *p_stMatrix;
    else if (eTransform - GLI_E_TransformTexture0 < C_ulNbStages)
        gs_a_stTextureMatrices[eTransform - GLI_E_TransformTexture0] = *p_stMatrix;
}

void GLI_GL3_fn_vSetMaterial(const struct GLI_tdstDriverMaterial_ *p_stMaterial)
{
    gs_stMaterial = *p_stMaterial;
    gs_ulChanged |= C_ulStates;
}

void GLI_GL3_fn_vSetLight(unsigned long ulLight, const struct GLI_tdstDriverLight_ *p_stLight)
{
    if (ulLight >= C_ulNbLights)
    {
        fn_vSay("no light", ulLight);
        return;
    }
    gs_a_stLights[ulLight] = *p_stLight;
    gs_ulChanged |= C_ulLights;
}

void GLI_GL3_fn_vEnableLight(unsigned long ulLight, ACP_tdxBool bOn)
{
    if (ulLight >= C_ulNbLights)
        return;
    gs_a_bLightIsOn[ulLight] = bOn;
    gs_ulChanged |= C_ulLights;
}

void GLI_GL3_fn_vSetViewport(unsigned long ulLeft, unsigned long ulTop, unsigned long ulWidth, unsigned long ulHeight)
{
    gs_a4_ulViewport[0] = ulLeft;
    gs_a4_ulViewport[1] = ulTop;
    gs_a4_ulViewport[2] = ulWidth;
    gs_a4_ulViewport[3] = ulHeight;
    gs_ulChanged |= C_ulViewport;
}

void GLI_GL3_fn_vSetTexture(unsigned long ulStage, struct GLI_tdstDriverTexture_ *p_stTexture)
{
    if (ulStage >= C_ulNbStages)
        return;
    gs_a_p_stTextures[ulStage] = p_stTexture;
    gs_ulChanged |= C_ulTextures;
}

/* it is released; NULL: only another one was bound meanwhile */
void GLI_GL3_fn_vForgetTexture(const struct GLI_tdstDriverTexture_ *p_stTexture)
{
    int i;

    for (i = 0; p_stTexture != NULL && i < C_ulNbStages; i++)
        if (gs_a_p_stTextures[i] == p_stTexture)
            gs_a_p_stTextures[i] = NULL;
    gs_ulChanged |= C_ulTextures;
}

void GLI_GL3_fn_vSetVertexFormat(unsigned long ulFormat)
{
    gs_ulFormat = ulFormat;
    gs_ulChanged |= C_ulVertices;
}

void GLI_GL3_fn_vSetVertexStream(unsigned long ulStream, struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned long ulVertexSize)
{
    if (ulStream >= C_ulNbStreams)
        return;
    gs_a_stStreams[ulStream].p_stBuffer = p_stBuffer;
    gs_a_stStreams[ulStream].ulVertexSize = ulVertexSize;
    gs_ulChanged |= C_ulVertices;
}

void GLI_GL3_fn_vSetIndices(struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned long ulFirstVertex)
{
    if (gs_p_stIndices != p_stBuffer)
        gs_ulChanged |= C_ulVertices;
    gs_p_stIndices = p_stBuffer;
    gs_ulFirstVertex = ulFirstVertex;
}

void GLI_GL3_fn_vForgetBuffer(const struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    int i;

    for (i = 0; i < C_ulNbStreams; i++)
        if (gs_a_stStreams[i].p_stBuffer == p_stBuffer)
            gs_a_stStreams[i].p_stBuffer = NULL;
    if (gs_p_stIndices == p_stBuffer)
        gs_p_stIndices = NULL;
    gs_ulChanged |= C_ulVertices;
}

static GLenum fn_eGetCompare(unsigned long eCompare)
{
    return GL_NEVER + eCompare - 1;             /* the same order */
}

static GLenum fn_eGetBlend(unsigned long eBlend)
{
    switch (eBlend)
    {
    case GLI_E_BlendZero: return GL_ZERO;
    case GLI_E_BlendOne: return GL_ONE;
    case GLI_E_BlendSrcColor: return GL_SRC_COLOR;
    case GLI_E_BlendSrcAlpha: return GL_SRC_ALPHA;
    case GLI_E_BlendInvSrcAlpha: return GL_ONE_MINUS_SRC_ALPHA;
    case GLI_E_BlendDestAlpha: return GL_DST_ALPHA;
    case GLI_E_BlendDestColor: return GL_DST_COLOR;
    }
    fn_vSay("no blending", eBlend);
    return GL_ONE;
}

static GLenum fn_eGetStencilOp(unsigned long eOp)
{
    switch (eOp)
    {
    case GLI_E_StencilOpKeep: return GL_KEEP;
    case GLI_E_StencilOpReplace: return GL_REPLACE;
    case GLI_E_StencilOpIncrease: return GL_INCR_WRAP;
    case GLI_E_StencilOpDecrease: return GL_DECR_WRAP;
    }
    fn_vSay("no stencil operation", eOp);
    return GL_KEEP;
}

static void fn_vSwitch(GLenum eWhat, unsigned long bOn)
{
    if (bOn)
        M_GL(Enable)(eWhat);
    else
        M_GL(Disable)(eWhat);
}

static void fn_vSendColor(GLint iWhere, unsigned long ulColor)
{
    GLfloat a4_f[4];

    a4_f[0] = ((ulColor >> 16) & 0xFF) / 255.0f;
    a4_f[1] = ((ulColor >> 8) & 0xFF) / 255.0f;
    a4_f[2] = (ulColor & 0xFF) / 255.0f;
    a4_f[3] = (ulColor >> 24) / 255.0f;
    M_GL(Uniform4fv)(iWhere, 1, a4_f);
}

static void fn_vSendInts(GLint iWhere, GLint i0, GLint i1, GLint i2)
{
    GLint a4_i[4];

    a4_i[0] = i0;
    a4_i[1] = i1;
    a4_i[2] = i2;
    a4_i[3] = 0;
    M_GL(Uniform4iv)(iWhere, 1, a4_i);
}

static void fn_vSendStates(void)
{
    const unsigned long *a_ul = gs_a_ulStates;
    GLfloat a4_f[4] = { 0.0f };

    fn_vSwitch(GL_DEPTH_TEST, a_ul[GLI_E_StateZEnable]);
    M_GL(DepthMask)(a_ul[GLI_E_StateZWriteEnable] != 0);
    M_GL(DepthFunc)(fn_eGetCompare(a_ul[GLI_E_StateZFunc]));
    fn_vSwitch(GL_BLEND, a_ul[GLI_E_StateAlphaBlendEnable]);
    if (a_ul[GLI_E_StateAlphaBlendEnable])
    {
        M_GL(BlendFunc)(fn_eGetBlend(a_ul[GLI_E_StateSrcBlend]), fn_eGetBlend(a_ul[GLI_E_StateDestBlend]));
        M_GL(BlendEquation)(a_ul[GLI_E_StateBlendOp] == GLI_E_BlendOpRevSubtract ? GL_FUNC_REVERSE_SUBTRACT : GL_FUNC_ADD);
    }
    fn_vSwitch(GL_CULL_FACE, a_ul[GLI_E_StateCullMode] != GLI_E_CullNone);
    M_GL(CullFace)(a_ul[GLI_E_StateCullMode] == GLI_E_CullClockwise ? GL_FRONT : GL_BACK);
    M_GL(ColorMask)((a_ul[GLI_E_StateColorWriteEnable] & GLI_E_ColorWriteRed) != 0, (a_ul[GLI_E_StateColorWriteEnable] & GLI_E_ColorWriteGreen) != 0,
                    (a_ul[GLI_E_StateColorWriteEnable] & GLI_E_ColorWriteBlue) != 0, (a_ul[GLI_E_StateColorWriteEnable] & GLI_E_ColorWriteAlpha) != 0);
    fn_vSwitch(GL_STENCIL_TEST, a_ul[GLI_E_StateStencilEnable]);
    M_GL(StencilMask)(a_ul[GLI_E_StateStencilWriteMask]);
    if (a_ul[GLI_E_StateStencilEnable])
    {
        M_GL(StencilFunc)(fn_eGetCompare(a_ul[GLI_E_StateStencilFunc]), a_ul[GLI_E_StateStencilRef], a_ul[GLI_E_StateStencilMask]);
        M_GL(StencilOp)(fn_eGetStencilOp(a_ul[GLI_E_StateStencilFail]), fn_eGetStencilOp(a_ul[GLI_E_StateStencilZFail]), fn_eGetStencilOp(a_ul[GLI_E_StateStencilPass]));
    }
    M_GL(Uniform1i)(gs_stUniforms.iNormalize, a_ul[GLI_E_StateNormalizeNormals] != 0);
    M_GL(Uniform1i)(gs_stUniforms.iLighting, a_ul[GLI_E_StateLighting] != 0);
    fn_vSendColor(gs_stUniforms.iAmbient, a_ul[GLI_E_StateAmbient]);
    M_GL(Uniform4fv)(gs_stUniforms.iMaterialAmbient, 1, &gs_stMaterial.stAmbient.xR);
    M_GL(Uniform4fv)(gs_stUniforms.iMaterialDiffuse, 1, &gs_stMaterial.stDiffuse.xR);
    M_GL(Uniform4fv)(gs_stUniforms.iMaterialEmissive, 1, &gs_stMaterial.stEmissive.xR);
    M_GL(Uniform1i)(gs_stUniforms.iFog, a_ul[GLI_E_StateFogEnable] != 0);
    fn_vSendColor(gs_stUniforms.iFogColor, a_ul[GLI_E_StateFogColor]);
    memcpy(&a4_f[0], &a_ul[GLI_E_StateFogStart], sizeof(a4_f[0]));
    memcpy(&a4_f[1], &a_ul[GLI_E_StateFogEnd], sizeof(a4_f[1]));
    M_GL(Uniform4fv)(gs_stUniforms.iFogRange, 1, a4_f);
    fn_vSendInts(gs_stUniforms.iAlphaTest, a_ul[GLI_E_StateAlphaTestEnable] != 0, a_ul[GLI_E_StateAlphaFunc], 0);
    M_GL(Uniform1f)(gs_stUniforms.iAlphaRef, (GLfloat)(a_ul[GLI_E_StateAlphaRef] & 0xFF));
}

static GLint fn_iGetMinFilter(unsigned long eMin, unsigned long eMip)
{
    ACP_tdxBool bLinear = eMin == GLI_E_FilterLinear;

    if (eMip == GLI_E_FilterNone)
        return bLinear ? GL_LINEAR : GL_NEAREST;
    if (eMip == GLI_E_FilterPoint)
        return bLinear ? GL_LINEAR_MIPMAP_NEAREST : GL_NEAREST_MIPMAP_NEAREST;
    return bLinear ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_LINEAR;
}

static void fn_vSendStages(void)
{
    GLint a_a4_iColor[C_ulNbStages][4], a_a4_iAlpha[C_ulNbStages][4], a_a4_iCoord[C_ulNbStages][4];
    int i;

    for (i = 0; i < C_ulNbStages; i++)
    {
        const unsigned long *a_ul = gs_a_a_ulStageStates[i];

        a_a4_iColor[i][0] = a_ul[GLI_E_StageColorOp];
        a_a4_iColor[i][1] = a_ul[GLI_E_StageColorArg1];
        a_a4_iColor[i][2] = a_ul[GLI_E_StageColorArg2];
        a_a4_iColor[i][3] = gs_a_p_stTextures[i] != NULL;
        a_a4_iAlpha[i][0] = a_ul[GLI_E_StageAlphaOp];
        a_a4_iAlpha[i][1] = a_ul[GLI_E_StageAlphaArg1];
        a_a4_iAlpha[i][2] = a_ul[GLI_E_StageAlphaArg2];
        a_a4_iAlpha[i][3] = 0;
        a_a4_iCoord[i][0] = a_ul[GLI_E_StageTexCoordIndex] & 0xFFFF;
        a_a4_iCoord[i][1] = (a_ul[GLI_E_StageTexCoordIndex] & GLI_C_ulCameraSpaceNormal) != 0;
        a_a4_iCoord[i][2] = a_ul[GLI_E_StageTextureTransformFlags] != GLI_E_TextureTransformDisable;
        a_a4_iCoord[i][3] = 0;
        if (gs_a_p_stTextures[i] == NULL)
            continue;
        M_GL(SamplerParameteri)(gs_a_uiSamplers[i], GL_TEXTURE_WRAP_S, a_ul[GLI_E_StageAddressU] == GLI_E_AddressClamp ? GL_CLAMP_TO_EDGE : GL_REPEAT);
        M_GL(SamplerParameteri)(gs_a_uiSamplers[i], GL_TEXTURE_WRAP_T, a_ul[GLI_E_StageAddressV] == GLI_E_AddressClamp ? GL_CLAMP_TO_EDGE : GL_REPEAT);
        M_GL(SamplerParameteri)(gs_a_uiSamplers[i], GL_TEXTURE_MAG_FILTER, a_ul[GLI_E_StageMagFilter] == GLI_E_FilterLinear ? GL_LINEAR : GL_NEAREST);
        M_GL(SamplerParameteri)(gs_a_uiSamplers[i], GL_TEXTURE_MIN_FILTER, fn_iGetMinFilter(a_ul[GLI_E_StageMinFilter], a_ul[GLI_E_StageMipFilter]));
    }
    M_GL(Uniform4iv)(gs_stUniforms.iStageColor, C_ulNbStages, a_a4_iColor[0]);
    M_GL(Uniform4iv)(gs_stUniforms.iStageAlpha, C_ulNbStages, a_a4_iAlpha[0]);
    M_GL(Uniform4iv)(gs_stUniforms.iStageCoord, C_ulNbStages, a_a4_iCoord[0]);
}

static void fn_vBindTextures(void)
{
    int i;

    for (i = 0; i < C_ulNbStages; i++)
        if (gs_a_p_stTextures[i] != NULL)
            GLI_GL3_fn_vColorTexture(gs_a_p_stTextures[i]);
    for (i = 0; i < C_ulNbStages; i++)
    {
        M_GL(ActiveTexture)(GL_TEXTURE0 + i);
        M_GL(BindTexture)(GL_TEXTURE_2D, gs_a_p_stTextures[i] != NULL ? gs_a_p_stTextures[i]->uiTexture : 0);
    }
}

static void fn_vMultiply(struct GLI_tdstMatrix_ *p_stResult, const struct GLI_tdstMatrix_ *p_stFirst, const struct GLI_tdstMatrix_ *p_stSecond)
{
    int i, j;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            p_stResult->a4_a4_x[i][j] = p_stFirst->a4_a4_x[i][0] * p_stSecond->a4_a4_x[0][j] + p_stFirst->a4_a4_x[i][1] * p_stSecond->a4_a4_x[1][j]
                                        + p_stFirst->a4_a4_x[i][2] * p_stSecond->a4_a4_x[2][j] + p_stFirst->a4_a4_x[i][3] * p_stSecond->a4_a4_x[3][j];
}

/* Direct3D's rows are OpenGL's columns and the point stands on the other side: the numbers are sent as they are */
static void fn_vSendMatrices(void)
{
    struct GLI_tdstMatrix_ stWorldView;
    GLfloat a9_fNormals[9], fDeterminant;
    int i, j;

    fn_vMultiply(&stWorldView, &gs_stWorld, &gs_stView);
#define M_xAt(i, j) stWorldView.a4_a4_x[(i) % 3][(j) % 3]
#define M_xMinor(i, j) (M_xAt((i) + 1, (j) + 1) * M_xAt((i) + 2, (j) + 2) - M_xAt((i) + 1, (j) + 2) * M_xAt((i) + 2, (j) + 1))
    fDeterminant = M_xAt(0, 0) * M_xMinor(0, 0) + M_xAt(0, 1) * M_xMinor(0, 1) + M_xAt(0, 2) * M_xMinor(0, 2);
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            a9_fNormals[i * 3 + j] = fDeterminant != 0.0f ? M_xMinor(i, j) / fDeterminant : M_xAt(i, j);
#undef M_xMinor
#undef M_xAt
    M_GL(UniformMatrix4fv)(gs_stUniforms.iWorldView, 1, GL_FALSE, stWorldView.a4_a4_x[0]);
    M_GL(UniformMatrix3fv)(gs_stUniforms.iNormals, 1, GL_FALSE, a9_fNormals);
    M_GL(UniformMatrix4fv)(gs_stUniforms.iProjection, 1, GL_FALSE, gs_stProjection.a4_a4_x[0]);
    M_GL(UniformMatrix4fv)(gs_stUniforms.iTextureMatrix, C_ulNbStages, GL_FALSE, gs_a_stTextureMatrices[0].a4_a4_x[0]);
}

static void fn_vTurnToCamera(GLfloat *a3_f, const struct MTH3D_tdstVector_ *p_stVector, ACP_tdxBool bPoint)
{
    int j;

    for (j = 0; j < 3; j++)
        a3_f[j] = p_stVector->xX * gs_stView.a4_a4_x[0][j] + p_stVector->xY * gs_stView.a4_a4_x[1][j] + p_stVector->xZ * gs_stView.a4_a4_x[2][j]
                  + (bPoint ? gs_stView.a4_a4_x[3][j] : 0.0f);
}

static void fn_vSendLights(void)
{
    GLfloat a_a4_fDiffuse[C_ulNbLightsInShader][4], a_a4_fAmbient[C_ulNbLightsInShader][4], a_a4_fPosition[C_ulNbLightsInShader][4];
    GLfloat a_a4_fDirection[C_ulNbLightsInShader][4], a_a4_fShape[C_ulNbLightsInShader][4], a_fTheta[C_ulNbLightsInShader];
    int i, iNb = 0;

    for (i = 0; i < C_ulNbLights; i++)
    {
        const struct GLI_tdstDriverLight_ *p_stLight = &gs_a_stLights[i];
        GLfloat fLength;

        if (!gs_a_bLightIsOn[i])
            continue;
        if (iNb == C_ulNbLightsInShader)
        {
            fn_vSay("too many lights at once, one more is", i);
            break;
        }
        memcpy(a_a4_fDiffuse[iNb], &p_stLight->stDiffuse, 3 * sizeof(GLfloat));
        a_a4_fDiffuse[iNb][3] = (GLfloat)p_stLight->eType;
        memcpy(a_a4_fAmbient[iNb], &p_stLight->stAmbient, 3 * sizeof(GLfloat));
        a_a4_fAmbient[iNb][3] = p_stLight->xRange;
        fn_vTurnToCamera(a_a4_fPosition[iNb], &p_stLight->stPosition, TRUE);
        a_a4_fPosition[iNb][3] = p_stLight->xFalloff;
        fn_vTurnToCamera(a_a4_fDirection[iNb], &p_stLight->stDirection, FALSE);
        a_a4_fDirection[iNb][3] = 0.0f;
        fLength = sqrtf(a_a4_fDirection[iNb][0] * a_a4_fDirection[iNb][0] + a_a4_fDirection[iNb][1] * a_a4_fDirection[iNb][1] + a_a4_fDirection[iNb][2] * a_a4_fDirection[iNb][2]);
        if (fLength > 0.0f)
        {
            a_a4_fDirection[iNb][0] /= fLength;
            a_a4_fDirection[iNb][1] /= fLength;
            a_a4_fDirection[iNb][2] /= fLength;
        }
        memcpy(a_a4_fShape[iNb], p_stLight->a3_xAttenuation, 3 * sizeof(GLfloat));
        a_a4_fShape[iNb][3] = cosf(p_stLight->xPhi / 2.0f);
        a_fTheta[iNb] = cosf(p_stLight->xTheta / 2.0f);
        iNb++;
    }
    M_GL(Uniform1i)(gs_stUniforms.iNbLights, iNb);
    if (iNb == 0)
        return;
    M_GL(Uniform4fv)(gs_stUniforms.iLightDiffuse, iNb, a_a4_fDiffuse[0]);
    M_GL(Uniform4fv)(gs_stUniforms.iLightAmbient, iNb, a_a4_fAmbient[0]);
    M_GL(Uniform4fv)(gs_stUniforms.iLightPosition, iNb, a_a4_fPosition[0]);
    M_GL(Uniform4fv)(gs_stUniforms.iLightDirection, iNb, a_a4_fDirection[0]);
    M_GL(Uniform4fv)(gs_stUniforms.iLightShape, iNb, a_a4_fShape[0]);
    for (i = 0; i < iNb; i++)
        M_GL(Uniform1f)(gs_stUniforms.iLightTheta + i, a_fTheta[i]);
}

/* one part of the vertices; uiAttribute is on when there is a buffer */
static void fn_vSetAttribute(GLuint uiAttribute, unsigned long ulStream, GLint iSize, GLenum eType, unsigned long *p_ulOffset)
{
    GLuint uiBuffer = GLI_GL3_fn_uiGetBuffer(gs_a_stStreams[ulStream].p_stBuffer);

    if (uiBuffer != 0)
    {
        M_GL(BindBuffer)(GL_ARRAY_BUFFER, uiBuffer);
        M_GL(EnableVertexAttribArray)(uiAttribute);
        M_GL(VertexAttribPointer)(uiAttribute, iSize, eType, eType == GL_UNSIGNED_BYTE, gs_a_stStreams[ulStream].ulVertexSize, (const void *)(uintptr_t)*p_ulOffset);
    }
    *p_ulOffset += eType == GL_UNSIGNED_BYTE ? 4 : iSize * sizeof(GLfloat);
}

static void fn_vSetVertices(void)
{
    unsigned long a_ulOffsets[C_ulNbStreams] = { 0 }, i, ulStream;
    unsigned long ulNbTexCoords = (gs_ulFormat & GLI_C_ulVertexTexCountMask) >> GLI_C_ulVertexTexCountShift;
    ACP_tdxBool bOnScreen = (gs_ulFormat & GLI_E_VertexScreenPosition) != 0;
    ACP_tdxBool bColorInStream1 = (gs_ulFormat & GLI_E_VertexColorInStream1) != 0;

    for (i = 0; i < E_NbAttributes; i++)
        M_GL(DisableVertexAttribArray)(i);
    fn_vSetAttribute(E_Position, 0, bOnScreen ? 4 : 3, GL_FLOAT, &a_ulOffsets[0]);
    if (gs_ulFormat & GLI_E_VertexNormal)
        fn_vSetAttribute(E_Normal, 0, 3, GL_FLOAT, &a_ulOffsets[0]);
    if (gs_ulFormat & GLI_E_VertexColor)
        fn_vSetAttribute(E_Color, 0, GL_BGRA, GL_UNSIGNED_BYTE, &a_ulOffsets[0]);
    ulStream = gs_ulFormat & GLI_E_VertexTexInStream1 ? 1 : 0;
    for (i = 0; i < ulNbTexCoords; i++)
        fn_vSetAttribute(E_TexCoord0 + i, ulStream, 2, GL_FLOAT, &a_ulOffsets[ulStream]);
    if (bColorInStream1)
        fn_vSetAttribute(E_Color, 1, GL_BGRA, GL_UNSIGNED_BYTE, &a_ulOffsets[1]);
    M_GL(BindBuffer)(GL_ELEMENT_ARRAY_BUFFER, GLI_GL3_fn_uiGetBuffer(gs_p_stIndices));
    M_GL(Uniform1i)(gs_stUniforms.iOnScreen, bOnScreen);
    M_GL(Uniform1i)(gs_stUniforms.iHasColor, bColorInStream1 || (gs_ulFormat & GLI_E_VertexColor) != 0);
}

static void fn_vSendColorSources(void)
{
    ACP_tdxBool bHasColor = (gs_ulFormat & (GLI_E_VertexColor | GLI_E_VertexColorInStream1)) != 0;

    /* without a colour of the vertex the material's counts */
    fn_vSendInts(gs_stUniforms.iColorSource, bHasColor && gs_a_ulStates[GLI_E_StateAmbientMaterialSource] == GLI_E_ColorSourceVertex,
                 bHasColor && gs_a_ulStates[GLI_E_StateDiffuseMaterialSource] == GLI_E_ColorSourceVertex,
                 bHasColor && gs_a_ulStates[GLI_E_StateEmissiveMaterialSource] == GLI_E_ColorSourceVertex);
}

static void fn_vSendViewport(void)
{
    GLfloat a4_f[4];
    int i;

    for (i = 0; i < 4; i++)
        a4_f[i] = (GLfloat)gs_a4_ulViewport[i];
    M_GL(Viewport)(gs_a4_ulViewport[0], gs_a4_ulViewport[1], gs_a4_ulViewport[2], gs_a4_ulViewport[3]);
    M_GL(Uniform4fv)(gs_stUniforms.iViewport, 1, a4_f);
}

static void fn_vPrepareDraw(void)
{
    if (gs_ulChanged & C_ulTextures)
        fn_vBindTextures();
    if (gs_ulChanged & (C_ulStages | C_ulTextures))
        fn_vSendStages();
    if (gs_ulChanged & C_ulStates)
        fn_vSendStates();
    if (gs_ulChanged & C_ulMatrices)
        fn_vSendMatrices();
    if (gs_ulChanged & C_ulLights)
        fn_vSendLights();
    if (gs_ulChanged & C_ulVertices)
        fn_vSetVertices();
    if (gs_ulChanged & (C_ulVertices | C_ulStates))
        fn_vSendColorSources();
    if (gs_ulChanged & C_ulViewport)
        fn_vSendViewport();
    gs_ulChanged = 0;
}

static GLenum fn_eGetPrimitive(enum GLI_tdePrimitive_ ePrimitive, unsigned long ulNbPrimitives, GLsizei *p_lNbVertices)
{
    *p_lNbVertices = ePrimitive == GLI_E_TriangleList ? ulNbPrimitives * 3 : ulNbPrimitives + 2;
    return ePrimitive == GLI_E_TriangleList ? GL_TRIANGLES : ePrimitive == GLI_E_TriangleStrip ? GL_TRIANGLE_STRIP : GL_TRIANGLE_FAN;
}

void GLI_GL3_fn_vDrawPrimitives(enum GLI_tdePrimitive_ ePrimitive, unsigned long ulFirstVertex, unsigned long ulNbPrimitives)
{
    GLsizei lNbVertices;
    GLenum eMode = fn_eGetPrimitive(ePrimitive, ulNbPrimitives, &lNbVertices);

    if (gs_a_stStreams[0].p_stBuffer == NULL || ulNbPrimitives == 0)
        return;
    fn_vPrepareDraw();
    M_GL(DrawArrays)(eMode, ulFirstVertex, lNbVertices);
}

void GLI_GL3_fn_vDrawIndexedPrimitives(enum GLI_tdePrimitive_ ePrimitive, unsigned long ulNbVertices, unsigned long ulFirstIndex, unsigned long ulNbPrimitives)
{
    GLsizei lNbIndices;
    GLenum eMode = fn_eGetPrimitive(ePrimitive, ulNbPrimitives, &lNbIndices);

    if (gs_a_stStreams[0].p_stBuffer == NULL || gs_p_stIndices == NULL || ulNbPrimitives == 0)
        return;
    fn_vPrepareDraw();
    M_GL(DrawElementsBaseVertex)(eMode, lNbIndices, GL_UNSIGNED_SHORT, (const void *)(uintptr_t)(ulFirstIndex * sizeof(unsigned short)), gs_ulFirstVertex);
}

/* all of what is drawn into now */
void GLI_GL3_fn_vMakeBlack(void)
{
    M_GL(ColorMask)(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    M_GL(ClearColor)(0.0f, 0.0f, 0.0f, 0.0f);
    M_GL(Clear)(GL_COLOR_BUFFER_BIT);
    gs_ulChanged |= C_ulStates;
}

/* only the part in the viewport, whatever may be written */
void GLI_GL3_fn_vClear(unsigned long ulClear, unsigned long ulColor, MTH_tdxReal xZ, unsigned long ulStencil)
{
    GLbitfield ulMask = 0;

    if (ulClear & GLI_E_ClearTarget)
    {
        M_GL(ColorMask)(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        M_GL(ClearColor)(((ulColor >> 16) & 0xFF) / 255.0f, ((ulColor >> 8) & 0xFF) / 255.0f, (ulColor & 0xFF) / 255.0f, (ulColor >> 24) / 255.0f);
        ulMask |= GL_COLOR_BUFFER_BIT;
    }
    if (ulClear & GLI_E_ClearZBuffer)
    {
        M_GL(DepthMask)(GL_TRUE);
        M_GL(ClearDepth)(xZ);
        ulMask |= GL_DEPTH_BUFFER_BIT;
    }
    if (ulClear & GLI_E_ClearStencil)
    {
        M_GL(StencilMask)(0xFFFFFFFF);
        M_GL(ClearStencil)(ulStencil);
        ulMask |= GL_STENCIL_BUFFER_BIT;
    }
    M_GL(Enable)(GL_SCISSOR_TEST);
    M_GL(Scissor)(gs_a4_ulViewport[0], gs_a4_ulViewport[1], gs_a4_ulViewport[2], gs_a4_ulViewport[3]);
    M_GL(Clear)(ulMask);
    M_GL(Disable)(GL_SCISSOR_TEST);
    gs_ulChanged |= C_ulStates;
}
