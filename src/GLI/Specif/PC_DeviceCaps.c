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
unsigned int                    GLI_g_ulRefreshesPerPicture = 1;

#define C_xLowestRefreshRate    40.0f
#define C_xHighestRefreshRate   210.0f      /* the steps of the engine are counted in milliseconds */

ACP_tdxBool GLI_bIsLightReflectionSupported(const struct GLI_tdstDriverCaps_ *p_stCaps)
{
    if (!GLI_gs_bLightReflectionTested)
    {
        GLI_gs_bLightReflectionSupported = p_stCaps->bCanEndStages;
        GLI_gs_bLightReflectionTested = TRUE;
    }
    return GLI_gs_bLightReflectionSupported;
}

/* FIX(BUGS.md#123): a monitor faster than the engine can count gets a picture with every second refresh, or every third ... */
static void GLI_vSetRefreshRate(MTH_tdxReal xRate)
{
    GLI_g_ulRefreshesPerPicture = 1;
    if (xRate < C_xLowestRefreshRate)
        xRate = 60.0f;
    while (xRate / GLI_g_ulRefreshesPerPicture >= C_xHighestRefreshRate)
        GLI_g_ulRefreshesPerPicture++;
    GLI_g_stCaps.fRefreshRate = xRate / GLI_g_ulRefreshesPerPicture;
}

void GLI_vReadDeviceCaps(void)
{
    struct GLI_tdstDriverCaps_ stCaps;

    GLI_g_p_stDriver->vGetCaps(&stCaps);
    GLI_vSetRefreshRate((float)stCaps.ulRefreshRate);
    GLI_g_stCaps.ulMaxStreams = stCaps.ulMaxStreams;
    if (stCaps.bMipMapping)
        GLI_g_stCaps.ulTextureCaps |= GLI_C_ulCapsMipMapping;
    if (!GLI_bIsWaterEffectSupported(&stCaps))
        GLI_vActivateEffects(GLI_C_lEffectWaterCircles, FALSE);
    if (!GLI_bIsLightReflectionSupported(&stCaps))
        GLI_vActivateEffects(GLI_C_lEffectLightReflection, FALSE);
    GLI_bIsHeatFxSupported(&stCaps);
}
