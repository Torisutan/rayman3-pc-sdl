#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "ERM.h"
#include "IPT.h"
#include "MEC.h"
#include "HMU.h"
#include "SAI.h"
#include "VID.h"
#include "SPO.h"

#define CS_M_SAIInitFlags            0x13u

void __cdecl fn_vCollSetInitValueSAI(void *hCollSet);
void __cdecl fn_vCollSetFreeInitValueSAI(void *hCollSet);

void CAM_fn_vLoadCameraConstants(void)
{

    struct CAM_tdstCameraConstants_ *pSrc = (struct CAM_tdstCameraConstants_*)((char*)&CAM_g_stCameraConstants + 0);
    CAM_g_stCameraConstants.xRayCameraSphereToGo1 = 0.35f;
    CAM_g_stCameraConstants.xRayCameraSphereToGo2 = 0.35f;
    CAM_g_stCameraConstants.xRayCameraSphereToSee1 = 0.1f;
    CAM_g_stCameraConstants.xRayCameraSphereToSee2 = 0.1f;
    CAM_g_stCameraConstants.xBaseAngleComputePosNormal = 0.7853982f;
    CAM_g_stCameraConstants.xBaseAngleComputePosFailure = 0.7853982f;
    CAM_g_stCameraConstants.xBaseCutAngle = 0.3926991f;
    CAM_g_stCameraConstants.xAverageForComputePos = 0.4f;
    CAM_g_stCameraConstants.xAverageForComputeLinearSpeed = 0.4f;
    CAM_g_stCameraConstants.xMinLinearSpeedCamera = 0.005f;
    CAM_g_stCameraConstants.xMinLinearSpeedTgtPerso = 0.01f;
    CAM_g_stCameraConstants.xMinAngularSpeedTgtPerso = 0.01f;
    CAM_g_stCameraConstants.xEpsilonDynTgtAngle = 0.7853982f;
    CAM_g_stCameraConstants.xEpsilonDynTgtFocalAngle = 0.19634954f;
    CAM_g_stCameraConstants.xEpsilonForEqualVectors = 0.5f;
    CAM_g_stCameraConstants.xOffsetMinDistPerso = 0.05f;
    CAM_g_stCameraConstants.xDistanceForNoCut = 5.0f;
    CAM_g_stCameraConstants.xNumRayCameraCanGo = 3;
    CAM_g_stCameraConstants.xNumRayCameraCanSee = 1;
    CAM_g_stCameraConstants.xTickTestVisibility = 4;
    CAM_g_stCameraConstants.xTickFindBetterPos = 20;
    CAM_g_stCameraConstants.xTickFindBetterPosIfNoMove = 60;
    CAM_g_stCameraConstants.xTickFailureCantSee = 60;
    CAM_g_stCameraConstants.xDynSpeed_LinearFactNorm = 3.0f;
    CAM_g_stCameraConstants.xDynSpeed_LinearMax = 10.0f;
    CAM_g_stCameraConstants.xDynSpeed_LinearMulPerso = 1.5f;
    CAM_g_stCameraConstants.xDynSpeed_AngularFactNorm = 3.0f;
    CAM_g_stCameraConstants.xDynSpeed_AngularMax = 3.0f;
    CAM_g_stCameraConstants.xDynSpeed_AngularMulPerso = 0.0f;
    CAM_g_stCameraConstants.xDynSpeed_TargetFactNorm = 4.0f;
    CAM_g_stCameraConstants.xDynSpeed_TargetMax = 10.0f;
    CAM_g_stCameraConstants.xDynSpeed_TargetMulPerso = 1.0f;
    CAM_g_stCameraConstants.xCutAngleFactorPos = 1.0f;
    CAM_g_stCameraConstants.xCutAngleFactorTgt = 1.0f;
    CAM_g_stCameraConstants.wFlags = 0;
    memcpy(&CAM_g_stCopyCameraConstants, pSrc, sizeof(struct CAM_tdstCameraConstants_));
}

