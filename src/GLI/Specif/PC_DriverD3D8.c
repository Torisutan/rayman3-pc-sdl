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

const GLI_tdstDriver GLI_g_stDriverD3D8 =
{
    fn_vSetRenderState,
    fn_vSetStageState
};
