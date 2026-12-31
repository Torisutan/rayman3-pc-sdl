#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DPT.h"
#include "FIL.h"
#include "GAM.h"
#include "DPT/userdir.h"
#include "DPT/Specif/userdir.h"
#include "FIL/Specif/path.h"

#define C_szIniSection "Rayman3"

static char gs_szIniFile[260];
static char gs_szSaveGame[260];
static char gs_szSnapShot[260];

/* settings the original's setup program wrote, for a player who has none */
static const struct { const char *szKey; const char *szValue; } gs_a_stDefault[] =
{
    { "Gli_Mode", "0 - 800 x 600 x 32" },
    { "VignettesFile", "Vignette.cnt" },
    { "TnL", "1" },
    { "TriLinear", "1" },
    { "TexturesCompressed", "1" },
    { "TexturesMem", "Agp" }
};

ACP_tdxBool DPT_fn_bCreateFolder(const char *szFolder)
{
    return FIL_fn_bMakeFolder(szFolder);
}

ACP_tdxBool DPT_fn_bSetGameFolder(const char *szFolder)
{
    char szData[1024];

    SDL_snprintf(szData, sizeof(szData), "%s/Gamedatabin", szFolder);
    if (!FIL_fn_bDoesPathExist(szData) || !FIL_fn_bSetCurrentFolder(szFolder))
        return FALSE;
    if (!FIL_fn_bGetCurrentFolder(GAM_g_szGameDirectory, sizeof(GAM_g_szGameDirectory)))
        return FALSE;
    _strlwr(GAM_g_szGameDirectory);
    if (GAM_g_szGameDirectory[0] && GAM_g_szGameDirectory[strlen(GAM_g_szGameDirectory) - 1] == '\\')
        GAM_g_szGameDirectory[strlen(GAM_g_szGameDirectory) - 1] = 0;
    return TRUE;
}

ACP_tdxBool DPT_fn_bGoToGameFolder(void)
{
    const char *szGiven = getenv("RAYMAN3_GAME_DIR");
    const char *szProgram = SDL_GetBasePath();

    if (szGiven != NULL && szGiven[0] != 0)
        return DPT_fn_bSetGameFolder(szGiven);
    return (szProgram != NULL && DPT_fn_bSetGameFolder(szProgram)) || DPT_fn_bSetGameFolder(".");
}

/* copies the file unless there is one already */
static ACP_tdxBool fn_bCopyOnce(const char *szFrom, const char *szTo)
{
    char szSystemFrom[FIL_C_lMaxSystemPath];
    char szSystemTo[FIL_C_lMaxSystemPath];

    return FIL_fn_bDoesPathExist(szTo) || (FIL_fn_bDoesPathExist(szFrom) && SDL_CopyFile(FIL_fn_szGetSystemPath(szFrom, szSystemFrom), FIL_fn_szGetSystemPath(szTo, szSystemTo)));
}

static SDL_EnumerationResult SDLCALL fn_eCopyEntry(void *p_vTo, const char *szFolder, const char *szName)
{
    char szFrom[1024];
    char szTo[1024];
    SDL_PathInfo stInfo;

    SDL_snprintf(szFrom, sizeof(szFrom), "%s%s", szFolder, szName);
    SDL_snprintf(szTo, sizeof(szTo), "%s\\%s", (const char *)p_vTo, szName);
    if (SDL_GetPathInfo(szFrom, &stInfo) && stInfo.type == SDL_PATHTYPE_FILE)
        fn_bCopyOnce(szFrom, szTo);
    return SDL_ENUM_CONTINUE;
}

/* the user's folder szTo is made; the first time it gets the files of szName in the folder of the game */
static void fn_vInitFolder(const char *szName, char *szTo)
{
    char szGame[1024];
    char szVirtual[1024];
    char szSystem[FIL_C_lMaxSystemPath];

    if (FIL_fn_bDoesPathExist(szTo))
        return;
    if (!FIL_fn_bMakeFolder(szTo))
    {
        SDL_Log("Cannot create %s: %s", szTo, SDL_GetError());
        return;
    }
    SDL_snprintf(szGame, sizeof(szGame), "%s\\%s", GAM_g_szGameDirectory, szName);
    if (DPT_fn_bGetVirtualPath(szGame, szVirtual, sizeof(szVirtual)))       /* first: the original reads these before the others */
        SDL_EnumerateDirectory(szVirtual, fn_eCopyEntry, szTo);
    SDL_EnumerateDirectory(FIL_fn_szGetSystemPath(szGame, szSystem), fn_eCopyEntry, szTo);
}

