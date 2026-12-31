#include "SND/sndfiles.hpp"

#include <stdio.h>
#include <string.h>
#include <math.h>      /* before the one inside extern "C" */

extern "C"
{
#include "GAM/Basic.h"
}
#include "FIL/Specif/path.h"

extern "C"
{

bool SND_fn_bIsWholePath(const char *czName)
{
    return czName[0] == '\\' || czName[0] == '/' || (czName[0] && czName[1] == ':');
}

/* a name with its whole path is looked for there */
bool SND_fn_bIsFileInDirectory(const char *czDir, const char *czName)
{
    char        cz_Path[520];

    if (SND_fn_bIsWholePath(czName))
        return FIL_fn_bDoesPathExist(czName) != 0;
    sprintf(cz_Path, "%s\\%s", czDir, czName);
    return FIL_fn_bDoesPathExist(cz_Path) != 0;
}

bool SND_fn_bGetCurrentDirectory(char *czDir, int iMaxChar)
{
    return FIL_fn_bGetCurrentFolder(czDir, iMaxChar) != 0;
}

/* as it is named, else from the folder of the game */
FILE *SND_fn_pOpenFile(const char *czName, const char *czMode)
{
    char          szLowerName[260];
    char         *szName = szLowerName;
    FILE         *p_File = FIL_fn_p_stOpen(czName, czMode);

    if (p_File)
        return p_File;
    strcpy(szLowerName, czName);
    _strlwr(szLowerName);
    if (GAM_g_szGameDirectory[0] && strstr(szLowerName, GAM_g_szGameDirectory) == szLowerName)
        szName += strlen(GAM_g_szGameDirectory) + 1;
    return FIL_fn_p_stOpen(szName, czMode);
}

int SND_fn_iCloseFile(FILE *p_File)
{
    return fclose(p_File);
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
