#include "GLI.h"
#include "GLI/Specif/d3d8.h"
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
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHABLENDENABLE, FALSE);
        GLI_g_stRenderStates.ulAlphaBlendEnable = FALSE;
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILENABLE, TRUE);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILREF, 0xA0);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILFUNC, D3DCMP_ALWAYS);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILPASS, D3DSTENCILOP_REPLACE);
}

void GLI_vEndStencilOfObject(void)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILENABLE, FALSE);
}

void GLI_vEndShadowVolumes(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILENABLE, FALSE);
    if (GLI_g_stRenderStates.ulZWriteEnable != TRUE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, TRUE);
        GLI_g_stRenderStates.ulZWriteEnable = TRUE;
    }
    if (GLI_g_stRenderStates.ulAlphaBlendEnable != FALSE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHABLENDENABLE, FALSE);
        GLI_g_stRenderStates.ulAlphaBlendEnable = FALSE;
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
    if (GLI_g_stRenderStates.xCullMode != (float)D3DCULL_CCW)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_CULLMODE, D3DCULL_CCW);
        GLI_g_stRenderStates.xCullMode = (float)D3DCULL_CCW;
    }
}

void GLI_vBeginFrontOfShadowVolumes(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    if (GLI_g_stRenderStates.ulZWriteEnable != FALSE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, FALSE);
        GLI_g_stRenderStates.ulZWriteEnable = FALSE;
    }
    if (GLI_g_stRenderStates.ulAlphaBlendEnable != TRUE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHABLENDENABLE, TRUE);
        GLI_g_stRenderStates.ulAlphaBlendEnable = TRUE;
    }
    if (GLI_g_stRenderStates.ulSrcBlend != D3DBLEND_ZERO)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_SRCBLEND, D3DBLEND_ZERO);
        GLI_g_stRenderStates.ulSrcBlend = D3DBLEND_ZERO;
    }
    if (GLI_g_stRenderStates.ulDestBlend != D3DBLEND_ONE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_DESTBLEND, D3DBLEND_ONE);
        GLI_g_stRenderStates.ulDestBlend = D3DBLEND_ONE;
    }
    if (GLI_g_a_stTextureStages[0].p_stTexture != NULL)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
        GLI_g_a_stTextureStages[0].p_stTexture = NULL;
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILENABLE, TRUE);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_SHADEMODE, D3DSHADE_FLAT);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILFUNC, D3DCMP_ALWAYS);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILREF, 1);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILMASK, 0xFFFFFFFF);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILWRITEMASK, 0xFFFFFFFF);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILPASS, D3DSTENCILOP_INCR);
    if (GLI_g_stRenderStates.xCullMode != (float)D3DCULL_CCW)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_CULLMODE, D3DCULL_CCW);
        GLI_g_stRenderStates.xCullMode = (float)D3DCULL_CCW;
    }
}

void GLI_vBeginBackOfShadowVolumes(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILPASS, D3DSTENCILOP_DECR);
    if (GLI_g_stRenderStates.xCullMode != (float)D3DCULL_CW)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_CULLMODE, D3DCULL_CW);
        GLI_g_stRenderStates.xCullMode = (float)D3DCULL_CW;
    }
}

void GLI_vSelectShadowedPixels(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    if (GLI_g_stRenderStates.ulZWriteEnable != FALSE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, FALSE);
        GLI_g_stRenderStates.ulZWriteEnable = FALSE;
    }
    if (GLI_g_stRenderStates.ulAlphaBlendEnable != TRUE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHABLENDENABLE, TRUE);
        GLI_g_stRenderStates.ulAlphaBlendEnable = TRUE;
    }
    if (GLI_g_stRenderStates.ulSrcBlend != D3DBLEND_ZERO)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_SRCBLEND, D3DBLEND_ZERO);
        GLI_g_stRenderStates.ulSrcBlend = D3DBLEND_ZERO;
    }
    if (GLI_g_stRenderStates.ulDestBlend != D3DBLEND_ONE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_DESTBLEND, D3DBLEND_ONE);
        GLI_g_stRenderStates.ulDestBlend = D3DBLEND_ONE;
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILREF, 0x7E);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILFUNC, D3DCMP_GREATEREQUAL);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILPASS, D3DSTENCILOP_KEEP);
}
