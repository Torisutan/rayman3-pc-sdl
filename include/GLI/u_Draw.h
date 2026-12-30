#ifndef __GLI_U_DRAW_H__
#define __GLI_U_DRAW_H__

#include "acp_base.h"

struct GLD_tdstViewportAttributes_;
struct GLI_tdstMaterial_;
struct MTH3D_tdstVector_;

unsigned char fn_bDisplaySky(void *hCamSector, void *hCamera, void *p_stVpt);
int GLI_vDrawWorldSpriteWithUVsOrientedOpt(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, float xU0, float xV0, float xU1, float xV1, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned int AnimTime, float xAngle);

#endif
