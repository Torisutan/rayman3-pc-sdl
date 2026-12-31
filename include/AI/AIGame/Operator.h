#ifndef __AI_AIGAME_OPERATOR_H__
#define __AI_AIGAME_OPERATOR_H__
#include "HDL.h"
#include "acp_base.h"
#include "MTH/MTH_Real.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

extern HIE_tdxHandleToSuperObject g_hCurrentSuperObjPerso;

struct tdstNodeInterpret_* fn_p_stAffectOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stArrayOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stDotOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stModelCastOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stOperatorGetPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, HIE_tdxHandleToSuperObject *hSuperObjPersoFound);
struct tdstNodeInterpret_* fn_p_stScalarOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stUltraOperator(HIE_tdxHandleToSuperObject hCurrentSuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stVectorDotOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stVectorOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stVectorScalarOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
void fn_vGetUltraOperatorPerso(ACP_tdxBool bYouHaveRightToUseThisFunction, HIE_tdxHandleToSuperObject hCurrentSuperObjPerso, HIE_tdxHandleToSuperObject *hNewSuperObjPerso);
void fn_vSetUltraOperatorPerso(HIE_tdxHandleToSuperObject hCurrentSuperObjPerso, HIE_tdxHandleToSuperObject hNewCurrentSuperObjPerso);
void fn_vSetVectorComponentForAffectOperator(unsigned char ucXYZflag, struct MTH3D_tdstVector_* p_stVector, MTH_tdxReal xReal);

#endif
