#ifndef __GAM_STRUCTUR_STATE_H__
#define __GAM_STRUCTUR_STATE_H__
#include "HDL.h"

struct tdstAnim3d_;

struct LST2_tdstAnchorTotdxHandleToProhibitOpt {
    tdxHandleToProhibit hFirstElementSLk;
    tdxHandleToProhibit hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorTotdxHandleToTransitionOpt {
    tdxHandleToTransition hFirstElementSLk;
    tdxHandleToTransition hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct tdstProhibit_ {
    tdxHandleToProhibit hNextBrotherSLk;
    tdxHandleToState h_ProhibitedState;
};

struct tdstState_ {
    tdxHandleToState hNextBrotherSLk;
    struct tdstAnim3d_* p_stAnim;
    struct LST2_tdstAnchorTotdxHandleToTransitionOpt hForTransitionArray;
    struct LST2_tdstAnchorTotdxHandleToProhibitOpt hForProhibitArray;
    tdxHandleToState h_NextState;
    void *h_LinkedMechanicsIdCard;
    char *szLevelList;
    char *szAnimationSectionName;
    unsigned char ucRepeatAnimation;
    signed char scSpeedAnim;
    unsigned char ucTransitionStatusFlag;
    unsigned char ucCustomBits;
};

struct tdstTransition_ {
    tdxHandleToTransition hNextBrotherSLk;
    tdxHandleToState h_TargetState;
    tdxHandleToState h_StateToGo;
    unsigned char ucLinkingType;
};

tdxHandleToState fn_hGetNextStateInState(tdxHandleToState h_State);
void *fn_hGetStateMechanicsIdCard(tdxHandleToState h_State);
tdxHandleToState fn_hGetStateToGoInTransition(tdxHandleToTransition h_Transition);
int fn_hIfExistProhibitedState(tdxHandleToState h_State, tdxHandleToState h_TargetState);
tdxHandleToTransition fn_hIfExistTransitionalWithTargetState(tdxHandleToState h_State, tdxHandleToState h_TargetState);
signed char fn_scGetSpeedInState(tdxHandleToState h_State);
unsigned char fn_ucGetLinkingTypeInTransition(tdxHandleToTransition h_Transition);
unsigned char fn_ucGetStateCustomBits(tdxHandleToState h_State);
void fn_vSetAnimInState(tdxHandleToState h_State, struct tdstAnim3d_* p_stAnim);
void fn_vSetNextStateInState(tdxHandleToState h_State, tdxHandleToState h_NextState);
void fn_vSetRepeatAnimationInState(tdxHandleToState h_State, unsigned char ucRepeatAnimation);
void fn_vSetSpeedInState(tdxHandleToState h_State, signed char scSpeedAnim);
struct tdstAnim3d_* fn_p_stGetAnimInState(tdxHandleToState h_State);

#define C_ucProhibitedState   1

#endif
