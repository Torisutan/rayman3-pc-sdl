#ifndef __GLI_U_DRAW_H__
#define __GLI_U_DRAW_H__

#include "HDL.h"
#include "MTH/MTH_Real.h"
#include "acp_base.h"

struct GLD_tdstViewportAttributes_;
struct GLI_tdstMaterial_;
struct MTH3D_tdstVector_;

ACP_tdxBool fn_bDisplaySky(void *hCamSector, void *hCamera, void *p_stVpt);
int GLI_vDrawWorldSpriteWithUVsOrientedOpt(struct MTH3D_tdstVector_ *p_stCenter, ACP_tdxHandleOfMaterial hMaterial, MTH_tdxReal xSizeX, MTH_tdxReal xSizeY, MTH_tdxReal xU0, MTH_tdxReal xV0, MTH_tdxReal xU1, MTH_tdxReal xV1, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned int AnimTime, MTH_tdxReal xAngle);

#endif
