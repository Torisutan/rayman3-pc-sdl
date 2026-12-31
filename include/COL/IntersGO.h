#ifndef __COL_INTERSGO_H__
#define __COL_INTERSGO_H__

#include "HDL.h"
#include "MTH/MTH_Real.h"
#include "acp_base.h"

struct COL_tdstCollideObject_;
struct GEO_tdstElementIndexedTriangles_;
struct GEO_tdstGeometricObject_;
struct GLI_tdstDataOfElement_;
struct GMT_tdstGameMaterial_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

struct COL_tdstElementAlignedBoxes_ {
    struct COL_tdstIndexedAlignedBox_* d_stListOfAlignedBoxes;
    ACP_tdxIndex xNbAlignedBoxes;
    ACP_tdxIndex xIndexOfParallelBox;
};

struct COL_tdstElementIndexedTriangles_ {
    GMT_tdxHandleToGameMaterial hMaterial;
    struct COL_tdstTripledIndex_* d_stListOfFacesTripled;
    struct MTH3D_tdstVector_* d_stListOfFacesNormals;
    ACP_tdxIndex xNbFaces;
    ACP_tdxIndex xIndexOfParallelBox;
    struct GEO_tdstElementIndexedTriangles_* p_stGeometricElementForVisualisation;
    struct COL_tdstTripledIndex_* d_stListOfFacesEdges;
    struct MTH3D_tdstVector_* d_stListOfEdgesNormals;
    MTH_tdxReal * d_xListOfEdgesCoeff;
    ACP_tdxIndex xNbEdges;
};

struct COL_tdstIndexedAlignedBox_ {
    short xMinPoint;
    short xMaxPoint;
    GMT_tdxHandleToGameMaterial hMaterial;
};

struct COL_tdstIndexedSphere_ {
    MTH_tdxReal xRadius;
    GMT_tdxHandleToGameMaterial hMaterial;
    short xCenterPoint;
};

struct COL_tdstTripledIndex_ {
    ACP_tdxIndex a3_xIndex[3];
};

extern unsigned int g_xMask;

ACP_tdxBool INT_fn_bDetectIntersectGeomObjWithGeomObj(struct COL_tdstCollideObject_* p_stGeomObj1, struct MAT_tdstTransformation_* _p_stMatrix1, struct COL_tdstCollideObject_* p_stGeomObj2, struct MAT_tdstTransformation_* _p_stMatrix2, GMT_tdxHandleToGameMaterial *_p_hMat1, GMT_tdxHandleToGameMaterial *_p_hMat2);
ACP_tdxBool INT_fn_bDetectIntersectSegmentWithFaceOfCollideObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct COL_tdstCollideObject_* p_stGeomObj);
ACP_tdxBool INT_fn_bGetInclusionPointInCollideObject(struct MTH3D_tdstVector_ *p_stPoint, struct COL_tdstCollideObject_ *p_stGeomObj);
ACP_tdxBool INT_fn_bIntersectSegmentWithFaceOfCollideObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVertexB, struct MTH3D_tdstVector_* p_stVectAB, struct COL_tdstCollideObject_* p_stGeomObj, ACP_tdxIndex xNbMaxElements, ACP_tdxIndex * p_xNbElements, struct GLI_tdstDataOfElement_* d_stDataOfElement);
ACP_tdxBool INT_fn_bIntersectSegmentWithFaceOfGeometricObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVertexB, struct MTH3D_tdstVector_* p_stVectAB, struct GEO_tdstGeometricObject_* p_stGeomObj, ACP_tdxIndex xNbMaxElements, ACP_tdxIndex * p_xNbElements, struct GLI_tdstDataOfElement_* d_stDataOfElement);
void INT_fn_vViewAndAddFaceElementInList(ACP_tdxIndex xNbMaxElements, ACP_tdxIndex * p_xNbElements, struct GLI_tdstDataOfElement_* d_stDataOfElement, struct MTH3D_tdstVector_* p_stVertexA, ACP_tdxBool bBack, struct MTH3D_tdstVector_* p_stHit, ACP_tdxIndex xElements, ACP_tdxIndex xDataElementIndex);

ACP_tdxBool INT_fn_bGetInclusionPointInGeometricObject(struct MTH3D_tdstVector_ *p_stPoint, struct COL_tdstCollideObject_ *p_stGeomObj);

#endif
