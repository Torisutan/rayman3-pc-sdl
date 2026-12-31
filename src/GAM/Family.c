#include <stddef.h>
#include "AI.h"
#include "COL.h"
#include "GAM.h"
#include "IPT.h"
#include "LST.h"
#include "MEC.h"

void fn_vDesinitFamilyStructureForPriority(unsigned char ucPriority)
{
    struct tdstFamilyList_* p_stThisFamily;
    struct tdstFamilyList_* p_stNextFamily;

    for (p_stThisFamily = g_stEngineStructure.hFamilyList.hFirstElementDyn, p_stNextFamily = p_stThisFamily ? p_stThisFamily->hNextBrotherDyn : NULL; p_stThisFamily;
         p_stThisFamily = p_stNextFamily, p_stNextFamily = p_stThisFamily ? p_stThisFamily->hNextBrotherDyn : NULL)
    {
        if (p_stThisFamily->ucPriority == ucPriority)
        {
            LST2_M_DynamicIsolate(p_stThisFamily);
        }
    }
}

struct COL_tdstBoundingSphere_* fn_vGetBoundingVolumeOfFamily(tdxHandleToFamilyList h_Family)
{
    return h_Family->hBoundingSphere;
}

tdxHandleToObjectsTablesList fn_hGetObjectsTableOfFamilyByIndex(tdxHandleToFamilyList _hFamily, ACP_tdxIndex _xIndex)
{
    short xForMacro = 0;
    tdxHandleToObjectsTablesList hTable;

    for (xForMacro = 0, hTable = _hFamily->hForObjectsTablesList.hFirstElementSLk; xForMacro < _xIndex; xForMacro++, hTable = hTable->hNextBrotherSLk);

    return hTable;
}

ACP_tdxBool fn_bGetFamilyProperty(tdxHandleToFamilyList h_Family, unsigned char ucPropertyMask)
{
    return (unsigned char)(h_Family->ucProperties & ucPropertyMask);
}
