#ifndef __COL_COLLELTS_H__
#define __COL_COLLELTS_H__
#include "HDL.h"
#include "acp_base.h"
#include "MTH/MTH_Real.h"

struct COL_tdstCollideObject_;
struct GMT_tdstGameMaterial_;

GMT_tdxHandleToGameMaterial COL_hGetGameMaterialOfIndexedAlignedBox(struct COL_tdstCollideObject_* hObject, short hElement, ACP_tdxIndex xNumberOfAlignedBox);
GMT_tdxHandleToGameMaterial COL_hGetGameMaterialOfIndexedSphere(struct COL_tdstCollideObject_* hObject, short hElement, ACP_tdxIndex xNumberOfSphere);
short COL_lGetAlignedBoxNbBoxes(struct COL_tdstCollideObject_* hObject, short hElement);
short COL_lGetIndexedSphereNbSpheres(struct COL_tdstCollideObject_* _hObject, short hElement);
void COL_vCreateElementAlignedBoxes(struct COL_tdstCollideObject_ *hObject, signed short *p_hElement, ACP_tdxIndex xNbAlignedBoxes);
void COL_vCreateElementSpheres(struct COL_tdstCollideObject_ *hObject, signed short *p_hElement, ACP_tdxIndex xNbSpheres);
void COL_vGetGameMaterialOfIndexedTriangles(struct COL_tdstCollideObject_* hObject, short hElement, GMT_tdxHandleToGameMaterial *p_hMaterial);
void COL_vGetMinMaxPointOfIndexedAlignedBox(struct COL_tdstCollideObject_* hObject, short hElement, ACP_tdxIndex xNumberOfAlignedBox, short* p_xMinPoint, short* p_xMaxPoint);
void COL_vSetRadiusOfIndexedSphere(struct COL_tdstCollideObject_* hObject, short hElement, ACP_tdxIndex xNumberOfSphere, MTH_tdxReal xRadius);

void COL_fn_vFirstInit(void);

#endif
