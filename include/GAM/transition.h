#ifndef __GAM_TRANSITION_H__
#define __GAM_TRANSITION_H__

struct HIE_tdstSuperObject_;
struct tdstEngineObject_;

enum GAM_eLoadingMode {
    GAM_eFixLoading = 0,
    GAM_eLevelLoading = 1,
    GAM_eTransitionLoading = 2,
};

extern unsigned char g_bLevelHasTransitionMemory;
extern int g_lTransitionBloc;

unsigned char fn_bLevelHasTransitionMemory(void);
unsigned char fn_bScriptTransitionDeallocationCondition(void);
int fn_lGetTransitionBloc(void);
void fn_vPushAllocModeAccordingToEngineObject(struct tdstEngineObject_* p_stObject);
void fn_vPushAllocModeAccordingToObject(void* _p_stSuperObject);
void fn_vSetLevelHasTransitionMemory(unsigned char bValue);
void fn_vSetTransitionBloc(int lBloc);

#endif
