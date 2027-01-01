#include <SDL3/SDL_stdinc.h>
#include "GLI/Specif/GLI_Drivers.h"

/* the first is the default; one that cannot begin gives way to the next */
static const GLI_tdstDriver *const gs_a_p_stDrivers[] =
{
#ifdef GLI_VULKAN
    &GLI_g_stDriverVK,
#endif
    &GLI_g_stDriverGL3,
#ifdef GLI_DIRECT3D8
    &GLI_g_stDriverD3D8,
#endif
};

#ifdef GLI_VULKAN
const GLI_tdstDriver *GLI_g_p_stDriver = &GLI_g_stDriverVK;
#else
const GLI_tdstDriver *GLI_g_p_stDriver = &GLI_g_stDriverGL3;
#endif

void GLI_fn_vSelectDriver(const char *szName)
{
    unsigned int i;

    for (i = 0; i < SDL_arraysize(gs_a_p_stDrivers); i++)
        if (!SDL_strcasecmp(gs_a_p_stDrivers[i]->szName, szName))
            GLI_g_p_stDriver = gs_a_p_stDrivers[i];
}

const GLI_tdstDriver *GLI_fn_p_stGetDriverAfter(const GLI_tdstDriver *p_stDriver)
{
    unsigned int i;

    for (i = 0; gs_a_p_stDrivers[i] != p_stDriver; i++)
        ;
    return gs_a_p_stDrivers[(i + 1) % SDL_arraysize(gs_a_p_stDrivers)];
}

const GLI_tdstDriver *GLI_fn_p_stGetNextDriver(void)
{
    return GLI_fn_p_stGetDriverAfter(GLI_g_p_stDriver);
}
