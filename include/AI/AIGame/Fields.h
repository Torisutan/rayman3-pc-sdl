#ifndef __AI_AIGAME_FIELDS_H__
#define __AI_AIGAME_FIELDS_H__
#include "HDL.h"

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;

extern unsigned char AI_g_ucLastMarioPadUsed;

unsigned char fn_ucGetFieldAbsoluteAxisX(HIE_tdxHandleToSuperObject hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldAbsoluteAxisY(HIE_tdxHandleToSuperObject hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldAbsoluteAxisZ(HIE_tdxHandleToSuperObject hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldNormSpeed(HIE_tdxHandleToSuperObject hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldOrientation(HIE_tdxHandleToSuperObject hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPadAnalogForce(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPadGlobalVector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPadHorizontalAxis(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPadRotationAngle(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPadSector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPadTrueAnalogForce(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPadVerticalAxis(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPosition(HIE_tdxHandleToSuperObject hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPrevComportIntell(HIE_tdxHandleToSuperObject hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPrevComportReflex(HIE_tdxHandleToSuperObject hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldShadowScaleX(HIE_tdxHandleToSuperObject hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldShadowScaleY(HIE_tdxHandleToSuperObject hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldSpeed(HIE_tdxHandleToSuperObject hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldSystemDate(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldSystemTime(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldDefaultFunction(HIE_tdxHandleToSuperObject hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldOrientation(void);
unsigned char fn_ucSetFieldPadAnalogForce(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldPadGlobalVector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldPadHorizontalAxis(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldPadRotationAngle(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldPadSector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldPadTrueAnalogForce(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldPadVerticalAxis(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldShadowScaleX(HIE_tdxHandleToSuperObject hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldShadowScaleY(HIE_tdxHandleToSuperObject hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldSystemDate(HIE_tdxHandleToSuperObject hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldSystemTime(HIE_tdxHandleToSuperObject hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);

#endif
