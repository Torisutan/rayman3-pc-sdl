/* gl_draw.c : brings the states of the engine (GliShared) to OpenGL before each draw */
#include <stddef.h>
#include <string.h>
#include "GliGL3vf/GliGL3vf.h"
#include "GliGL3vf/GLI_Shaders.h"

/* the members of the shared blocks are single uniforms here: a block for each draw, however it was sent, took half as long again */
struct GLI_GL3_tdstUniform_
{
    const char *szName;
    GLenum eType;
    GLsizei iNb;
    size_t ulOffset;                            /* in the block */
    GLint iPlace;
};

static struct GLI_GL3_tdstUniform_ gs_a_stDrawUniforms[] =
{
    { "u_WorldView", GL_FLOAT_MAT4, 1, offsetof(struct GLI_SHR_tdstDrawBlock_, stWorldView) },
    { "u_Projection", GL_FLOAT_MAT4, 1, offsetof(struct GLI_SHR_tdstDrawBlock_, stProjection) },
    { "u_Normals", GL_FLOAT_MAT4, 1, offsetof(struct GLI_SHR_tdstDrawBlock_, stNormals) },
    { "u_TextureMatrix", GL_FLOAT_MAT4, GLI_SHR_C_ulNbStages, offsetof(struct GLI_SHR_tdstDrawBlock_, a_stTexture) },
    { "u_Viewport", GL_FLOAT_VEC4, 1, offsetof(struct GLI_SHR_tdstDrawBlock_, a4_fViewport) },
    { "u_Vertex", GL_INT_VEC4, 1, offsetof(struct GLI_SHR_tdstDrawBlock_, lOnScreen) },
    { "u_ColorSource", GL_INT_VEC4, 1, offsetof(struct GLI_SHR_tdstDrawBlock_, lAmbientSource) },
    { "u_MaterialAmbient", GL_FLOAT_VEC4, 1, offsetof(struct GLI_SHR_tdstDrawBlock_, stMaterialAmbient) },
    { "u_MaterialDiffuse", GL_FLOAT_VEC4, 1, offsetof(struct GLI_SHR_tdstDrawBlock_, stMaterialDiffuse) },
    { "u_MaterialEmissive", GL_FLOAT_VEC4, 1, offsetof(struct GLI_SHR_tdstDrawBlock_, stMaterialEmissive) },
    { "u_Ambient", GL_FLOAT_VEC4, 1, offsetof(struct GLI_SHR_tdstDrawBlock_, stAmbient) },
    { "u_FogColor", GL_FLOAT_VEC4, 1, offsetof(struct GLI_SHR_tdstDrawBlock_, stFogColor) },
    { "u_FogRange", GL_FLOAT_VEC4, 1, offsetof(struct GLI_SHR_tdstDrawBlock_, fFogStart) },
    { "u_Tests", GL_INT_VEC4, 1, offsetof(struct GLI_SHR_tdstDrawBlock_, lFog) },
    { "u_StageCoord", GL_INT_VEC4, GLI_SHR_C_ulNbStages, offsetof(struct GLI_SHR_tdstDrawBlock_, a_a4_lStageCoord) },
    { "u_StageColor", GL_INT_VEC4, GLI_SHR_C_ulNbStages, offsetof(struct GLI_SHR_tdstDrawBlock_, a_a4_lStageColor) },
    { "u_StageAlpha", GL_INT_VEC4, GLI_SHR_C_ulNbStages, offsetof(struct GLI_SHR_tdstDrawBlock_, a_a4_lStageAlpha) }
};
static struct GLI_GL3_tdstUniform_ gs_a_stLightUniforms[] =
{
    { "u_NbLights", GL_INT_VEC4, 1, offsetof(struct GLI_SHR_tdstLightBlock_, lNbLights) },
    { "u_LightDiffuse", GL_FLOAT_VEC4, GLI_SHR_C_ulNbLightsInShader, offsetof(struct GLI_SHR_tdstLightBlock_, a_a4_fDiffuse) },
    { "u_LightAmbient", GL_FLOAT_VEC4, GLI_SHR_C_ulNbLightsInShader, offsetof(struct GLI_SHR_tdstLightBlock_, a_a4_fAmbient) },
    { "u_LightPosition", GL_FLOAT_VEC4, GLI_SHR_C_ulNbLightsInShader, offsetof(struct GLI_SHR_tdstLightBlock_, a_a4_fPosition) },
    { "u_LightDirection", GL_FLOAT_VEC4, GLI_SHR_C_ulNbLightsInShader, offsetof(struct GLI_SHR_tdstLightBlock_, a_a4_fDirection) },
    { "u_LightShape", GL_FLOAT_VEC4, GLI_SHR_C_ulNbLightsInShader, offsetof(struct GLI_SHR_tdstLightBlock_, a_a4_fShape) }
};
#define C_iNbDrawUniforms (sizeof(gs_a_stDrawUniforms) / sizeof(gs_a_stDrawUniforms[0]))
#define C_iNbLightUniforms (sizeof(gs_a_stLightUniforms) / sizeof(gs_a_stLightUniforms[0]))

