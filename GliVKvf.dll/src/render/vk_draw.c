/* vk_draw.c : brings the states of the engine (GliShared) to Vulkan before each draw */
#include <string.h>
#include "GliVKvf/GliVKvf.h"

static const uint32_t gs_a_ulVertexShader[] =
{
#include "GliVKvf/GLI_FixedFunction.vert.h"
};
static const uint32_t gs_a_ulPixelShader[] =
{
#include "GliVKvf/GLI_FixedFunction.frag.h"
};

#define C_ulNoStream GLI_SHR_C_ulNbStreams      /* its vertices are all 0, for the parts a format does not have */
#define C_ulSizeOfNoStream 256
#define C_xLevelOfFirst 0.25f                   /* nearer to the first level than to the second */

/* what Vulkan wants to know long before the draw; the other states are set as they come */
struct GLI_VK_tdstPipeline_
{
    unsigned long ulVertexFormat;
    unsigned long eSrcBlend, eDestBlend, eBlendOp;      /* 0: no blending */
    unsigned long ulColorWrite;
    ACP_tdxBool bTargetHasAlpha;
    VkPipeline hPipeline;
};

static struct GLI_VK_tdstPipeline_ *gs_d_stPipelines;
static unsigned long gs_ulNbPipelines;
static VkPipelineCache gs_hCache;
static VkDescriptorSetLayout gs_hSetLayout;
static VkPipelineLayout gs_hLayout;
static VkShaderModule gs_hVertexShader, gs_hPixelShader;
static VkSampler gs_a_a_a_a_a_hSamplers[2][2][2][2][3];
static struct GLI_VK_tdstBuffer_ gs_stNoStream;
static struct GLI_tdstDriverTexture_ *gs_p_stNoTexture;
static struct GLI_tdstDriverTexture_ *gs_p_stTarget;
static ACP_tdxBool gs_bRendering;

/* where the blocks of the last draw are */
static VkBuffer gs_a2_hBlocks[2];
static uint32_t gs_a2_ulBlocks[2];
static uint64_t gs_ulBlocksSubmission;

/* ---- what is drawn into ---- */

void GLI_VK_fn_vEndRendering(void)
{
    if (!gs_bRendering)
        return;
    M_VK(CmdEndRendering)(GLI_VK_g_hCommands);
    gs_bRendering = FALSE;
}

/* NULL: the screen */
void GLI_VK_fn_vSetTarget(struct GLI_tdstDriverTexture_ *p_stTexture)
{
    GLI_VK_fn_vEndRendering();
    gs_p_stTarget = p_stTexture != NULL ? p_stTexture : GLI_VK_g_p_stScreen;
    GLI_SHR_g_stStates.ulChanged |= GLI_SHR_E_ChangedStates | GLI_SHR_E_ChangedViewport;
}

static void fn_vBeginRendering(void)
{
    VkRenderingAttachmentInfo stColor = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO }, stDepth = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };
    VkRenderingInfo stInfo = { VK_STRUCTURE_TYPE_RENDERING_INFO };

    if (gs_bRendering)
        return;
    gs_p_stTarget->ulDrawn = GLI_VK_g_ulSubmission;
    GLI_VK_fn_vSetLayout(GLI_VK_g_hCommands, &gs_p_stTarget->stImage, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    GLI_VK_fn_vSetLayout(GLI_VK_g_hCommands, &gs_p_stTarget->stDepth, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);
    stColor.imageView = gs_p_stTarget->stImage.hView;
    stColor.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    stColor.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    stColor.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    stDepth.imageView = gs_p_stTarget->stDepth.hView;
    stDepth.imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
    stDepth.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    stDepth.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    stInfo.renderArea.extent.width = gs_p_stTarget->ulWidth;
    stInfo.renderArea.extent.height = gs_p_stTarget->ulHeight;
    stInfo.layerCount = 1;
    stInfo.colorAttachmentCount = 1;
    stInfo.pColorAttachments = &stColor;
    stInfo.pDepthAttachment = stInfo.pStencilAttachment = &stDepth;
    M_VK(CmdBeginRendering)(GLI_VK_g_hCommands, &stInfo);
    gs_bRendering = TRUE;
}

