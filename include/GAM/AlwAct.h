#ifndef __GAM_ALWACT_H__
#define __GAM_ALWACT_H__

#include "HDL.h"
#include "acp_base.h"

struct HIE_tdstSuperObject_;

struct LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn {
    tdxHandleToAlwaysActiveCharacterNode hFirstElementDyn;
    tdxHandleToAlwaysActiveCharacterNode hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct tdstAlwaysActiveCharacter_ {
    tdxHandleToAlwaysActiveCharacterNode hNextBrotherDyn;
    tdxHandleToAlwaysActiveCharacterNode hPrevBrotherDyn;
    struct LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn* hFatherDyn;
    HIE_tdxHandleToSuperObject hAlwActSuperObject;
    ACP_tdxBool bDynamicAlwaysActive;
};

extern int GROS_ANTIBUG_DE_LA_MORT_QUI_TUE;

ACP_tdxBool fn_bGetIfCharacterIsInAlwaysActiveCharacterList(HIE_tdxHandleToSuperObject hCharacter);
ACP_tdxBool fn_bGetIfCharacterIsInAlwaysActiveCharacterListAndDynamicallyActived(HIE_tdxHandleToSuperObject hCharacter);
tdxHandleToAlwaysActiveCharacterNode fn_hGetFirstAlwaysActiveCharNode(void);
tdxHandleToAlwaysActiveCharacterNode fn_hGetNextAlwaysActiveCharNode(tdxHandleToAlwaysActiveCharacterNode hCharNode, ACP_tdxBool bTestDynamicAlwaysActive);
void fn_vChangeDynamicAlwaysActiveState(HIE_tdxHandleToSuperObject hCharacter, ACP_tdxBool bNewState);
void fn_vReInitAllDynamicAlwaysActiveState(void);
void fn_vReInitAllMiscFlagForAlwaysActiveState(void);
HIE_tdxHandleToSuperObject fn_hGetCharacterInAlwaysActiveCharacterNode(tdxHandleToAlwaysActiveCharacterNode hCharNode);

#endif