void __cdecl fn_vCollSetAlloc(struct tdstEngineObject_ *p_stObject)
{

    if (p_stObject==NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_CollSet!=NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_CollSet = fn_h_CollSetRealAlloc();
    fn_vCollSetInitValueSAI(p_stObject->h_CollSet);
}

MS_tdxHandleToCollSet fn_h_CollSetRealAlloc(void)
{
    MS_tdxHandleToCollSet h_CollSet;

    h_CollSet = (struct tdstCollSet_*)HMU_fn_p_vMalloc(sizeof(struct tdstCollSet_), 0);

    h_CollSet->ucCharacterPriority = 0;
    h_CollSet->hZddList = NULL;
    h_CollSet->hZdeList = NULL;
    h_CollSet->hZdmList = NULL;
    h_CollSet->hZdrList = NULL;
    h_CollSet->hZddActivationList = NULL;
    h_CollSet->hZdeActivationList = NULL;
    h_CollSet->hZdmActivationList = NULL;
    h_CollSet->hZdrActivationList = NULL;

    h_CollSet->stColliderInfo.ucColliderPriority = 0;

    h_CollSet->ulFBZddPriviligedZones = 0;
    h_CollSet->ulFBZdePriviligedZones = 0;
    h_CollSet->ulFBZdmPriviligedZones = 0;
    h_CollSet->ulFBZdrPriviligedZones = 0;
    h_CollSet->ucCollComputeFrequency = 1;

    return h_CollSet;
}

void fn_vCollSetFree(struct tdstEngineObject_* p_stObject)
{
    if (!p_stObject) {
        M_GameFatalError(E_uwGameMiniStructObjectNull);
    }
    if (!p_stObject->h_CollSet) {
        M_GameFatalError(E_uwGameMiniStructNull);
    }

    fn_vCollSetFreeInitValueSAI(p_stObject->h_CollSet);
}

void fn_vCollSetInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (!p_stObject) {
        M_GameFatalError(E_uwGameMiniStructObjectNull);
    }
    if (!p_stObject->h_CollSet) {
        M_GameFatalError(E_uwGameMiniStructNull);
    }

    switch (eObjectInit)
    {
    case OTI_WhenGameStart:
    case OTI_MapLoaded:
    case OTI_LoadSavedGame:
        fn_vCollSetInitValueSAI(p_stObject->h_CollSet);
        p_stObject->h_CollSet->stColliderInfo.ucColliderPriority = 0;
        p_stObject->h_CollSet->ulFBZddPriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdePriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdmPriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdrPriviligedZones = 0;
        break;
    case OTI_ReinitTheMap:
    case OTI_PlayerDead:
        p_stObject->h_CollSet->stColliderInfo.ucColliderPriority = 0;
        p_stObject->h_CollSet->ulFBZddPriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdePriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdmPriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdrPriviligedZones = 0;
        break;
    case OTI_AlwaysCreated:
        break;
    }
}

void fn_vCollSetDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!p_stObject->h_CollSet) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
}

void __cdecl fn_vCollSetCopyClone(struct tdstEngineObject_ * _p_stObjectDest,
                                      struct tdstEngineObject_ * _p_stObjectSrc)
{

    memcpy(_p_stObjectDest->h_CollSet,
           _p_stObjectSrc->h_CollSet,
           fn_ulCollSetSizeOf() - sizeof(struct stColliderInfo_));
}

unsigned char fn_ucCollSetGetColliderPriority(MS_tdxHandleToCollSet _hCollSet)
{
    return _hCollSet->stColliderInfo.ucColliderPriority;
}

unsigned char fn_ucCollSetGetColliderType(MS_tdxHandleToCollSet _hCollSet)
{
    return _hCollSet->stColliderInfo.ucColliderType;
}

struct HIE_tdstSuperObject_* fn_stCollSetGetColliderActor(MS_tdxHandleToCollSet _hCollSet, short _wIndex)
{
    if (_wIndex >= 0 && _wIndex < 2)
        return (struct HIE_tdstSuperObject_*)_hCollSet->stColliderInfo.a_stColliderActors[_wIndex];
    return NULL;
}

