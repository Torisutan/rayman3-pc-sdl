#ifndef __GAM_SNAPSHOT_H__
#define __GAM_SNAPSHOT_H__

#include "acp_base.h"
int fn_bGetFreeSnapShotName(char *p_szLevelName, char *p_szSnapShotName);
int fn_lListSnapShots(void);
int fn_lGetPreviousSnapShot(char *p_szFileName, int bSame);
int fn_lGetNextSnapShot(char *p_szFileName, int bSame);
void fn_vSaveSnapShot(void);

#endif
