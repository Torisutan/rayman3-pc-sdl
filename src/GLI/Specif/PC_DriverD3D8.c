/* PC_DriverD3D8.c : the driver that passes everything on to Direct3D 8, as retail did */
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/GLI_Drivers.h"

static void fn_vSetRenderState(enum GLI_tdeRenderState_ eState, unsigned long ulValue)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, eState, ulValue);
}

static void fn_vSetStageState(unsigned long ulStage, enum GLI_tdeStageState_ eState, unsigned long ulValue)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, ulStage, eState, ulValue);
}

/* the structures of the table are Direct3D's with other names */
static void fn_vSetTransform(unsigned long eTransform, const struct GLI_tdstMatrix_ *p_stMatrix)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, eTransform, (const D3DMATRIX *)p_stMatrix);
}

static void fn_vSetMaterial(const struct GLI_tdstDriverMaterial_ *p_stMaterial)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetMaterial(GLI_g_p_stD3DDevice, (const D3DMATERIAL8 *)p_stMaterial);
}

static void fn_vSetLight(unsigned long ulLight, const struct GLI_tdstDriverLight_ *p_stLight)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetLight(GLI_g_p_stD3DDevice, ulLight, (const D3DLIGHT8 *)p_stLight);
}

static void fn_vEnableLight(unsigned long ulLight, ACP_tdxBool bOn)
{
    GLI_g_p_stD3DDevice->lpVtbl->LightEnable(GLI_g_p_stD3DDevice, ulLight, bOn);
}

static void fn_vSetViewport(unsigned long ulLeft, unsigned long ulTop, unsigned long ulWidth, unsigned long ulHeight)
{
    D3DVIEWPORT8 stViewport;

    stViewport.X = ulLeft;
    stViewport.Y = ulTop;
    stViewport.Width = ulWidth;
    stViewport.Height = ulHeight;
    stViewport.MinZ = 0.0f;
    stViewport.MaxZ = 1.0f;
    GLI_g_p_stD3DDevice->lpVtbl->SetViewport(GLI_g_p_stD3DDevice, &stViewport);
}

const GLI_tdstDriver GLI_g_stDriverD3D8 =
{
    fn_vSetRenderState,
    fn_vSetStageState,
    fn_vSetTransform,
    fn_vSetMaterial,
    fn_vSetLight,
    fn_vEnableLight,
    fn_vSetViewport
};
