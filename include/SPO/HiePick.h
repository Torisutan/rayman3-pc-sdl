#ifndef __SPO_HIEPICK_H__
#define __SPO_HIEPICK_H__

#include "HDL.h"
#include "PIC/Pick_st.h"
#include "acp_base.h"

struct COL_tdstCollideObject_;
struct GEO_tdstGeometricObject_;
struct GMT_tdstCollideMaterial_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;

struct HIE_tdstPickInfo_ {
    HIE_tdxHandleToSuperObject hSprObject;
    ACP_tdxHandleOfObject hGeoObject;
    struct COL_tdstCollideObject_* hCollideObject;
    struct PIC_tdstPickedObject_ stPickedObject;
};

ACP_tdxBool HIE_bDetectIntersectSegmentWithSuperObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, HIE_tdxHandleToSuperObject _hSprObj);
ACP_tdxBool HIE_bIntersectSegmentWithFirstSuperObject(struct MTH3D_tdstVector_ *_p_stVertexA, struct MTH3D_tdstVector_ *_p_stVectAB, HIE_tdxHandleToSuperObject hSprObj, struct MTH3D_tdstVector_ *_p_stHit, struct MTH3D_tdstVector_ *_p_stNormal, HIE_tdxHandleToSuperObject *_p_hSprObjHit, GMT_tdxHandleToCollideMaterial *_p_hColMat);
signed char HIE_cDetectObjectIntersectSegmentWithSuperObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, HIE_tdxHandleToSuperObject _hSprObj, signed char cTypeOfSearch, struct COL_tdstCollideObject_** a_hHandleOnResult, short* p_NbOfObjectsFound);

#define HIE_C_DepthPickingObjects 3

#endif
