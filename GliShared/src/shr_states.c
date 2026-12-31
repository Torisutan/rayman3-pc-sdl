/* shr_states.c : the states of Direct3D 8 without programs, as the engine sets them, and the data the shaders make them from */
#include <math.h>
#include <string.h>
#include <SDL3/SDL_log.h>
#include "GliShared/GLI_FixedFunction.h"

#define C_ulNbLights 64                         /* numbers the engine may give */

struct GLI_SHR_tdstStates_ GLI_SHR_g_stStates;
struct GLI_SHR_tdstDrawBlock_ GLI_SHR_g_stDrawBlock;
struct GLI_SHR_tdstLightBlock_ GLI_SHR_g_stLightBlock;

static struct GLI_tdstMatrix_ gs_stWorld, gs_stView;
static struct GLI_tdstDriverLight_ gs_a_stLights[C_ulNbLights];
static ACP_tdxBool gs_a_bLightIsOn[C_ulNbLights];

void GLI_SHR_fn_vSay(const char *szWhat, unsigned long ulValue)
{
    static int s_iNb = 0;

    if (s_iNb++ < 50)
        SDL_LogError(SDL_LOG_CATEGORY_RENDER, "%s driver: %s %lu", GLI_g_p_stDriver->szName, szWhat, ulValue);
}

static void fn_vSetIdentity(struct GLI_tdstMatrix_ *p_stMatrix)
{
    int i;

    memset(p_stMatrix, 0, sizeof(*p_stMatrix));
    for (i = 0; i < 4; i++)
        p_stMatrix->a4_a4_x[i][i] = 1.0f;
}

/* as far as the engine relies on it */
void GLI_SHR_fn_vResetStates(void)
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

    memset(&GLI_SHR_g_stStates, 0, sizeof(GLI_SHR_g_stStates));
    memset(&GLI_SHR_g_stDrawBlock, 0, sizeof(GLI_SHR_g_stDrawBlock));
    memset(&GLI_SHR_g_stLightBlock, 0, sizeof(GLI_SHR_g_stLightBlock));
    for (i = 0; i < sizeof(a_a2_ulStates) / sizeof(a_a2_ulStates[0]); i++)
        GLI_SHR_g_stStates.a_ulStates[a_a2_ulStates[i][0]] = a_a2_ulStates[i][1];
    for (i = 0; i < GLI_SHR_C_ulNbStages; i++)
    {
        unsigned long *a_ul = GLI_SHR_g_stStates.a_a_ulStageStates[i];

        a_ul[GLI_E_StageColorOp] = i == 0 ? GLI_E_OpModulate : GLI_E_OpDisable;
        a_ul[GLI_E_StageAlphaOp] = i == 0 ? GLI_E_OpSelectArg1 : GLI_E_OpDisable;
        a_ul[GLI_E_StageColorArg1] = a_ul[GLI_E_StageAlphaArg1] = GLI_E_ArgTexture;
        a_ul[GLI_E_StageColorArg2] = a_ul[GLI_E_StageAlphaArg2] = GLI_E_ArgCurrent;
        a_ul[GLI_E_StageTexCoordIndex] = i;
        a_ul[GLI_E_StageAddressU] = a_ul[GLI_E_StageAddressV] = GLI_E_AddressWrap;
        a_ul[GLI_E_StageMagFilter] = a_ul[GLI_E_StageMinFilter] = GLI_E_FilterPoint;
        fn_vSetIdentity(&GLI_SHR_g_stDrawBlock.a_stTexture[i]);
    }
    fn_vSetIdentity(&gs_stWorld);
    fn_vSetIdentity(&gs_stView);
    fn_vSetIdentity(&GLI_SHR_g_stDrawBlock.stProjection);
    memset(gs_a_bLightIsOn, 0, sizeof(gs_a_bLightIsOn));
    GLI_SHR_g_stStates.ulChanged = GLI_SHR_E_ChangedAll;
}

void GLI_SHR_fn_vSetRenderState(enum GLI_tdeRenderState_ eState, unsigned long ulValue)
{
    GLI_SHR_g_stStates.a_ulStates[eState] = ulValue;
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedStates;
}

