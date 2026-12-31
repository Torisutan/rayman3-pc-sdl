#ifndef __SHW_SHADDRAW_H__
#define __SHW_SHADDRAW_H__

#include "HDL.h"

struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;
struct HIE_tdstSuperObject_;

extern ACP_tdxIndex g_xIndexOfShadow;
extern struct HIE_tdstSuperObject_* p_hHandleOfShadowedSuperObject[10];

ACP_tdxBool SHW_bDidCharacterHaveAShadowLastFrame(HIE_tdxHandleToSuperObject _hHandleOfCharacter);
void SHW_fn_vGlobalInitShadowCounter(void);
void SHW_fn_vSentToViewPort(struct GLD_tdstViewportAttributes_* _p_stVpt, HIE_tdxHandleToSuperObject _hHandleOfCharacter, void* _p_vUnused, int _lSectorDrawmask, ACP_tdxHandleOfObject _hHandleOfGeometricShadowObject);
void shw_fn_vInternalDrawShadow(struct GLD_tdstViewportAttributes_ *_p_stVpt, HIE_tdxHandleToSuperObject _hHandleOfCharacter, HIE_tdxHandleToSuperObject _hSprObjSector, long _lSectorDrawmask);

void SHW_fn_vCloseShadow(short hDevice);

#endif
