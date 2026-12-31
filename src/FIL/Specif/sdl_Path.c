#include <SDL3/SDL.h>
#ifdef _WIN32
#include <direct.h>
#else
#include <unistd.h>
#endif
#include "FIL.h"
#include "HMU.h"
#include "LST.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/path.h"

/* ---- names ---- */

#ifndef _WIN32
static SDL_EnumerationResult SDLCALL fn_eCompareName(void *p_vWanted, const char *szFolder, const char *szName)
{
    struct FIL_tdstWantedName_ *p_stWanted = (struct FIL_tdstWantedName_ *)p_vWanted;

    if (strlen(szName) != p_stWanted->ulLength || SDL_strncasecmp(szName, p_stWanted->szName, p_stWanted->ulLength))
        return SDL_ENUM_CONTINUE;
    memcpy(p_stWanted->szName, szName, p_stWanted->ulLength);
    return SDL_ENUM_SUCCESS;
}
#endif

char *FIL_fn_szGetSystemPath(const char *szPath, char *szSystem)
{
#ifndef _WIN32
    struct FIL_tdstWantedName_ stWanted;
    char *pcEnd, cEnd, cBegin;
#endif

    SDL_strlcpy(szSystem, szPath, FIL_C_lMaxSystemPath);
#ifndef _WIN32
    for (pcEnd = szSystem; *pcEnd != 0; pcEnd++)
        if (*pcEnd == '\\')
            *pcEnd = '/';
    if (SDL_GetPathInfo(szSystem, NULL))
        return szSystem;
    /* part by part; what is not there keeps the letters it was asked for with */
    for (stWanted.szName = szSystem; *stWanted.szName != 0; stWanted.szName = pcEnd)
    {
        stWanted.szName += strspn(stWanted.szName, "/");
        stWanted.ulLength = strcspn(stWanted.szName, "/");
        pcEnd = stWanted.szName + stWanted.ulLength;
        cEnd = *pcEnd;
        *pcEnd = 0;
        if (stWanted.ulLength != 0 && !SDL_GetPathInfo(szSystem, NULL))
        {
            char szFolder[FIL_C_lMaxSystemPath];

            cBegin = *stWanted.szName;
            *stWanted.szName = 0;
            SDL_strlcpy(szFolder, szSystem[0] != 0 ? szSystem : ".", sizeof(szFolder));
            *stWanted.szName = cBegin;
            SDL_EnumerateDirectory(szFolder, fn_eCompareName, &stWanted);
        }
        *pcEnd = cEnd;
    }
#endif
    return szSystem;
}

/* ---- files ---- */

FILE *FIL_fn_p_stOpen(const char *szPath, const char *szMode)
{
    char szSystem[FIL_C_lMaxSystemPath];

    return fopen(FIL_fn_szGetSystemPath(szPath, szSystem), szMode);
}

ACP_tdxBool FIL_fn_bDoesPathExist(const char *szPath)
{
    char szSystem[FIL_C_lMaxSystemPath];

    return SDL_GetPathInfo(FIL_fn_szGetSystemPath(szPath, szSystem), NULL);
}

ACP_tdxBool FIL_fn_bRemoveFile(const char *szPath)
{
    char szSystem[FIL_C_lMaxSystemPath];

    return remove(FIL_fn_szGetSystemPath(szPath, szSystem)) == 0;
}

/* ---- folders ---- */

ACP_tdxBool FIL_fn_bMakeFolder(const char *szFolder)
{
    char szSystem[FIL_C_lMaxSystemPath];

    return SDL_CreateDirectory(FIL_fn_szGetSystemPath(szFolder, szSystem));
}

ACP_tdxBool FIL_fn_bSetCurrentFolder(const char *szFolder)
{
    char szSystem[FIL_C_lMaxSystemPath];

    return chdir(FIL_fn_szGetSystemPath(szFolder, szSystem)) == 0;
}

ACP_tdxBool FIL_fn_bGetCurrentFolder(char *szFolder, long lSize)
{
    return getcwd(szFolder, lSize) != NULL;
}

