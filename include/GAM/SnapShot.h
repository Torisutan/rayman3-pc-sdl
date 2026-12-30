#ifndef __GAM_SNAPSHOT_H__
#define __GAM_SNAPSHOT_H__

#include "acp_base.h"
int fn_bGetFreeSnapShotName(char *p_szLevelName, char *p_szSnapShotName);
long fn_lListSnapShots(void);
long fn_lGetPreviousSnapShot(char *p_szFileName, int bSame);
long fn_lGetNextSnapShot(char *p_szFileName, int bSame);
void fn_vSaveSnapShot(void);

#endif
