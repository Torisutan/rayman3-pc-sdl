#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_messagebox.h>
#include "ERM.h"

#define C_iMaxButtons 2

/* the texts of the game are Latin-1, SDL wants UTF-8 */
static char *fn_szToUtf8(const char *_szText)
{
    return SDL_iconv_string("UTF-8", "ISO-8859-1", _szText, SDL_strlen(_szText) + 1);
}

/* one that cannot be shown counts as cancelled: the callers would ask for ever */
int Erm_fn_iShowBox(char *_szText, char *_szTitle, unsigned int _uiStyle)
{
    static const SDL_MessageBoxButtonData a_stOk[] = { { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT | SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, Erm_C_iMessageOk, "OK" } };
    static const SDL_MessageBoxButtonData a_stRetryCancel[C_iMaxButtons] =
    {
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, Erm_C_iMessageRetry, "Retry" },
        { SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, Erm_C_iMessageCancel, "Cancel" }
    };
    SDL_MessageBoxData stBox = { 0 };
    int iAnswer = Erm_C_iMessageCancel;
    char *szText = fn_szToUtf8(_szText);
    char *szTitle = fn_szToUtf8(_szTitle);

    switch (_uiStyle & Erm_C_uiMessagePicture)
    {
    case Erm_C_uiMessageStop:
        stBox.flags = SDL_MESSAGEBOX_ERROR;
        break;
    case Erm_C_uiMessageExclamation:
        stBox.flags = SDL_MESSAGEBOX_WARNING;
        break;
    default:
        stBox.flags = SDL_MESSAGEBOX_INFORMATION;
        break;
    }
    stBox.title = szTitle ? szTitle : "";
    stBox.message = szText ? szText : "";
    stBox.buttons = a_stOk;
    stBox.numbuttons = 1;
    if ((_uiStyle & Erm_C_uiMessageButtons) == Erm_C_uiMessageRetryCancel)
    {
        stBox.buttons = a_stRetryCancel;
        stBox.numbuttons = C_iMaxButtons;
    }
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s: %s", stBox.title, stBox.message);      /* SDL 3.4.2 crashes in its box where X has no screen */
    if (!SDL_ShowMessageBox(&stBox, &iAnswer) || iAnswer < 0)
        iAnswer = Erm_C_iMessageCancel;
    SDL_free(szText);
    SDL_free(szTitle);
    return iAnswer;
}

/* without the game: before it can draw, or where it cannot go on */
void Erm_fn_vShowError(char *_szTitle, char *_szText)
{
    Erm_fn_iShowBox(_szText, _szTitle, Erm_C_uiMessageOk | Erm_C_uiMessageStop);
}