struct MTH3D_tdstVector_ fn_stCollSetGetColliderVector(MS_tdxHandleToCollSet _hCollSet, short _wIndex)
{
    struct MTH3D_tdstVector_ stNullVect = { 0.0f, 0.0f, 0.0f };

    return ((_wIndex >= 0) && (_wIndex < 2)) ? _hCollSet->stColliderInfo.a_stColliderVectors[_wIndex] : stNullVect;
}

MTH_tdxReal fn_xCollSetGetColliderReal(MS_tdxHandleToCollSet _hCollSet, short _wIndex)
{
    return (_wIndex >= 0 && _wIndex < C_wCollsetNbCollisionReals)
    ? _hCollSet->stColliderInfo.a_xColliderReals[_wIndex]
    : 0.0f;
}

void fn_vCollSetSetColliderPriority(MS_tdxHandleToCollSet _hCollSet, unsigned char _ucPri)
{
    _hCollSet->stColliderInfo.ucColliderPriority = _ucPri;
}

void fn_vCollSetSetColliderType(MS_tdxHandleToCollSet _hCollSet, unsigned char _ucType)
{
    _hCollSet->stColliderInfo.ucColliderType = _ucType;
}

void fn_vCollSetSetColliderVector(MS_tdxHandleToCollSet _hCollSet, short _wIndex, struct MTH3D_tdstVector_* _p_stVector)
{
    if (_wIndex >= 0 && _wIndex < 2)
        _hCollSet->stColliderInfo.a_stColliderVectors[_wIndex] = *_p_stVector;
}

void fn_vCollSetSetColliderActor(MS_tdxHandleToCollSet _hCollSet, short _wIndex, HIE_tdxHandleToSuperObject _hActor)
{
    if (_wIndex >= 0 && _wIndex < 2)
        _hCollSet->stColliderInfo.a_stColliderActors[_wIndex] = _hActor;
}

void fn_vCollSetSetColliderReal(MS_tdxHandleToCollSet _hCollSet, short _wIndex, MTH_tdxReal _xReal)
{
    if (_wIndex >= 0 && _wIndex < 2)
        _hCollSet->stColliderInfo.a_xColliderReals[_wIndex] = _xReal;
}

ZDX_tdxHandleToZdxList CS_fn_hGetZdxList(unsigned char ucZoneType, HIE_tdxHandleToSuperObject hSuperObj)
{
    MS_tdxHandleToCollSet hCollSet = hSuperObj->hLinkedObject.p_stCharacter->h_CollSet;

    if (!hCollSet)
        return NULL;

    switch (ucZoneType)
    {
    case C_ucTypeZdd:
        return hCollSet->hZddList;
    case C_ucTypeZde:
        return hCollSet->hZdeList;
    case C_ucTypeZdm:
        return hCollSet->hZdmList;
    case C_ucTypeZdr:
        return hCollSet->hZdrList;
    }
    return NULL;
}

ZDX_tdxHandleToCsaList CS_fn_hGetActivationList(unsigned char ucZoneType,HIE_tdxHandleToSuperObject hSuperObj)
{
    MS_tdxHandleToCollSet h_CollSet = hSuperObj ? M_GetMSHandle(hSuperObj,CollSet) : NULL;

    return( h_CollSet ? CS_fn_hGetActivationListInCollSet(ucZoneType,h_CollSet) : NULL);
}

ZDX_tdxHandleToCsaList CS_fn_hGetActivationListInCollSet(unsigned char _ucZoneType, MS_tdxHandleToCollSet _hCollSet)
{
    switch (_ucZoneType)
    {
    case C_ucTypeZdd:
        return _hCollSet->hZddActivationList;
    case C_ucTypeZde:
        return _hCollSet->hZdeActivationList;
    case C_ucTypeZdm:
        return _hCollSet->hZdmActivationList;
    case C_ucTypeZdr:
        return _hCollSet->hZdrActivationList;
    }
    return NULL;
}

unsigned char CS_fn_ucGetCharacterPriority(MS_tdxHandleToCollSet _hCollSet)
{
    return _hCollSet->ucCharacterPriority;
}

