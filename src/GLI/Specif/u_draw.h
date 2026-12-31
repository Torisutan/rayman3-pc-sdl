#ifndef __GLI_SPECIF_U_DRAW_H__
#define __GLI_SPECIF_U_DRAW_H__
#include "HDL.h"
#include "MTH/MTH_Real.h"

struct GLD_tdstViewportAttributes_;
struct GLI_tdstMaterial_;
struct MTH3D_tdstVector_;

extern void GLI_vDisplayFrame(struct MTH3D_tdstVector_ *pPosition, struct MTH3D_tdstVector_ *pDirection, float Transparency, struct GLD_tdstViewportAttributes_ *_p_stViewport);
extern long GLI_vDrawWorldOrthoPlanarSprite(struct MTH3D_tdstVector_ *p_stCenter, ACP_tdxHandleOfMaterial hMaterial, MTH_tdxReal xSizeX, MTH_tdxReal xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulDepth, struct MTH3D_tdstVector_ *p_stAxisX, struct MTH3D_tdstVector_ *p_stAxisZ);
extern long GLI_vDrawWorldPlanarSprite(struct MTH3D_tdstVector_ *p_stCenter, ACP_tdxHandleOfMaterial hMaterial, MTH_tdxReal xSizeX, MTH_tdxReal xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulDepth);

#endif
