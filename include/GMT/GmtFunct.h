#ifndef __GMT_GMTFUNCT_H__
#define __GMT_GMTFUNCT_H__
#include "HDL.h"

struct GMT_tdstCollideMaterial_;
struct GMT_tdstGameMaterial_;

GMT_tdxHandleToCollideMaterial GMT_fn_hGetCollideMaterial(GMT_tdxHandleToGameMaterial hGameMat);
unsigned short GMT_fn_hGetCollideMaterialIdentifier(GMT_tdxHandleToCollideMaterial hCollideMaterial);
int GMT_fn_hGetSoundMaterial(GMT_tdxHandleToGameMaterial hGameMat);

#endif
