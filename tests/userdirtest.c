/* userdirtest.c : the folders of settings, saved games and pictures, in made-up folders below build/userdirtest (tools/userdirtest.py).
   The name of the folder has letters outside of ASCII and outside of every single code page */
#include <SDL3/SDL.h>
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DPT/userdir.h"
#include "DPT/Specif/userdir.h"
#include "FIL/FIL_Ini.h"

char GAM_g_szGameDirectory[260];

void *HMU_fn_p_vMalloc(unsigned int ulSize, ACP_tdxBool bTempMalloc)
{
    return NULL;
}

static int  gs_iWrong;
static char gs_szRoot[260];

static void fn_vCheck(const char *szWhat, int bOk)
{
    if (!bOk)
    {
        gs_iWrong++;
        printf("WRONG: %s (%s)\n", szWhat, DPT_fn_szGetUbiIniFile());
    }
}

static char *fn_szPath(const char *szName)
{
    static char a4_szPath[4][520];
    static int  i;

    i = (i + 1) % 4;
    snprintf(a4_szPath[i], sizeof(a4_szPath[i]), "%s\\%s", gs_szRoot, szName);
    return a4_szPath[i];
}

static void fn_vWrite(const char *szName, const char *szText)
{
    char szFolder[520];
    FILE *p_stFile;

    strcpy(szFolder, fn_szPath(szName));
    *strrchr(szFolder, '\\') = 0;
    SDL_CreateDirectory(szFolder);
    p_stFile = fopen(fn_szPath(szName), "wb");      /* as the engine opens files */
    fn_vCheck("fopen", p_stFile != NULL);
    if (p_stFile)
    {
        fputs(szText, p_stFile);
        fclose(p_stFile);
    }
}

static int fn_bHolds(const char *szPath, const char *szText)
{
    char *d_cText = (char *)SDL_LoadFile(szPath, NULL);
    int   bSame = d_cText != NULL && !strcmp(d_cText, szText);

    SDL_free(d_cText);
    return bSame;
}

/* a player for the dialog: one answer after the other, then "cancel" */
static const char *gs_a_szAnswer[4];
static int gs_iAsked, gs_iWarned;

static void fn_vAnswer(SDL_FileDialogType eType, SDL_DialogFileCallback pfn_vPicked, void *p_vUserData, SDL_PropertiesID ulProperties)
{
    static char szFolder[1024];
    const char *a_szFile[2] = { NULL, NULL };

    if (gs_a_szAnswer[gs_iAsked] != NULL)
    {
        SDL_strlcpy(szFolder, fn_szPath(gs_a_szAnswer[gs_iAsked++]), sizeof(szFolder));
        a_szFile[0] = szFolder;
    }
    pfn_vPicked(p_vUserData, a_szFile, -1);
}

static bool fn_bWarn(SDL_MessageBoxFlags ulFlags, const char *szTitle, const char *szMessage, SDL_Window *p_stWindow)
{
    gs_iWarned++;
    return true;
}

#define SDL_ShowFileDialogWithProperties fn_vAnswer
#define SDL_ShowSimpleMessageBox fn_bWarn
#include "DPT/Specif/sdl_gamedir.c"

static int fn_bSetting(const char *szKey, const char *szExpected)
{
    char szValue[256];

    FIL_fn_ulGetProfileString("Rayman3", szKey, "", szValue, sizeof(szValue), DPT_fn_szGetUbiIniFile());
    return !strcmp(szValue, szExpected);
}

static void fn_vStart(const char *szGame, const char *szUser)
{
    _putenv_s("RAYMAN3_GAME_DIR", fn_szPath(szGame));
    _putenv_s("RAYMAN3_USER_DIR", szUser ? fn_szPath(szUser) : "");
    fn_vCheck("the folder of the game", DPT_fn_bGoToGameFolder());
    DPT_fn_vInitUserFolder();
}

