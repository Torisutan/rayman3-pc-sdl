#ifndef __GAM_TRANSITION_H__
#define __GAM_TRANSITION_H__
#include "acp_base.h"

struct HIE_tdstSuperObject_;
struct tdstEngineObject_;

enum GAM_eLoadingMode {
    GAM_eFixLoading = 0,
    GAM_eLevelLoading = 1,
    GAM_eTransitionLoading = 2,
};

extern ACP_tdxBool g_bLevelHasTransitionMemory;
extern int g_lTransitionBloc;

ACP_tdxBool fn_bLevelHasTransitionMemory(void);
ACP_tdxBool fn_bScriptTransitionDeallocationCondition(void);
int fn_lGetTransitionBloc(void);
void fn_vPushAllocModeAccordingToEngineObject(struct tdstEngineObject_* p_stObject);
void fn_vPushAllocModeAccordingToObject(void* _p_stSuperObject);
void fn_vSetLevelHasTransitionMemory(ACP_tdxBool bValue);
void fn_vSetTransitionBloc(int lBloc);

#endif