void CS_fn_vSetCharacterPriority(MS_tdxHandleToCollSet hCollSet, unsigned char _ucPriority)
{
    hCollSet->ucCharacterPriority = _ucPriority;
}

ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithMap(MS_tdxHandleToCollSet _hCollSet)
{
    return _hCollSet->ucCollisionFlag & C_ucCollSet_NO_COLLISION_WITH_MAP;
}

ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithProjectile(MS_tdxHandleToCollSet _hCollSet)
{
    return _hCollSet->ucCollisionFlag & C_ucCollSet_NO_COLLISION_WITH_PROJECTILE;
}

ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithSecondaryCharacter(MS_tdxHandleToCollSet _hCollSet)
{
    return _hCollSet->ucCollisionFlag & C_ucCollSet_NO_COLLISION_WITH_SECONDARY_CHARACTER;
}

ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithMainCharacter(MS_tdxHandleToCollSet _hCollSet)
{
    return _hCollSet->ucCollisionFlag & C_ucCollSet_NO_COLLISION_WITH_MAIN_CHARACTER;
}

ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithOtherSectors(MS_tdxHandleToCollSet _hCollSet)
{
    return _hCollSet->ucCollisionFlag & C_ucCollSet_NO_COLLISION_WITH_OTHER_SECTORS;
}

ACP_tdxBool fn_bCollSetGetCharacterNoCollisionZdeWithProjectile(MS_tdxHandleToCollSet _hCollSet)
{
    return _hCollSet->ucCollisionFlag & C_ucCollSet_NO_COLLISION_ZDE_WITH_PROJECTILE;
}

void fn_vCollSetSetCharacterNoCollisionWithMap(MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue != 0)
        _hCollSet->ucCollisionFlag |= C_ucCollSet_NO_COLLISION_WITH_MAP;
    else
        _hCollSet->ucCollisionFlag &= ~C_ucCollSet_NO_COLLISION_WITH_MAP;
}

void fn_vCollSetSetCharacterNoCollisionWithProjectile(MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue != 0)
        _hCollSet->ucCollisionFlag |= C_ucCollSet_NO_COLLISION_WITH_PROJECTILE;
    else
        _hCollSet->ucCollisionFlag &= ~C_ucCollSet_NO_COLLISION_WITH_PROJECTILE;
}

void fn_vCollSetSetCharacterNoCollisionWithSecondaryCharacter(MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue != 0)
        _hCollSet->ucCollisionFlag |= C_ucCollSet_NO_COLLISION_WITH_SECONDARY_CHARACTER;
    else
        _hCollSet->ucCollisionFlag &= ~C_ucCollSet_NO_COLLISION_WITH_SECONDARY_CHARACTER;
}

void fn_vCollSetSetCharacterNoCollisionWithMainCharacter(MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue != 0)
        _hCollSet->ucCollisionFlag |= C_ucCollSet_NO_COLLISION_WITH_MAIN_CHARACTER;
    else
        _hCollSet->ucCollisionFlag &= ~C_ucCollSet_NO_COLLISION_WITH_MAIN_CHARACTER;
}

void fn_vCollSetSetCharacterNoCollisionWithOtherSectors(MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue != 0)
        _hCollSet->ucCollisionFlag |= C_ucCollSet_NO_COLLISION_WITH_OTHER_SECTORS;
    else
        _hCollSet->ucCollisionFlag &= ~C_ucCollSet_NO_COLLISION_WITH_OTHER_SECTORS;
}

void fn_vCollSetSetCharacterNoCollisionZdeWithProjectile(MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue != 0)
        _hCollSet->ucCollisionFlag |= C_ucCollSet_NO_COLLISION_ZDE_WITH_PROJECTILE;
    else
        _hCollSet->ucCollisionFlag &= ~C_ucCollSet_NO_COLLISION_ZDE_WITH_PROJECTILE;
}

