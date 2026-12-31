#ifndef __GLI_SPECIF_PC_DEVICECAPS_H__
#define __GLI_SPECIF_PC_DEVICECAPS_H__

#include <windows.h>
#include "ENG.h"
#include "GLI/Specif/GLI_Drivers.h"

/* ulTextureCaps of the device */
#define GLI_C_ulCapsMipMapping 0x04

extern struct tdstGliCaps_ GLI_g_stCaps;

BOOL GLI_bIsLightReflectionSupported(const struct GLI_tdstDriverCaps_ *p_stCaps);

void GLI_vReadDeviceCaps(void);

#endif
