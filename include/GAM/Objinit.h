#ifndef __GAM_OBJINIT_H__
#define __GAM_OBJINIT_H__

#include "HDL.h"
#include "acp_base.h"
#include "GAM/STRUCTUR/Objects.h"

struct HIE_tdstSuperObject_;
struct tdstEngineObject_;
struct tdstFamilyList_;

extern int g_lSoundObjectTypeAnim;
extern struct tdstStructureHandleFunction_ g_a_stStructureHandleFunction[12];
extern unsigned char g_ucGameModuleId;

void fn_vDestroyAllHierarchy(struct HIE_tdstSuperObject_* p_stSuperObject);
ACP_tdxBool GAM_fn_bIsActorToLoad(unsigned char ucActorId);
ACP_tdxBool GAM_fn_bIsFamilyToLoad(unsigned char ucFamilyId);
void GAM_fn_vInitActorsToLoad(void);
void GAM_fn_vInitFamiliesToLoad(void);
void GAM_fn_vSetActorToLoad(struct tdstEngineObject_* p_stEngineObject);
void GAM_fn_vSetFamilyToLoad(tdxHandleToFamilyList h_Family);
void fn_vDesactiveAnObject(struct tdstEngineObject_* p_stObject);
void fn_vDesinitOneObject(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjIniType);
void fn_vForceActiveAnObject(struct tdstEngineObject_* p_stObject);
void fn_vForceReinitAllObjects(void);
void fn_vInitAllObjectTree(enum tdeObjectTreeInit_ eObjIniType, struct HIE_tdstSuperObject_* p_stSupObject);
void fn_vInitAllObjectsWhenMapJustLoaded(void);
void fn_vInitAllObjectsWhenNewGameStart(void);
void fn_vInitAllObjectsWhenPlayerDead(void);
void fn_vInitAllObjectsWhenSavedGameJustLoaded(void);
void fn_vInitObjectsWhenPlayerChangeSector(HIE_tdxHandleToSuperObject hCharacter, HIE_tdxHandleToSuperObject hCurrentSector, HIE_tdxHandleToSuperObject hPreviousSector);
void fn_vInitOneObject(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjIniType);
void fn_vKillEngineObjectOrAlwaysByPointer(struct tdstEngineObject_* p_stObject);
void fn_vReInitActorsWhenSectorBecomesActive(HIE_tdxHandleToSuperObject _hSector);
void fn_vSnifThePlayerIsDead(void);
void fn_vSnifThePlayerIsDeadWithResurrectionAt(HIE_tdxHandleToSuperObject _hCharacterPositionOne, HIE_tdxHandleToSuperObject _hCharacterPositionTwo);

struct stListOfFamiliesToLoad_ {
    unsigned char a_ucId[16];
    unsigned int u32NbElements;
};

#endif