ACP_tdxBool fn_bGetCharacterForceCollisionWhenNotMoving(HIE_tdxHandleToSuperObject _hSuperObject)
{
    MS_tdxHandleToCollSet hCollSet = _hSuperObject != NULL ? _hSuperObject->hLinkedObject.p_stCharacter->h_CollSet : NULL;
    unsigned int bResult = hCollSet != NULL ? hCollSet->ucCollisionFlag & C_ucCollSet_FORCE_COLLISION_WHEN_NOT_MOVING : 0;
    return bResult;
}

void fn_vCollSetSetCollComputeFrequency(MS_tdxHandleToCollSet _hCollSet, unsigned char _ucFrequency)
{
    _hCollSet->ucCollComputeFrequency = _ucFrequency;
}

unsigned char fn_ucCollSetGetCollComputeFrequency(MS_tdxHandleToCollSet _hCollSet)
{
    return (unsigned char)(_hCollSet ? _hCollSet->ucCollComputeFrequency : 1);
}

unsigned char fn_ucCollSetGetCollComputeFrequencySO(HIE_tdxHandleToSuperObject hSuperObj)
{
    MS_tdxHandleToCollSet h_CollSet = hSuperObj ? hSuperObj->hLinkedObject.p_stCharacter->h_CollSet : NULL;

    return (unsigned char)(h_CollSet ? fn_ucCollSetGetCollComputeFrequency(h_CollSet) : 1);
}

void fn_vCorrectAllActivationLists(struct tdstEngineObject_* _p_stObject)
{
    int bWarningZdd;
    int bWarningZde;
    int bWarningZdm;
    int bWarningZdr;
    MS_tdxHandleToCollSet hCollSet;
    int lNumberOfState;

    hCollSet = _p_stObject->h_CollSet; if (hCollSet)
    {
        bWarningZdd = 0; bWarningZde = 0; bWarningZdm = 0; bWarningZdr = 0;
        lNumberOfState = _p_stObject->h_3dData->h_Family->hForStateArray.lNumberOfElementsSLk;
        if (hCollSet->hZddActivationList)
        {
            bWarningZdd = fn_bHadToCorrectActivationList(hCollSet->hZddActivationList, lNumberOfState);
        }
        if (hCollSet->hZdeActivationList)
        {
            bWarningZde = fn_bHadToCorrectActivationList(hCollSet->hZdeActivationList, lNumberOfState);
        }
        if (hCollSet->hZdmActivationList)
        {
            bWarningZdm = fn_bHadToCorrectActivationList(hCollSet->hZdmActivationList, lNumberOfState);
        }
        if (hCollSet->hZdrActivationList)
        {
            bWarningZdr = fn_bHadToCorrectActivationList(hCollSet->hZdrActivationList, lNumberOfState);
        }
        if (bWarningZde || bWarningZdd || bWarningZdm || bWarningZdr)
        {
            Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 64, -1, 255, 255, NULL);
            Erm_fn_ClearLastError(0);
        }
    }
}

void fn_vSetCurrentZoneSetOfType(unsigned char _ucZoneType, MS_tdxHandleToCollSet _hCollSet, ZDX_tdxHandleToZoneSetList _hCurrentZoneSet)
{
    switch (_ucZoneType)
    {
    case C_ucTypeZdd:
        _hCollSet->hZddCurrentActivation = _hCurrentZoneSet;
        break;
    case C_ucTypeZdr:
        _hCollSet->hZdrCurrentActivation = _hCurrentZoneSet;
        break;
    case C_ucTypeZde:
        _hCollSet->hZdeCurrentActivation = _hCurrentZoneSet;
        break;
    case C_ucTypeZdm:
        _hCollSet->hZdmCurrentActivation = _hCurrentZoneSet;
        break;
    }
}

ZDX_tdxHandleToZoneSetList fn_hGetCurrentZoneSetOfType(unsigned char _ucZoneType, MS_tdxHandleToCollSet _hCollSet)
{
    switch (_ucZoneType)
    {
    case C_ucTypeZdd:
        return _hCollSet->hZddCurrentActivation;
    case C_ucTypeZdr:
        return _hCollSet->hZdrCurrentActivation;
    case C_ucTypeZde:
        return _hCollSet->hZdeCurrentActivation;
    case C_ucTypeZdm:
        return _hCollSet->hZdmCurrentActivation;
    }
    return NULL;
}