static struct GLI_SHR_tdstDrawBlock_ gs_stSentDrawBlock;
static struct GLI_SHR_tdstLightBlock_ gs_stSentLightBlock;
static GLuint gs_a_uiSamplers[GLI_SHR_C_ulNbStages];

static GLuint fn_uiCompile(GLenum eType, const char *szShader)
{
    const char *a3_szSource[3];
    char szLog[1024];
    GLuint uiShader = M_GL(CreateShader)(eType);
    GLint iDone = 0;

    a3_szSource[0] = "#version 330 core\n";
    a3_szSource[1] = gs_szSharedShader;
    a3_szSource[2] = szShader;
    M_GL(ShaderSource)(uiShader, 3, a3_szSource, NULL);
    M_GL(CompileShader)(uiShader);
    M_GL(GetShaderiv)(uiShader, GL_COMPILE_STATUS, &iDone);
    if (iDone)
        return uiShader;
    M_GL(GetShaderInfoLog)(uiShader, sizeof(szLog), NULL, szLog);
    SDL_LogError(SDL_LOG_CATEGORY_RENDER, "shader: %s", szLog);
    return 0;
}

static void fn_vFindUniforms(GLuint uiProgram, struct GLI_GL3_tdstUniform_ *a_stUniforms, int iNb)
{
    int i;

    for (i = 0; i < iNb; i++)
        a_stUniforms[i].iPlace = M_GL(GetUniformLocation)(uiProgram, a_stUniforms[i].szName);
}

/* those that are others now; of arrays the first iNbUsed */
static void fn_vSendUniforms(const struct GLI_GL3_tdstUniform_ *a_stUniforms, int iNb, GLsizei iNbUsed, const void *p_vBlock, void *p_vSent)
{
    int i;

    for (i = 0; i < iNb; i++)
    {
        const struct GLI_GL3_tdstUniform_ *p_st = &a_stUniforms[i];
        const char *p_cNew = (const char *)p_vBlock + p_st->ulOffset;
        char *p_cSent = (char *)p_vSent + p_st->ulOffset;
        GLsizei iNbSent = p_st->iNb > 1 && p_st->iNb > iNbUsed ? iNbUsed : p_st->iNb;
        size_t ulSize = iNbSent * (p_st->eType == GL_FLOAT_MAT4 ? 16 : 4) * sizeof(float);

        if (memcmp(p_cSent, p_cNew, ulSize) == 0)
            continue;
        memcpy(p_cSent, p_cNew, ulSize);
        if (p_st->eType == GL_FLOAT_MAT4)
            M_GL(UniformMatrix4fv)(p_st->iPlace, iNbSent, GL_FALSE, (const GLfloat *)p_cNew);
        else if (p_st->eType == GL_FLOAT_VEC4)
            M_GL(Uniform4fv)(p_st->iPlace, iNbSent, (const GLfloat *)p_cNew);
        else
            M_GL(Uniform4iv)(p_st->iPlace, iNbSent, (const GLint *)p_cNew);
    }
}

ACP_tdxBool GLI_GL3_fn_bInitDraw(void)
{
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
    fn_vFindUniforms(uiProgram, gs_a_stDrawUniforms, C_iNbDrawUniforms);
    fn_vFindUniforms(uiProgram, gs_a_stLightUniforms, C_iNbLightUniforms);
    memset(&gs_stSentDrawBlock, 0, sizeof(gs_stSentDrawBlock));         /* uniforms begin with 0 */
    memset(&gs_stSentLightBlock, 0, sizeof(gs_stSentLightBlock));
    M_GL(GenSamplers)(GLI_SHR_C_ulNbStages, gs_a_uiSamplers);
    for (i = 0; i < GLI_SHR_C_ulNbStages; i++)
    {
        SDL_snprintf(szName, sizeof(szName), "u_Texture%d", i);
        M_GL(Uniform1i)(M_GL(GetUniformLocation)(uiProgram, szName), i);
        M_GL(BindSampler)(i, gs_a_uiSamplers[i]);
    }
    M_GL(GenVertexArrays)(1, &uiArray);
    M_GL(BindVertexArray)(uiArray);
    M_GL(FrontFace)(GL_CCW);                    /* clockwise to the player: the first line is the top one */
    M_GL(Disable)(GL_DITHER);
    GLI_SHR_fn_vResetStates();
    return TRUE;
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
    GLI_SHR_fn_vSay("no blending", eBlend);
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
    GLI_SHR_fn_vSay("no stencil operation", eOp);
    return GL_KEEP;
}

