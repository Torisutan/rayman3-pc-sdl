#ifndef __MOR_SPECIF_MORPH_H__
#define __MOR_SPECIF_MORPH_H__

#include "MTH/MTH3d.h"

struct GEO_tdstGeometricObject_;
struct HIE_tdstSuperObject_;

struct MOR_stMorphObject_ {
    struct GEO_tdstGeometricObject_* hBaseObject;
    unsigned int ulNbVectors;
    struct MOR_stMorphVector_* d_stMorphVector;
};

struct MOR_stMorphVector_ {
    short xVertexIndex;
    struct MTH3D_tdstVector_ stDeformationVector;
};

/* ucMorphType, given by the scripts */
#define MOR_C_ucMorphAndRemove   1   /* the channel is free again at the end */
#define MOR_C_ucMorphAndStay     2
#define MOR_C_ucMorphAndBack     3   /* at the end the same way back, then it stays */
#define MOR_C_ucMorphByScript    4   /* time does not move it */
#define MOR_C_ucMorphTwoObjects  5   /* MOR_fn_xMorphing2 */

struct MOR_stMorphStruct_ {
    unsigned char bInUse;
    struct HIE_tdstSuperObject_* hActorSuperObject;
    short xStartIndexInObjectTable;
    short axEndIndexInObjectTable[10];
    unsigned char ucMorphType;
    unsigned char ucbMarkedForTermination;
    int iNbMillisecond;
    short xChannelIndex;
    unsigned char ucNbTarget;
    float axStart[10];
    float axEnd[10];
    float axCurrent[10];
    struct PO_tdstPhysicalObject_* pOriginalPhysicalObject;
    struct PO_tdstPhysicalObject_* pMorphedPhysicalObject;
};

void GLI_vSetObjectDeformed(struct GEO_tdstGeometricObject_* pObj);
void GEO_fn_vMorphAddInMainLoop(void);
int GLI_fn_vInitGeometricObjectFromArray(struct GEO_tdstGeometricObject_* pObj, int a, int b);
unsigned char MOR_fn_bIsCharacterMorphed(struct HIE_tdstSuperObject_* _hActorSuperObject);
void MOR_fn_vMorphTo(struct MOR_stMorphStruct_* mp);
void MOR_fn_vMorphTo2(struct MOR_stMorphStruct_* mp);
void MOR_fn_vRemoveMorph2(struct HIE_tdstSuperObject_* hSuperObject);
void MOR_fn_vTerminateMorphsForThisFrame(void);
short MOR_fn_xGetMorphTaskIndex(struct HIE_tdstSuperObject_* _hActorSuperObject, short _xChannelIndex);
short MOR_fn_xMorphing2(struct HIE_tdstSuperObject_* _hActorSuperObject, short _xStartIndexInObjectTable, short* _xEndIndexInObjectTable, unsigned char _ucNbTargets, float* _xRatio, short _xChannelIndex, unsigned char _ucMorphType);
void fn_vLastDeinitMorphTaskList(void);

#endif
