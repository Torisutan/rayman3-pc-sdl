#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "LST.h"
#include "SCT.h"
#include "LDR/Specif/u_memory.h"
#include "SND.h"

unsigned long fn_ulStateSizeOf();

void fn_vSetAnimInState(tdxHandleToState h_State, struct tdstAnim3d_* p_stAnim)
{
    h_State->p_stAnim = p_stAnim;
}

unsigned long fn_ulStateSizeOf()
{
	return (sizeof(struct tdstState_));
}

tdxHandleToState fn_hGetNextStateInState(tdxHandleToState h_State)
{
    return h_State->h_NextState;
}

void fn_vSetNextStateInState(tdxHandleToState h_State, tdxHandleToState h_NextState)
{
    h_State->h_NextState = h_NextState;
}

void fn_vSetRepeatAnimationInState(tdxHandleToState h_State, unsigned char ucRepeatAnimation)
{
    h_State->ucRepeatAnimation = ucRepeatAnimation;
}

signed char fn_scGetSpeedInState(tdxHandleToState h_State)
{
    return h_State->scSpeedAnim;
}

void fn_vSetSpeedInState(tdxHandleToState h_State, signed char scSpeedAnim)
{
    h_State->scSpeedAnim = scSpeedAnim;
}

void *fn_hGetStateMechanicsIdCard(tdxHandleToState h_State)
{
    return h_State->h_LinkedMechanicsIdCard;
}

unsigned char fn_ucGetStateCustomBits(tdxHandleToState h_State)
{
    return h_State->ucCustomBits;
}

tdxHandleToState fn_h_TmpStateAlloc(void)
{
    tdxHandleToState h_State;
    unsigned long ulSize;

    ulSize = fn_ulStateSizeOf();
    h_State = (struct tdstState_*)HMU_fn_p_vMalloc(ulSize, 1);
    if (h_State == NULL)
        return NULL;
    memset(h_State, 0, ulSize);
    LST2_M_StaticInitAnchor(&h_State->hForTransitionArray);
    LST2_M_StaticInitAnchor(&h_State->hForProhibitArray);
    h_State->ucTransitionStatusFlag = 0;
    h_State->scSpeedAnim = 1;
    return h_State;
}

tdxHandleToState fn_hGetStateToGoInTransition(tdxHandleToTransition h_Transition)
{
    return h_Transition->h_StateToGo;
}

tdxHandleToState fn_hGetTargetStateInTransition(tdxHandleToTransition h_Transition)
{
    return h_Transition->h_TargetState;
}

unsigned char fn_ucGetLinkingTypeInTransition(tdxHandleToTransition h_Transition)
{
    return h_Transition->ucLinkingType;
}

tdxHandleToTransition fn_hIfExistTransitionalWithTargetState(tdxHandleToState h_State, tdxHandleToState h_TargetState)
{
    int i;
    struct tdstTransition_* p_stTransition;

    LST2_M_StaticForEachElementOf(&h_State->hForTransitionArray, p_stTransition, i)
    {
        if (fn_hGetTargetStateInTransition(p_stTransition) == h_TargetState)
        {
            return p_stTransition;
        }
    }
    return NULL;
}

int fn_hIfExistProhibitedState(tdxHandleToState h_State, tdxHandleToState h_TargetState)
{
    struct tdstProhibit_* p_stProhibit;
    int i;
    int max;

    p_stProhibit = h_State->hForProhibitArray.hFirstElementSLk;
    max = h_State->hForProhibitArray.lNumberOfElementsSLk;
    for (i = 0; (p_stProhibit != NULL) && (i < max); p_stProhibit = p_stProhibit->hNextBrotherSLk, i++)
    {
        if (p_stProhibit->h_ProhibitedState == h_TargetState)
            return 1;
    }
    return 0;
}

void fn_h_TmpStateFree(tdxHandleToState h_State)
{
    HMU_fn_vFree((void **)&h_State, 1);
}

void fn_vFirstInitObjectTypeStructure(void)
{
    LST2_M_DynamicInitAnchor(&g_stObjectTypes.hFamilyType);
    LST2_M_DynamicInitAnchor(&g_stObjectTypes.hModelType);
    LST2_M_DynamicInitAnchor(&g_stObjectTypes.hPersonalType);
}
