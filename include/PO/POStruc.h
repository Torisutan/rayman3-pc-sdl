#ifndef __PO_POSTRUC_H__
#define __PO_POSTRUC_H__
#include "HDL.h"

struct COL_tdstBoundingSphere_;
struct GEO_tdstVisualSet_;
struct tdstPhysicalCollSet_;

struct PO_tdstPhysicalObject_ {
    GEO_tdxHandleToVisualSet _hVisualSet;
    PCS_tdxHandleToPhysicalCollSet _hCollideSet;
    struct COL_tdstBoundingSphere_* _hVisualBoundingVolume;
    struct COL_tdstBoundingSphere_* _hCollideBoundingVolume;
};

#endif
