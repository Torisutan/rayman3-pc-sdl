#include "GLI.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/GLI_Drivers.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Specif/PC_Stencil.h"

#define C_StencilStart 0x7F

void GLI_vClearStencil(void)
{
    GLI_g_p_stD3DDevice->lpVtbl->Clear(GLI_g_p_stD3DDevice, 0, NULL, D3DCLEAR_STENCIL, 0, 0.0f, C_StencilStart);
}

void GLI_vBeginStencilOfObject(void)
{
    if (GLI_g_stRenderStates.ulAlphaBlendEnable != FALSE)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateAlphaBlendEnable, FALSE);
        GLI_g_stRenderStates.ulAlphaBlendEnable = FALSE;
    }
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilEnable, TRUE);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilRef, 0xA0);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilFunc, GLI_E_CompareAlways);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilPass, GLI_E_StencilOpReplace);
}

void GLI_vEndStencilOfObject(void)
{
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilEnable, FALSE);
}

void GLI_vEndShadowVolumes(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilEnable, FALSE);
    if (GLI_g_stRenderStates.ulZWriteEnable != TRUE)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateZWriteEnable, TRUE);
        GLI_g_stRenderStates.ulZWriteEnable = TRUE;
    }
    if (GLI_g_stRenderStates.ulAlphaBlendEnable != FALSE)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateAlphaBlendEnable, FALSE);
        GLI_g_stRenderStates.ulAlphaBlendEnable = FALSE;
    }
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateShadeMode, GLI_E_ShadeGouraud);
    if (GLI_g_stRenderStates.xCullMode != (float)GLI_E_CullCounterClockwise)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateCullMode, GLI_E_CullCounterClockwise);
        GLI_g_stRenderStates.xCullMode = (float)GLI_E_CullCounterClockwise;
    }
}

void GLI_vBeginFrontOfShadowVolumes(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    if (GLI_g_stRenderStates.ulZWriteEnable != FALSE)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateZWriteEnable, FALSE);
        GLI_g_stRenderStates.ulZWriteEnable = FALSE;
    }
    if (GLI_g_stRenderStates.ulAlphaBlendEnable != TRUE)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateAlphaBlendEnable, TRUE);
        GLI_g_stRenderStates.ulAlphaBlendEnable = TRUE;
    }
    if (GLI_g_stRenderStates.ulSrcBlend != GLI_E_BlendZero)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateSrcBlend, GLI_E_BlendZero);
        GLI_g_stRenderStates.ulSrcBlend = GLI_E_BlendZero;
    }
    if (GLI_g_stRenderStates.ulDestBlend != GLI_E_BlendOne)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateDestBlend, GLI_E_BlendOne);
        GLI_g_stRenderStates.ulDestBlend = GLI_E_BlendOne;
    }
    if (GLI_g_a_stTextureStages[0].p_stTexture != NULL)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
        GLI_g_a_stTextureStages[0].p_stTexture = NULL;
    }
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilEnable, TRUE);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateShadeMode, GLI_E_ShadeFlat);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilFunc, GLI_E_CompareAlways);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilRef, 1);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilZFail, GLI_E_StencilOpKeep);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilFail, GLI_E_StencilOpKeep);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilMask, 0xFFFFFFFF);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilWriteMask, 0xFFFFFFFF);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilPass, GLI_E_StencilOpIncrease);
    if (GLI_g_stRenderStates.xCullMode != (float)GLI_E_CullCounterClockwise)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateCullMode, GLI_E_CullCounterClockwise);
        GLI_g_stRenderStates.xCullMode = (float)GLI_E_CullCounterClockwise;
    }
}

void GLI_vBeginBackOfShadowVolumes(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilPass, GLI_E_StencilOpDecrease);
    if (GLI_g_stRenderStates.xCullMode != (float)GLI_E_CullClockwise)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateCullMode, GLI_E_CullClockwise);
        GLI_g_stRenderStates.xCullMode = (float)GLI_E_CullClockwise;
    }
}

void GLI_vSelectShadowedPixels(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    if (GLI_g_stRenderStates.ulZWriteEnable != FALSE)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateZWriteEnable, FALSE);
        GLI_g_stRenderStates.ulZWriteEnable = FALSE;
    }
    if (GLI_g_stRenderStates.ulAlphaBlendEnable != TRUE)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateAlphaBlendEnable, TRUE);
        GLI_g_stRenderStates.ulAlphaBlendEnable = TRUE;
    }
    if (GLI_g_stRenderStates.ulSrcBlend != GLI_E_BlendZero)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateSrcBlend, GLI_E_BlendZero);
        GLI_g_stRenderStates.ulSrcBlend = GLI_E_BlendZero;
    }
    if (GLI_g_stRenderStates.ulDestBlend != GLI_E_BlendOne)
    {
        GLI_g_p_stDriver->vSetRenderState(GLI_E_StateDestBlend, GLI_E_BlendOne);
        GLI_g_stRenderStates.ulDestBlend = GLI_E_BlendOne;
    }
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilRef, 0x7E);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilFunc, GLI_E_CompareGreaterEqual);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateStencilPass, GLI_E_StencilOpKeep);
}
