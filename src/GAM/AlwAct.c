#include <stddef.h>
#include <stdio.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "ERM.h"
#include "FIL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "PLD.h"
#include "SVG.h"
#include "ago.h"


static __inline ACP_tdxBool fn_bStandardGameIsAlwaysActive(MS_tdxHandleToStandardGame h_StdGame)
{
    return (unsigned char)(h_StdGame->ucMiscFlags & GAM_C_AlwaysActive ? 1 : 0);
}

ACP_tdxBool fn_bGetIfCharacterIsInAlwaysActiveCharacterList(HIE_tdxHandleToSuperObject hCharacter)
{
    return fn_bStandardGameIsAlwaysActive(hCharacter->hLinkedObject.p_stCharacter->h_StandardGame);
}

ACP_tdxBool fn_bGetIfCharacterIsInAlwaysActiveCharacterListAndDynamicallyActived(HIE_tdxHandleToSuperObject hCharacter)
{
    tdxHandleToAlwaysActiveCharacterNode hCharNode;
    ACP_tdxBool bReturn;

    bReturn = FALSE;
    if (fn_bStandardGameIsAlwaysActive(M_GetMSHandle(hCharacter,StandardGame)))
    {
        for (hCharNode = fn_hGetFirstAlwaysActiveCharNode(); hCharNode; hCharNode = fn_hGetNextAlwaysActiveCharNode(hCharNode, 0))
        {
            if (hCharNode->hAlwActSuperObject == hCharacter && hCharNode->bDynamicAlwaysActive == 1)
                bReturn = TRUE;
        }
    }
    return bReturn;
}

tdxHandleToAlwaysActiveCharacterNode fn_hGetFirstAlwaysActiveCharNode(void)
{
    return g_stEngineStructure.hAlwaysActiveCharactersList.hFirstElementDyn;
}

tdxHandleToAlwaysActiveCharacterNode fn_hGetNextAlwaysActiveCharNode(tdxHandleToAlwaysActiveCharacterNode hCharNode, ACP_tdxBool bTestDynamicAlwaysActive)
{
    tdxHandleToAlwaysActiveCharacterNode hNextCharNode;

    hNextCharNode = hCharNode->hNextBrotherDyn;
    if (bTestDynamicAlwaysActive)
        while (hNextCharNode && !hNextCharNode->bDynamicAlwaysActive)
            hNextCharNode = hNextCharNode->hNextBrotherDyn;
    return hNextCharNode;
}

void fn_vChangeDynamicAlwaysActiveState(HIE_tdxHandleToSuperObject hCharacter, ACP_tdxBool bNewState)
{
    tdxHandleToAlwaysActiveCharacterNode hCharNode;
    ACP_tdxBool bFound;

    bFound = 0;
    for (hCharNode = fn_hGetFirstAlwaysActiveCharNode(); hCharNode; hCharNode = fn_hGetNextAlwaysActiveCharNode(hCharNode, 0))
    {
        if (hCharNode->hAlwActSuperObject == hCharacter)
        {
            bFound = 1;
            hCharNode->bDynamicAlwaysActive = bNewState;
        }
    }
    if (!bFound)
        M_GameInformationError(E_uwGameScriptCallBackDescriptionUnknownAction);
}

void fn_vReInitAllDynamicAlwaysActiveState(void)
{
    tdxHandleToAlwaysActiveCharacterNode hCharNode;

    for (hCharNode = fn_hGetFirstAlwaysActiveCharNode(); hCharNode; hCharNode = fn_hGetNextAlwaysActiveCharNode(hCharNode, 0))
        hCharNode->bDynamicAlwaysActive = 1;
}

void fn_vReInitAllMiscFlagForAlwaysActiveState(void)
{
    tdxHandleToAlwaysActiveCharacterNode hCharNode;
    for (hCharNode = fn_hGetFirstAlwaysActiveCharNode(); hCharNode; hCharNode = fn_hGetNextAlwaysActiveCharNode(hCharNode, 0))
        hCharNode->hAlwActSuperObject->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags |= GAM_C_AlwaysActive;
}