int main(int argc, char *argv[])
{
    char szSettings[DPT_C_lMaxUserFolder], szSaves[DPT_C_lMaxUserFolder], szStore[520];

    snprintf(gs_szRoot, sizeof(gs_szRoot), "%s\\J\xC3\xB6rg \xE3\x81\x82 %s", argv[1], argv[2]);
    SDL_CreateDirectory(gs_szRoot);
    _putenv_s("LOCALAPPDATA", fn_szPath("local"));

    /* a new player, German game */
    fn_vWrite("new\\Gamedatabin\\x", "");
    fn_vWrite("new\\language.ini", "[Language]\r\nID=4\r\n");
    fn_vStart("new", "user1");
    fn_vCheck("language", fn_bSetting("Language", "German"));
    fn_vCheck("mode", fn_bSetting("Gli_Mode", "0 - 800 x 600 x 32"));
    fn_vCheck("vignettes", fn_bSetting("VignettesFile", "Vignette.cnt"));
    fn_vCheck("folder for saved games", SDL_GetPathInfo(fn_szPath("user1\\SaveGame"), NULL) && !strcmp(DPT_fn_szGetSaveGameFolder(), fn_szPath("user1\\SaveGame")));
    fn_vCheck("folder for pictures", SDL_GetPathInfo(fn_szPath("user1\\SnapShot"), NULL));
    fn_vCheck("nothing in the folder of the game", !SDL_GetPathInfo(fn_szPath("new\\Ubi.ini"), NULL) && !SDL_GetPathInfo(fn_szPath("new\\Gamedata"), NULL));

    /* a player of the original: settings and one saved game were redirected by Windows, others stand in the folder of the game */
    fn_vWrite("old\\Gamedatabin\\x", "");
    fn_vWrite("old\\Gamedata\\SaveGame\\A.sav", "game A");
    fn_vWrite("old\\Gamedata\\SaveGame\\B.sav", "game B");
    fn_vWrite("old\\SnapShot\\P00.bmp", "picture");
    snprintf(szStore, sizeof(szStore), "local\\VirtualStore%s\\Gamedata\\SaveGame\\B.sav", fn_szPath("old") + 2);
    fn_vWrite(szStore, "redirected B");
    fn_vCheck("Windows folder", DPT_fn_bGetOldIniFile(szSettings, sizeof(szSettings)));
    snprintf(szStore, sizeof(szStore), "local\\VirtualStore%s", szSettings + 2);
    fn_vWrite(szStore, "[Rayman3]\r\nLanguage=Italian\r\nGli_Mode=1 - 1024 x 768 x 32\r\nTnL=0\r\n");
    fn_vStart("old", "user2");
    fn_vCheck("old language", fn_bSetting("Language", "Italian"));
    fn_vCheck("old mode", fn_bSetting("Gli_Mode", "1 - 1024 x 768 x 32"));
    fn_vCheck("old TnL", fn_bSetting("TnL", "0"));
    fn_vCheck("missing key", fn_bSetting("VignettesFile", "Vignette.cnt"));
    fn_vCheck("A", fn_bHolds(fn_szPath("user2\\SaveGame\\A.sav"), "game A"));
    fn_vCheck("B", fn_bHolds(fn_szPath("user2\\SaveGame\\B.sav"), "redirected B"));
    fn_vCheck("P00", fn_bHolds(fn_szPath("user2\\SnapShot\\P00.bmp"), "picture"));
    fn_vCheck("old files stay", fn_bHolds(fn_szPath("old\\Gamedata\\SaveGame\\B.sav"), "game B") && !SDL_GetPathInfo(fn_szPath("old\\Ubi.ini"), NULL));

    /* the next start: nothing is copied again, neither changed nor deleted games come back */
    FIL_fn_bWriteProfileString("Rayman3", "Language", "French", DPT_fn_szGetUbiIniFile());
    fn_vWrite("user2\\SaveGame\\A.sav", "further");
    remove(fn_szPath("user2\\SaveGame\\B.sav"));
    fn_vStart("old", "user2");
    fn_vCheck("own language", fn_bSetting("Language", "French"));
    fn_vCheck("own A", fn_bHolds(fn_szPath("user2\\SaveGame\\A.sav"), "further"));
    fn_vCheck("deleted B", !SDL_GetPathInfo(fn_szPath("user2\\SaveGame\\B.sav"), NULL));

    /* portable: everything in the folder of the game */
    fn_vWrite("portable\\Gamedatabin\\x", "");
    fn_vWrite("portable\\portable.txt", "");
    fn_vWrite("portable\\Gamedata\\SaveGame\\C.sav", "game C");
    fn_vStart("portable", NULL);
    fn_vCheck("portable settings", SDL_GetPathInfo(fn_szPath("portable\\Ubi.ini"), NULL) && fn_bSetting("VignettesFile", "Vignette.cnt"));
    fn_vCheck("portable saved games", !strcmp(fn_szGetSaveGamePathOfUbiIni(), "Gamedata\\SaveGame") && fn_bHolds("Gamedata\\SaveGame\\C.sav", "game C"));

    /* without data; and found where the program is started */
    _putenv_s("RAYMAN3_GAME_DIR", fn_szPath("nowhere"));
    fn_vCheck("a given folder without data is refused", !DPT_fn_bGoToGameFolder());
    _putenv_s("RAYMAN3_GAME_DIR", "");
    fn_vCheck("chdir", _chdir(fn_szPath("old")) == 0 && DPT_fn_bGoToGameFolder() && strstr(GAM_g_szGameDirectory, "\\old") != NULL);
    fn_vCheck("chdir", _chdir(fn_szPath("local")) == 0 && !DPT_fn_bGoToGameFolder());

    /* the dialog: a folder without data first, then the right one, which is remembered; then the player gives up */
    fn_vCheck("nothing remembered", !DPT_fn_bGoToRecordedGameFolder(fn_szPath("gamedir")));
    gs_a_szAnswer[0] = "local";
    gs_a_szAnswer[1] = "old";
    fn_vCheck("the dialog", DPT_fn_bAskForGameFolder(fn_szPath("gamedir")) && strstr(GAM_g_szGameDirectory, "\\old") != NULL);
    fn_vCheck("one refused", gs_iAsked == 2 && gs_iWarned == 1);
    fn_vCheck("chdir", _chdir(fn_szPath("local")) == 0);
    fn_vCheck("remembered", DPT_fn_bGoToRecordedGameFolder(fn_szPath("gamedir")) && strstr(GAM_g_szGameDirectory, "\\old") != NULL);
    fn_vCheck("cancelled", !DPT_fn_bAskForGameFolder(fn_szPath("gamedir2")) && !SDL_GetPathInfo(fn_szPath("gamedir2"), NULL));

    fn_vCheck("folders of the user", DPT_fn_bGetSystemFolders(szSettings, szSaves));
    printf("%d wrong; without a test they would be in %s\n", gs_iWrong, szSettings);
    return gs_iWrong != 0;
}
