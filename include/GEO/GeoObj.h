#ifndef __GEO_GEOOBJ_H__
#define __GEO_GEOOBJ_H__

#include "HDL.h"
#include "MTH/MTH3d.h"

struct GEO_tdstDoubledIndex_;
struct GEO_tdstEdge_;
struct GLI_tdstCamera_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

/* ulType: how the object turns to the camera */
enum {
    GEO_C_ulNoLookAt = 0,
    GEO_C_ulLookAt = 1,
    GEO_C_ulLookAtAroundZ = 2,
    GEO_C_ulLookAtAroundY = 3
};

struct GEO_tdstGeometricObject_ {
    struct MTH3D_tdstVector_* d_stListOfPoints;
    struct MTH3D_tdstVector_* d_stListOfPointsNormals;
    float** d_dfVertexTransparency;
    unsigned char ucTransparencyIsDeformed;
    unsigned char ucIsDeformed;
    short* d_xListOfElementsTypes;
    void** d_stListOfElements;
    struct GEO_tdstEdge_* d_stListOfEdges;
    struct GEO_tdstParallelBox_* d_stListOfParallelBoxes;
    unsigned int ulType;
    ACP_tdxIndex xNbPoints;
    ACP_tdxIndex xNbElements;
    ACP_tdxIndex xNbEdges;
    ACP_tdxIndex xNbParallelBoxes;
    MTH_tdxReal xBoudingSphereRadius;
    struct MTH3D_tdstVector_ xBoudingSphereCenter;
    struct GEO_tdstDoubledIndex_* d_stListOfEdgesDI;
    ACP_tdxIndex xNbEdgesDI;
    unsigned char ucOutlined;
    unsigned char ucUnknown43;
    unsigned long ulUnknown44;
    int bUsedForShadowDrawing;
    int bUsedForShadowCreating;
    unsigned int bIsStatic;
    unsigned long ulUnknown54;
    unsigned long ulSpecialDrawFlags;
};

struct GEO_tdstParallelBox_ {
    struct MTH3D_tdstVector_ stMinPoint;
    struct MTH3D_tdstVector_ stMaxPoint;
};

struct GLD_tdstViewportAttributes_;

ACP_tdxBool GEO_bIsLookAt(struct GEO_tdstGeometricObject_* p_stObj);
void GEO_vCreateTMPGeometricObject(struct GEO_tdstGeometricObject_** p_hObject, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements);
void GEO_vTurnLookAt(struct GEO_tdstGeometricObject_ *p_stObj, struct GLD_tdstViewportAttributes_ *hVpt, struct GLI_tdstCamera_ *_pstCameraFromPushBuffer, struct MAT_tdstTransformation_ *p_stCurrentMatrix);
struct GEO_tdstParallelBox_* GEO_hGetParallelBox(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xParallelBox);
void GEO_vCreateGeometricObject(ACP_tdxHandleOfObject *p_hObject, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements);
void GEO_vCreateObjectListOfParallelBox(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xNumberOfParallelBoxes);
void GEO_vEndModifyObject(ACP_tdxHandleOfObject hObject);
unsigned char GEO_vGetFaceSurfaceSpeed(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xElement, ACP_tdxIndex xFace, struct MTH3D_tdstVector_* p_vSpeed, int lMTIndex);
void GEO_vGetNormalOfGeometricObjectElement(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xElementIndex, ACP_tdxIndex xDataElementIndex, struct MTH3D_tdstVector_* p_stNormal);
void GEO_vGetPointOfObject(ACP_tdxHandleOfObject hObject, struct MTH3D_tdstVector_* p_stPoint, ACP_tdxIndex xIndexOfPoint);
void GEO_vInitGeometricObject(struct GEO_tdstGeometricObject_* p_stObjectToCreate, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements);
void GEO_vSetPointOfObject(ACP_tdxHandleOfObject hObject, struct MTH3D_tdstVector_* p_stPoint, ACP_tdxIndex xIndexOfPoint);
void GEO_xComputeIndexUsedByElements(struct GEO_tdstGeometricObject_* p_stObj);
ACP_tdxIndex GEO_xGetParallelBoxIndexOfElement(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xIndexElement);
void GEO_vComputeObjectParallelBox(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xParallelBox);
void GEO_xComputeObjectNormals(struct GEO_tdstGeometricObject_* p_stObj);

#define C_lMaxVertexPerObject 5000
#define GEO_C_xNoParallelBox	((ACP_tdxIndex)-1)

/* ulSpecialDrawFlags */
#define GEO_C_ulDrawHeat            0x08
#define GEO_C_ulDrawReflectionMask  0x10
#define GEO_C_ulDrawReflection      0x20
#define GEO_C_ulDrawAllLights       0x40

void GEO_xComputeNormalWeightedBySurf( struct MTH3D_tdstVector_ *p_stPResult, struct MTH3D_tdstVector_ *p_stPA, struct MTH3D_tdstVector_ *p_stPB, struct MTH3D_tdstVector_ *p_stPC);
void GEO_xComputeObjectSphereBox(ACP_tdxHandleOfObject hObject, struct MTH3D_tdstVector_* p_stCenter, MTH_tdxReal * p_xRadius);
ACP_tdxHandleOfMaterial GEO_hGetMaterialOfElement(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xElement, ACP_tdxIndex xIndex);

#endif