/* only the part in the viewport, whatever may be written */
void GLI_VK_fn_vClear(unsigned long ulClear, unsigned long ulColor, MTH_tdxReal xZ, unsigned long ulStencil)
{
    const unsigned long *a4_ul = GLI_SHR_g_stStates.a4_ulViewport;
    VkClearAttachment a2_stClears[2];
    VkClearRect stRect;
    uint32_t ulNb = 0;

    memset(a2_stClears, 0, sizeof(a2_stClears));
    if (ulClear & GLI_E_ClearTarget)
    {
        a2_stClears[ulNb].aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        a2_stClears[ulNb].clearValue.color.float32[0] = ((ulColor >> 16) & 0xFF) / 255.0f;
        a2_stClears[ulNb].clearValue.color.float32[1] = ((ulColor >> 8) & 0xFF) / 255.0f;
        a2_stClears[ulNb].clearValue.color.float32[2] = (ulColor & 0xFF) / 255.0f;
        a2_stClears[ulNb].clearValue.color.float32[3] = (ulColor >> 24) / 255.0f;
        ulNb++;
    }
    if (ulClear & (GLI_E_ClearZBuffer | GLI_E_ClearStencil))
    {
        a2_stClears[ulNb].aspectMask = (ulClear & GLI_E_ClearZBuffer ? VK_IMAGE_ASPECT_DEPTH_BIT : 0) | (ulClear & GLI_E_ClearStencil ? VK_IMAGE_ASPECT_STENCIL_BIT : 0);
        a2_stClears[ulNb].clearValue.depthStencil.depth = xZ;
        a2_stClears[ulNb].clearValue.depthStencil.stencil = ulStencil;
        ulNb++;
    }
    if (ulNb == 0 || a4_ul[0] >= gs_p_stTarget->ulWidth || a4_ul[1] >= gs_p_stTarget->ulHeight || a4_ul[2] == 0 || a4_ul[3] == 0)
        return;
    stRect.rect.offset.x = a4_ul[0];
    stRect.rect.offset.y = a4_ul[1];
    stRect.rect.extent.width = SDL_min(a4_ul[2], gs_p_stTarget->ulWidth - a4_ul[0]);
    stRect.rect.extent.height = SDL_min(a4_ul[3], gs_p_stTarget->ulHeight - a4_ul[1]);
    stRect.baseArrayLayer = 0;
    stRect.layerCount = 1;
    fn_vBeginRendering();
    M_VK(CmdClearAttachments)(GLI_VK_g_hCommands, ulNb, a2_stClears, 1, &stRect);
}

/* ---- states ---- */

static VkCompareOp fn_eGetCompare(unsigned long eCompare)
{
    switch (eCompare)
    {
    case GLI_E_CompareEqual:
        return VK_COMPARE_OP_EQUAL;
    case GLI_E_CompareLessEqual:
        return VK_COMPARE_OP_LESS_OR_EQUAL;
    case GLI_E_CompareGreaterEqual:
        return VK_COMPARE_OP_GREATER_OR_EQUAL;
    case GLI_E_CompareAlways:
        return VK_COMPARE_OP_ALWAYS;
    }
    GLI_SHR_fn_vSay("no comparison", eCompare);
    return VK_COMPARE_OP_ALWAYS;
}

static VkBlendFactor fn_eGetBlend(unsigned long eBlend, ACP_tdxBool bTargetHasAlpha)
{
    switch (eBlend)
    {
    case GLI_E_BlendZero:
        return VK_BLEND_FACTOR_ZERO;
    case GLI_E_BlendOne:
        return VK_BLEND_FACTOR_ONE;
    case GLI_E_BlendSrcColor:
        return VK_BLEND_FACTOR_SRC_COLOR;
    case GLI_E_BlendSrcAlpha:
        return VK_BLEND_FACTOR_SRC_ALPHA;
    case GLI_E_BlendInvSrcAlpha:
        return VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    case GLI_E_BlendDestAlpha:
        return bTargetHasAlpha ? VK_BLEND_FACTOR_DST_ALPHA : VK_BLEND_FACTOR_ONE;
    case GLI_E_BlendDestColor:
        return VK_BLEND_FACTOR_DST_COLOR;
    }
    GLI_SHR_fn_vSay("no blending", eBlend);
    return VK_BLEND_FACTOR_ONE;
}

static VkStencilOp fn_eGetStencilOp(unsigned long eOp)
{
    switch (eOp)
    {
    case GLI_E_StencilOpKeep:
        return VK_STENCIL_OP_KEEP;
    case GLI_E_StencilOpReplace:
        return VK_STENCIL_OP_REPLACE;
    case GLI_E_StencilOpIncrease:
        return VK_STENCIL_OP_INCREMENT_AND_WRAP;
    case GLI_E_StencilOpDecrease:
        return VK_STENCIL_OP_DECREMENT_AND_WRAP;
    }
    GLI_SHR_fn_vSay("no stencil operation", eOp);
    return VK_STENCIL_OP_KEEP;
}

