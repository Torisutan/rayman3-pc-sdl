/* The vibration of the pads. DirectInput played such effects by itself; the pads of today only take a strength, so it is
   worked out here every time the input is read. */
#include <string.h>
#include "INO.h"
#include "INO/INO.h"
#include "INO/effect.h"
#include "IPT.h"

static INO_tdstDeviceEffects gs_a_stDeviceEffects[INO_C_wNbMaxDevice];
static ACP_tdxBool gs_bPaused = FALSE;

/* the scripts give 2 to 3 for 0 to 1 at times */
static MTH_tdxReal fn_xClampValue(MTH_tdxReal xValue)
{
    if (xValue >= 2.0f)
        xValue -= 2.0f;
    return xValue < 0.0f ? 0.0f : xValue > 1.0f ? 1.0f : xValue;
}

static INO_tdstDeviceEffects *fn_p_stGetEffects(struct stDevice *hDev)
{
    short wDevice;

    if (hDev == NULL || !hDev->m_p_stCaps->m_ucForceFeedBack)
        return NULL;
    wDevice = INO_fn_wGetDeviceNumber(hDev);
    return wDevice < 0 ? NULL : &gs_a_stDeviceEffects[wDevice];
}

static INO_tdstEffect *fn_p_stGetEffect(struct stDevice *hDev, signed char cEffectNumber)
{
    INO_tdstDeviceEffects *p_stEffects = fn_p_stGetEffects(hDev);

    if (p_stEffects == NULL || cEffectNumber < 0 || cEffectNumber >= INO_C_cNbMaxEffect)
        return NULL;
    return &p_stEffects->a_stEffect[cEffectNumber];
}

static INO_tdstEffect *fn_p_stGetPrecreatedEffect(struct stDevice *hDev, signed char cEffectNumber)
{
    INO_tdstDeviceEffects *p_stEffects = fn_p_stGetEffects(hDev);

    if (p_stEffects == NULL || cEffectNumber < 0 || cEffectNumber >= INO_C_cNbMaxPrecreatedEffect)
        return NULL;
    return &p_stEffects->a_stPrecreated[cEffectNumber];
}

static signed char fn_cGetFreeEffect(INO_tdstEffect *a_stEffect, signed char cNbEffects)
{
    signed char i;

    for (i = 0; i < cNbEffects; i++)
        if (a_stEffect[i].eState == INO_E_EffectFree)
            return i;
    return -1;
}

static void fn_vSetEffect(INO_tdstEffect *p_stEffect, MTH_tdxReal xFadeInStartValue, MTH_tdxReal xFadeInTime,
    MTH_tdxReal xConstantValue, MTH_tdxReal xConstantTime, MTH_tdxReal xFadeOutStopValue, MTH_tdxReal xFadeOutTime)
{
    p_stEffect->eState = INO_E_EffectReady;
    p_stEffect->xFadeInStartValue = fn_xClampValue(xFadeInStartValue);
    p_stEffect->xFadeInTime = xFadeInTime > 0.0f ? xFadeInTime : 0.0f;
    p_stEffect->xConstantValue = fn_xClampValue(xConstantValue);
    p_stEffect->xConstantTime = xConstantTime;
    p_stEffect->xFadeOutStopValue = fn_xClampValue(xFadeOutStopValue);
    p_stEffect->xFadeOutTime = xFadeOutTime > 0.0f ? xFadeOutTime : 0.0f;
    p_stEffect->xTime = 0.0f;
}

/* one plays at a time */
static void fn_vStartEffect(INO_tdstDeviceEffects *p_stEffects, INO_tdstEffect *p_stEffect)
{
    int i;

    for (i = 0; i < INO_C_cNbMaxEffect; i++)
        if (p_stEffects->a_stEffect[i].eState == INO_E_EffectPlaying)
            p_stEffects->a_stEffect[i].eState = INO_E_EffectSilent;
    for (i = 0; i < INO_C_cNbMaxPrecreatedEffect; i++)
        if (p_stEffects->a_stPrecreated[i].eState == INO_E_EffectPlaying)
            p_stEffects->a_stPrecreated[i].eState = INO_E_EffectReady;
    p_stEffect->eState = INO_E_EffectPlaying;
    p_stEffect->xTime = 0.0f;
}

