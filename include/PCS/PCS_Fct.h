#ifndef __PCS_PCS_FCT_H__
#define __PCS_PCS_FCT_H__
#include "HDL.h"

struct COL_tdstCollideObject_;
struct tdstPhysicalCollSet_;

struct COL_tdstCollideObject_* PCS_fn_hGetGeoObjOfPhysicalCollSet(unsigned char ucZoneType, PCS_tdxHandleToPhysicalCollSet _hPhyCollSet);

#endif
