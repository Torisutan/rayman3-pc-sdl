#ifndef __MOR_H__
#define __MOR_H__

#include "MOR/specif/dupobjmp.h"
#include "MOR/specif/morph.h"

#include "HDL.h"

struct GEO_tdstGeometricObject_;
struct HIE_tdstSuperObject_;
struct PO_tdstPhysicalObject_;

typedef struct { MTH_tdxReal x, y, z, w; } MOR_tdstUnalignedVector4;

#define R3_MOR_H

ACP_tdxIndex MOR_fn_xPrepareMorph(struct HIE_tdstSuperObject_ *_hActorSuperObject, ACP_tdxIndex _xStartIndexInObjectTable, ACP_tdxIndex *_axEndIndexInObjectTable, unsigned char _ucNbTarget, int _iNbMillisecond, MTH_tdxReal *_axStart, MTH_tdxReal *_axEnd, unsigned char _ucMorphType, ACP_tdxIndex _xChannelIndex);
void MOR_fn_vDeleteGeometricObject(ACP_tdxHandleOfObject *_ppGeometricObject);
void MOR_fn_vDeletePhysicalObject(struct PO_tdstPhysicalObject_* _pPhysicalObject);
ACP_tdxBool MOR_fn_bIsChannelMorphed(struct HIE_tdstSuperObject_* _hActorSuperObject, ACP_tdxIndex _xChannelIndex);
ACP_tdxBool MOR_fn_bRemoveMorphedObjectFromHierarchy(struct HIE_tdstSuperObject_ *hSuperObject, struct PO_tdstPhysicalObject_ *p_stPhysicalObjectToRemove, struct PO_tdstPhysicalObject_ *p_stPhysicalObjectToPut);
struct PO_tdstPhysicalObject_* MOR_fn_hGetMorphedObject(ACP_tdxIndex _xIndex);
void MOR_fn_vDoMorph(ACP_tdxIndex _xIndex);
void MOR_fn_vRemoveAllMorphedObjects(void);
ACP_tdxHandleOfObject MOR_fn_xCopyGeometricObjectForMorph(struct GEO_tdstGeometricObject_* hObject1);
short MOR_fn_xMorphing(struct HIE_tdstSuperObject_ *_hActorSuperObject, ACP_tdxIndex _xStartIndexInObjectTable, ACP_tdxIndex *_xEndIndexInObjectTable, unsigned char _ucNbTargets, MTH_tdxReal *_xRatio, ACP_tdxIndex _xChannelIndex, unsigned char _ucMorphType);
short MOR_fn_xStopMorph(struct HIE_tdstSuperObject_* _hActorSuperObject, ACP_tdxIndex _xChannelIndex);

#endif
