#include <string.h>
#include "GLI.h"
#include "GLI/Specif/d3d8.h"
#include "ENG.h"
#include "GLI/Specif/Init_Gli.h"
#include "GLI/Specif/PC_DeviceCaps.h"
#include "GLI/Specif/PC_HeatFx.h"
#include "GLI/Specif/PC_WaterEffect.h"
#include "GLI/Specif/PC_Device.h"

BOOL                     GLI_gs_bLightReflectionSupported;
BOOL                     GLI_gs_bLightReflectionTested;
struct tdstGliCaps_      GLI_g_stCaps;

BOOL GLI_bIsLightReflectionSupported(D3DCAPS8 *p_stCaps)
{
    if (!GLI_gs_bLightReflectionTested)
    {
        GLI_gs_bLightReflectionSupported = p_stCaps->TextureOpCaps & D3DTEXOPCAPS_DISABLE;
        GLI_gs_bLightReflectionTested = TRUE;
    }
    return GLI_gs_bLightReflectionSupported;
}

long GLI_lReadDeviceCaps(void)
{
    D3DCAPS8 stCaps;

    memset(&stCaps, 0, sizeof(D3DCAPS8));
    GLI_g_p_stD3D->lpVtbl->GetDeviceCaps(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, &stCaps);
    GLI_g_stCaps.ulMaxStreams = stCaps.MaxStreams;
    if (stCaps.TextureCaps & D3DPTEXTURECAPS_PERSPECTIVE)
        GLI_g_stCaps.ulTextureCaps |= GLI_C_ulCapsMipMapping;
    if (!GLI_bIsWaterEffectSupported(&stCaps))
        GLI_vActivateEffects(GLI_C_lEffectWaterCircles, FALSE);
    if (!GLI_bIsLightReflectionSupported(&stCaps))
        GLI_vActivateEffects(GLI_C_lEffectLightReflection, FALSE);
    GLI_bIsHeatFxSupported(&stCaps);
    return 0;
}
