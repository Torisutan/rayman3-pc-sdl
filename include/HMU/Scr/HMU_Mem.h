#ifndef __HMU_SCR_HMU_MEM_H__
#define __HMU_SCR_HMU_MEM_H__
#include "acp_base.h"

extern void* HMU_g_p_vSndDirectSoundAlloc[1000];
extern unsigned int HMU_g_ulLastSndDirectAlloc;

void* HMU_fn_pvSndMalloc(unsigned int u32Size);
void* HMU_fn_pvSndRealloc(void* p_vPointer, unsigned int u32Size);
void HMU_fn_vFree(void** p_vPointer, ACP_tdxBool bTempMalloc);
void HMU_fn_vSndFree(void** p_vPointer);

#endif
