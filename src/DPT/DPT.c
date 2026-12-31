#include <string.h>
#include "DPT.h"

void fn_vSetEngineDLLPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szEngineDLL, _p_szPath);
}

char* fn_szGetEngineDLLPath(void)
{
    return g_stDataPath.szEngineDLL;
}

void fn_vSetGameDataPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szGameData, _p_szPath);
    strupr(g_stDataPath.szGameData);
}

char* fn_szGetGameDataPath(void)
{
    return g_stDataPath.szGameData;
}

void fn_vSetSaveGameDataPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szSaveGame, _p_szPath);
}

void fn_vSetVideosDataPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szVideo, _p_szPath);
}

char* fn_szGetVideosDataPath(void)
{
    return g_stDataPath.szVideo;
}

void fn_vSetWorldDataPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szWorld, _p_szPath);
}

void fn_vSetLevelsDataPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szLevels, _p_szPath);
}

char* fn_szGetLevelsDataPath(void)
{
    return g_stDataPath.szLevels;
}

void fn_vSetSoundDataPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szSound, _p_szPath);
}

void fn_vSetVignettesDataPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szVignettes, _p_szPath);
}

char* fn_szGetVignettesDataPath(void)
{
    return g_stDataPath.szVignettes;
}

void fn_vSetOptionsDataPath(char* _p_szPath)
{
    strcpy(g_stDataPath.szOptions, _p_szPath);
}
