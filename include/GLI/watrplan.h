#ifndef __GLI_WATRPLAN_H__
#define __GLI_WATRPLAN_H__
#include "MTH/MTH_Real.h"

struct MTH3D_tdstVector_;

extern signed char g_cSinusEffectState;

void GLI_vRestoreSinusContext(void);
void GLI_vSaveSinusContext(void);
void GLI_vSetSinEffetBase(MTH_tdxReal xBase);
signed char GLI_fn_SinusEffect_vGetFlag(void);
void GLI_fn_SinusEffect_vSetAmplitude(struct MTH3D_tdstVector_* _p_stAmpVector);
void GLI_fn_SinusEffect_vSetFlag(signed char _cFlag);
void GLI_fn_SinusEffect_vSetState(signed char _cState);
void GLI_vSetSinusEffectOnRLIAmp(MTH_tdxReal xRed, MTH_tdxReal xGreen, MTH_tdxReal xBlue);
void GLI_vSetSinusEffectOnRLIBase(MTH_tdxReal xRed, MTH_tdxReal xGreen, MTH_tdxReal xBlue);
void GLI_vUpdateEffectData(unsigned long _ulDeltaT);
void GLI_vInitWaterplaneModule(void);
signed char GLI_fn_SinusEffect_cIsSecondViewportAffected(void);
signed char GLI_fn_SinusEffect_vGetState(void);

#define C_SinusEffect_cAffectSecondViewPort	1
/* states from 64 on that a script sets change a flag */
enum tdeSinusEffectSwitch_ {
    eSinusEffect_SecondViewPortOff = 64,
    eSinusEffect_SecondViewPortOn = 65,
    eSinusEffect_ZFactorOff = 66,
    eSinusEffect_ZFactorOn = 67
};

#define C_SinusEffect_cUseZFactor			2

struct GLD_tdstViewportAttributes_;
void __cdecl GLI_fn_SinusEffect_vSetFreq(long _lXFreq, long _lYFreq, long _lZFreq);
void GLI_vApplySinusToVertexAndNormal(struct MTH3D_tdstVector_ *p_stOut, struct MTH3D_tdstVector_ *p_stIn, struct MTH3D_tdstVector_ *p_stNormal);
void GLI_vApplySinusToVertexWithFactor(struct MTH3D_tdstVector_ *p_stOut, struct MTH3D_tdstVector_ *p_stIn, MTH_tdxReal xFactor);
void GLI_vComputeSinusNormal(struct MTH3D_tdstVector_ *p_stIn, struct MTH3D_tdstVector_ *p_stNormal);
void GLI_vSetWaterplane(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stNormal, MTH_tdxReal xDistance);
void GLI_vSetWaterplaneOff(void);
void GLI_vSetWaterplaneOn(void);
void GLI_vWaterplaneDisable2DSinus(void);

#endif
