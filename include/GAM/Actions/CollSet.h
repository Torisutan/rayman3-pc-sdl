#ifndef __GAM_ACTIONS_COLLSET_H__
#define __GAM_ACTIONS_COLLSET_H__

#include "HDL.h"
typedef unsigned char tdeCollSetPrivilegedActivation;

#include "GAM/InitEnum.h"
#include "MTH/MTH3d.h"
#include "acp_base.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstCsaList_;
struct tdstEngineObject_;
struct tdstZdxList_;
struct tdstZoneSetList_;

/* ucCollisionFlag */
#define C_ucCollSet_NO_COLLISION_WITH_MAP                  0x01
#define C_ucCollSet_NO_COLLISION_WITH_PROJECTILE           0x02
#define C_ucCollSet_NO_COLLISION_WITH_SECONDARY_CHARACTER  0x04
#define C_ucCollSet_NO_COLLISION_WITH_MAIN_CHARACTER       0x08
#define C_ucCollSet_FORCE_COLLISION_WHEN_NOT_MOVING        0x10
#define C_ucCollSet_NO_COLLISION_WITH_OTHER_SECTORS        0x20
#define C_ucCollSet_NO_COLLISION_ZDE_WITH_PROJECTILE       0x40

struct stColliderInfo_ {
    struct HIE_tdstSuperObject_* a_stColliderActors[2];
    struct MTH3D_tdstVector_ a_stColliderVectors[2];
    MTH_tdxReal a_xColliderReals[2];
    unsigned char ucColliderType;
    unsigned char ucColliderPriority;
    unsigned char a2_ucUnused[2];
};

struct tdstCollSet_ {
    ZDX_tdxHandleToZdxList hZddList;
    ZDX_tdxHandleToZdxList hZdeList;
    ZDX_tdxHandleToZdxList hZdmList;
    ZDX_tdxHandleToZdxList hZdrList;
    ZDX_tdxHandleToCsaList hZddActivationList;
    ZDX_tdxHandleToCsaList hZdeActivationList;
    ZDX_tdxHandleToCsaList hZdmActivationList;
    ZDX_tdxHandleToCsaList hZdrActivationList;
    ZDX_tdxHandleToZoneSetList hZddCurrentActivation;
    ZDX_tdxHandleToZoneSetList hZdeCurrentActivation;
    ZDX_tdxHandleToZoneSetList hZdrCurrentActivation;
    ZDX_tdxHandleToZoneSetList hZdmCurrentActivation;
    unsigned int ulFBZddPriviligedZones;
    unsigned int ulFBZdePriviligedZones;
    unsigned int ulFBZdmPriviligedZones;
    unsigned int ulFBZdrPriviligedZones;
    unsigned char ucCollComputeFrequency;
    unsigned char ucCharacterPriority;
    unsigned char ucCollisionFlag;
    struct stColliderInfo_ stColliderInfo;
};

