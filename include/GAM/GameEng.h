#ifndef __GAM_GAMEENG_H__
#define __GAM_GAMEENG_H__

#include "HDL.h"
#include "acp_base.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct GLI_tdstLight_;

extern unsigned char g_ucIsEdInGhostMode;
extern HIE_tdxHandleToSuperObject SECT_g_hFatherSector;
extern struct HIE_tdstSuperObject_* gp_stDynamicWorld;
extern struct HIE_tdstSuperObject_* gp_stInactiveDynamicWorld;
extern unsigned int g_a2_ulPos[2];
extern unsigned int g_a2_ulSize[2];
extern int g_bCinemascopeOn;
extern struct GLI_tdstLight_ *gp_stLight;
extern struct HIE_tdstSuperObject_* gp_stActualWorld;

void fn_vDisplayAll(unsigned char _ucViewPortIndex);
ACP_tdxBool DEMO_fn_bUpdateDynamicHierarchy(void);
ACP_tdxBool GAM_fn_bIsCharacterActive(HIE_tdxHandleToSuperObject hSuperObj);
long GAM_fn_lGetNbPersoActive(void);
void GAM_fn_vAddActorsFromNewlyActiveSectors(void);
void GAM_fn_vAddAlwaysActiveActors(ACP_tdxBool _bIsAnInit);
void GAM_fn_vRemoveActorsFromNewlyInactiveSectors(void);
void GAM_fn_vUpdateDynamicHierarchy_New(void);
void GAM_fn_vUpdateTooFarFlag(HIE_tdxHandleToSuperObject _hSO);
void fn_vClearDynamicHierarchy(HIE_tdxHandleToSuperObject _hSOCurrentSector);
void fn_vDesinitInactivePerso(void);
void fn_vDestructAllFatherSonLinks(void);
void fn_vEngine(int lUnused);
void fn_vReputCharacterSuperObjectAtTheWorld(HIE_tdxHandleToSuperObject h_SupObject);
void fn_vToggleCinemascope(int bValue);
void fn_vTreatCameraHierarchy(HIE_tdxHandleToSuperObject hSuperObj, ACP_tdxBool bForcedActivity);
void fn_vTreatDynamicHierarchy(HIE_tdxHandleToSuperObject hSuperObj, HIE_tdxHandleToSuperObject hMainChar, struct MTH3D_tdstVector_* p_stMainCharTranslation);
void fn_vTreatDynamicHierarchyOfPlatForms(HIE_tdxHandleToSuperObject hSuperObj);

void fn_vUpdateCinemascope(void);

#endif