/* the language chosen when the game was installed */
static const char *fn_szGetInstalledLanguage(void)
{
    static const char *a_szLanguage[] = { "French", "English", "Spanish", "Italian", "German" };
    long lLanguage = FIL_fn_lGetProfileInt("Language", "ID", 1, ".\\language.ini");

    return a_szLanguage[lLanguage >= 0 && lLanguage < SDL_arraysize(a_szLanguage) ? lLanguage : 1];
}

static void fn_vSetDefault(const char *szKey, const char *szDefault)
{
    char szValue[256];

    FIL_fn_ulGetProfileString(C_szIniSection, szKey, "", szValue, sizeof(szValue), gs_szIniFile);
    if (szValue[0] == 0)
        FIL_fn_bWriteProfileString(C_szIniSection, szKey, szDefault, gs_szIniFile);
}

static void fn_vInitSettings(void)
{
    char szOld[260];
    char szVirtual[1024];
    unsigned long i;

    if (!FIL_fn_bDoesPathExist(gs_szIniFile) && DPT_fn_bGetOldIniFile(szOld, sizeof(szOld)))
    {
        if (!DPT_fn_bGetVirtualPath(szOld, szVirtual, sizeof(szVirtual)) || !fn_bCopyOnce(szVirtual, gs_szIniFile))
            fn_bCopyOnce(szOld, gs_szIniFile);
    }
    for (i = 0; i < SDL_arraysize(gs_a_stDefault); i++)
        fn_vSetDefault(gs_a_stDefault[i].szKey, gs_a_stDefault[i].szValue);
    fn_vSetDefault("Language", fn_szGetInstalledLanguage());
}

void DPT_fn_vInitUserFolder(void)
{
    char szSettings[DPT_C_lMaxUserFolder];
    char szSaves[DPT_C_lMaxUserFolder];
    const char *szGiven = getenv("RAYMAN3_USER_DIR");

    if (szGiven != NULL && szGiven[0] != 0 && strlen(szGiven) < sizeof(szSettings))
    {
        strcpy(szSettings, szGiven);
        strcpy(szSaves, szGiven);
    }
    else if (FIL_fn_bDoesPathExist("portable.txt") || !DPT_fn_bGetSystemFolders(szSettings, szSaves)
             || !FIL_fn_bMakeFolder(szSettings) || !FIL_fn_bMakeFolder(szSaves))
    {
        strcpy(gs_szIniFile, ".\\Ubi.ini");
        strcpy(gs_szSaveGame, "Gamedata\\SaveGame");
        strcpy(gs_szSnapShot, "SnapShot");
        FIL_fn_bMakeFolder(gs_szSaveGame);
        FIL_fn_bMakeFolder(gs_szSnapShot);
        fn_vInitSettings();
        return;
    }
    FIL_fn_bMakeFolder(szSettings);
    snprintf(gs_szIniFile, sizeof(gs_szIniFile), "%s\\Ubi.ini", szSettings);
    snprintf(gs_szSaveGame, sizeof(gs_szSaveGame), "%s\\SaveGame", szSaves);
    snprintf(gs_szSnapShot, sizeof(gs_szSnapShot), "%s\\SnapShot", szSaves);
    fn_vInitFolder("Gamedata\\SaveGame", gs_szSaveGame);
    fn_vInitFolder("SnapShot", gs_szSnapShot);
    fn_vInitSettings();
}

char *DPT_fn_szGetUbiIniFile(void)
{
    return gs_szIniFile;
}

char *DPT_fn_szGetSaveGameFolder(void)
{
    return gs_szSaveGame;
}

char *DPT_fn_szGetSnapShotFolder(void)
{
    return gs_szSnapShot;
}

char *fn_szGetSaveGamePathOfUbiIni(void)
{
    static char szSaveDir[260];

    FIL_fn_ulGetProfileString("Rayman Arena", "SaveDir", gs_szSaveGame, szSaveDir, sizeof(szSaveDir), gs_szIniFile);
    return szSaveDir;
}
