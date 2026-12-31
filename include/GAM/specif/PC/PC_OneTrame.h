#ifndef __GAM_SPECIF_PC_ONETRAME_H__
#define __GAM_SPECIF_PC_ONETRAME_H__

void fn_vCreateOneTrameThread(void);
void fn_vResumeOneTrameThread(void);
void fn_vSuspendOneTrameThread(void);
unsigned char fn_bIsOneTrameThreadIdle(void);
void fn_vEnterOneTrameCriticalSection(void);
void fn_vLeaveOneTrameCriticalSection(void);

#endif
