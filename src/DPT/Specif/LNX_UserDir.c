#include <stdio.h>
#include <stdlib.h>
#include "DPT/Specif/userdir.h"

#define C_szUserSubFolder "/UbiSoft/Rayman 3"

/* a folder of the XDG base directories: the variable when it holds an absolute path, else szDefault in the home folder */
static ACP_tdxBool fn_bGetXdgFolder(const char *szVariable, const char *szDefault, char *szFolder)
{
    const char *szValue = getenv(szVariable);

    if (szValue != NULL && szValue[0] == '/')
        return snprintf(szFolder, DPT_C_lMaxUserFolder, "%s%s", szValue, C_szUserSubFolder) < DPT_C_lMaxUserFolder;
    szValue = getenv("HOME");
    return szValue != NULL && szValue[0] == '/' && snprintf(szFolder, DPT_C_lMaxUserFolder, "%s/%s%s", szValue, szDefault, C_szUserSubFolder) < DPT_C_lMaxUserFolder;
}

ACP_tdxBool DPT_fn_bGetSystemFolders(char *szSettings, char *szSaves)
{
    return fn_bGetXdgFolder("XDG_CONFIG_HOME", ".config", szSettings) && fn_bGetXdgFolder("XDG_DATA_HOME", ".local/share", szSaves);
}

/* the original game never ran here */
ACP_tdxBool DPT_fn_bGetOldIniFile(char *szPath, long lSize)
{
    return FALSE;
}

ACP_tdxBool DPT_fn_bGetVirtualPath(const char *szPath, char *szVirtual, long lSize)
{
    return FALSE;
}