unsigned int CS_fn_ulGetPrivilegedActivationZoneInCollSet(unsigned char _ucZoneType, MS_tdxHandleToCollSet _hCollSet)
{
    switch (_ucZoneType)
    {
    case C_ucTypeZdd:
        return _hCollSet->ulFBZddPriviligedZones;
    case C_ucTypeZdr:
        return _hCollSet->ulFBZdrPriviligedZones;
    case C_ucTypeZde:
        return _hCollSet->ulFBZdePriviligedZones;
    case C_ucTypeZdm:
        return _hCollSet->ulFBZdmPriviligedZones;
    }
    return 0;
}

void CS_fn_vSetPrivilegedActivationZoneInCollSet(unsigned char _ucZoneType, MS_tdxHandleToCollSet _hCollSet, unsigned int _ulFB)
{
    switch (_ucZoneType)
    {
    case C_ucTypeZdd:
        _hCollSet->ulFBZddPriviligedZones = _ulFB;
        break;
    case C_ucTypeZdr:
        _hCollSet->ulFBZdrPriviligedZones = _ulFB;
        break;
    case C_ucTypeZde:
        _hCollSet->ulFBZdePriviligedZones = _ulFB;
        break;
    case C_ucTypeZdm:
        _hCollSet->ulFBZdmPriviligedZones = _ulFB;
        break;
    }
}

void CS_fn_vSetPrivilegedActivationZone(unsigned char _ucZoneType, MS_tdxHandleToCollSet _hCollSet, short _wIndex, tdeCollSetPrivilegedActivation _ePrivilege)
{
    short wDecal = (short)(_wIndex << 1);
    unsigned long ulFB = CS_fn_ulGetPrivilegedActivationZoneInCollSet(_ucZoneType, _hCollSet);

    switch (_ePrivilege)
    {
    case edmPriviligedDefault:
        ulFB &= ~(3 << wDecal);
        break;
    case edmPriviligedActivated:
        ulFB &= ~(3 << wDecal);
        ulFB |= 1U << wDecal;
        break;
    case edmPriviligedDisactivated:
        ulFB &= ~(3 << wDecal);
        ulFB |= 2 << wDecal;
        break;
    }
    CS_fn_vSetPrivilegedActivationZoneInCollSet(_ucZoneType, _hCollSet, ulFB);
}

unsigned char CS_fn_eGetPrivilegedActivationZone(unsigned char _ucZoneType, MS_tdxHandleToCollSet _hCollSet, short _wIndex)
{
    unsigned int ulFB;

    ulFB = CS_fn_ulGetPrivilegedActivationZoneInCollSet(_ucZoneType, _hCollSet);

    if (!ulFB)
        return edmPriviligedDefault;

    ulFB &= 3 << (short)(_wIndex * 2);
    switch ((unsigned char)(ulFB >> (short)(_wIndex * 2)))
    {
    case edmPriviligedDefault:
        return edmPriviligedDefault;
    case edmPriviligedActivated:
        return edmPriviligedActivated;
    case edmPriviligedDisactivated:
        return edmPriviligedDisactivated;
    }
    return edmNumberOfPrivilegedActivation;
}

void __cdecl fn_vCollSetInitValueSAI(void *hCollSet)
{

    SAI_fn_bInsertCharInTable((void*)&((struct tdstCollSet_*)hCollSet)->ucCollisionFlag,		CS_M_SAIInitFlags);
    SAI_fn_bInsertCharInTable((void*)&((struct tdstCollSet_*)hCollSet)->ucCollComputeFrequency,CS_M_SAIInitFlags);
}

void __cdecl fn_vCollSetFreeInitValueSAI(void *hCollSet)
{

    SAI_fn_bRemoveValueFromTable((void*)&((struct tdstCollSet_*)hCollSet)->ucCollisionFlag,		CS_M_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void*)&((struct tdstCollSet_*)hCollSet)->ucCollComputeFrequency,	CS_M_SAIInitFlags);
}
