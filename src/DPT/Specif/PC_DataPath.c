#include <windows.h>
#include <string.h>
#include "DPT.h"
#include "FIL.h"

/* the settings of the game */
char *DPT_fn_szGetUbiIniFile(void)
{
    static char szIniFile[MAX_PATH];

    GetWindowsDirectory(szIniFile, sizeof(szIniFile) - sizeof("/UbiSoft/Ubi.ini"));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    return szIniFile;
}

char* fn_szGetSaveGamePathOfUbiIni(void)
{
    static char szSaveDir[260];

    if (g_stDataPath.szSaveGame[0] == 0)
        strcpy(g_stDataPath.szSaveGame, "SaveGame");
    FIL_fn_ulGetProfileString("Rayman Arena", "SaveDir", g_stDataPath.szSaveGame, szSaveDir, sizeof(szSaveDir), DPT_fn_szGetUbiIniFile());
    return szSaveDir;
}

void fn_vComputeTempDataPath(void)
{
    GetTempPath(sizeof(g_stDataPath.szTemp), g_stDataPath.szTemp);

    if (g_stDataPath.szTemp[strlen(g_stDataPath.szTemp) - 1] == '\\' || g_stDataPath.szTemp[strlen(g_stDataPath.szTemp) - 1] == '/')
        g_stDataPath.szTemp[strlen(g_stDataPath.szTemp) - 1] = '\0';
}
