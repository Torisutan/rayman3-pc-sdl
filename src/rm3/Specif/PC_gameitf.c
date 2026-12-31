#include <windows.h>
#include <SDL3/SDL_video.h>
#include "RM3/Specif/PC_gameitf.h"
#include "RM3/Specif/sdl_gameitf.h"

HWND GAM_fn_hGetMainWindow(void)
{
    return (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(GAM_fn_p_stGetWindow()), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
}

int GAM_fn_bIsSecondGame(void)
{
    CreateMutexA(NULL, TRUE, "Rayman3");
    return GetLastError() == ERROR_ALREADY_EXISTS;
}
