#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "AI.h"
#include "GAM.h"

void GAM_fn_vReadMapNames(void)
{
    HANDLE hFind;
    WIN32_FIND_DATA stFindData;
    char szPath[256];

    g_ucNbMapNames = 0;
    sprintf(szPath, "%s\\GAMEDATAbin\\*.*", g_szCDRomPath);
    hFind = FindFirstFile(szPath, &stFindData);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            if ((stFindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && stFindData.cFileName[0] != '.' && stricmp(stFindData.cFileName, "world")
                && g_ucNbMapNames < GAM_C_lMaxMapName && strlen(stFindData.cFileName) < GAM_C_lMaxLengthMapName)      /* FIX(BUGS.md#100) */
                strcpy(g_a_szMapName[g_ucNbMapNames++], stFindData.cFileName);
        } while (FindNextFile(hFind, &stFindData));
        FindClose(hFind);
    }
}