void GLI_SHR_fn_vSetStageState(unsigned long ulStage, enum GLI_tdeStageState_ eState, unsigned long ulValue)
{
    if (ulStage < GLI_SHR_C_ulNbStages)
    {
        GLI_SHR_g_stStates.a_a_ulStageStates[ulStage][eState] = ulValue;
        GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedStages;
    }
    else if (eState == GLI_E_StageColorOp && ulValue != GLI_E_OpDisable)
        GLI_SHR_fn_vSay("no texture stage", ulStage);
}

/* Direct3D's rows are the columns of the shaders and the point stands on the other side: the numbers are sent as they are */
void GLI_SHR_fn_vSetTransform(unsigned long eTransform, const struct GLI_tdstMatrix_ *p_stMatrix)
{
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedMatrices;
    if (eTransform == GLI_E_TransformWorld)
        gs_stWorld = *p_stMatrix;
    else if (eTransform == GLI_E_TransformView)
    {
        gs_stView = *p_stMatrix;
        GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedLights;
    }
    else if (eTransform == GLI_E_TransformProjection)
        GLI_SHR_g_stDrawBlock.stProjection = *p_stMatrix;
    else if (eTransform - GLI_E_TransformTexture0 < GLI_SHR_C_ulNbStages)
        GLI_SHR_g_stDrawBlock.a_stTexture[eTransform - GLI_E_TransformTexture0] = *p_stMatrix;
}

void GLI_SHR_fn_vSetMaterial(const struct GLI_tdstDriverMaterial_ *p_stMaterial)
{
    GLI_SHR_g_stDrawBlock.stMaterialAmbient = p_stMaterial->stAmbient;
    GLI_SHR_g_stDrawBlock.stMaterialDiffuse = p_stMaterial->stDiffuse;
    GLI_SHR_g_stDrawBlock.stMaterialEmissive = p_stMaterial->stEmissive;
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedStates;
}

void GLI_SHR_fn_vSetLight(unsigned long ulLight, const struct GLI_tdstDriverLight_ *p_stLight)
{
    if (ulLight >= C_ulNbLights)
    {
        GLI_SHR_fn_vSay("no light", ulLight);
        return;
    }
    gs_a_stLights[ulLight] = *p_stLight;
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedLights;
}

void GLI_SHR_fn_vEnableLight(unsigned long ulLight, ACP_tdxBool bOn)
{
    if (ulLight >= C_ulNbLights)
        return;
    gs_a_bLightIsOn[ulLight] = bOn;
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedLights;
}

void GLI_SHR_fn_vSetViewport(unsigned long ulLeft, unsigned long ulTop, unsigned long ulWidth, unsigned long ulHeight)
{
    GLI_SHR_g_stStates.a4_ulViewport[0] = ulLeft;
    GLI_SHR_g_stStates.a4_ulViewport[1] = ulTop;
    GLI_SHR_g_stStates.a4_ulViewport[2] = ulWidth;
    GLI_SHR_g_stStates.a4_ulViewport[3] = ulHeight;
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedViewport;
}

void GLI_SHR_fn_vSetTexture(unsigned long ulStage, struct GLI_tdstDriverTexture_ *p_stTexture)
{
    if (ulStage >= GLI_SHR_C_ulNbStages)
        return;
    GLI_SHR_g_stStates.a_p_stTextures[ulStage] = p_stTexture;
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedTextures;
}

void GLI_SHR_fn_vForgetTexture(const struct GLI_tdstDriverTexture_ *p_stTexture)
{
    int i;

    for (i = 0; i < GLI_SHR_C_ulNbStages; i++)
        if (GLI_SHR_g_stStates.a_p_stTextures[i] == p_stTexture)
            GLI_SHR_g_stStates.a_p_stTextures[i] = NULL;
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedTextures;
}

/* the drivers read the flags themselves */
unsigned long GLI_SHR_fn_ulCreateVertexFormat(unsigned long ulFormat)
{
    return ulFormat;
}

void GLI_SHR_fn_vDeleteVertexFormat(unsigned long ulFormat)
{
}

void GLI_SHR_fn_vSetVertexFormat(unsigned long ulFormat)
{
    GLI_SHR_g_stStates.ulVertexFormat = ulFormat;
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedVertices;
}

void GLI_SHR_fn_vSetVertexStream(unsigned long ulStream, struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned long ulVertexSize)
{
    if (ulStream >= GLI_SHR_C_ulNbStreams)
        return;
    GLI_SHR_g_stStates.a_stStreams[ulStream].p_stBuffer = p_stBuffer;
    GLI_SHR_g_stStates.a_stStreams[ulStream].ulVertexSize = ulVertexSize;
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedVertices;
}

