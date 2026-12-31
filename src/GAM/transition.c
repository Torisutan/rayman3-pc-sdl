#include "AI.h"
#include "GAM.h"
#include "SPO.h"

int g_lTransitionBloc = 2;
ACP_tdxBool g_bLoadNewLevel = 0;
ACP_tdxBool g_bLevelHasTransitionMemory = 0;

ACP_tdxBool fn_bLevelHasTransitionMemory(void)
{
    return g_bLevelHasTransitionMemory;
}

void fn_vSetLevelHasTransitionMemory(ACP_tdxBool bValue)
{
    g_bLevelHasTransitionMemory = bValue;
}

ACP_tdxBool fn_bScriptTransitionDeallocationCondition(void)
{
    return 1;
}

int fn_lGetTransitionBloc(void)
{
    return g_lTransitionBloc;
}

void fn_vSetTransitionBloc(int lBloc)
{
    g_lTransitionBloc = lBloc;
}

void fn_vPushAllocModeAccordingToEngineObject(struct tdstEngineObject_* p_stObject)
{
    enum GAM_eLoadingMode eCurrentMode;
    eCurrentMode = GAM_fn_uwGetEngineLoading();
    if (fn_bIsInFix(p_stObject))
        GAM_fn_vPushAllocMode(GAM_eFixLoading);
    else
        GAM_fn_vPushAllocMode(eCurrentMode);
}

void fn_vPushAllocModeAccordingToObject(void* _p_stSuperObject)
{
    if (_p_stSuperObject == NULL)
        GAM_fn_vPushAllocMode(GAM_eFixLoading);
    else
        fn_vPushAllocModeAccordingToEngineObject(M_GetEngineObject((struct HIE_tdstSuperObject_*)_p_stSuperObject));
}
