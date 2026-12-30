#ifndef __GLI_SPECIF_PC_DEVICECAPS_H__
#define __GLI_SPECIF_PC_DEVICECAPS_H__

#include "ENG.h"
#include "GLI/Specif/d3d8.h"

/* ulTextureCaps of the device */
#define GLI_C_ulCapsMipMapping 0x04

extern struct tdstGliCaps_ GLI_g_stCaps;

BOOL FUN_00496a90(D3DCAPS8 *p_stCaps);

long FUN_00496ac0(void);

#endif
