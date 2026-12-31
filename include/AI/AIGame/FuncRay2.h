#ifndef __AI_AIGAME_FUNCRAY2_H__
#define __AI_AIGAME_FUNCRAY2_H__

#include "HDL.h"
#include "acp_base.h"
#include "MTH/MTH_Real.h"
#include "AI/AIGame/EnumFunc.h"

struct COL_tdstCollideObject_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;
struct tdstFamilyList_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

/* first parameter of eFunc_PS2_MagicBox: what a script asks of the platform */
enum tdeMagicBox_
{
    eMagicBox_HadShadowLastFrame = 1000,
    eMagicBox_1530 = 1530,                      /* always 0 */
    eMagicBox_1531 = 1531,                      /* those without a name: always 1 */
    eMagicBox_IsCDWrong = 1532,                 /* never: this version has no CD */
    eMagicBox_1612 = 1612,
    eMagicBox_1615 = 1615,
    eMagicBox_GotoWebSite = 2101,
    eMagicBox_DoVarsNeedToBeSet = 4000,         /* 1 the first time */
    eMagicBox_4001 = 4001,
    eMagicBox_6000 = 6000,
    eMagicBox_ForbidExitFromMenu = 6001,
    eMagicBox_GetRevisitEnvironment = 6002,
    eMagicBox_DisplayEndOfGameRecap = 6003,
    eMagicBox_Last = 1807000
};

extern float g_DistanceActMax;
extern float g_DistanceActMin;
extern HIE_tdxHandleToSuperObject g_hCharacterMaskedForResearch;

HIE_tdxHandleToSuperObject fn_hGetClosestPersoInSector(HIE_tdxHandleToSuperObject _hCloserSO, MTH_tdxReal * _p_xBestDist, MTH_tdxReal * _p_xPrevWeight, HIE_tdxHandleToSuperObject _hMe, struct MTH3D_tdstVector_* _p_stMyVector, struct MTH3D_tdstVector_* _p_stActorSighting, struct MAT_tdstTransformation_* _p_stGlobToPerso, HIE_tdxHandleToSuperObject _hSector, unsigned int _ulFilterCustomBits, MTH_tdxReal _xXWeight, float _x2DWeight, float _x3DWeight, unsigned short _xMask, MTH_tdxReal _xCosXoY, MTH_tdxReal _xCosYoZ, tdxHandleToFamilyList _hFamily, enum tdeFuncId_ _eFuncId);
HIE_tdxHandleToSuperObject fn_hGetNearestActorInSectorWithAnyCustombit(HIE_tdxHandleToSuperObject _hMe, HIE_tdxHandleToSuperObject _hSector, unsigned int _ulFilterCustomBits, enum tdeFuncId_ _eFuncId);
struct tdstNodeInterpret_* fn_p_stCINEGetGenerateEvent(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stCapabilityFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stCloserAndCollisionWPInGraph(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stCloserWPInGraph(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stCode4PersoLePlusProche(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stCode4PointsDair(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stCode4PointsDeMagie(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stCode4TextAffiche(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stDotProduct(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEmptyText(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stFunctPS2(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stFunctTurnToPosition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stGetCPUCounter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stGetCloserNetwork(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stGetNbActivePerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stGetNbFrame(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stGetNearestActorInCurrentSector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stGetSPOCoordinates(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stGetScrollSpeed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stGetSituationOnRail(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stGetZDxCenter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stGraphFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stGraphToWayFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stMTGetScrollSpeed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stMiscFuncOnTypeOfWP(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stPersoCapabilityFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stSAV2_DoVarsNeedToBeSet(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stTextComparison(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stTractionFactorFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stTravelOnAGraph(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stVectorOperations(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stWayFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
unsigned char fn_vGetZoneCenter(struct COL_tdstCollideObject_* _hGeoObj, struct MTH3D_tdstVector_* _hZoneCenter);
void fn_vInitDistanceAct(void);
void fn_vInitRecherchePerso(void);
void fn_vInternGetZDxCenter(HIE_tdxHandleToSuperObject _hCharacter, unsigned short _xMask, unsigned char _ucZoneType, ACP_tdxBool _bInGlobalCoordinates, struct MTH3D_tdstVector_* _p_stReturnVector);
void fn_vSetCharacterMaskedForResearch(HIE_tdxHandleToSuperObject hCharacter);
void fn_vSetDistanceActMax(MTH_tdxReal xDistACT);
void fn_vSetDistanceActMin(MTH_tdxReal xDistACT);

#endif
