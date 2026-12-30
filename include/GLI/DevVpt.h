#ifndef __GLI_DEVVPT_H__
#define __GLI_DEVVPT_H__

#include "acp_base.h"
struct GLD_stDevice;
struct GLD_tdstViewportAttributes_;
void __cdecl GLD_PC_fn_vRestartFrameTimer(void);
struct GLD_stDevice * __cdecl GLD_pGetDevice(short hDev);
void FUN_0046f6d0(struct GLD_tdstViewportAttributes_ *pstViewAttrib);

struct GLD_tdstDeviceAttributes_;
int GLD_bFlipDeviceWithSynchro(short hDev, enum Synchro eSynchro);
int GLD_bIsDeviceHandleValid(short hDev);
int GLD_bClearDevice(short hDev);
int GLD_bCreateDevice(struct GLD_tdstDeviceAttributes_ *pstDevAttrib, short *p_hDev);

#endif
