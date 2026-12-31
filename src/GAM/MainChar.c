#include "AI.h"
#include "GAM.h"
#include "MTH.h"
#include "MEC.h"
#include "SCT.h"
#include "MAT/matspscl.h"
#include "Mat/MatPriv.h"

void MC_fn_vSetCharacterInMainCharacterNode(MC_tdxHandleToMainCharacterNode hMainCharNode, HIE_tdxHandleToSuperObject hCharacter)
{
    hMainCharNode->hCharacter = hCharacter;
}

HIE_tdxHandleToSuperObject MC_fn_hGetCharacterInMainCharacterNode(MC_tdxHandleToMainCharacterNode hMainCharNode)
{
    return hMainCharNode->hCharacter;
}

MC_tdxHandleToMainCharacterNode MC_fn_hGetFirstMainCharNode(void)
{
    return g_stEngineStructure.hMainCharacterList.hFirstElementDyn;
}

MC_tdxHandleToMainCharacterNode MC_fn_hGetNextMainCharNode(MC_tdxHandleToMainCharacterNode hMainCharNode)
{
    return hMainCharNode->hNextBrotherDyn;
}

void MC_fn_vSetNewMainCharacter(MC_tdxHandleToMainCharacterNode hMainCharNode, HIE_tdxHandleToSuperObject hCharacter)
{
    hMainCharNode->hNewCharacterForTheNextFrame = hCharacter;
}

HIE_tdxHandleToSuperObject MC_fn_hGetNewMainCharacter(MC_tdxHandleToMainCharacterNode hMainCharNode)
{
    return hMainCharNode->hNewCharacterForTheNextFrame;
}

int fn_bGetVectorFromPhonem(struct MTH3D_tdstVector_* p_stVector, char cPhonem, struct tdstFamilyList_* p_stFamily)
{
    unsigned int i;
    char* pc;
    int iIndex;

    for (i = 0; i < p_stFamily->ulNumberLipSynchValues; i++)
    {
        if (p_stFamily->ax_stLipsSynchValues[i].cCode == cPhonem)
        {
            pc = (char*)p_stFamily->ax_stLipsSynchValues;
            pc = pc + 4;
            p_stVector->xX = ((float*)pc)[iIndex = i * 4];
            pc = (char*)p_stFamily->ax_stLipsSynchValues;
            pc = pc + 8;
            p_stVector->xY = ((float*)pc)[iIndex = i * 4];
            pc = (char*)p_stFamily->ax_stLipsSynchValues;
            pc = pc + 12;
            p_stVector->xZ = ((float*)pc)[iIndex = i * 4];
            return 1;
        }
    }

    p_stVector->xX = 1.0f;
    p_stVector->xY = 1.0f;
    p_stVector->xZ = 1.0f;

    if (cPhonem == 0x32)
    {
        SND_fn_vResetLastMarker();
        return 0;
    }

    return 1;
}

void fn_vPlayNewLipsSynchro(struct tdstAChannel_* p_stChannel, struct tdstFamilyList_* p_stFamily)
{
    int bNoEnd;
    char cPhonem;
    struct MTH3D_tdstVector_ stVector;
    static char cLastPhonem = '*';
    static unsigned long ulTrameCounter;
    static struct MTH3D_tdstVector_ stLastVector;

    cPhonem = (char)SND_fn_s32GetLastMarker();
    if (cPhonem == '1')
        return;
    bNoEnd = fn_bGetVectorFromPhonem(&stVector, cPhonem, p_stFamily);
    if (bNoEnd)
    {
        if (cLastPhonem != cPhonem)
        {
            ulTrameCounter = 0;
            fn_bGetVectorFromPhonem(&stLastVector, cLastPhonem, p_stFamily);
            cLastPhonem = cPhonem;
        }
        if (cPhonem != '*')
        {
            switch (ulTrameCounter)
            {
            case 0:
                MTH3D_M_vLinearInterpolVector(&stVector, &stLastVector, &stVector, 0.33f);
                break;
            case 1:
                MTH3D_M_vLinearInterpolVector(&stVector, &stLastVector, &stVector, 0.66f);
                break;
            }
            ulTrameCounter++;
            MAT_fn_vSetScale(p_stChannel->hSupObject->hLocalMatrix, &stVector);
        }
    }
    else
    {
        p_stChannel->bLipsChannel = 0;
        MAT_fn_vRemoveScale(p_stChannel->hSupObject->hLocalMatrix, p_stChannel->hSupObject->hLocalMatrix);
        cLastPhonem = '*';
    }
}