ACP_tdxBool INO_fn_bGetEffectValue(const INO_tdstEffect *p_stEffect, MTH_tdxReal *p_xValue)
{
    MTH_tdxReal xTime = p_stEffect->xTime;

    *p_xValue = p_stEffect->xConstantValue;
    if (xTime < p_stEffect->xFadeInTime)
    {
        *p_xValue = p_stEffect->xFadeInStartValue + (p_stEffect->xConstantValue - p_stEffect->xFadeInStartValue) * xTime / p_stEffect->xFadeInTime;
        return TRUE;
    }
    xTime -= p_stEffect->xFadeInTime;
    if (p_stEffect->xConstantTime < 0.0f || xTime < p_stEffect->xConstantTime)
        return TRUE;
    xTime -= p_stEffect->xConstantTime;
    if (xTime < p_stEffect->xFadeOutTime)
    {
        *p_xValue = p_stEffect->xConstantValue + (p_stEffect->xFadeOutStopValue - p_stEffect->xConstantValue) * xTime / p_stEffect->xFadeOutTime;
        return TRUE;
    }
    *p_xValue = 0.0f;
    return FALSE;
}

signed char INO_fn_cPreCreateConstantFFBEffect(struct stDevice* hDev, MTH_tdxReal xFadeInStartValue, MTH_tdxReal xFadeInTime,
    MTH_tdxReal xConstantValue, MTH_tdxReal xConstantTime, MTH_tdxReal xFadeOutStopValue, MTH_tdxReal xFadeOutTime)
{
    INO_tdstDeviceEffects *p_stEffects = fn_p_stGetEffects(hDev);
    signed char cEffectNumber = p_stEffects ? fn_cGetFreeEffect(p_stEffects->a_stPrecreated, INO_C_cNbMaxPrecreatedEffect) : -1;

    if (cEffectNumber != -1)
        fn_vSetEffect(&p_stEffects->a_stPrecreated[cEffectNumber], xFadeInStartValue, xFadeInTime, xConstantValue, xConstantTime, xFadeOutStopValue, xFadeOutTime);
    return cEffectNumber;
}

void INO_fn_vDeletePreCreatedConstantFFBEffect(struct stDevice* hDev, signed char cEffectNumber)
{
    INO_tdstEffect *p_stEffect = fn_p_stGetPrecreatedEffect(hDev, cEffectNumber);

    if (p_stEffect)
        p_stEffect->eState = INO_E_EffectFree;
}

void INO_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(struct stDevice* hDev)
{
    INO_tdstDeviceEffects *p_stEffects = fn_p_stGetEffects(hDev);

    if (p_stEffects)
        memset(p_stEffects->a_stPrecreated, 0, sizeof(p_stEffects->a_stPrecreated));
}

void INO_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices(void)
{
    int i;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        memset(gs_a_stDeviceEffects[i].a_stPrecreated, 0, sizeof(gs_a_stDeviceEffects[i].a_stPrecreated));
}

void INO_fn_vStartPreCreatedFFBEffect(unsigned long ulCurrentTime, struct stDevice* hDev, signed char cEffectNumber)
{
    INO_tdstEffect *p_stEffect = fn_p_stGetPrecreatedEffect(hDev, cEffectNumber);

    if (p_stEffect && p_stEffect->eState != INO_E_EffectFree)
        fn_vStartEffect(fn_p_stGetEffects(hDev), p_stEffect);
}

void INO_fn_vStopPreCreatedFFBEffect(unsigned long ulCurrentTime, struct stDevice* hDev, signed char cEffectNumber)
{
    INO_tdstEffect *p_stEffect = fn_p_stGetPrecreatedEffect(hDev, cEffectNumber);

    if (p_stEffect && p_stEffect->eState == INO_E_EffectPlaying)
        p_stEffect->eState = INO_E_EffectReady;
}

