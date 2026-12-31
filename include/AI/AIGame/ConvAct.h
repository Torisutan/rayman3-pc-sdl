#ifndef __AI_AIGAME_CONVACT_H__
#define __AI_AIGAME_CONVACT_H__

#include "AI/AIGame/EnumAct.h"

struct HIE_tdstSuperObject_;
struct tdstNodeInterpret_;

typedef unsigned char (*tdfn_MetaActionFunction_)(struct HIE_tdstSuperObject_*);
typedef struct tdstNodeInterpret_* (*tdfn_MetaActionInitFunction_)(struct HIE_tdstSuperObject_*, struct tdstNodeInterpret_*);

tdfn_MetaActionFunction_ fn_p_fn_pGetMetaActionFunctionPtr(enum tdeMetaActionId_ eMetaActionId);
tdfn_MetaActionInitFunction_ fn_p_fn_pGetMetaActionInitFunctionPtr(enum tdeMetaActionId_ eMetaActionId);
char* szGetMetaActionTypeInParamFromId(enum tdeMetaActionId_ eMetaActionId);

struct tdstMetaActionEntry_ {
    struct tdstNodeInterpret_* (*p_fn_p_stMetaActionInitFunction)(struct HIE_tdstSuperObject_*, struct tdstNodeInterpret_*);
    unsigned char (*p_fn_ucMetaActionFunction)(struct HIE_tdstSuperObject_*);
    char szMetaActionTypeParam[9];
};

#endif
