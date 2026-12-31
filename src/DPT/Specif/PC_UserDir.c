#include <windows.h>
#include <SDL3/SDL_filesystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DPT/Specif/userdir.h"

ACP_tdxBool DPT_fn_bGetSystemFolders(char *szSettings, char *szSaves)
{
    const char *szDocuments = SDL_GetUserFolder(SDL_FOLDER_DOCUMENTS);      /* ends with a separator */

    if (szDocuments == NULL || snprintf(szSettings, DPT_C_lMaxUserFolder, "%sUbiSoft\\Rayman 3", szDocuments) >= DPT_C_lMaxUserFolder)
        return FALSE;
    strcpy(szSaves, szSettings);
    return TRUE;
}

ACP_tdxBool DPT_fn_bGetOldIniFile(char *szPath, long lSize)
{
    unsigned int uiLength = GetWindowsDirectoryA(szPath, lSize);

    if (uiLength == 0 || uiLength + sizeof("\\UbiSoft\\Ubi.ini") > (unsigned long)lSize)
        return FALSE;
    strcat(szPath, "\\UbiSoft\\Ubi.ini");
    return TRUE;
}

/* C:\Name is in %LOCALAPPDATA%\VirtualStore\Name */
ACP_tdxBool DPT_fn_bGetVirtualPath(const char *szPath, char *szVirtual, long lSize)
{
    const char *szLocal = getenv("LOCALAPPDATA");

    return szLocal != NULL && szPath[0] != 0 && szPath[1] == ':' && snprintf(szVirtual, lSize, "%s\\VirtualStore%s", szLocal, szPath + 2) < lSize;
}