signed char INO_fn_cCreateAndLaunchConstantFFBEffect(unsigned long ulCurrentTime, struct stDevice* hDev,
    MTH_tdxReal xFadeInStartValue, MTH_tdxReal xFadeInTime, MTH_tdxReal xConstantValue, MTH_tdxReal xConstantTime,
    MTH_tdxReal xFadeOutStopValue, MTH_tdxReal xFadeOutTime)
{
    INO_tdstDeviceEffects *p_stEffects = fn_p_stGetEffects(hDev);
    signed char cEffectNumber = p_stEffects ? fn_cGetFreeEffect(p_stEffects->a_stEffect, INO_C_cNbMaxEffect) : -1;

    if (cEffectNumber != -1)
    {
        fn_vSetEffect(&p_stEffects->a_stEffect[cEffectNumber], xFadeInStartValue, xFadeInTime, xConstantValue, xConstantTime, xFadeOutStopValue, xFadeOutTime);
        fn_vStartEffect(p_stEffects, &p_stEffects->a_stEffect[cEffectNumber]);
    }
    return cEffectNumber;
}

void INO_fn_vStopFFBEffect(unsigned long ulCurrentTime, struct stDevice* hDev, signed char cEffectNumber)
{
    INO_tdstEffect *p_stEffect = fn_p_stGetEffect(hDev, cEffectNumber);

    if (p_stEffect)
        p_stEffect->eState = INO_E_EffectFree;
}

void INO_fn_vStopAllFFBEffectForDevice(unsigned long ulCurrentTime, struct stDevice* hDev)
{
    signed char i;

    for (i = 0; i < INO_C_cNbMaxEffect; i++)
        INO_fn_vStopFFBEffect(ulCurrentTime, hDev, i);
}

void INO_fn_vStopAllFFBEffectForAllDevice(unsigned long ulCurrentTime)
{
    int i;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        memset(gs_a_stDeviceEffects[i].a_stEffect, 0, sizeof(gs_a_stDeviceEffects[i].a_stEffect));
}

signed char INO_fn_cStopFFBEffectWithFade(unsigned long ulCurrentTime, struct stDevice* hDev, signed char cEffectNumber,
    MTH_tdxReal xFadeOutStopValue, MTH_tdxReal xFadeOutTime)
{
    INO_tdstEffect *p_stEffect = fn_p_stGetEffect(hDev, cEffectNumber);
    signed char     cNewEffectNumber;

    if (p_stEffect == NULL)
        return -1;
    cNewEffectNumber = INO_fn_cCreateAndLaunchConstantFFBEffect(ulCurrentTime, hDev, p_stEffect->xConstantValue, 0.0f,
                                                                p_stEffect->xConstantValue, 0.0f, xFadeOutStopValue, xFadeOutTime);
    INO_fn_vStopFFBEffect(ulCurrentTime, hDev, cEffectNumber);
    return cNewEffectNumber;
}

void INO_fn_vPauseAllFFBEffectForAllDevice(unsigned long ulCurrentTime)
{
    gs_bPaused = TRUE;
}

void INO_fn_vResumeAllFFBEffectForAllDevice(void)
{
    gs_bPaused = FALSE;
}

void INO_fn_vForceFeedBackRunTime(unsigned long ulCurrentTime, struct stDevice* hDev)
{
    INO_tdstDeviceEffects *p_stEffects = fn_p_stGetEffects(hDev);
    INO_tdstEffect        *p_stEffect;
    MTH_tdxReal            xElapsed, xValue, xStrength = 0.0f;
    unsigned long          ulTime;
    int                    i;

    if (p_stEffects == NULL)
        return;
    ulTime = INO_fn_ulGetTime();
    xElapsed = gs_bPaused ? 0.0f : (ulTime - p_stEffects->ulLastTime) * 0.001f;
    p_stEffects->ulLastTime = ulTime;
    for (i = 0; i < INO_C_cNbMaxEffect + INO_C_cNbMaxPrecreatedEffect; i++)
    {
        p_stEffect = i < INO_C_cNbMaxEffect ? &p_stEffects->a_stEffect[i] : &p_stEffects->a_stPrecreated[i - INO_C_cNbMaxEffect];
        if (p_stEffect->eState != INO_E_EffectPlaying && p_stEffect->eState != INO_E_EffectSilent)
            continue;
        p_stEffect->xTime += xElapsed;
        if (!INO_fn_bGetEffectValue(p_stEffect, &xValue))
            p_stEffect->eState = i < INO_C_cNbMaxEffect ? INO_E_EffectFree : INO_E_EffectReady;
        else if (p_stEffect->eState == INO_E_EffectPlaying)
            xStrength = xValue;
    }
    INO_fn_vRumble(hDev, gs_bPaused ? 0.0f : xStrength);
}
