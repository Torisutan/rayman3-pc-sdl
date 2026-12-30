#ifndef __GAM_BLACKBOX_H__
#define __GAM_BLACKBOX_H__

void SAV2_fn_vFirstInit(void);
int fn_bBbStartMonitoring(long lChannel);
int fn_bBbStopMonitoring(long lChannel);
void fn_vBbFrameManagement(void);
short fn_wBbDeclareVariable2Monitor(void *_p_vAddress, long _lType, char *_szName, long _lOption);

#endif
