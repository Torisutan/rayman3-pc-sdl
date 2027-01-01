#ifndef __GAM_BLACKBOX_H__
#define __GAM_BLACKBOX_H__

void SAV2_fn_vFirstInit(void);
int fn_bBbStartMonitoring(int lChannel);
int fn_bBbStopMonitoring(int lChannel);
short fn_wBbDeclareVariable2Monitor(void *_p_vAddress, int _lType, char *_szName, int _lOption);

#endif
