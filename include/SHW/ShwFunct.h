#ifndef __SHW_SHWFUNCT_H__
#define __SHW_SHWFUNCT_H__
#include "HDL.h"

struct GLD_tdstViewportAttributes_;
struct HIE_tdstSuperObject_;

void SHW_fn_vDrawShadow(struct GLD_tdstViewportAttributes_* _p_stVpt, HIE_tdxHandleToSuperObject _hHandleOfCharacter, HIE_tdxHandleToSuperObject _hSprObjSector, int _lSectorDrawmask);
void SHW_fn_vInitShadowCounter(void);
void SHW_fn_vInitShadow(short _hGLDDevice, int bMustAlloc);

#endif
