#ifndef __DPT_DPT_H__
#define __DPT_DPT_H__
#include "acp_base.h"

struct tdstDataPath_ {
    char szGameData[260];
    char szEngineDLL[260];
    char szSaveGame[260];
    char szWorld[260];
    char szLevels[260];
    char szSound[260];
    char szGraphicsClasses[260];
    char szGraphicsBanks[260];
    char szVignettes[260];
    char szOptions[260];
    char szTemp[260];
    char szMenus[260];
    char szMenusAnims[260];
    char szVideo[260];
};

extern struct tdstDataPath_ g_stDataPath;

char* fn_szGetGameDataPath(void);
void fn_vSetGameDataPath(char* _p_szPath);

char* fn_szGetLevelsDataPath(void);
char* fn_szGetSaveGamePathOfUbiIni(void);
char *DPT_fn_szGetUbiIniFile(void);
char* fn_szGetEngineDLLPath(void);
void fn_vSetEngineDLLPath(char* _p_szPath);
void fn_vSetLevelsDataPath(char* _p_szPath);
void fn_vSetOptionsDataPath(char* _p_szPath);
void fn_vSetSaveGameDataPath(char* _p_szPath);
void fn_vSetSoundDataPath(char* _p_szPath);
void fn_vSetVignettesDataPath(char* _p_szPath);
void fn_vSetWorldDataPath(char* _p_szPath);
void fn_vComputeTempDataPath(void);

ACP_tdxBool DPT_fn_bValidatePath(char *_p_szStartPath, char *_p_szFileName);
void fn_vSetVideosDataPath(char* _p_szPath);
char* fn_szGetVideosDataPath(void);
char* fn_szGetVignettesDataPath(void);

#endif
