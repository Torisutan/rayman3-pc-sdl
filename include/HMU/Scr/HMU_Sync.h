#ifndef __HMU_SCR_HMU_SYNC_H__
#define __HMU_SCR_HMU_SYNC_H__
#include "acp_base.h"

extern ACP_tdxBool HMU_g_bInitialized;

ACP_tdxBool HMU_fn_bIsInitialized(void);
void HMU_fn_vCreateCriticalSection(void);
void HMU_fn_vEnterCriticalSection(void);
void HMU_fn_vLeaveCriticalSection(void);

#endif
