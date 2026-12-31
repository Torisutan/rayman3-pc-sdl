#include <stddef.h>
#include "AI.h"
#include "ERM.h"
#include "IPT.h"
#include "SAI.h"
#include "SAI/Sai_str.h"
#include "SAI/SAI_Priv.h"

struct SAI_tdstInternalStructure_ SAI_g_stInternalStructure;

unsigned char SAI_fn_bInsertCharInTable(void* _p_vValue, SAI_tdeFlags _eFlags)
{
    return SAI_fn_bInsertAnElementInList(&SAI_g_stInternalStructure, _p_vValue, 1, SAI_eType8, _eFlags);
}

unsigned char SAI_fn_bInsertLongInTable(void* _p_vValue, SAI_tdeFlags _eFlags)
{
    return SAI_fn_bInsertAnElementInList(&SAI_g_stInternalStructure, _p_vValue, 4, SAI_eType32, _eFlags);
}

unsigned char SAI_fn_bInsertFloatInTable(void* _p_vValue, SAI_tdeFlags _eFlags)
{
    return SAI_fn_bInsertAnElementInList(&SAI_g_stInternalStructure, _p_vValue, 4, SAI_eType32, _eFlags);
}

unsigned char SAI_fn_bInsertPointerInTable(void* _p_vValue, SAI_tdeFlags _eFlags)
{
    return SAI_fn_bInsertAnElementInList(&SAI_g_stInternalStructure, _p_vValue, 8, SAI_eTypePointer, _eFlags);
}

unsigned char SAI_fn_bInsertMTHRealInTable(void* _p_vValue, SAI_tdeFlags _eFlags)
{
    return SAI_fn_bInsertFloatInTable(_p_vValue, _eFlags);
}

unsigned char SAI_fn_bInsertMTHVectorInTable(void* _p_vValue, SAI_tdeFlags _eFlags)
{
    return SAI_fn_bInsertArrayInTable(_p_vValue, 3 * 4, _eFlags);
}

unsigned char SAI_fn_bRemoveValueFromTable(void* _p_vValue, SAI_tdeFlags _eFlags)
{
    return SAI_fn_bFreeAnElementFromList(&SAI_g_stInternalStructure, _p_vValue, _eFlags);
}

void* SAI_fn_p_vGetTableValuePointerOf(void* _p_vValue, unsigned short _eFlags)
{
    unsigned short eIntarnalFlags;
    struct SAI_tdstListEntry_* hListEntry;
    void* p_vReturn;

    p_vReturn = NULL;
    eIntarnalFlags = SAI_fn_eVerifyFlags(_eFlags);
    hListEntry = fn_hSearchAnElementInList(&SAI_g_stInternalStructure, _p_vValue, eIntarnalFlags);
    if (hListEntry)
    {
        switch (hListEntry->eFlags & C_TypesFlags)
        {
        case SAI_eType1:
        case SAI_eType8:
            p_vReturn = &hListEntry->uData.ucCharData;
            break;
        case SAI_eType16:
            p_vReturn = &hListEntry->uData.uwShortData;
            break;
        case SAI_eType32:
            p_vReturn = &hListEntry->uData.ulLongData;
            break;
        case SAI_eType64:
            p_vReturn = &hListEntry->uData.i64Long64Data;
            break;
        case SAI_eTypePointer:
            p_vReturn = &hListEntry->uData.stPointerData;
            break;
        case SAI_eTypeXX:
            p_vReturn = (void*)hListEntry->uData.stArrayData.p_ucPointer;
            break;
        default:
            p_vReturn = NULL;
            break;
        }
    }
    return p_vReturn;
}

unsigned char SAI_fn_bInsertArrayInTable(void* param0, unsigned int _ulSize, SAI_tdeFlags _eFlags)
{
    return SAI_fn_bInsertAnElementInList(&SAI_g_stInternalStructure, param0, _ulSize, SAI_eTypeXX, _eFlags);
}

unsigned char SAI_fn_bInitAllWhen(SAI_tdeFlags _eUserFlags)
{
    return SAI_fn_bInitAllTableWhen(&SAI_g_stInternalStructure, _eUserFlags);
}

unsigned short SAI_fn_eVerifyFlags(unsigned short eFlags)
{
    eFlags &= C_UserFlags;

    if (((eFlags & SAI_ePlayerSaveTableValue) && (eFlags & SAI_ePlayerSaveCurrentValue)) || ((eFlags & SAI_eLevelSaveTableValue) && (eFlags & SAI_eLevelSaveCurrentValue)))
    {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(8, g_ucSAIModuleId, 0, 5, -1, 255, 255, NULL);
    }

    if ((eFlags & SAI_ePlayerSaveTableValue) || (eFlags & SAI_ePlayerSaveCurrentValue))
        eFlags |= SAI_eInitWhenPlayerGameSavedLoaded;

    if ((eFlags & SAI_eLevelSaveTableValue) || (eFlags & SAI_eLevelSaveCurrentValue))
        eFlags |= SAI_eInitWhenLevelGameSavedLoaded;

    if ((eFlags & SAI_ePlayerSaveCurrentValue) || (eFlags & SAI_eLevelSaveCurrentValue))
    {
        if (eFlags & (SAI_eInitWhenMapLoaded | SAI_eInitWhenReinitTheMap | SAI_eInitWhenPlayerDead))
            Erm_fn_v_UpdateLastError(8, g_ucSAIModuleId, 0, 9, -1, 255, 255, NULL);
    }

    return eFlags;
}