static void fn_vSetStates(void)
{
    const unsigned long *a_ul = GLI_SHR_g_stStates.a_ulStates;
    VkCommandBuffer hCommands = GLI_VK_g_hCommands;

    M_VK(CmdSetDepthTestEnable)(hCommands, a_ul[GLI_E_StateZEnable] != 0);
    M_VK(CmdSetDepthWriteEnable)(hCommands, a_ul[GLI_E_StateZWriteEnable] != 0);
    M_VK(CmdSetDepthCompareOp)(hCommands, fn_eGetCompare(a_ul[GLI_E_StateZFunc]));
    /* the front is what is clockwise to the player */
    M_VK(CmdSetCullMode)(hCommands, a_ul[GLI_E_StateCullMode] == GLI_E_CullNone ? VK_CULL_MODE_NONE
                                    : a_ul[GLI_E_StateCullMode] == GLI_E_CullClockwise ? VK_CULL_MODE_FRONT_BIT : VK_CULL_MODE_BACK_BIT);
    M_VK(CmdSetStencilTestEnable)(hCommands, a_ul[GLI_E_StateStencilEnable] != 0);
    M_VK(CmdSetStencilOp)(hCommands, VK_STENCIL_FACE_FRONT_AND_BACK, fn_eGetStencilOp(a_ul[GLI_E_StateStencilFail]), fn_eGetStencilOp(a_ul[GLI_E_StateStencilPass]),
                          fn_eGetStencilOp(a_ul[GLI_E_StateStencilZFail]), fn_eGetCompare(a_ul[GLI_E_StateStencilFunc]));
    M_VK(CmdSetStencilCompareMask)(hCommands, VK_STENCIL_FACE_FRONT_AND_BACK, a_ul[GLI_E_StateStencilMask]);
    M_VK(CmdSetStencilWriteMask)(hCommands, VK_STENCIL_FACE_FRONT_AND_BACK, a_ul[GLI_E_StateStencilWriteMask]);
    M_VK(CmdSetStencilReference)(hCommands, VK_STENCIL_FACE_FRONT_AND_BACK, a_ul[GLI_E_StateStencilRef]);
}

static void fn_vSetViewport(void)
{
    const unsigned long *a4_ul = GLI_SHR_g_stStates.a4_ulViewport;
    VkViewport stViewport;
    VkRect2D stAll = { { 0, 0 } };

    stViewport.x = (float)a4_ul[0];
    stViewport.y = (float)a4_ul[1];
    stViewport.width = (float)SDL_max(a4_ul[2], 1);
    stViewport.height = (float)a4_ul[3];
    stViewport.minDepth = 0.0f;
    stViewport.maxDepth = 1.0f;
    stAll.extent.width = gs_p_stTarget->ulWidth;
    stAll.extent.height = gs_p_stTarget->ulHeight;
    M_VK(CmdSetViewport)(GLI_VK_g_hCommands, 0, 1, &stViewport);
    M_VK(CmdSetScissor)(GLI_VK_g_hCommands, 0, 1, &stAll);
}

/* ---- pipelines ---- */

