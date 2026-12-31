#ifndef __GMT_GMTVPROT_H__
#define __GMT_GMTVPROT_H__
#include "HDL.h"

struct GMT_tdstGameMaterial_;

GMT_tdxHandleToGameMaterial GMT_fn_hCreateFor3DOS(void);
void GMT_fn_vCopyFor3DOS(GMT_tdxHandleToGameMaterial hDst, GMT_tdxHandleToGameMaterial hSrc);
void GMT_fn_vDestroyFor3DOS(GMT_tdxHandleToGameMaterial hGameMat);

#endif
