#ifndef __FIL_FIL_PUB_H__
#define __FIL_FIL_PUB_H__
#include "HDL.h"

struct FIL_tdstFileNameListElement_ {
    FIL_tdxHandleToFileNameListElement hNextBrotherDyn;
    FIL_tdxHandleToFileNameListElement hPrevBrotherDyn;
    struct LST2_tdstAnchorToFIL_tdxHandleToFileNameListElementDyn* hFatherDyn;
    char *szFileName;
};

struct LST2_tdstAnchorToFIL_tdxHandleToFileNameListElementDyn {
    FIL_tdxHandleToFileNameListElement hFirstElementDyn;
    FIL_tdxHandleToFileNameListElement hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct FIL_tdstFileNameList_ {
    struct LST2_tdstAnchorToFIL_tdxHandleToFileNameListElementDyn hFileNameListAnchor;
};

unsigned int FIL_fn_ulGetNumberOfFiles(FIL_tdxHandleToFileNameList hHandleToFileNameList);
void FIL_fn_vFirstInit(void);

#endif
