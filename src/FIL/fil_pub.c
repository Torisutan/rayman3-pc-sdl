#include <stdio.h>
#include "AI.h"
#include "ERM.h"
#include "FIL.h"
#include "ago.h"

unsigned int FIL_fn_ulGetNumberOfFiles(FIL_tdxHandleToFileNameList hHandleToFileNameList)
{
    return hHandleToFileNameList->hFileNameListAnchor.lNumberOfElementsDyn;
}
