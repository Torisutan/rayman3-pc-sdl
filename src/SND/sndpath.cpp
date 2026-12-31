#include "SND/sndpath.hpp"

#include <string.h>

using namespace usnd;

/* the path czRelative has seen from the folder of the file czFrom, without "." and ".." (tests/pathtest.cpp) */
int usnd::usnd_uiComputeAbsolutePath(const char *czFrom, const char *czRelative, char *czResult, unsigned int uiSize)
{
    char         cz_Path[520];
    const char  *pc_LastSlash = strrchr(czFrom, '\\');
    size_t       uiFrom = pc_LastSlash ? pc_LastSlash + 1 - czFrom : 0;
    size_t       uiRoot = uiFrom >= 3 && czFrom[1] == ':' ? 3 : 0;
    size_t       uiResult = uiRoot;
    char        *pc_Part;
    char        *pc_Next;

    if (czRelative[0] == '\\')
        czRelative++;
    if (uiFrom + strlen(czRelative) >= sizeof(cz_Path) || uiFrom + strlen(czRelative) >= uiSize)
        return 0;
    if (czRelative[0] && czRelative[1] == ':')
    {
        uiFrom = 0;
        uiRoot = uiResult = 3;
    }
    memcpy(cz_Path, czFrom, uiFrom);
    strcpy(cz_Path + uiFrom, czRelative);
    memcpy(czResult, cz_Path, uiRoot);
    for (pc_Part = cz_Path + uiRoot; pc_Part; pc_Part = pc_Next)
    {
        size_t uiPart;

        pc_Next = strchr(pc_Part, '\\');
        uiPart = pc_Next ? pc_Next++ - pc_Part : strlen(pc_Part);
        if (uiPart == 1 && pc_Part[0] == '.')
            continue;
        if (uiPart == 2 && pc_Part[0] == '.' && pc_Part[1] == '.')
        {
            if (uiResult > uiRoot)
                uiResult--;
            while (uiResult > uiRoot && czResult[uiResult - 1] != '\\')
                uiResult--;
            continue;
        }
        memcpy(czResult + uiResult, pc_Part, uiPart);
        uiResult += uiPart;
        if (pc_Next)
            czResult[uiResult++] = '\\';
    }
    czResult[uiResult] = 0;
    return 1;
}
