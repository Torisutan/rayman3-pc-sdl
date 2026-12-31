#ifndef __MOR_SPECIF_MORPH_H__
#define __MOR_SPECIF_MORPH_H__

#include "acp_base.h"
#include "MTH/MTH3d.h"

struct GEO_tdstGeometricObject_;
struct HIE_tdstSuperObject_;

struct MOR_stMorphObject_ {
    struct GEO_tdstGeometricObject_* hBaseObject;
    unsigned int ulNbVectors;
    struct MOR_stMorphVector_* d_stMorphVector;
};

struct MOR_stMorphVector_ {
    ACP_tdxIndex xVertexIndex;
    struct MTH3D_tdstVector_ stDeformationVector;
};

/* ucMorphType, given by the scripts */
#define MOR_C_ucMorphAndRemove   1   /* the channel is free again at the end */
#define MOR_C_ucMorphAndStay     2
#define MOR_C_ucMorphAndBack     3   /* at the end the same way back, then it stays */
#define MOR_C_ucMorphByScript    4   /* time does not move it */
#define MOR_C_ucMorphTwoObjects  5   /* MOR_fn_xMorphing2 */

struct MOR_stMorphStruct_ {
    ACP_tdxBool bInUse;
    struct HIE_tdstSuperObject_* hActorSuperObject;
    ACP_tdxIndex xStartIndexInObjectTable;
    ACP_tdxIndex axEndIndexInObjectTable[10];
    unsigned char ucMorphType;
    unsigned char ucbMarkedForTermination;
    int iNbMillisecond;
    ACP_tdxIndex xChannelIndex;
    unsigned char ucNbTarget;
    MTH_tdxReal axStart[10];
    MTH_tdxReal axEnd[10];
    MTH_tdxReal axCurrent[10];
    struct PO_tdstPhysicalObject_* pOriginalPhysicalObject;
    struct PO_tdstPhysicalObject_* pMorphedPhysicalObject;
};

void GLI_vSetObjectDeformed(struct GEO_tdstGeometricObject_* pObj);
void GEO_fn_vMorphAddInMainLoop(void);
int GLI_fn_vInitGeometricObjectFromArray(struct GEO_tdstGeometricObject_* pObj, int a, int b);
ACP_tdxBool MOR_fn_bIsCharacterMorphed(struct HIE_tdstSuperObject_* _hActorSuperObject);
void MOR_fn_vMorphTo(struct MOR_stMorphStruct_* mp);
void MOR_fn_vMorphTo2(struct MOR_stMorphStruct_* mp);
void MOR_fn_vRemoveMorph2(struct HIE_tdstSuperObject_* hSuperObject);
void MOR_fn_vTerminateMorphsForThisFrame(void);
ACP_tdxIndex MOR_fn_xGetMorphTaskIndex(struct HIE_tdstSuperObject_* _hActorSuperObject, ACP_tdxIndex _xChannelIndex);
short MOR_fn_xMorphing2(struct HIE_tdstSuperObject_* _hActorSuperObject, ACP_tdxIndex _xStartIndexInObjectTable, ACP_tdxIndex * _xEndIndexInObjectTable, unsigned char _ucNbTargets, MTH_tdxReal * _xRatio, ACP_tdxIndex _xChannelIndex, unsigned char _ucMorphType);
void fn_vLastDeinitMorphTaskList(void);

#endif
