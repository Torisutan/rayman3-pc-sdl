#ifndef __AI_AIBASE_ARRAY_H__
#define __AI_AIBASE_ARRAY_H__

#include "AI/AIBase/GSParam.h"
#include "AI/AIGame/EnumVar.h"

struct tdstArray_ {
    enum tdeDsgVarTypeId_ eType;
    unsigned char ucMaxSize;
    union tduGetSetParamForNode_ d_ArrayElement[255];
};

#define M_ARRAY_ELEMENT(array,n)	((void *)((char *)(array)->d_ArrayElement + (n) * fn_iGetArrayElementSize(M_ARRAY_TYPE(array))))
#define M_ARRAY_SIZE(array)			((array)->ucMaxSize)
#define M_ARRAY_TYPE(array)			((array)->eType)

/* numbers and vectors are as large as in the files, handles as large as a pointer */
static __inline int fn_iGetArrayElementSize(enum tdeDsgVarTypeId_ eType)
{
    if (eType == eDsgVarType_Vector)
        return sizeof(struct MTH3D_tdstVector_);
    if (eType == eDsgVarType_Integer || eType == eDsgVarType_Float || eType == eDsgVarType_Text)
        return sizeof(int);
    return sizeof(void *);
}

#endif
