#include <windows.h>
#include <string.h>
#include "DPT.h"

char* fn_szGetSaveGamePathOfUbiIni(void)
{
    static char szSaveDir[260];
    char szIniFile[260];

    if (g_stDataPath.szSaveGame[0] == 0)
        strcpy(g_stDataPath.szSaveGame, "SaveGame");
    GetWindowsDirectory(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    GetPrivateProfileString("Rayman Arena", "SaveDir", g_stDataPath.szSaveGame, szSaveDir, sizeof(szSaveDir), szIniFile);
    return szSaveDir;
}

void fn_vComputeTempDataPath(void)
{
    GetTempPath(sizeof(g_stDataPath.szTemp), g_stDataPath.szTemp);

    if (g_stDataPath.szTemp[strlen(g_stDataPath.szTemp) - 1] == '\\' || g_stDataPath.szTemp[strlen(g_stDataPath.szTemp) - 1] == '/')
        g_stDataPath.szTemp[strlen(g_stDataPath.szTemp) - 1] = '\0';
}
