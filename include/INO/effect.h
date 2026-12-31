#ifndef __INO_EFFECT_H__
#define __INO_EFFECT_H__

#include "MTH/MTH_Real.h"

#define INO_C_cNbMaxEffect            3
#define INO_C_cNbMaxPrecreatedEffect  20

typedef enum INO_tdeEffectState_
{
    INO_E_EffectFree,
    INO_E_EffectReady,          /* made in advance, not started */
    INO_E_EffectPlaying,
    INO_E_EffectSilent          /* another one took over; keeps its number until its time is up */
} INO_tdeEffectState;

/* a push of the pad: comes up to its value, stays, goes away. Values 0 to 1, times in seconds */
typedef struct INO_tdstEffect_
{
    INO_tdeEffectState eState;
    MTH_tdxReal xFadeInStartValue;
    MTH_tdxReal xFadeInTime;
    MTH_tdxReal xConstantValue;
    MTH_tdxReal xConstantTime;  /* below 0: until it is stopped */
    MTH_tdxReal xFadeOutStopValue;
    MTH_tdxReal xFadeOutTime;
    MTH_tdxReal xTime;          /* since it started */
} INO_tdstEffect;

typedef struct INO_tdstDeviceEffects_
{
    INO_tdstEffect a_stEffect[INO_C_cNbMaxEffect];
    INO_tdstEffect a_stPrecreated[INO_C_cNbMaxPrecreatedEffect];
    unsigned long  ulLastTime;
} INO_tdstDeviceEffects;

ACP_tdxBool INO_fn_bGetEffectValue(const INO_tdstEffect *p_stEffect, MTH_tdxReal *p_xValue);    /* FALSE: it is over */

#endif