unsigned char CS_fn_eGetPrivilegedActivationZone(unsigned char _ucZoneType, MS_tdxHandleToCollSet _hCollSet, short _wIndex);
ZDX_tdxHandleToCsaList CS_fn_hGetActivationList(unsigned char ucZoneType, HIE_tdxHandleToSuperObject hSuperObj);
ZDX_tdxHandleToZdxList CS_fn_hGetZdxList(unsigned char ucZoneType, HIE_tdxHandleToSuperObject hSuperObj);
unsigned char CS_fn_ucGetCharacterPriority(MS_tdxHandleToCollSet _hCollSet);
unsigned int CS_fn_ulGetPrivilegedActivationZoneInCollSet(unsigned char _ucZoneType, MS_tdxHandleToCollSet _hCollSet);
void CS_fn_vSetCharacterPriority(MS_tdxHandleToCollSet hCollSet, unsigned char _ucPriority);
void CS_fn_vSetPrivilegedActivationZone(unsigned char _ucZoneType, MS_tdxHandleToCollSet _hCollSet, short _wIndex, tdeCollSetPrivilegedActivation _ePrivilege);
ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithMainCharacter(MS_tdxHandleToCollSet _hCollSet);
ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithMap(MS_tdxHandleToCollSet _hCollSet);
ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithOtherSectors(MS_tdxHandleToCollSet _hCollSet);
ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithProjectile(MS_tdxHandleToCollSet _hCollSet);
ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithSecondaryCharacter(MS_tdxHandleToCollSet _hCollSet);
ACP_tdxBool fn_bCollSetGetCharacterNoCollisionZdeWithProjectile(MS_tdxHandleToCollSet _hCollSet);
ACP_tdxBool fn_bGetCharacterForceCollisionWhenNotMoving(HIE_tdxHandleToSuperObject _hSuperObject);
ZDX_tdxHandleToZoneSetList fn_hGetCurrentZoneSetOfType(unsigned char _ucZoneType, MS_tdxHandleToCollSet _hCollSet);
MS_tdxHandleToCollSet fn_h_CollSetRealAlloc(void);
struct HIE_tdstSuperObject_* fn_stCollSetGetColliderActor(MS_tdxHandleToCollSet _hCollSet, short _wIndex);
struct MTH3D_tdstVector_ fn_stCollSetGetColliderVector(MS_tdxHandleToCollSet _hCollSet, short _wIndex);
unsigned char fn_ucCollSetGetCollComputeFrequency(MS_tdxHandleToCollSet _hCollSet);
unsigned char fn_ucCollSetGetCollComputeFrequencySO(HIE_tdxHandleToSuperObject hSuperObj);
unsigned char fn_ucCollSetGetColliderPriority(MS_tdxHandleToCollSet _hCollSet);
unsigned char fn_ucCollSetGetColliderType(MS_tdxHandleToCollSet _hCollSet);
void fn_vCollSetAlloc(struct tdstEngineObject_* p_stObject);
void fn_vCollSetCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vCollSetDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vCollSetFree(struct tdstEngineObject_* p_stObject);
void fn_vCollSetInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vCollSetSetCharacterNoCollisionWithMainCharacter(MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue);
void fn_vCollSetSetCharacterNoCollisionWithMap(MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue);
void fn_vCollSetSetCharacterNoCollisionWithOtherSectors(MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue);
void fn_vCollSetSetCharacterNoCollisionWithProjectile(MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue);
void fn_vCollSetSetCharacterNoCollisionWithSecondaryCharacter(MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue);
void fn_vCollSetSetCharacterNoCollisionZdeWithProjectile(MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue);
void fn_vCollSetSetCollComputeFrequency(MS_tdxHandleToCollSet _hCollSet, unsigned char _ucFrequency);
void fn_vCollSetSetColliderActor(MS_tdxHandleToCollSet _hCollSet, short _wIndex, HIE_tdxHandleToSuperObject _hActor);
void fn_vCollSetSetColliderPriority(MS_tdxHandleToCollSet _hCollSet, unsigned char _ucPri);
void fn_vCollSetSetColliderReal(MS_tdxHandleToCollSet _hCollSet, short _wIndex, MTH_tdxReal _xReal);
void fn_vCollSetSetColliderType(MS_tdxHandleToCollSet _hCollSet, unsigned char _ucType);
void fn_vCollSetSetColliderVector(MS_tdxHandleToCollSet _hCollSet, short _wIndex, struct MTH3D_tdstVector_* _p_stVector);
void fn_vCorrectAllActivationLists(struct tdstEngineObject_* _p_stObject);
void fn_vSetCurrentZoneSetOfType(unsigned char _ucZoneType, MS_tdxHandleToCollSet _hCollSet, ZDX_tdxHandleToZoneSetList _hCurrentZoneSet);
MTH_tdxReal fn_xCollSetGetColliderReal(MS_tdxHandleToCollSet _hCollSet, short _wIndex);
unsigned int fn_ulCollSetSizeOf(void);

#define C_wCollsetNbCollisionReals	2

ZDX_tdxHandleToCsaList CS_fn_hGetActivationListInCollSet(unsigned char _ucZoneType, MS_tdxHandleToCollSet _hCollSet);
void CS_fn_vSetPrivilegedActivationZoneInCollSet(unsigned char _ucZoneType, MS_tdxHandleToCollSet _hCollSet, unsigned int _ulFB);
enum tdeCollSetPrivilegedActivation_
{
 edmPriviligedDefault		= 0x00,
 edmPriviligedActivated		= 0x01,
 edmPriviligedDisactivated	= 0x02,
 edmNumberOfPrivilegedActivation
};

#endif