static VkPipeline fn_hCreatePipeline(const struct GLI_VK_tdstPipeline_ *p_stWanted)
{
    static const VkDynamicState a_eDynamic[] =
    {
        VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR, VK_DYNAMIC_STATE_CULL_MODE, VK_DYNAMIC_STATE_PRIMITIVE_TOPOLOGY,
        VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE, VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE, VK_DYNAMIC_STATE_DEPTH_COMPARE_OP, VK_DYNAMIC_STATE_STENCIL_TEST_ENABLE,
        VK_DYNAMIC_STATE_STENCIL_OP, VK_DYNAMIC_STATE_STENCIL_COMPARE_MASK, VK_DYNAMIC_STATE_STENCIL_WRITE_MASK, VK_DYNAMIC_STATE_STENCIL_REFERENCE,
        VK_DYNAMIC_STATE_VERTEX_INPUT_BINDING_STRIDE
    };
    static const VkFormat a5_eFloats[5] = { VK_FORMAT_B8G8R8A8_UNORM, VK_FORMAT_R32_SFLOAT, VK_FORMAT_R32G32_SFLOAT, VK_FORMAT_R32G32B32_SFLOAT, VK_FORMAT_R32G32B32A32_SFLOAT };
    struct GLI_SHR_tdstAttribute_ a_stParts[GLI_SHR_E_NbAttributes];
    VkVertexInputAttributeDescription a_stAttributes[GLI_SHR_E_NbAttributes];
    VkVertexInputBindingDescription a_stStreams[C_ulNoStream + 1];
    VkPipelineShaderStageCreateInfo a2_stShaders[2] = { { VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO }, { VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO } };
    VkPipelineVertexInputStateCreateInfo stVertices = { VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO };
    VkPipelineInputAssemblyStateCreateInfo stPrimitives = { VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO };
    VkPipelineViewportStateCreateInfo stViewport = { VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO };
    VkPipelineRasterizationStateCreateInfo stRaster = { VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO };
    VkPipelineMultisampleStateCreateInfo stSamples = { VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO };
    VkPipelineDepthStencilStateCreateInfo stDepth = { VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO };
    VkPipelineColorBlendAttachmentState stBlend;
    VkPipelineColorBlendStateCreateInfo stBlends = { VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO };
    VkPipelineDynamicStateCreateInfo stDynamic = { VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO };
    VkPipelineRenderingCreateInfo stTarget = { VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO };
    VkGraphicsPipelineCreateInfo stInfo = { VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO };
    VkFormat eColorFormat = GLI_VK_C_eColorFormat;
    VkPipeline hPipeline;
    unsigned long i;

    GLI_SHR_fn_vGetVertexParts(p_stWanted->ulVertexFormat, a_stParts);
    for (i = 0; i < GLI_SHR_E_NbAttributes; i++)
    {
        a_stAttributes[i].location = i;
        a_stAttributes[i].binding = a_stParts[i].bUsed ? a_stParts[i].ulStream : C_ulNoStream;
        a_stAttributes[i].format = a5_eFloats[a_stParts[i].bUsed ? a_stParts[i].ucNbFloats : 4];
        a_stAttributes[i].offset = a_stParts[i].bUsed ? a_stParts[i].ulOffset : 0;
    }
    for (i = 0; i <= C_ulNoStream; i++)
    {
        a_stStreams[i].binding = i;
        a_stStreams[i].stride = 0;
        a_stStreams[i].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
    }
    stVertices.vertexAttributeDescriptionCount = GLI_SHR_E_NbAttributes;
    stVertices.pVertexAttributeDescriptions = a_stAttributes;
    stVertices.vertexBindingDescriptionCount = C_ulNoStream + 1;
    stVertices.pVertexBindingDescriptions = a_stStreams;
    a2_stShaders[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    a2_stShaders[0].module = gs_hVertexShader;
    a2_stShaders[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    a2_stShaders[1].module = gs_hPixelShader;
    a2_stShaders[0].pName = a2_stShaders[1].pName = "main";
    stPrimitives.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    stViewport.viewportCount = stViewport.scissorCount = 1;
    stRaster.polygonMode = VK_POLYGON_MODE_FILL;
    stRaster.frontFace = VK_FRONT_FACE_CLOCKWISE;
    stRaster.lineWidth = 1.0f;
    stSamples.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

    memset(&stBlend, 0, sizeof(stBlend));
    if (p_stWanted->eBlendOp != 0)
    {
        stBlend.blendEnable = VK_TRUE;
        stBlend.srcColorBlendFactor = stBlend.srcAlphaBlendFactor = fn_eGetBlend(p_stWanted->eSrcBlend, p_stWanted->bTargetHasAlpha);
        stBlend.dstColorBlendFactor = stBlend.dstAlphaBlendFactor = fn_eGetBlend(p_stWanted->eDestBlend, p_stWanted->bTargetHasAlpha);
        stBlend.colorBlendOp = stBlend.alphaBlendOp = p_stWanted->eBlendOp == GLI_E_BlendOpRevSubtract ? VK_BLEND_OP_REVERSE_SUBTRACT : VK_BLEND_OP_ADD;
    }
    stBlend.colorWriteMask = (p_stWanted->ulColorWrite & GLI_E_ColorWriteRed ? VK_COLOR_COMPONENT_R_BIT : 0) | (p_stWanted->ulColorWrite & GLI_E_ColorWriteGreen ? VK_COLOR_COMPONENT_G_BIT : 0)
                             | (p_stWanted->ulColorWrite & GLI_E_ColorWriteBlue ? VK_COLOR_COMPONENT_B_BIT : 0) | (p_stWanted->ulColorWrite & GLI_E_ColorWriteAlpha ? VK_COLOR_COMPONENT_A_BIT : 0);
    stBlends.attachmentCount = 1;
    stBlends.pAttachments = &stBlend;
    stDynamic.dynamicStateCount = SDL_arraysize(a_eDynamic);
    stDynamic.pDynamicStates = a_eDynamic;
    stTarget.colorAttachmentCount = 1;
    stTarget.pColorAttachmentFormats = &eColorFormat;
    stTarget.depthAttachmentFormat = stTarget.stencilAttachmentFormat = GLI_VK_g_eDepthFormat;

    stInfo.pNext = &stTarget;
    stInfo.stageCount = 2;
    stInfo.pStages = a2_stShaders;
    stInfo.pVertexInputState = &stVertices;
    stInfo.pInputAssemblyState = &stPrimitives;
    stInfo.pViewportState = &stViewport;
    stInfo.pRasterizationState = &stRaster;
    stInfo.pMultisampleState = &stSamples;
    stInfo.pDepthStencilState = &stDepth;
    stInfo.pColorBlendState = &stBlends;
    stInfo.pDynamicState = &stDynamic;
    stInfo.layout = gs_hLayout;
    return M_VK(CreateGraphicsPipelines)(GLI_VK_g_hDevice, gs_hCache, 1, &stInfo, NULL, &hPipeline) == VK_SUCCESS ? hPipeline : VK_NULL_HANDLE;
}

static VkPipeline fn_hGetPipeline(void)
{
    const unsigned long *a_ul = GLI_SHR_g_stStates.a_ulStates;
    struct GLI_VK_tdstPipeline_ st, *d_st;
    unsigned long i;

    memset(&st, 0, sizeof(st));
    st.ulVertexFormat = GLI_SHR_g_stStates.ulVertexFormat;
    if (a_ul[GLI_E_StateAlphaBlendEnable])
    {
        st.eSrcBlend = a_ul[GLI_E_StateSrcBlend];
        st.eDestBlend = a_ul[GLI_E_StateDestBlend];
        st.eBlendOp = a_ul[GLI_E_StateBlendOp];
    }
    st.ulColorWrite = a_ul[GLI_E_StateColorWriteEnable];
    st.bTargetHasAlpha = GLI_VK_fn_bHasAlpha(gs_p_stTarget);
    for (i = 0; i < gs_ulNbPipelines; i++)
    {
        st.hPipeline = gs_d_stPipelines[i].hPipeline;
        if (!memcmp(&st, &gs_d_stPipelines[i], sizeof(st)))
            return st.hPipeline;
    }
    d_st = (struct GLI_VK_tdstPipeline_ *)SDL_realloc(gs_d_stPipelines, (gs_ulNbPipelines + 1) * sizeof(st));
    if (d_st == NULL)
        return VK_NULL_HANDLE;
    gs_d_stPipelines = d_st;
    st.hPipeline = fn_hCreatePipeline(&st);
    if (st.hPipeline == VK_NULL_HANDLE)
        GLI_SHR_fn_vSay("no pipeline for the vertex format", st.ulVertexFormat);
    gs_d_stPipelines[gs_ulNbPipelines++] = st;
    return st.hPipeline;
}

/* ---- before a draw ---- */

static VkSampler fn_hGetSampler(const unsigned long *a_ulStage)
{
    VkSampler *p_h = &gs_a_a_a_a_a_hSamplers[a_ulStage[GLI_E_StageAddressU] == GLI_E_AddressClamp][a_ulStage[GLI_E_StageAddressV] == GLI_E_AddressClamp]
                      [a_ulStage[GLI_E_StageMagFilter] == GLI_E_FilterLinear][a_ulStage[GLI_E_StageMinFilter] == GLI_E_FilterLinear][SDL_min(a_ulStage[GLI_E_StageMipFilter], GLI_E_FilterLinear)];
    VkSamplerCreateInfo stInfo = { VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO };

    if (*p_h != VK_NULL_HANDLE)
        return *p_h;
    stInfo.addressModeU = a_ulStage[GLI_E_StageAddressU] == GLI_E_AddressClamp ? VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE : VK_SAMPLER_ADDRESS_MODE_REPEAT;
    stInfo.addressModeV = a_ulStage[GLI_E_StageAddressV] == GLI_E_AddressClamp ? VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE : VK_SAMPLER_ADDRESS_MODE_REPEAT;
    stInfo.addressModeW = stInfo.addressModeU;
    stInfo.magFilter = a_ulStage[GLI_E_StageMagFilter] == GLI_E_FilterLinear ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
    stInfo.minFilter = a_ulStage[GLI_E_StageMinFilter] == GLI_E_FilterLinear ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
    stInfo.mipmapMode = a_ulStage[GLI_E_StageMipFilter] == GLI_E_FilterLinear ? VK_SAMPLER_MIPMAP_MODE_LINEAR : VK_SAMPLER_MIPMAP_MODE_NEAREST;
    stInfo.maxLod = a_ulStage[GLI_E_StageMipFilter] == GLI_E_FilterNone ? C_xLevelOfFirst : VK_LOD_CLAMP_NONE;
    if (M_VK(CreateSampler)(GLI_VK_g_hDevice, &stInfo, NULL, p_h) != VK_SUCCESS)
        GLI_SHR_fn_vSay("no sampler, stage", a_ulStage[GLI_E_StageTexCoordIndex]);
    return *p_h;
}

static ACP_tdxBool fn_bSendBlock(int i, const void *p_vBlock, unsigned long ulSize)
{
    VkDeviceSize ulOffset;
    void *p_v = GLI_VK_fn_p_vGetUpload(ulSize, &gs_a2_hBlocks[i], &ulOffset);

    if (p_v == NULL)
        return FALSE;
    memcpy(p_v, p_vBlock, ulSize);
    gs_a2_ulBlocks[i] = (uint32_t)ulOffset;
    return TRUE;
}

/* TRUE: one of them stands elsewhere now */
static ACP_tdxBool fn_bSendBlocks(void)
{
    static struct GLI_SHR_tdstDrawBlock_ s_stSentDraw;
    static struct GLI_SHR_tdstLightBlock_ s_stSentLights;
    ACP_tdxBool bAll = gs_ulBlocksSubmission != GLI_VK_g_ulSubmission, bDraw, bLights;

    GLI_SHR_fn_vUpdateBlocks(&bDraw, &bLights);
    /* most draws change buffers and textures only: nothing of that is in the blocks */
    bDraw = bAll || (bDraw && memcmp(&s_stSentDraw, &GLI_SHR_g_stDrawBlock, sizeof(s_stSentDraw)));
    bLights = bAll || (bLights && memcmp(&s_stSentLights, &GLI_SHR_g_stLightBlock, sizeof(s_stSentLights)));
    if (bDraw && fn_bSendBlock(0, &GLI_SHR_g_stDrawBlock, sizeof(s_stSentDraw)))
        s_stSentDraw = GLI_SHR_g_stDrawBlock;
    if (bLights && fn_bSendBlock(1, &GLI_SHR_g_stLightBlock, sizeof(s_stSentLights)))
        s_stSentLights = GLI_SHR_g_stLightBlock;
    gs_ulBlocksSubmission = GLI_VK_g_ulSubmission;
    return bDraw || bLights;
}

static void fn_vSetVertices(void)
{
    VkBuffer a_hBuffers[C_ulNoStream + 1], hIndices = GLI_VK_fn_hUseBuffer(GLI_SHR_g_stStates.p_stIndices);
    VkDeviceSize a_ulOffsets[C_ulNoStream + 1] = { 0 }, a_ulSizes[C_ulNoStream + 1] = { 0 };
    int i;

    for (i = 0; i <= C_ulNoStream; i++)
    {
        a_hBuffers[i] = i < C_ulNoStream ? GLI_VK_fn_hUseBuffer(GLI_SHR_g_stStates.a_stStreams[i].p_stBuffer) : VK_NULL_HANDLE;
        if (a_hBuffers[i] == VK_NULL_HANDLE)
            a_hBuffers[i] = gs_stNoStream.hBuffer;
        else
            a_ulSizes[i] = GLI_SHR_g_stStates.a_stStreams[i].ulVertexSize;
    }
    M_VK(CmdBindVertexBuffers2)(GLI_VK_g_hCommands, 0, C_ulNoStream + 1, a_hBuffers, a_ulOffsets, NULL, a_ulSizes);
    if (hIndices != VK_NULL_HANDLE)
        M_VK(CmdBindIndexBuffer)(GLI_VK_g_hCommands, hIndices, 0, VK_INDEX_TYPE_UINT16);
}

static ACP_tdxBool fn_bPrepareDraw(enum GLI_tdePrimitive_ ePrimitive)
{
    static VkImageView s_a_hViews[GLI_SHR_C_ulNbStages];
    static VkSampler s_a_hSamplers[GLI_SHR_C_ulNbStages];
    static VkPipeline s_hPipeline;
    unsigned long ulChanged, i;

    /* first: copies end the rendering */
    if (GLI_SHR_g_stStates.ulChanged & GLI_SHR_E_ChangedTextures)
        for (i = 0; i < GLI_SHR_C_ulNbStages; i++)
            if (GLI_SHR_g_stStates.a_p_stTextures[i] != NULL)
                GLI_VK_fn_vUseTexture(GLI_SHR_g_stStates.a_p_stTextures[i]);
    if (GLI_SHR_g_stStates.ulChanged & GLI_SHR_E_ChangedVertices)
    {
        GLI_VK_fn_vSendBuffer(GLI_SHR_g_stStates.p_stIndices);
        for (i = 0; i < C_ulNoStream; i++)
            GLI_VK_fn_vSendBuffer(GLI_SHR_g_stStates.a_stStreams[i].p_stBuffer);
    }
    fn_vBeginRendering();
    ulChanged = GLI_SHR_g_stStates.ulChanged;
    if (ulChanged & (GLI_SHR_E_ChangedStates | GLI_SHR_E_ChangedVertices))
    {
        s_hPipeline = fn_hGetPipeline();
        if (s_hPipeline != VK_NULL_HANDLE)
            M_VK(CmdBindPipeline)(GLI_VK_g_hCommands, VK_PIPELINE_BIND_POINT_GRAPHICS, s_hPipeline);
    }
    if (s_hPipeline == VK_NULL_HANDLE)
        return FALSE;
    if (ulChanged & GLI_SHR_E_ChangedStates)
        fn_vSetStates();
    if (ulChanged & GLI_SHR_E_ChangedViewport)
        fn_vSetViewport();
    if (ulChanged & GLI_SHR_E_ChangedVertices)
        fn_vSetVertices();
    if (ulChanged & (GLI_SHR_E_ChangedStages | GLI_SHR_E_ChangedTextures))
        for (i = 0; i < GLI_SHR_C_ulNbStages; i++)
        {
            struct GLI_tdstDriverTexture_ *p_stTexture = GLI_SHR_g_stStates.a_p_stTextures[i];

            s_a_hViews[i] = p_stTexture != NULL ? p_stTexture->hReadView : gs_p_stNoTexture->hReadView;
            s_a_hSamplers[i] = fn_hGetSampler(GLI_SHR_g_stStates.a_a_ulStageStates[i]);
        }
    if ((ulChanged != 0 && fn_bSendBlocks()) || (ulChanged & (GLI_SHR_E_ChangedStages | GLI_SHR_E_ChangedTextures)))
    {
        VkDescriptorSet hSet = GLI_VK_fn_hGetDescriptorSet(gs_hSetLayout, gs_a2_hBlocks, s_a_hViews, s_a_hSamplers);

        if (hSet == VK_NULL_HANDLE)
        {
            GLI_SHR_fn_vSay("no descriptor set, submission", (unsigned long)GLI_VK_g_ulSubmission);
            return FALSE;
        }
        M_VK(CmdBindDescriptorSets)(GLI_VK_g_hCommands, VK_PIPELINE_BIND_POINT_GRAPHICS, gs_hLayout, 0, 1, &hSet, 2, gs_a2_ulBlocks);
    }
    M_VK(CmdSetPrimitiveTopology)(GLI_VK_g_hCommands, ePrimitive == GLI_E_TriangleList ? VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST
                                                      : ePrimitive == GLI_E_TriangleStrip ? VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP : VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN);
    GLI_SHR_g_stStates.ulChanged = 0;
    return TRUE;
}

void GLI_VK_fn_vDrawPrimitives(enum GLI_tdePrimitive_ ePrimitive, unsigned long ulFirstVertex, unsigned long ulNbPrimitives)
{
    if (GLI_SHR_g_stStates.a_stStreams[0].p_stBuffer == NULL || ulNbPrimitives == 0 || !fn_bPrepareDraw(ePrimitive))
        return;
    M_VK(CmdDraw)(GLI_VK_g_hCommands, GLI_SHR_fn_ulGetNbVertices(ePrimitive, ulNbPrimitives), 1, ulFirstVertex, 0);
}

void GLI_VK_fn_vDrawIndexedPrimitives(enum GLI_tdePrimitive_ ePrimitive, unsigned long ulNbVertices, unsigned long ulFirstIndex, unsigned long ulNbPrimitives)
{
    if (GLI_SHR_g_stStates.a_stStreams[0].p_stBuffer == NULL || GLI_SHR_g_stStates.p_stIndices == NULL || ulNbPrimitives == 0 || !fn_bPrepareDraw(ePrimitive))
        return;
    M_VK(CmdDrawIndexed)(GLI_VK_g_hCommands, GLI_SHR_fn_ulGetNbVertices(ePrimitive, ulNbPrimitives), 1, ulFirstIndex, GLI_SHR_g_stStates.ulFirstVertex, 0);
}

/* ---- begin and end ---- */

static VkShaderModule fn_hCreateShader(const uint32_t *a_ulCode, size_t ulSize)
{
    VkShaderModuleCreateInfo stInfo = { VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO };
    VkShaderModule hShader;

    stInfo.codeSize = ulSize;
    stInfo.pCode = a_ulCode;
    return M_VK(CreateShaderModule)(GLI_VK_g_hDevice, &stInfo, NULL, &hShader) == VK_SUCCESS ? hShader : VK_NULL_HANDLE;
}

ACP_tdxBool GLI_VK_fn_bInitDraw(void)
{
    static const unsigned long s_ulWhite = 0xFFFFFFFF;
    VkDescriptorSetLayoutBinding a_stBindings[2 + GLI_SHR_C_ulNbStages];
    VkDescriptorSetLayoutCreateInfo stSet = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO };
    VkPipelineLayoutCreateInfo stLayout = { VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO };
    VkPipelineCacheCreateInfo stCache = { VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO };
    int i;

    memset(a_stBindings, 0, sizeof(a_stBindings));
    for (i = 0; i < SDL_arraysize(a_stBindings); i++)
    {
        a_stBindings[i].binding = i;
        a_stBindings[i].descriptorCount = 1;
        a_stBindings[i].descriptorType = i < 2 ? VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC : VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        a_stBindings[i].stageFlags = i < 2 ? VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT : VK_SHADER_STAGE_FRAGMENT_BIT;
    }
    stSet.bindingCount = SDL_arraysize(a_stBindings);
    stSet.pBindings = a_stBindings;
    stLayout.setLayoutCount = 1;
    stLayout.pSetLayouts = &gs_hSetLayout;
    if (M_VK(CreateDescriptorSetLayout)(GLI_VK_g_hDevice, &stSet, NULL, &gs_hSetLayout) != VK_SUCCESS
        || M_VK(CreatePipelineLayout)(GLI_VK_g_hDevice, &stLayout, NULL, &gs_hLayout) != VK_SUCCESS
        || M_VK(CreatePipelineCache)(GLI_VK_g_hDevice, &stCache, NULL, &gs_hCache) != VK_SUCCESS)
        return FALSE;
    gs_hVertexShader = fn_hCreateShader(gs_a_ulVertexShader, sizeof(gs_a_ulVertexShader));
    gs_hPixelShader = fn_hCreateShader(gs_a_ulPixelShader, sizeof(gs_a_ulPixelShader));
    if (gs_hVertexShader == VK_NULL_HANDLE || gs_hPixelShader == VK_NULL_HANDLE
        || !GLI_VK_fn_bCreateBuffer(&gs_stNoStream, C_ulSizeOfNoStream, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 0, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
        return FALSE;
    memset(gs_stNoStream.p_ucMapped, 0, C_ulSizeOfNoStream);
    gs_p_stNoTexture = GLI_VK_fn_p_stCreateTexture(1, 1, 1, GLI_E_Format8888);
    if (gs_p_stNoTexture == NULL)
        return FALSE;
    GLI_VK_fn_vCopyInTexture(gs_p_stNoTexture, 0, &s_ulWhite, sizeof(s_ulWhite), GLI_E_Format8888);
    GLI_SHR_fn_vResetStates();
    return TRUE;
}

/* the card is idle */
void GLI_VK_fn_vReleaseDraw(void)
{
    VkSampler *a_hSamplers = &gs_a_a_a_a_a_hSamplers[0][0][0][0][0];
    unsigned long i;

    for (i = 0; i < gs_ulNbPipelines; i++)
        M_VK(DestroyPipeline)(GLI_VK_g_hDevice, gs_d_stPipelines[i].hPipeline, NULL);
    SDL_free(gs_d_stPipelines);
    gs_d_stPipelines = NULL;
    gs_ulNbPipelines = 0;
    for (i = 0; i < sizeof(gs_a_a_a_a_a_hSamplers) / sizeof(VkSampler); i++)
        M_VK(DestroySampler)(GLI_VK_g_hDevice, a_hSamplers[i], NULL);
    memset(gs_a_a_a_a_a_hSamplers, 0, sizeof(gs_a_a_a_a_a_hSamplers));
    if (gs_stNoStream.hBuffer != VK_NULL_HANDLE)
        GLI_VK_fn_vReleaseBuffer(&gs_stNoStream);
    if (gs_p_stNoTexture != NULL)
        GLI_VK_fn_vReleaseTexture(gs_p_stNoTexture);
    gs_p_stNoTexture = gs_p_stTarget = NULL;
    M_VK(DestroyShaderModule)(GLI_VK_g_hDevice, gs_hVertexShader, NULL);
    M_VK(DestroyShaderModule)(GLI_VK_g_hDevice, gs_hPixelShader, NULL);
    M_VK(DestroyPipelineCache)(GLI_VK_g_hDevice, gs_hCache, NULL);
    M_VK(DestroyPipelineLayout)(GLI_VK_g_hDevice, gs_hLayout, NULL);
    M_VK(DestroyDescriptorSetLayout)(GLI_VK_g_hDevice, gs_hSetLayout, NULL);
    gs_hVertexShader = gs_hPixelShader = VK_NULL_HANDLE;
    gs_hCache = VK_NULL_HANDLE;
    gs_hLayout = VK_NULL_HANDLE;
    gs_hSetLayout = VK_NULL_HANDLE;
    gs_ulBlocksSubmission = 0;
    gs_bRendering = FALSE;
}
