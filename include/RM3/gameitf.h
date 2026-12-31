#ifndef __RM3_GAMEITF_H__
#define __RM3_GAMEITF_H__

#include "SND/Specif/PC_SndInit.h"

extern short g_h_AllCm_MainDisplayDevice;

short fn_hGetGLDDevice(unsigned long _ulValue);
void fn_v_EngMain_EmptyFunction__Fv(void);

int GAM_fn_bIsApplicationRunning(void);
void GAM_fn_vTreatMessages(void);
void GAM_fn_vClipCursor(void);
void GAM_fn_vUnclipCursor(void);
int GAM_fn_iPauseApplication(int _iReason);
int GAM_fn_iRestoreApplication(int _iReason);
void *fn_hGetDrawSemaphore(void);

void GAM_fn_vActivateClipCursor(void);
char *GAM_PC_fn_szGetCmdLine(void);

void fn_vInitSoundStruct(struct SND_tdstInitStruct *p_stInitStruct);
void * GAM_fn_hGetMainThread(void);
void GAM_fn_vGoToProgramDirectory(void);

#endif
