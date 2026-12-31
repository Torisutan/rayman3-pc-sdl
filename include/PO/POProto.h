#ifndef __PO_POPROTO_H__
#define __PO_POPROTO_H__
#include "HDL.h"

struct GEO_tdstVisualSet_;
struct PO_tdstPhysicalObject_;
struct tdstPhysicalCollSet_;

PCS_tdxHandleToPhysicalCollSet PO_fn_hGetCollideSet(PO_tdxHandleToPhysicalObject _hPhysicalObject);
GEO_tdxHandleToVisualSet PO_fn_hGetVisualSet(PO_tdxHandleToPhysicalObject _hPhysicalObject);

struct GEO_tdstBoundingSphere_;
struct GEO_tdstBoundingSphere_* PO_fn_hGetBoundingVolume(PO_tdxHandleToPhysicalObject _hPhysicalObject);

#endif
