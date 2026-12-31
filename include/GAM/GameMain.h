#ifndef __GAM_GAMEMAIN_H__
#define __GAM_GAMEMAIN_H__
#include "HDL.h"

struct HIE_tdstSuperObject_;

void GAM_vClearCop0Register24(void);
void DEMO_fn_vGetACompleteCharacterPosition(HIE_tdxHandleToSuperObject hSO);
void fn_vTreatCharactersInSector(HIE_tdxHandleToSuperObject hCharacter);

#endif
