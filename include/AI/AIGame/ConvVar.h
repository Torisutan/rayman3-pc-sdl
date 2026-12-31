#ifndef __AI_AIGAME_CONVVAR_H__
#define __AI_AIGAME_CONVVAR_H__

#include "AI/AIBase/VarType.h"
#include "AI/AIGame/EnumVar.h"

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

enum tdeVariableType_ fn_GetDsgVarType(enum tdeDsgVarTypeId_ eDsgVarTypeId);
struct tdstNodeInterpret_* fn_p_stEvalDsgVarRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);

typedef unsigned char (*tdp_fn_ucGetDsgVarFunctionPtr)(void *, unsigned char, struct tdstGetSetParam_ *);
typedef unsigned char (*tdp_fn_ucSetDsgVarFunctionPtr)(void *, unsigned char, struct tdstGetSetParam_ *);
tdp_fn_ucGetDsgVarFunctionPtr fn_p_fn_pGetDsgVarGetFunctionPtr(enum tdeDsgVarTypeId_ eDsgVarTypeId);
tdp_fn_ucSetDsgVarFunctionPtr fn_p_fn_pGetDsgVarSetFunctionPtr(enum tdeDsgVarTypeId_ eDsgVarTypeId);

struct tdstSaveTypeEntry_ {
    unsigned short eFlags;
};

struct tdstInitTypeEntry_ {
    enum tdeObjectTreeInit_ eFlags;
};

struct tdstDsgVarTypeTableEntry_ {
    enum tdeVariableType_ eVariableType;
    unsigned char (*p_fn_ucGetDsgVarFunction)(void*, unsigned char, struct tdstGetSetParam_*);
    unsigned char (*p_fn_ucSetDsgVarFunction)(void*, unsigned char, struct tdstGetSetParam_*);
};

#endif
