#ifndef __INO_INO_H__
#define __INO_INO_H__

#include "acp_base.h"
struct stDevice;
short __cdecl INO_PC_wInitMouseState(struct stDevice *pDevice, short hDev);

void INO_fn_vPauseAllFFBEffectForAllDevice(unsigned long ulCurrentTime);
void INO_fn_vResumeAllFFBEffectForAllDevice(void);

extern int IPT_PC_g_bMouseEnabled;

#endif
