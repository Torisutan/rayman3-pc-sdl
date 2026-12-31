#include "GLI.h"
#include "GLI/Specif/GLI_Drivers.h"
#include "ENG.h"
#include "GLI/Specif/Init_Gli.h"
#include "GLI/Specif/PC_DeviceCaps.h"
#include "GLI/Specif/PC_HeatFx.h"
#include "GLI/Specif/PC_WaterEffect.h"
#include "GLI/Specif/PC_Device.h"

ACP_tdxBool                     GLI_gs_bLightReflectionSupported;
ACP_tdxBool                     GLI_gs_bLightReflectionTested;
struct tdstGliCaps_      GLI_g_stCaps;

ACP_tdxBool GLI_bIsLightReflectionSupported(const struct GLI_tdstDriverCaps_ *p_stCaps)
{
    if (!GLI_gs_bLightReflectionTested)
    {
        GLI_gs_bLightReflectionSupported = p_stCaps->bCanEndStages;
        GLI_gs_bLightReflectionTested = TRUE;
    }
    return GLI_gs_bLightReflectionSupported;
}

void GLI_vReadDeviceCaps(void)
{
    struct GLI_tdstDriverCaps_ stCaps;

    GLI_g_p_stDriver->vGetCaps(&stCaps);
    GLI_g_stCaps.fRefreshRate = (float)stCaps.ulRefreshRate;
    GLI_g_stCaps.ulMaxStreams = stCaps.ulMaxStreams;
    if (stCaps.bMipMapping)
        GLI_g_stCaps.ulTextureCaps |= GLI_C_ulCapsMipMapping;
    if (!GLI_bIsWaterEffectSupported(&stCaps))
        GLI_vActivateEffects(GLI_C_lEffectWaterCircles, FALSE);
    if (!GLI_bIsLightReflectionSupported(&stCaps))
        GLI_vActivateEffects(GLI_C_lEffectLightReflection, FALSE);
    GLI_bIsHeatFxSupported(&stCaps);
}