void GLI_SHR_fn_vSetIndices(struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned long ulFirstVertex)
{
    if (GLI_SHR_g_stStates.p_stIndices != p_stBuffer)
        GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedVertices;
    GLI_SHR_g_stStates.p_stIndices = p_stBuffer;
    GLI_SHR_g_stStates.ulFirstVertex = ulFirstVertex;
}

void GLI_SHR_fn_vForgetBuffer(const struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    int i;

    for (i = 0; i < GLI_SHR_C_ulNbStreams; i++)
        if (GLI_SHR_g_stStates.a_stStreams[i].p_stBuffer == p_stBuffer)
            GLI_SHR_g_stStates.a_stStreams[i].p_stBuffer = NULL;
    if (GLI_SHR_g_stStates.p_stIndices == p_stBuffer)
        GLI_SHR_g_stStates.p_stIndices = NULL;
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedVertices;
}

static void fn_vAddPart(struct GLI_SHR_tdstAttribute_ *p_stPart, unsigned long ulStream, unsigned char ucNbFloats, unsigned long *a_ulOffsets)
{
    p_stPart->bUsed = TRUE;
    p_stPart->ucNbFloats = ucNbFloats;
    p_stPart->ulStream = ulStream;
    p_stPart->ulOffset = a_ulOffsets[ulStream];
    a_ulOffsets[ulStream] += ucNbFloats == 0 ? 4 : ucNbFloats * sizeof(float);
}

/* where the parts of a vertex stand, in the order GLI_tdeVertexFormat_ tells */
void GLI_SHR_fn_vGetVertexParts(unsigned long ulFormat, struct GLI_SHR_tdstAttribute_ a_stParts[GLI_SHR_E_NbAttributes])
{
    unsigned long a_ulOffsets[GLI_SHR_C_ulNbStreams] = { 0 }, i;
    unsigned long ulNbTexCoords = (ulFormat & GLI_C_ulVertexTexCountMask) >> GLI_C_ulVertexTexCountShift;

    memset(a_stParts, 0, GLI_SHR_E_NbAttributes * sizeof(a_stParts[0]));
    fn_vAddPart(&a_stParts[GLI_SHR_E_Position], 0, (ulFormat & GLI_E_VertexScreenPosition) ? 4 : 3, a_ulOffsets);
    if (ulFormat & GLI_E_VertexNormal)
        fn_vAddPart(&a_stParts[GLI_SHR_E_Normal], 0, 3, a_ulOffsets);
    if (ulFormat & GLI_E_VertexColor)
        fn_vAddPart(&a_stParts[GLI_SHR_E_Color], 0, 0, a_ulOffsets);
    for (i = 0; i < ulNbTexCoords && GLI_SHR_E_TexCoord0 + i < GLI_SHR_E_NbAttributes; i++)
        fn_vAddPart(&a_stParts[GLI_SHR_E_TexCoord0 + i], (ulFormat & GLI_E_VertexTexInStream1) ? 1 : 0, 2, a_ulOffsets);
    if (ulFormat & GLI_E_VertexColorInStream1)
        fn_vAddPart(&a_stParts[GLI_SHR_E_Color], 1, 0, a_ulOffsets);
}

unsigned long GLI_SHR_fn_ulGetNbVertices(enum GLI_tdePrimitive_ ePrimitive, unsigned long ulNbPrimitives)
{
    return ePrimitive == GLI_E_TriangleList ? ulNbPrimitives * 3 : ulNbPrimitives + 2;
}

static void fn_vSetColor(struct GEO_tdstColor_ *p_stColor, unsigned long ulColor)
{
    p_stColor->xR = ((ulColor >> 16) & 0xFF) / 255.0f;
    p_stColor->xG = ((ulColor >> 8) & 0xFF) / 255.0f;
    p_stColor->xB = (ulColor & 0xFF) / 255.0f;
    p_stColor->xA = (ulColor >> 24) / 255.0f;
}

