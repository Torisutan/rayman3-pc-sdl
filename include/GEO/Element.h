#ifndef __GEO_ELEMENT_H__
#define __GEO_ELEMENT_H__

#include "GEO/Fmd.h"
#include "HDL.h"
#include "MTH/MTH2d.h"
#include "MTH/MTH3d.h"

struct ACP_tdst2DUVValues_;
struct GEO_tdstColor_;
struct GEO_tdstFaceMapDescriptor_;
struct GEO_tdstGeometricObject_;
struct GEO_tdstSprite_;
struct GLI_tdstMaterial_;
struct MTH3D_tdstVector_;

struct GEO_tdstDoubledIndex_ {
    ACP_tdxIndex a2_xIndex[2];
};

struct GEO_tdstElementAlignedBoxes_ {
    struct GEO_tdstIndexedAlignedBox_* d_stListOfAlignedBoxes;
    ACP_tdxIndex xNbAlignedBoxes;
    ACP_tdxIndex xIndexOfParallelBox;
};

struct GEO_tdstElementCones_ {
    struct GEO_tdstIndexedCone_* d_stListOfCones;
    ACP_tdxIndex xNbCones;
    ACP_tdxIndex xIndexOfParallelBox;
};

struct GEO_tdstElementFaceMapDescriptors_ {
    ACP_tdxIndex xNbFaces;
    struct GEO_tdstFaceMapTriangle_* d_stListOfFacesQuadrupled;
    struct MTH3D_tdstVector_* d_stListOfFacesNormals;
    ACP_tdxIndex xIndexOfParallelBox;
};

struct GEO_tdstElementIndexedTriangles_ {
    ACP_tdxHandleOfMaterial hVisualMaterial;
    ACP_tdxIndex xNbFaces;
    ACP_tdxIndex xNbElementUV;
    ACP_tdxIndex xNbUVStages;
    struct GEO_tdstTripledIndex_* d_stListOfFacesTripled;
    struct GEO_tdstTripledIndex_* d_stListOfFacesTripledIndexUV;
    struct MTH3D_tdstVector_* d_stListOfFacesNormals;
    struct ACP_tdst2DUVValues_* d_stListOfElementUV;
    struct GEO_tdstTripledIndex_* d_stListOfFacesEdges;
    struct GEO_tdstTripledIndex_* d_stListOfFacesAdjacent;
    short* d_stListOfIndexUsedByThisElement;
    ACP_tdxIndex xNumberOfIndexsUsed;
    ACP_tdxIndex xIndexOfParallelBox;
    void *p_xSpecialValue;   /* the vertex buffers of the driver; quads: their indices */
    ACP_tdxBool bVisibleInPortal;
    unsigned char ucNotUsed;
    ACP_tdxIndex xNbOptimizedVertices;
    short* a2_d_xOptimizedVertices[2];
    ACP_tdxIndex xNbStripIndices;
    ACP_tdxIndex xNbListTriangles;
    short* a2_d_xOptimizedIndices[2];
    unsigned long ulMultiTextureFunction;
    long lOnlyTextureStage;
};

struct GEO_tdstElementLines_ {
    MTH_tdxReal xThickness;
    struct GEO_tdstDoubledIndex_* d_stListOfLineIndex;
    ACP_tdxHandleOfMaterial *d_hListOfLinesVisualMaterial;
    struct GEO_tdstColor_* d_stListOfLinesReceivedLightIntensity;
    ACP_tdxIndex xNbLines;
    ACP_tdxIndex xIndexOfParallelBox;
};

struct GEO_tdstElementPoints_ {
    MTH_tdxReal xFatness;
    short *d_xListOfPointIndex;
    ACP_tdxHandleOfMaterial hVisualMaterial;
    ACP_tdxIndex xNbPoints;
    ACP_tdxIndex xIndexOfParallelBox;
};

struct GEO_tdstElementSpheres_ {
    struct GEO_tdstIndexedSphere_* d_stListOfSpheres;
    ACP_tdxIndex xNbSpheres;
    ACP_tdxIndex xIndexOfParallelBox;
};

struct GEO_tdstElementSprite_ {
    struct GEO_tdstIndexedSprite_* d_stListOfSprites;
    ACP_tdxIndex xNbSprites;
    ACP_tdxIndex xIndexOfParallelBox;
    signed char cFastDraw;
    void *p_stOwnerObject;
};

struct GEO_tdstElementTMeshes_ {
    ACP_tdxHandleOfMaterial hVisualMaterial;
    ACP_tdxIndex xNbMeshAtoms;
    ACP_tdxIndex xNbFaces;
    ACP_tdxIndex xNbUV;
    void *d_stListOfMeshAtoms;
    struct MTH3D_tdstVector_* d_stListOfFacesNormals;
    struct ACP_tdst2DUVValues_* d_stListOfElementUV;
    ACP_tdxIndex xIndexOfParallelBox;
};

struct GEO_tdstTripledIndex_ {
    ACP_tdxIndex a3_xIndex[3];
};

struct GEO_tdstFaceMapTriangle_ {
    struct GEO_tdstTripledIndex_ stFaceTripled;
    ACP_tdxHandleOfFMD hFaceMapDescriptor;
};

struct GEO_tdstIndexedAlignedBox_ {
    short xMinPoint;
    short xMaxPoint;
    ACP_tdxHandleOfMaterial hVisualMaterial;
};