static void fn_vSwitch(GLenum eWhat, unsigned long bOn)
{
    if (bOn)
        M_GL(Enable)(eWhat);
    else
        M_GL(Disable)(eWhat);
}

static void fn_vSendStates(void)
{
    const unsigned long *a_ul = GLI_SHR_g_stStates.a_ulStates;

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

static void fn_vSetSamplers(void)
{
    int i;

    for (i = 0; i < GLI_SHR_C_ulNbStages; i++)
    {
        const unsigned long *a_ul = GLI_SHR_g_stStates.a_a_ulStageStates[i];

        if (GLI_SHR_g_stStates.a_p_stTextures[i] == NULL)
            continue;
        M_GL(SamplerParameteri)(gs_a_uiSamplers[i], GL_TEXTURE_WRAP_S, a_ul[GLI_E_StageAddressU] == GLI_E_AddressClamp ? GL_CLAMP_TO_EDGE : GL_REPEAT);
        M_GL(SamplerParameteri)(gs_a_uiSamplers[i], GL_TEXTURE_WRAP_T, a_ul[GLI_E_StageAddressV] == GLI_E_AddressClamp ? GL_CLAMP_TO_EDGE : GL_REPEAT);
        M_GL(SamplerParameteri)(gs_a_uiSamplers[i], GL_TEXTURE_MAG_FILTER, a_ul[GLI_E_StageMagFilter] == GLI_E_FilterLinear ? GL_LINEAR : GL_NEAREST);
        M_GL(SamplerParameteri)(gs_a_uiSamplers[i], GL_TEXTURE_MIN_FILTER, fn_iGetMinFilter(a_ul[GLI_E_StageMinFilter], a_ul[GLI_E_StageMipFilter]));
    }
}

static void fn_vBindTextures(void)
{
    int i;

    for (i = 0; i < GLI_SHR_C_ulNbStages; i++)
        if (GLI_SHR_g_stStates.a_p_stTextures[i] != NULL)
            GLI_GL3_fn_vColorTexture(GLI_SHR_g_stStates.a_p_stTextures[i]);
    for (i = 0; i < GLI_SHR_C_ulNbStages; i++)
    {
        M_GL(ActiveTexture)(GL_TEXTURE0 + i);
        M_GL(BindTexture)(GL_TEXTURE_2D, GLI_SHR_g_stStates.a_p_stTextures[i] != NULL ? GLI_SHR_g_stStates.a_p_stTextures[i]->uiTexture : 0);
    }
}

static void fn_vSetVertices(void)
{
    struct GLI_SHR_tdstAttribute_ a_stParts[GLI_SHR_E_NbAttributes];
    GLuint i, uiBuffer;

    GLI_SHR_fn_vGetVertexParts(GLI_SHR_g_stStates.ulVertexFormat, a_stParts);
    for (i = 0; i < GLI_SHR_E_NbAttributes; i++)
    {
        uiBuffer = a_stParts[i].bUsed ? GLI_GL3_fn_uiGetBuffer(GLI_SHR_g_stStates.a_stStreams[a_stParts[i].ulStream].p_stBuffer) : 0;
        if (uiBuffer == 0)
        {
            M_GL(DisableVertexAttribArray)(i);
            continue;
        }
        M_GL(BindBuffer)(GL_ARRAY_BUFFER, uiBuffer);
        M_GL(EnableVertexAttribArray)(i);
        M_GL(VertexAttribPointer)(i, a_stParts[i].ucNbFloats == 0 ? GL_BGRA : a_stParts[i].ucNbFloats, a_stParts[i].ucNbFloats == 0 ? GL_UNSIGNED_BYTE : GL_FLOAT, a_stParts[i].ucNbFloats == 0,
                                  GLI_SHR_g_stStates.a_stStreams[a_stParts[i].ulStream].ulVertexSize, (const void *)(uintptr_t)a_stParts[i].ulOffset);
    }
    M_GL(BindBuffer)(GL_ELEMENT_ARRAY_BUFFER, GLI_GL3_fn_uiGetBuffer(GLI_SHR_g_stStates.p_stIndices));
}

static void fn_vPrepareDraw(void)
{
    unsigned long ulChanged = GLI_SHR_g_stStates.ulChanged;
    const unsigned long *a4_ulViewport = GLI_SHR_g_stStates.a4_ulViewport;
    ACP_tdxBool bDrawBlock, bLightBlock;

    if (ulChanged == 0)
        return;
    GLI_SHR_fn_vUpdateBlocks(&bDrawBlock, &bLightBlock);
    if (bDrawBlock)
        fn_vSendUniforms(gs_a_stDrawUniforms, C_iNbDrawUniforms, GLI_SHR_C_ulNbStages, &GLI_SHR_g_stDrawBlock, &gs_stSentDrawBlock);
    if (bLightBlock)
        fn_vSendUniforms(gs_a_stLightUniforms, C_iNbLightUniforms, GLI_SHR_g_stLightBlock.lNbLights, &GLI_SHR_g_stLightBlock, &gs_stSentLightBlock);
    if (ulChanged & GLI_SHR_E_ChangedTextures)
        fn_vBindTextures();
    if (ulChanged & (GLI_SHR_E_ChangedStages | GLI_SHR_E_ChangedTextures))
        fn_vSetSamplers();
    if (ulChanged & GLI_SHR_E_ChangedStates)
        fn_vSendStates();
    if (ulChanged & GLI_SHR_E_ChangedVertices)
        fn_vSetVertices();
    if (ulChanged & GLI_SHR_E_ChangedViewport)
        M_GL(Viewport)(a4_ulViewport[0], a4_ulViewport[1], a4_ulViewport[2], a4_ulViewport[3]);
    GLI_SHR_g_stStates.ulChanged = 0;
}

static GLenum fn_eGetPrimitive(enum GLI_tdePrimitive_ ePrimitive)
{
    return ePrimitive == GLI_E_TriangleList ? GL_TRIANGLES : ePrimitive == GLI_E_TriangleStrip ? GL_TRIANGLE_STRIP : GL_TRIANGLE_FAN;
}

void GLI_GL3_fn_vDrawPrimitives(enum GLI_tdePrimitive_ ePrimitive, unsigned long ulFirstVertex, unsigned long ulNbPrimitives)
{
    if (GLI_SHR_g_stStates.a_stStreams[0].p_stBuffer == NULL || ulNbPrimitives == 0)
        return;
    fn_vPrepareDraw();
    M_GL(DrawArrays)(fn_eGetPrimitive(ePrimitive), ulFirstVertex, GLI_SHR_fn_ulGetNbVertices(ePrimitive, ulNbPrimitives));
}

void GLI_GL3_fn_vDrawIndexedPrimitives(enum GLI_tdePrimitive_ ePrimitive, unsigned long ulNbVertices, unsigned long ulFirstIndex, unsigned long ulNbPrimitives)
{
    if (GLI_SHR_g_stStates.a_stStreams[0].p_stBuffer == NULL || GLI_SHR_g_stStates.p_stIndices == NULL || ulNbPrimitives == 0)
        return;
    fn_vPrepareDraw();
    M_GL(DrawElementsBaseVertex)(fn_eGetPrimitive(ePrimitive), GLI_SHR_fn_ulGetNbVertices(ePrimitive, ulNbPrimitives), GL_UNSIGNED_SHORT,
                                 (const void *)(uintptr_t)(ulFirstIndex * sizeof(unsigned short)), GLI_SHR_g_stStates.ulFirstVertex);
}

/* all of what is drawn into now */
void GLI_GL3_fn_vMakeBlack(void)
{
    M_GL(ColorMask)(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    M_GL(ClearColor)(0.0f, 0.0f, 0.0f, 0.0f);
    M_GL(Clear)(GL_COLOR_BUFFER_BIT);
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedStates;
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
    M_GL(Scissor)(GLI_SHR_g_stStates.a4_ulViewport[0], GLI_SHR_g_stStates.a4_ulViewport[1], GLI_SHR_g_stStates.a4_ulViewport[2], GLI_SHR_g_stStates.a4_ulViewport[3]);
    M_GL(Clear)(ulMask);
    M_GL(Disable)(GL_SCISSOR_TEST);
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedStates;
}
