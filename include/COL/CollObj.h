#ifndef __COL_COLLOBJ_H__
#define __COL_COLLOBJ_H__

#include "acp_base.h"
#include "MTH/MTH3d.h"

struct COL_tdstIndexedSphere_;
struct COL_tdstOctree_;
struct MTH3D_tdstVector_;
struct MTH4D_tdstVector_;

struct COL_tdstCollideObject_ {
    ACP_tdxIndex xNbPoints;
    ACP_tdxIndex xNbElements;
    ACP_tdxIndex xNbParallelBoxes;
    struct MTH3D_tdstVector_* d_stListOfPoints;
    short* d_xListOfElementsTypes;
    void** d_stListOfElements;
    struct COL_tdstOctree_* p_stOctree;
    struct COL_tdstParallelBox_* d_stListOfParallelBoxes;
    MTH_tdxReal xBoudingSphereRadius;
    struct MTH3D_tdstVector_ xBoudingSphereCenter;
};

struct COL_tdstElementSpheres_ {
    struct COL_tdstIndexedSphere_* d_stListOfSpheres;
    ACP_tdxIndex xNbSpheres;
    ACP_tdxIndex xIndexOfParallelBox;
};

struct COL_tdstParallelBox_ {
    struct MTH3D_tdstVector_ stMinPoint;
    struct MTH3D_tdstVector_ stMaxPoint;
};

struct COL_tdstCollideObject_* COL_fn_hTransformTableOfObjectInOneObjectForGAM(struct COL_tdstCollideObject_* _hGeoObj, struct COL_tdstCollideObject_** a_hTableOfGeoObj, ACP_tdxIndex xNbOfObjects);
struct MTH3D_tdstVector_* COL_fn_pGetMaxPointOfParallelBox(struct COL_tdstParallelBox_* _p_stParallelBox);
struct MTH3D_tdstVector_* COL_fn_pGetMinPointOfParallelBox(struct COL_tdstParallelBox_* _p_stParallelBox);
void COL_fn_vAddObjectToSphere(struct COL_tdstCollideObject_ *_hGeometricObject, struct MTH3D_tdstVector_ *_p_stSphereCenter, MTH_tdxReal *_p_xSphereRadius);
void COL_fn_vComputeBoundingSphereOfOneSphereAndOnePoint(struct MTH3D_tdstVector_* _p_stReturnedSphereCenter, MTH_tdxReal * _p_xReturnedSphereRadius, struct MTH3D_tdstVector_* _p_stFirstSphereCenter, MTH_tdxReal _xFirstSphereRadius, struct MTH3D_tdstVector_* _p_stSecondSphereCenter);
void COL_fn_vComputeBoundingSphereOfTwoSpheres(struct MTH3D_tdstVector_* _p_stReturnedSphereCenter, MTH_tdxReal * _p_xReturnedSphereRadius, struct MTH3D_tdstVector_* _p_stFirstSphereCenter, MTH_tdxReal _xFirstSphereRadius, struct MTH3D_tdstVector_* _p_stSecondSphereCenter, MTH_tdxReal _xSecondSphereRadius);
void COL_fn_vGetInfoFromGeometricSphere(struct MTH3D_tdstVector_* _p_stSphereCenter, MTH_tdxReal * _p_xSphereRadius, struct COL_tdstCollideObject_* _hBoundingVolume);
void COL_fn_vUpdateMinMaxBoxWithPoint(struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint, struct MTH3D_tdstVector_* p_stPoint);
void COL_vComputeObjectParallelBox(struct COL_tdstCollideObject_* hObject, short xParallelBox);
void COL_vCreateCollideObject(struct COL_tdstCollideObject_ **p_hObject, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements);
void COL_vCreateObjectListOfParallelBox(struct COL_tdstCollideObject_* hObject, ACP_tdxIndex xNumberOfParallelBoxes);
void COL_vEndModifyObject(struct COL_tdstCollideObject_* hObject);
void COL_vGetNormalOfGeometricObjectElement(struct COL_tdstCollideObject_ *hObject, ACP_tdxIndex xElementIndex, ACP_tdxIndex xDataElementIndex, struct MTH3D_tdstVector_ *p_stNormal);
void COL_vGetPointOfObject(struct COL_tdstCollideObject_* hObject, struct MTH3D_tdstVector_* p_stPoint, ACP_tdxIndex xIndexOfPoint);
void COL_vSetPointOfObject(struct COL_tdstCollideObject_* hObject, struct MTH3D_tdstVector_* p_stPoint, ACP_tdxIndex xIndexOfPoint);
ACP_tdxIndex COL_xGetCollideObjectNumberOfElementsMax(struct COL_tdstCollideObject_* hObject);
ACP_tdxIndex COL_xGetCollideObjectNumberOfPoints(struct COL_tdstCollideObject_* hObject);
short COL_xGetElementType(struct COL_tdstCollideObject_* hObject, short xElement);
ACP_tdxIndex COL_xGetParallelBoxIndexOfElement(struct COL_tdstCollideObject_* hObject, ACP_tdxIndex xIndexElement);

struct COL_tdstBoundingSphere_;
struct MTH3D_tdstVector_ *COL_fn_pGetCenterPointOfBoundingSphere(struct COL_tdstBoundingSphere_ *_hBoundingSphere);
MTH_tdxReal COL_fn_xGetRadiusOfBoundingSphere(struct COL_tdstBoundingSphere_ *_hBoundingSphere);

#endif
