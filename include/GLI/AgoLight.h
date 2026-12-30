#ifndef __GLI_AGOLIGHT_H__
#define __GLI_AGOLIGHT_H__

#include "acp_base.h"
struct GEO_tdstColor_;
struct GLD_tdstViewportAttributes_;
struct MTH3D_tdstVector_;
void TestAddAGOLight(struct GLD_tdstViewportAttributes_ *_p_stVpt, struct MTH3D_tdstVector_ *_p_stPosition, struct GEO_tdstColor_ *_p_stColor, float _xFar);
void FUN_00592150(struct GLD_tdstViewportAttributes_ *_p_stVpt, struct MTH3D_tdstVector_ *_p_stAmbientColor, struct MTH3D_tdstVector_ *_p_stDirection, struct MTH3D_tdstVector_ *_p_stColor);
void FUN_00592110(struct GLD_tdstViewportAttributes_ *_p_stVpt);

#endif
