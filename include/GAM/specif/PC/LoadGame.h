#ifndef __GAM_SPECIF_PC_LOADGAME_H__
#define __GAM_SPECIF_PC_LOADGAME_H__

#include "acp_base.h"
void GAM_fn_vReadUbiIniString(char *szSection, char *szKey, long lSize, char *szValue);
void GAM_fn_vReadUbiIniFileForGame(void);
int GAM_fn_iGetCDOfCurrentLevel(void);
char *GAM_fn_szGetCDVolumeName(void);
char *GAM_fn_szGetTexturesPath(void);
char *GAM_fn_szGetTexturesFile(void);
char *GAM_fn_szGetVignettesFile(void);

extern long GAM_g_bCompleteInstall;

#endif