struct GEO_tdstIndexedCone_ {
    short xTopPoint;
    short xBasePoint;
    MTH_tdxReal xBaseRadius;
    ACP_tdxHandleOfMaterial hVisualMaterial;
};

struct GEO_tdstIndexedSphere_ {
    MTH_tdxReal xRadius;
    ACP_tdxHandleOfMaterial hVisualMaterial;
    short xCenterPoint;
};

struct GEO_tdstIndexedSprite_ {
    ACP_tdxHandleOfSprite hSprite;
    struct MTH2D_tdstVector_ stSize;
    struct MTH3D_tdstVector_ stAxe;
    struct ACP_tdst2DUVValues_ stUVpos;
    struct ACP_tdst2DUVValues_ stUVsize;
    short xCenterPoint;
};

extern unsigned char g_ucGEOModuleId;

struct GEO_tdstElementIndexedTriangles_* GEO_p_stAllocElementIndexedTriangles(ACP_tdxIndex xNbFaces, ACP_tdxIndex xNbElementUV, ACP_tdxIndex xNbUVStages);
void GEO_vCreateElementCones(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement *p_hElement, ACP_tdxIndex xNbCones);
void GEO_vCreateElementSpheres(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement *p_hElement, ACP_tdxIndex xNbSpheres);
void GEO_vSetCenterPointOfIndexedSphere(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xNumberOfSphere, ACP_tdxIndex xIndexOfPoint);
void GEO_vSetPointsOfIndexedCone(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xNumberOfCone, ACP_tdxIndex xTopPoint, ACP_tdxIndex xBasePoint);
void GEO_vSetRadiusOfIndexedCone(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xNumberOfCone, MTH_tdxReal xRadius);
void GEO_vSetRadiusOfIndexedSphere(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xNumberOfSphere, MTH_tdxReal xRadius);
void GEO_vSetVisualMaterialOfIndexedCone(ACP_tdxHandleOfObject hObject, short hElement, ACP_tdxIndex xNumberOfCone, ACP_tdxHandleOfMaterial hVisualMaterial);
void GEO_vSetVisualMaterialOfIndexedSphere(ACP_tdxHandleOfObject hObject, short hElement, ACP_tdxIndex xNumberOfSphere, ACP_tdxHandleOfMaterial hVisualMaterial);
int GEO_lGetIndexedTriangleNbFaces(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement);
void GEO_vGetFaceOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xIndexOfFace, short* p_xPoint1, short* p_xPoint2, short* p_xPoint3);
void GEO_vSetIndexedUVOfFaceOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xIndexOfFace, ACP_tdxIndex xUV1, ACP_tdxIndex xUV2, ACP_tdxIndex xUV3);
void GEO_vSetUVOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xIndexOfUV, struct ACP_tdst2DUVValues_* p_stUV);
void GEO_vSetFaceOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xIndexOfFace, ACP_tdxIndex xPoint1, ACP_tdxIndex xPoint2, ACP_tdxIndex xPoint3);
void GEO_vCreateElementIndexedTriangles(ACP_tdxHandleOfObject hObject, short* p_hElement, ACP_tdxIndex xNbFaces, ACP_tdxIndex xNbElementUV, ACP_tdxIndex xNbUVStages);

#define GEO_C_xElementAlignedBoxes        8
#define GEO_C_xElementCones								9
#define GEO_C_xElementDeformationSetInfo	13
#define GEO_C_xElementFaceMapDescriptors  2
#define GEO_C_xElementIndexedTriangles		1
#define GEO_C_xElementLines								6
#define GEO_C_xElementNULL								0
#define GEO_C_xElementPoints							5
#define GEO_C_xElementSpheres             7
#define GEO_C_xElementSprites							3
#define GEO_C_xElementTMeshes							4

struct GEO_tdstElementSpheres_ *GEO_p_stAllocElementSpheres(ACP_tdxIndex xNbSpheres);
struct GEO_tdstElementAlignedBoxes_ *GEO_p_stAllocElementAlignedBoxes(ACP_tdxIndex xNbAlignedBoxes);
void GEO_vGetVisualMaterialOfIndexedTriangles( ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxHandleOfMaterial *p_hMaterial);

struct GMT_tdstGameMaterial_;
void GEO_vGetGameMaterialOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, GMT_tdxHandleToGameMaterial *p_hMaterial);
void GEO_vSetGameMaterialOfIndexedCone(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xNumberOfCone, GMT_tdxHandleToGameMaterial hMaterial);

struct GEO_tdstInteriorPoints_ {
    struct MTH3D_tdstVector_ st_4Points[4];
};

struct GEO_tdstElementIndexedQuads_ {
    ACP_tdxHandleOfMaterial hVisualMaterial;
    ACP_tdxIndex xNbFaces;
    ACP_tdxIndex xNbElementUV;
    struct GEO_tdstQuadIndex_* d_stListOfFacesQuad;
    struct MTH3D_tdstVector_* d_stListOfFacesNormals;
    struct GEO_tdstQuadIndex_* d_stListOfFacesQuadIndexUV;
    struct ACP_tdst2DUVValues_* d_stListOfElementUV;
    struct GEO_tdstInteriorPoints_* d_stListOfInteriorPoints;
};

struct GEO_tdstQuadIndex_ {
    ACP_tdxIndex a4_xIndex[4];
};

#endif