static void fn_vUpdateStates(void)
{
    const unsigned long *a_ul = GLI_SHR_g_stStates.a_ulStates, ulFormat = GLI_SHR_g_stStates.ulVertexFormat;
    struct GLI_SHR_tdstDrawBlock_ *p_st = &GLI_SHR_g_stDrawBlock;

    p_st->lOnScreen = (ulFormat & GLI_E_VertexScreenPosition) != 0;
    p_st->lHasColor = (ulFormat & (GLI_E_VertexColor | GLI_E_VertexColorInStream1)) != 0;
    p_st->lNormalize = a_ul[GLI_E_StateNormalizeNormals] != 0;
    p_st->lLighting = a_ul[GLI_E_StateLighting] != 0;
    /* without a colour of the vertex the material's counts */
    p_st->lAmbientSource = p_st->lHasColor && a_ul[GLI_E_StateAmbientMaterialSource] == GLI_E_ColorSourceVertex;
    p_st->lDiffuseSource = p_st->lHasColor && a_ul[GLI_E_StateDiffuseMaterialSource] == GLI_E_ColorSourceVertex;
    p_st->lEmissiveSource = p_st->lHasColor && a_ul[GLI_E_StateEmissiveMaterialSource] == GLI_E_ColorSourceVertex;
    fn_vSetColor(&p_st->stAmbient, a_ul[GLI_E_StateAmbient]);
    fn_vSetColor(&p_st->stFogColor, a_ul[GLI_E_StateFogColor]);
    memcpy(&p_st->fFogStart, &a_ul[GLI_E_StateFogStart], sizeof(float));
    memcpy(&p_st->fFogEnd, &a_ul[GLI_E_StateFogEnd], sizeof(float));
    p_st->fAlphaRef = (float)(a_ul[GLI_E_StateAlphaRef] & 0xFF);
    p_st->lFog = a_ul[GLI_E_StateFogEnable] != 0;
    p_st->lAlphaTest = a_ul[GLI_E_StateAlphaTestEnable] != 0;
    p_st->lAlphaCompare = a_ul[GLI_E_StateAlphaFunc];
}

static void fn_vUpdateStages(void)
{
    int i;

    for (i = 0; i < GLI_SHR_C_ulNbStages; i++)
    {
        const unsigned long *a_ul = GLI_SHR_g_stStates.a_a_ulStageStates[i];
        long *a4_lCoord = GLI_SHR_g_stDrawBlock.a_a4_lStageCoord[i];
        long *a4_lColor = GLI_SHR_g_stDrawBlock.a_a4_lStageColor[i];
        long *a4_lAlpha = GLI_SHR_g_stDrawBlock.a_a4_lStageAlpha[i];

        a4_lCoord[0] = a_ul[GLI_E_StageTexCoordIndex] & 0xFFFF;
        a4_lCoord[1] = (a_ul[GLI_E_StageTexCoordIndex] & GLI_C_ulCameraSpaceNormal) != 0;
        a4_lCoord[2] = a_ul[GLI_E_StageTextureTransformFlags] != GLI_E_TextureTransformDisable;
        a4_lColor[0] = a_ul[GLI_E_StageColorOp];
        a4_lColor[1] = a_ul[GLI_E_StageColorArg1];
        a4_lColor[2] = a_ul[GLI_E_StageColorArg2];
        a4_lColor[3] = GLI_SHR_g_stStates.a_p_stTextures[i] != NULL;
        a4_lAlpha[0] = a_ul[GLI_E_StageAlphaOp];
        a4_lAlpha[1] = a_ul[GLI_E_StageAlphaArg1];
        a4_lAlpha[2] = a_ul[GLI_E_StageAlphaArg2];
    }
}

static void fn_vUpdateMatrices(void)
{
    struct GLI_tdstMatrix_ *p_stWorldView = &GLI_SHR_g_stDrawBlock.stWorldView;
    float fDeterminant;
    int i, j;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            p_stWorldView->a4_a4_x[i][j] = gs_stWorld.a4_a4_x[i][0] * gs_stView.a4_a4_x[0][j] + gs_stWorld.a4_a4_x[i][1] * gs_stView.a4_a4_x[1][j]
                                           + gs_stWorld.a4_a4_x[i][2] * gs_stView.a4_a4_x[2][j] + gs_stWorld.a4_a4_x[i][3] * gs_stView.a4_a4_x[3][j];
#define M_xAt(i, j) p_stWorldView->a4_a4_x[(i) % 3][(j) % 3]
#define M_xMinor(i, j) (M_xAt((i) + 1, (j) + 1) * M_xAt((i) + 2, (j) + 2) - M_xAt((i) + 1, (j) + 2) * M_xAt((i) + 2, (j) + 1))
    fDeterminant = M_xAt(0, 0) * M_xMinor(0, 0) + M_xAt(0, 1) * M_xMinor(0, 1) + M_xAt(0, 2) * M_xMinor(0, 2);
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            GLI_SHR_g_stDrawBlock.stNormals.a4_a4_x[i][j] = fDeterminant != 0.0f ? M_xMinor(i, j) / fDeterminant : M_xAt(i, j);
#undef M_xMinor
#undef M_xAt
}