static SDL_EnumerationResult SDLCALL fn_eAddName(void *p_vSearch, const char *szFolder, const char *szName)
{
    struct FIL_tdstSearch_ *p_stSearch = (struct FIL_tdstSearch_ *)p_vSearch;
    size_t ulName = strlen(szName), ulEnd = strlen(p_stSearch->szEnd);
    char szPath[FIL_C_lMaxSystemPath];
    SDL_PathInfo stInfo;
    char **d_szNames;

    if (ulName < ulEnd || SDL_strcasecmp(szName + ulName - ulEnd, p_stSearch->szEnd))
        return SDL_ENUM_CONTINUE;
    SDL_snprintf(szPath, sizeof(szPath), "%s%s", szFolder, szName);
    if (!SDL_GetPathInfo(szPath, &stInfo) || !(p_stSearch->ulAttrib & (stInfo.type == SDL_PATHTYPE_DIRECTORY ? FIL_C_ulAttribDirectory : FIL_C_ulAttribArchive)))        /* FIX(BUGS.md#117) */
        return SDL_ENUM_CONTINUE;
    d_szNames = (char **)SDL_realloc(p_stSearch->d_szNames, (p_stSearch->iNbNames + 1) * sizeof(char *));
    if (d_szNames == NULL)
        return SDL_ENUM_FAILURE;
    p_stSearch->d_szNames = d_szNames;
    if ((d_szNames[p_stSearch->iNbNames] = SDL_strdup(szName)) == NULL)
        return SDL_ENUM_FAILURE;
    p_stSearch->iNbNames++;
    return SDL_ENUM_CONTINUE;
}

/* as Windows sorts them: by the capital letters */
static int SDLCALL fn_iCompareNames(const void *p_vFirst, const void *p_vSecond)
{
    const unsigned char *szFirst = *(const unsigned char *const *)p_vFirst, *szSecond = *(const unsigned char *const *)p_vSecond;

    while (*szFirst != 0 && SDL_toupper(*szFirst) == SDL_toupper(*szSecond))
    {
        szFirst++;
        szSecond++;
    }
    return SDL_toupper(*szFirst) - SDL_toupper(*szSecond);
}

void FIL_fn_vSearchInFile(FIL_tdxHandleToFileNameList hFileNameList, const char *szPattern, unsigned long ulAttrib)
{
    struct FIL_tdstSearch_ stSearch = { NULL };
    struct FIL_tdstFileNameListElement_ *p_stElement;
    char szFolder[FIL_C_lMaxSystemPath], szSystem[FIL_C_lMaxSystemPath];
    const char *szNames = strrchr(szPattern, '*');
    int i;

    if (szNames == NULL)
        return;
    SDL_strlcpy(szFolder, szPattern, SDL_min(szNames - szPattern + 1, (long)sizeof(szFolder)));
    stSearch.szEnd = szNames + 1;
    if (szNames > szPattern + 1 && szNames[-1] == '.' && szNames[-2] == '*')        /* "*.*": all, those without a "." too */
        szFolder[szNames - szPattern - 2] = 0;
    stSearch.ulAttrib = ulAttrib;
    SDL_EnumerateDirectory(FIL_fn_szGetSystemPath(szFolder[0] != 0 ? szFolder : ".", szSystem), fn_eAddName, &stSearch);
    SDL_qsort(stSearch.d_szNames, stSearch.iNbNames, sizeof(char *), fn_iCompareNames);
    for (i = 0; i < stSearch.iNbNames; i++)
    {
        p_stElement = (struct FIL_tdstFileNameListElement_ *)HMU_fn_p_vMalloc(sizeof(struct FIL_tdstFileNameListElement_), 1);
        LST2_M_DynamicInitElement(p_stElement);
        p_stElement->szFileName = (char *)HMU_fn_p_vMalloc(strlen(stSearch.d_szNames[i]) + 1, 1);
        strcpy(p_stElement->szFileName, stSearch.d_szNames[i]);
        LST2_M_DynamicAddTail(&hFileNameList->hFileNameListAnchor, p_stElement);
        SDL_free(stSearch.d_szNames[i]);
    }
    SDL_free(stSearch.d_szNames);
}
