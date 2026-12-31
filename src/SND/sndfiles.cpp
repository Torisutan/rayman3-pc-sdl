#include "SND/sndfiles.hpp"

#include <stdio.h>
#include <string.h>
#include <math.h>      /* before the one inside extern "C" */
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#else
#include <unistd.h>
#endif

extern "C"
{
#include "GAM/Basic.h"
}

extern "C"
{

/* a name with its whole path is looked for there */
bool SND_fn_bIsFileInDirectory(const char *czDir, const char *czName)
{
    char        cz_Path[520];
    struct stat st_Stat;

    if (czName[0] == '\\' || czName[0] == '/' || (czName[0] && czName[1] == ':'))
        return stat(czName, &st_Stat) == 0;
    sprintf(cz_Path, "%s\\%s", czDir, czName);
    return stat(cz_Path, &st_Stat) == 0;
}

bool SND_fn_bGetCurrentDirectory(char *czDir, int iMaxChar)
{
    return getcwd(czDir, iMaxChar) != NULL;
}

/* as it is named, else from the folder of the game */
FILE *SND_fn_pOpenFile(const char *czName, const char *czMode)
{
    char          szLowerName[260];
    char         *szName = szLowerName;
    FILE         *p_File = fopen(czName, czMode);

    if (p_File)
        return p_File;
    strcpy(szLowerName, czName);
    _strlwr(szLowerName);
    if (GAM_g_szGameDirectory[0] && strstr(szLowerName, GAM_g_szGameDirectory) == szLowerName)
        szName += strlen(GAM_g_szGameDirectory) + 1;
    return fopen(szName, czMode);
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