static void fn_vTurnToCamera(float *a3_f, const struct MTH3D_tdstVector_ *p_stVector, ACP_tdxBool bPoint)
{
    int j;

    for (j = 0; j < 3; j++)
        a3_f[j] = p_stVector->xX * gs_stView.a4_a4_x[0][j] + p_stVector->xY * gs_stView.a4_a4_x[1][j] + p_stVector->xZ * gs_stView.a4_a4_x[2][j]
                  + (bPoint ? gs_stView.a4_a4_x[3][j] : 0.0f);
}

static void fn_vUpdateLights(void)
{
    struct GLI_SHR_tdstLightBlock_ *p_st = &GLI_SHR_g_stLightBlock;
    int i, j, iNb = 0;

    for (i = 0; i < C_ulNbLights; i++)
    {
        const struct GLI_tdstDriverLight_ *p_stLight = &gs_a_stLights[i];
        float *a4_fDirection = p_st->a_a4_fDirection[iNb], fLength;

        if (!gs_a_bLightIsOn[i])
            continue;
        if (iNb == GLI_SHR_C_ulNbLightsInShader)
        {
            GLI_SHR_fn_vSay("too many lights at once, one more is", i);
            break;
        }
        memcpy(p_st->a_a4_fDiffuse[iNb], &p_stLight->stDiffuse, 3 * sizeof(float));
        p_st->a_a4_fDiffuse[iNb][3] = (float)p_stLight->eType;
        memcpy(p_st->a_a4_fAmbient[iNb], &p_stLight->stAmbient, 3 * sizeof(float));
        p_st->a_a4_fAmbient[iNb][3] = p_stLight->xRange;
        fn_vTurnToCamera(p_st->a_a4_fPosition[iNb], &p_stLight->stPosition, TRUE);
        p_st->a_a4_fPosition[iNb][3] = p_stLight->xFalloff;
        fn_vTurnToCamera(a4_fDirection, &p_stLight->stDirection, FALSE);
        fLength = sqrtf(a4_fDirection[0] * a4_fDirection[0] + a4_fDirection[1] * a4_fDirection[1] + a4_fDirection[2] * a4_fDirection[2]);
        for (j = 0; j < 3 && fLength > 0.0f; j++)
            a4_fDirection[j] /= fLength;
        a4_fDirection[3] = cosf(p_stLight->xTheta / 2.0f);
        memcpy(p_st->a_a4_fShape[iNb], p_stLight->a3_xAttenuation, 3 * sizeof(float));
        p_st->a_a4_fShape[iNb][3] = cosf(p_stLight->xPhi / 2.0f);
        iNb++;
    }
    p_st->lNbLights = iNb;
}

void GLI_SHR_fn_vUpdateBlocks(ACP_tdxBool *p_bDrawBlock, ACP_tdxBool *p_bLightBlock)
{
    unsigned long ulChanged = GLI_SHR_g_stStates.ulChanged;
    int i;

    if (ulChanged & (GLI_SHR_E_ChangedStates | GLI_SHR_E_ChangedVertices))
        fn_vUpdateStates();
    if (ulChanged & (GLI_SHR_E_ChangedStages | GLI_SHR_E_ChangedTextures))
        fn_vUpdateStages();
    if (ulChanged & GLI_SHR_E_ChangedMatrices)
        fn_vUpdateMatrices();
    if (ulChanged & GLI_SHR_E_ChangedLights)
        fn_vUpdateLights();
    if (ulChanged & GLI_SHR_E_ChangedViewport)
        for (i = 0; i < 4; i++)
            GLI_SHR_g_stDrawBlock.a4_fViewport[i] = (float)GLI_SHR_g_stStates.a4_ulViewport[i];
    *p_bDrawBlock = (ulChanged & ~GLI_SHR_E_ChangedLights) != 0;
    *p_bLightBlock = (ulChanged & GLI_SHR_E_ChangedLights) != 0;
}
