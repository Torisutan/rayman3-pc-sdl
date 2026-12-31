#ifndef __AI_AIGAME_CONVCOND_H__
#define __AI_AIGAME_CONVCOND_H__

#include "acp_base.h"
#include "AI/AIGame/EnumCond.h"

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

struct tdstNodeInterpret_* fn_p_stEvalCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
unsigned char fn_ucGetConditionUltraOperator(enum tdeCondId_ eCondId);

typedef struct tdstNodeInterpret_ *(*tdp_fn_p_stConditionFunctionPtr)(struct HIE_tdstSuperObject_ *, struct tdstNodeInterpret_ *, long *);
tdp_fn_p_stConditionFunctionPtr fn_p_fn_pGetConditionFunctionPtr(enum tdeCondId_ eCondId);

struct tdstConditionEntry_ {
    tdp_fn_p_stConditionFunctionPtr p_fn_p_stConditionFunction;
    ACP_tdxBool bUltraCondtionFlag;
};

#endif
