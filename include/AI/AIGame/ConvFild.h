#ifndef __AI_AIGAME_CONVFILD_H__
#define __AI_AIGAME_CONVFILD_H__

#include "AI/AIBase/VarType.h"
#include "AI/AIGame/EnumFild.h"

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;

unsigned char (*fn_p_fn_pGetFieldGetFunctionPtr(enum tdeFieldId_ eFieldId))(struct HIE_tdstSuperObject_*, struct tdstGetSetParam_*);
enum tdeFieldTypeId_ fn_eGetEngineFieldType(enum tdeFieldId_ eFieldId);
void (*fn_p_fn_pGetFieldTypeGetFunctionPtr(enum tdeFieldTypeId_ eFieldTypeId))(struct tdstGetSetParam_*);

void (*fn_p_fn_pGetFieldTypeSetFunctionPtr(enum tdeFieldTypeId_ eFieldTypeId))(struct tdstGetSetParam_*);
unsigned char (*fn_p_fn_pGetFieldSetFunctionPtr(enum tdeFieldId_ eFieldId))(struct HIE_tdstSuperObject_*, struct tdstGetSetParam_*);

struct tdstFieldTypeEntry_ {
    enum tdeVariableType_ eType;
    void (*fn_p_fn_vGetTypeFunction)(struct tdstGetSetParam_*);
    void (*fn_p_fn_vSetTypeFunction)(struct tdstGetSetParam_*);
};

struct tdstFieldEntry_ {
    enum tdeFieldTypeId_ eType;
    unsigned char (*p_fn_cGetFieldFunction)(struct HIE_tdstSuperObject_*, struct tdstGetSetParam_*);
    unsigned char (*p_fn_cSetFieldFunction)(struct HIE_tdstSuperObject_*, struct tdstGetSetParam_*);
};

#endif
