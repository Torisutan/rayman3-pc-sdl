#ifndef __SCT_SECTEXT_H__
#define __SCT_SECTEXT_H__

#include "SCT/Sector.h"

struct GLD_tdstViewportAttributes_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct SECT_tdstListOfDNMLights_;
struct SECT_tdstListOfSOCharacters_;
struct SECT_tdstSector_;

void SCT_fn_vSendSectorWhereIAmToViewport(struct MTH3D_tdstVector_ *_p_stAbsolutePositionOfCamera, struct GLD_tdstViewportAttributes_ *_p_stVpt, HIE_tdxHandleToSuperObject _hSprObjSector, long _lDrawMask);
void SECT_fn_vSendDynamicLightsFromWhereIAmToViewport(struct GLD_tdstViewportAttributes_* _p_stVpt, HIE_tdxHandleToSuperObject _hSprObjSector);
void SCT_fn_vInitMaterialForGoThrough(void);
void SCT_fn_vInitMirrorFlagForAllSectors(HIE_tdxHandleToSuperObject _hStaticRoot);
void SCT_fn_vSendSectorWhereIAmToViewportWithMirror(struct MTH3D_tdstVector_* _p_stAbsolutePositionOfCamera, short _hDevice, short _hViewport, struct GLD_tdstViewportAttributes_* _p_stVpt, HIE_tdxHandleToSuperObject _hSprObjSector, long _lDrawMask);
void SCT_fn_vTestChangeSectorWithHistory(void* _pUnused, struct MTH3D_tdstVector_* _p_stAfterAbsolutePosition, HIE_tdxHandleToSuperObject *_p_hSectorSOWhereIWas);
int SECT_fn_bIsInBorderBox(struct MTH3D_tdstVector_* _p_stPosition, SECT_tdxHandleOfSectorObject _hSector);
ACP_tdxBool SECT_fn_bIsThisSectorVirtual(HIE_tdxHandleToSuperObject _hSprObjSector);
SECT_tdxHandleOfElementLstDNMLights SECT_fn_hCreateElementLstDNMLights(void);
HIE_tdxHandleToSuperObject SECT_fn_hResearchInWhatSectorIAm(HIE_tdxHandleToSuperObject SECT_hFatherSector, struct MTH3D_tdstVector_* p_stAbsolutePosition);
struct MTH3D_tdstVector_* SECT_fn_p_stGetMaxPointInBorder(SECT_tdxHandleOfSectorObject _hSector);
struct MTH3D_tdstVector_* SECT_fn_p_stGetMinPointInBorder(SECT_tdxHandleOfSectorObject _hSector);
void SECT_fn_vGetMaxPointInBorder(SECT_tdxHandleOfSectorObject _hSector, struct MTH3D_tdstVector_* _p_stMaxPoint);
void SECT_fn_vIsolateCharListNode(SECT_tdxHandleOfElementLstCharacter hNode);
void SECT_fn_vSetCharacterPointerInCharacterList(SECT_tdxHandleOfElementLstCharacter hCharacterElement, HIE_tdxHandleToSuperObject hSectorSuperObject);
void SECT_fn_vSetHandleOfLightsInDNMLightsList(SECT_tdxHandleOfElementLstDNMLights hDNMLightsElement, GLI_tdxHandleToLight hDNMLights);
signed char fn_cGetSectorCameraType(HIE_tdxHandleToSuperObject _hSprObjSector);
MTH_tdxReal fn_xGetSectorZFar(HIE_tdxHandleToSuperObject _hSprObjSector);
void SECT_fn_vGetMinPointInBorder(SECT_tdxHandleOfSectorObject _hSector, struct MTH3D_tdstVector_* _p_stMinPoint);

#define SCT_M_ForEachSoundEventNodeInSoundEventList(_hSector,_hSoundEventList,_i) \
for														\
(														\
	_i=SECT_fn_iGetNumberOfNodesInSoundEventList(_hSector), \
	(_hSoundEventList)=SCT_fn_hGetFirstSoundEventNodeInSoundEventList(_hSector);		\
	_i>0; 									\
	_i--,(_hSoundEventList)=SCT_fn_hGetNextSoundEventNodeInSoundEventList(_hSoundEventList)			\
)
#define SECT_M_ForEachActivityNodeInActivityInteractionList(_hSector,_hActList,_i) \
for														\
(														\
	_i=SECT_fn_iGetNumberOfNodesInActivityInteractionList(_hSector), \
	(_hActList)=SECT_fn_hGetFirstActivityNodeInActivityList(_hSector);		\
	_i>0; 									\
	_i--,(_hActList)=SECT_fn_hGetNextActivityNodeInActivityList(_hActList)			\
)
#define SECT_M_ForEachCharListInSector(_hSector,_hCharList,_i) \
for														\
(														\
	_i=0,(_hCharList)=SECT_fn_hGetFirstCharListInSector(_hSector);		\
	_hCharList;									\
	_i++,_hCharList=SECT_fn_hGetNextCharListInSector(_hCharList)			\
)
#define SECT_M_ForEachCollisionNodeInCollisionInteractionList(_hSector,_hCollList,_i) \
for														\
(														\
	_i=SECT_fn_iGetNumberOfNodesInCollisionList(_hSector), \
	(_hCollList)=SECT_fn_hGetFirstCollisionNodeInCollisionList(_hSector);		\
	_i>0; 									\
	_i--,(_hCollList)=SECT_fn_hGetNextCollisionNodeInCollisionList(_hCollList)			\
)
#define SECT_M_ForEachSoundNodeInSoundInteractionList(_hSector,_hSoundList,_i) \
for														\
(														\
	_i=SECT_fn_iGetNumberOfNodesInSoundInteractionList(_hSector), \
	(_hSoundList)=SECT_fn_hGetFirstSoundNodeInSoundList(_hSector);		\
	_i>0; 									\
	_i--,(_hSoundList)=SECT_fn_hGetNextSoundNodeInSoundList(_hSoundList)			\
)

static __inline int SECT_fn_iGetNumberOfNodesInActivityInteractionList(HIE_tdxHandleToSuperObject hSector)
{
	return LST2_M_StaticGetNumberOfElements(&((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(hSector))->stListOfSectorsInActivityInteraction);
}

static __inline int SECT_fn_iGetNumberOfNodesInCollisionList(HIE_tdxHandleToSuperObject hSector)
{
	return LST2_M_StaticGetNumberOfElements(&((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(hSector))->stListOfSectorsInCollisionInteraction);
}

static __inline int SECT_fn_iGetNumberOfNodesInSoundEventList(HIE_tdxHandleToSuperObject hSector)
{
	return LST2_M_StaticGetNumberOfElements(&((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(hSector))->stListOfSoundEvent);
}

static __inline int SECT_fn_iGetNumberOfNodesInSoundInteractionList(HIE_tdxHandleToSuperObject hSector)
{
	return LST2_M_StaticGetNumberOfElements(&((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(hSector))->stListOfSectorsInSoundInteraction);
}

#endif
