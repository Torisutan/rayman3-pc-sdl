#ifndef __GAM_ACTIONS_SECTINFO_H__
#define __GAM_ACTIONS_SECTINFO_H__

#include "HDL.h"

#include "GAM/InitEnum.h"
#include "MTH/MTH3d.h"
#include "acp_base.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct SECT_tdstListOfSOCharacters_;
struct tdstEngineObject_;

struct tdstSectInfo_ {
    HIE_tdxHandleToSuperObject hCurrentSector;
    SECT_tdxHandleOfElementLstCharacter hNodeInSector;
    struct MTH3D_tdstVector_ stPreviousPosition;
    HIE_tdxHandleToSuperObject hSectorSynchroCharacter;
};

HIE_tdxHandleToSuperObject GAM_fn_hGetCurrentSector(HIE_tdxHandleToSuperObject _hCharacter);
void GAM_fn_vSectInfoTestChangeSectorForCharacter(HIE_tdxHandleToSuperObject _hCharacter);
void GAM_fn_vSetObjectSectorSynchro(HIE_tdxHandleToSuperObject hCharacter, HIE_tdxHandleToSuperObject hSynchroCharacter);
ACP_tdxBool fn_bIsInFix(struct tdstEngineObject_* p_stObject);
HIE_tdxHandleToSuperObject fn_h_SectInfoGetCurrentSector(MS_tdxHandleToSectInfo h_SectInfo);
void fn_vInsertLightInSectorList(HIE_tdxHandleToSuperObject hSector, HIE_tdxHandleToSuperObject hCharacter);
void fn_vInsertObjectInSectorList(HIE_tdxHandleToSuperObject hSector, HIE_tdxHandleToSuperObject hCharacter);
void fn_vRemoveObjectInSectorList(HIE_tdxHandleToSuperObject hCharacter);
void fn_vSectInfoAlloc(struct tdstEngineObject_* p_stObject);
void fn_vSectInfoCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vSectInfoDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vSectInfoFree(struct tdstEngineObject_* p_stObject);
void fn_vSectInfoInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vSectInfoInitForSingleCharacter(HIE_tdxHandleToSuperObject hCharacter, struct MTH3D_tdstVector_* hPosition);
void fn_vSectInfoSetCurrentSector(MS_tdxHandleToSectInfo h_SectInfo, HIE_tdxHandleToSuperObject hCurrentSector);
unsigned int fn_ulSectInfoSizeOf(void);


#endif
