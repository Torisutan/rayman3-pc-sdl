#ifndef __GMT_GMTFUNC_H__
#define __GMT_GMTFUNC_H__
#include "HDL.h"
#include "MTH/MTH_Real.h"

struct GMT_tdstCollideMaterial_;
struct MTH3D_tdstVector_;

extern unsigned char g_ucGmtModuleId;

struct MTH3D_tdstVector_* GMT_fn_p_stGetCollideMaterialDirectionHandle(GMT_tdxHandleToCollideMaterial hCollideMaterial);
unsigned short GMT_fn_wGetCollideMaterialTypeForAi(GMT_tdxHandleToCollideMaterial hCollideMaterial);
MTH_tdxReal GMT_fn_xGetCollideMaterialCoeff(GMT_tdxHandleToCollideMaterial hCollideMaterial);

#endif
