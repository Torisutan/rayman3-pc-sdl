#ifndef __GAM_CLOCK_H__
#define __GAM_CLOCK_H__

#include "MTH/MTH_Real.h"
#include "TMR/Struct.h"

struct _stTimerCount;

extern int g_iFalseTime;
extern MTH_tdxReal GAM_g_a_xMat[5];
extern unsigned long GAM_g_ulMai;
extern unsigned long GAM_g_ulMatc;
extern int g_iFalseTimeFixedTime;
extern int g_iNoCropTime;
extern struct _stTimerCount g_stRealTimerCount;
extern struct _stTimerCount g_stRealTimerCountPaused;
extern MTH_tdxReal g_xVideoFrameDurationInSeconds;

void GLIPS2_vActualizeClock(void);
unsigned int fn_ulDetermineUsefulDT(void);
void fn_vActualizeEngineClock(void);
void fn_vFakeTimer(struct _stTimerCount* pstCurrentTimerCount);
void fn_vInitFrameLenght(void);
void fn_vLoadEngineClock(void);
void fn_vReinitEngineClock(void);
void fn_vSaveEngineClock(void);
void fn_vStartEngineClock(void);
void fn_vFirstInitEngineClock(void);

void fn_vStopEngineClock(void);

#endif
