#include "SND/Specif/PC_Files.hpp"

#include <windows.h>
#include <stdio.h>
#include <string.h>

extern "C"
{
#include "GAM/Basic.h"
#include "GAM/specif/PC/PC_OneTrame.h"
}

COneTrameUser::COneTrameUser(void) : m_bEntered(!fn_bIsOneTrameThreadIdle() && fn_bIsTransitionRunning())
{
    if (m_bEntered)
        fn_vEnterOneTrameCriticalSection();
}

COneTrameUser::~COneTrameUser()
{
    if (m_bEntered)
        fn_vLeaveOneTrameCriticalSection();
}

extern "C"
{

bool SND_fn_bIsFileInDirectory(const char *czDir, const char *czName)
{
    COneTrameUser o_User;

    return SearchPath(czDir, czName, NULL, 0, NULL, NULL) > 0;
}

bool SND_fn_bGetCurrentDirectory(char *czDir, int iMaxChar)
{
    return GetCurrentDirectory(iMaxChar, czDir) != 0;
}

/* as it is named, else from the folder of the game, else from the CD */
FILE *SND_fn_pOpenFile(const char *czName, const char *czMode)
{
    COneTrameUser o_User;
    char          szLowerName[260];
    char          szNameOnCD[520];
    char         *szName = szLowerName;
    FILE         *p_File = fopen(czName, czMode);

    if (p_File)
        return p_File;
    strcpy(szLowerName, czName);
    _strlwr(szLowerName);
    if (GAM_g_szGameDirectory[0] && strstr(szLowerName, GAM_g_szGameDirectory) == szLowerName)
        szName += strlen(GAM_g_szGameDirectory) + 1;
    p_File = fopen(szName, czMode);
    if (!p_File && g_szCDRomPath[0])
    {
        sprintf(szNameOnCD, "%s\\%s", g_szCDRomPath, szName);
        p_File = fopen(szNameOnCD, czMode);
    }
    return p_File;
}

int SND_fn_iCloseFile(FILE *p_File)
{
    return fclose(p_File);
}

int SND_fn_iSetFilePos(FILE *p_File, const fpos_t *p_stPos)
{
    fpos_t stPos = *p_stPos; /* some C libraries want it writable */

    return fsetpos(p_File, &stPos);
}

int SND_fn_iSeekFile(FILE *p_File, long lOffset, int iFrom)
{
    fseek(p_File, lOffset, iFrom);
    return ftell(p_File);
}

int SND_fn_iGetFilePos(FILE *p_File)
{
    return ftell(p_File);
}

unsigned int SND_fn_uiReadFile(void *pv_Data, unsigned int uiSize, unsigned int uiCount, FILE *p_File)
{
    return fread(pv_Data, uiSize, uiCount, p_File);
}

int SND_fn_iIsEndOfFile(FILE *p_File)
{
    return feof(p_File);
}

}
