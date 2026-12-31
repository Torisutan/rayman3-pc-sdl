#ifndef __SCT_SECTMIR_H__
#define __SCT_SECTMIR_H__
#include "HDL.h"

struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;
struct HIE_tdstSuperObject_;

void SCT_fn_vDoPreClippingForPortal(HIE_tdxHandleToSuperObject _hSector);
void SCT_fn_vFindAllMirrorsInVisibleSector(struct GLD_tdstViewportAttributes_* _p_stVpt, HIE_tdxHandleToSuperObject _hSprObjSector, HIE_tdxHandleToSuperObject *p_hHandleOfMirror, ACP_tdxHandleOfObject *p_hHandleOfGometricMirror, HIE_tdxHandleToSuperObject *p_hSectorOfMirror, short* p_shNbOfMirrors);
void SCT_fn_vPreClippingForOnePortal(HIE_tdxHandleToSuperObject _hIPOMirror);
int fn_iZCompare(const void * arg1, const void * arg2);

#endif
