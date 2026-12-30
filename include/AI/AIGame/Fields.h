#ifndef __AI_AIGAME_FIELDS_H__
#define __AI_AIGAME_FIELDS_H__

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;

extern unsigned char AI_g_ucLastMarioPadUsed;

unsigned char fn_ucGetFieldAbsoluteAxisX(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldAbsoluteAxisY(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldAbsoluteAxisZ(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldNormSpeed(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldOrientation(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPadAnalogForce(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPadGlobalVector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPadHorizontalAxis(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPadRotationAngle(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPadSector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPadTrueAnalogForce(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPadVerticalAxis(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPosition(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPrevComportIntell(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldPrevComportReflex(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldShadowScaleX(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldShadowScaleY(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldSpeed(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldSystemDate(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucGetFieldSystemTime(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldDefaultFunction(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldOrientation(void);
unsigned char fn_ucSetFieldPadAnalogForce(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldPadGlobalVector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldPadHorizontalAxis(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldPadRotationAngle(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldPadSector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldPadTrueAnalogForce(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldPadVerticalAxis(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldShadowScaleX(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldShadowScaleY(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldSystemDate(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldSystemTime(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);

#endif
