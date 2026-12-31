/* sdl_gamedir.c : asks the player for the folder of the game and remembers it, one line of UTF-8 */
#include <SDL3/SDL.h>
#include <string.h>
#include "DPT.h"
#include "DPT/userdir.h"
#include "DPT/Specif/userdir.h"

#define C_szTitle      "Rayman 3"
#define C_lMaxFolder   1024

static SDL_AtomicInt gs_stDialog;       /* the answer may come from another thread */
static char          gs_szPicked[C_lMaxFolder];

ACP_tdxBool DPT_fn_bGoToRecordedGameFolder(const char *szRecord)
{
    char       *szFolder = (char *)SDL_LoadFile(szRecord, NULL);
    ACP_tdxBool bFound;

    if (szFolder == NULL)
        return FALSE;
    szFolder[strcspn(szFolder, "\r\n")] = 0;
    bFound = szFolder[0] != 0 && DPT_fn_bSetGameFolder(szFolder);
    SDL_free(szFolder);
    return bFound;
}

static void SDLCALL fn_vFolderPicked(void *p_vUserData, const char *const *a_szFile, int iFilter)
{
    if (a_szFile == NULL)
        SDL_SetAtomicInt(&gs_stDialog, DPT_E_DialogFailed);
    else if (a_szFile[0] == NULL)
        SDL_SetAtomicInt(&gs_stDialog, DPT_E_DialogCancelled);
    else
    {
        SDL_strlcpy(gs_szPicked, a_szFile[0], sizeof(gs_szPicked));
        SDL_SetAtomicInt(&gs_stDialog, DPT_E_DialogPicked);
    }
}

static int fn_iShowDialog(void)
{
    SDL_PropertiesID ulProperties = SDL_CreateProperties();
    int              iAnswer;

    SDL_SetStringProperty(ulProperties, SDL_PROP_FILE_DIALOG_TITLE_STRING, "Rayman 3: choose the folder of the installed game (it holds Gamedatabin)");
    SDL_SetAtomicInt(&gs_stDialog, DPT_E_DialogWaiting);
    SDL_ShowFileDialogWithProperties(SDL_FILEDIALOG_OPENFOLDER, fn_vFolderPicked, NULL, ulProperties);
    while ((iAnswer = SDL_GetAtomicInt(&gs_stDialog)) == DPT_E_DialogWaiting)
        SDL_WaitEventTimeout(NULL, 100);        /* on some systems the answer comes with the events */
    SDL_DestroyProperties(ulProperties);
    return iAnswer;
}

ACP_tdxBool DPT_fn_bAskForGameFolder(const char *szRecord)
{
    char szMessage[C_lMaxFolder + 128];
    int  iAnswer;

    if (!SDL_InitSubSystem(SDL_INIT_VIDEO))
        return FALSE;
    while ((iAnswer = fn_iShowDialog()) == DPT_E_DialogPicked && !DPT_fn_bSetGameFolder(gs_szPicked))
    {
        SDL_snprintf(szMessage, sizeof(szMessage), "There is no Gamedatabin in\n%s\n\nPlease choose the folder Rayman 3 is installed in.", gs_szPicked);
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_WARNING, C_szTitle, szMessage, NULL);
    }
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
    if (iAnswer != DPT_E_DialogPicked)
        return FALSE;
    if (!SDL_SaveFile(szRecord, gs_szPicked, SDL_strlen(gs_szPicked)))
        SDL_Log("the folder of the game is not remembered: %s", SDL_GetError());
    return TRUE;
}

ACP_tdxBool DPT_fn_bFindGameFolder(void)
{
    const char *szGiven = SDL_getenv("RAYMAN3_GAME_DIR");
    char       *szFolder;
    char        szRecord[C_lMaxFolder];

    if (DPT_fn_bGoToGameFolder())
        return TRUE;
    if (szGiven != NULL && szGiven[0] != 0)
        return FALSE;
    szFolder = SDL_GetPrefPath(NULL, "rayman3-pc-sdl");
    SDL_snprintf(szRecord, sizeof(szRecord), "%sgamedir", szFolder != NULL ? szFolder : "");
    SDL_free(szFolder);
    return DPT_fn_bGoToRecordedGameFolder(szRecord) || DPT_fn_bAskForGameFolder(szRecord);
}
