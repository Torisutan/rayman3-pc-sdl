#ifndef __AI_AIGAME_CONVKEY_H__
#define __AI_AIGAME_CONVKEY_H__

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

struct tdstNodeInterpret_* fn_p_stEvalKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);

typedef struct tdstNodeInterpret_ *(*tdp_fn_p_stKeyWordFunctionPtr)(struct HIE_tdstSuperObject_ *, struct tdstNodeInterpret_ *, struct tdstGetSetParam_ *);
tdp_fn_p_stKeyWordFunctionPtr fn_p_fn_pGetKeyWordFunctionPtr(enum tdeKeyWordId_ eKeyWordId);

struct tdstKeyWordEntry_ {
    tdp_fn_p_stKeyWordFunctionPtr p_fn_p_stKeyWordFunction;
};

#endif
