#ifndef __GEO_GEOSPRIT_H__
#define __GEO_GEOSPRIT_H__
#include "HDL.h"
#include "acp_base.h"
#include "MTH/MTH_Real.h"

struct GLI_tdstMaterial_;
struct MTH2D_tdstVector_;

struct GEO_tdstSprite_ {
    ACP_tdxIndex xNbSprites;
    short* d_xSpriteDrawMode;
    MTH_tdxReal * d_xThresholds;
    struct MTH2D_tdstVector_* d_xSizeOfSprite;
    struct MTH2D_tdstVector_* d_xDisplacementOfSprite;
    ACP_tdxHandleOfMaterial *d_hVisualMaterial;
};

#define GEO_C_lSpriteDrawDisable       4
#define GEO_C_lSpriteDrawMode2DRotativ 2
#define GEO_C_lSpriteDrawMode2DScaled  1

#endif
