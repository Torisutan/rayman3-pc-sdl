#ifndef __GLI_SPECIF_PC_DEVICECAPS_H__
#define __GLI_SPECIF_PC_DEVICECAPS_H__

#include "ENG.h"
#include "GLI/Specif/GLI_Drivers.h"

/* ulTextureCaps of the device */
#define GLI_C_ulCapsMipMapping 0x04

extern struct tdstGliCaps_ GLI_g_stCaps;        /* fRefreshRate: pictures a second, for the engine */
extern unsigned int GLI_g_ulRefreshesPerPicture;    /* of the monitor; more than one when it is very fast */

ACP_tdxBool GLI_bIsLightReflectionSupported(const struct GLI_tdstDriverCaps_ *p_stCaps);

void GLI_vReadDeviceCaps(void);

#endif
