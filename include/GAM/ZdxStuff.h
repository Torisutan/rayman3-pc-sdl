#ifndef __GAM_ZDXSTUFF_H__
#define __GAM_ZDXSTUFF_H__

#include "PCS/PCS_Cst.h"

#include "SCT/Sector.h"

struct COL_tdstCollideObject_;
struct GMT_tdstGameMaterial_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct tdstCsaList_;

extern struct COL_tdstCollideObject_ *g_hCollisionGeoObj;
extern struct COL_tdstCollideObject_ *g_hStaticCollisionGeoObj;

struct GEO_tdstGeometricObject_;

ACP_tdxBool fn_bThisZdeFromOneVsThisZdeFromTwo(HIE_tdxHandleToSuperObject _hCharacterONE, unsigned char _ucModuleOrCharacterForONE, unsigned char _ucChannelNumberForONE, HIE_tdxHandleToSuperObject _hCharacterTWO, unsigned char _ucModuleOrCharacterForTWO, unsigned char _ucChannelNumberForTWO);
struct COL_tdstCollideObject_* ZDX_fn_hGetGeoObjOfTypeAndMatrixFromZdxInfos(HIE_tdxHandleToSuperObject _hCharacter, unsigned char _ucZoneType, unsigned char _ucModuleOrCharacter, unsigned char _ucChannelNumber, POS_tdxHandleToPosition *_p_hMatrix);
long fn_bHadToCorrectActivationList(struct tdstCsaList_ *_p_stCsaList, long _lNumberOfState);
ACP_tdxBool fn_bIsCharacterTWODetectedByCharacterOne(HIE_tdxHandleToSuperObject _hCharacterONE, HIE_tdxHandleToSuperObject _hCharacterTWO);
ACP_tdxBool fn_bIsCharacterTWODetectedByThisZddOfCharacterOne(HIE_tdxHandleToSuperObject _hCharacterONE, unsigned char _ucModuleOrCharacter, unsigned char _ucChannelNumber, HIE_tdxHandleToSuperObject _hCharacterTWO);
ACP_tdxBool fn_bIsThisZdeInClashWithCharacterZdeOfTypes(struct COL_tdstCollideObject_* _hGeoObj, POS_tdxHandleToPosition _hMatrix, HIE_tdxHandleToSuperObject _hCharacter, unsigned short _wMaterialMask);
ACP_tdxBool fn_bThisTypeFromOneVsThisTypeFromTwo(HIE_tdxHandleToSuperObject _hCharacterONE, unsigned short _wMaterialMaskOfONE, HIE_tdxHandleToSuperObject _hCharacterTWO, unsigned short _wMaterialMaskOfTWO);
ACP_tdxBool fn_bThisZdeFromOneVsAllZdeFromTwo(HIE_tdxHandleToSuperObject _hCharacterONE, unsigned char _ucModuleOrCharacter, unsigned char _ucChannelNumber, HIE_tdxHandleToSuperObject _hCharacterTWO, unsigned short _wMaterialMask);
struct COL_tdstCollideObject_* fn_hGetCollideZdxOfTypeAtIndex(unsigned char ucZoneType, unsigned short uwIndex, HIE_tdxHandleToSuperObject hSuperObj);
GMT_tdxHandleToGameMaterial fn_hIsTypeExistsInGeoObj(struct COL_tdstCollideObject_* _hGeoObj, unsigned short _wMaterialMask);
struct COL_tdstCollideObject_* fn_hMakeOneObjectFromManyOthers(unsigned char _ucZoneType, HIE_tdxHandleToSuperObject _hCharacter, struct COL_tdstCollideObject_* _hTargetObject);
struct COL_tdstCollideObject_* fn_hMakeOneObjectFromManyZdx(unsigned char _ucZoneType, HIE_tdxHandleToSuperObject _hCharacter);
struct COL_tdstCollideObject_* fn_hStaticMakeOneObjectFromManyZdx(unsigned char _ucZoneType, HIE_tdxHandleToSuperObject _hCharacter);
int fn_lGetZdxListNumberOfElements(unsigned char ucZoneType, HIE_tdxHandleToSuperObject hSuperObj);
void fn_vDetectAllObjectsInThisModule(HIE_tdxHandleToSuperObject _hCharacter, struct COL_tdstCollideObject_ *_hModule, struct MAT_tdstTransformation_ * _p_stMatrix, HIE_tdxHandleToSuperObject *_p_hSuperObjTable, long _lMaxNumberOfObjects, long * _lCurrentNumberOfObjects);
void fn_vFirstTimeInitCollisionGeometricObject(void);
void fn_vGetAllCharacterInContactWithThisGeoObj(HIE_tdxHandleToSuperObject _hSuperObj, struct COL_tdstCollideObject_ *_hGeoObj, POS_tdxHandleToPosition _hMatrix, HIE_tdxHandleToSuperObject *_hSuperObjTable, unsigned short _wMaterialMask, long _lMaxNumberOfObjects, long *_p_lCurrentNumberOfObjects);
void fn_vGetAllCharactersInContactWithThisModuleZde(HIE_tdxHandleToSuperObject _hSuperObj, unsigned char _ucChannelNumber, HIE_tdxHandleToSuperObject *_hSuperObjTable, unsigned short _wMaterialMask, long _lMaxNumberOfObjects, long *_p_lCurrentNumberofObjects);
void fn_vGetAllCharactersInContactWithThisZde(HIE_tdxHandleToSuperObject _hSuperObj, unsigned char _ucModuleOrCharacter, unsigned char _ucChannelNumber, HIE_tdxHandleToSuperObject *_hSuperObjTable, unsigned short* _p_uwNumber, unsigned short _wMaterialMask);
void fn_vThisTypeVsThisType(HIE_tdxHandleToSuperObject _hCharacter, unsigned short _wCharacterMask, unsigned short _wOthersMask, HIE_tdxHandleToSuperObject *_p_hObjectTable, unsigned short* _p_uwNumber);
void fn_vUpdateCurrentActivationForCharacter(HIE_tdxHandleToSuperObject _hCharacter);
struct COL_tdstCollideObject_* fn_hIsThisZoneActive(HIE_tdxHandleToSuperObject _hCharacter, unsigned char _ucZoneType, unsigned char _ucZoneNumber);

#define ZDX_M_ForEachZdxIndexListOfTypeInZoneSet(_ZoneType,_hZoneSet,_hZdxIndexList,_i) \
	LST2_M_StaticForEachElementOf(&_hZoneSet->hZdxIndexList, _hZdxIndexList, _i)

static __inline HIE_tdxHandleToSuperObject fn_hGetChannelModule(CHN_tdxHandleToChannel _hChannel)
{
    return _hChannel->hZoomSupObject ? _hChannel->hZoomSupObject : _hChannel->hSupObject;
}

struct COL_tdstCollideObject_ *fn_hGetGeometricZdxOfTypeAtIndex( unsigned char ucZoneType, unsigned short uwIndex, HIE_tdxHandleToSuperObject hSuperObj);

#endif
