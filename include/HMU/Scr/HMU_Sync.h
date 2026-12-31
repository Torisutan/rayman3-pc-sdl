#ifndef __HMU_SCR_HMU_SYNC_H__
#define __HMU_SCR_HMU_SYNC_H__

extern unsigned char HMU_g_bInitialized;

unsigned char HMU_fn_bIsInitialized(void);
void HMU_fn_vCreateCriticalSection(void);
void HMU_fn_vEnterCriticalSection(void);
void HMU_fn_vLeaveCriticalSection(void);

#endif
