#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "AI.h"
#include "DPT.h"
#include "DPT/userdir.h"
#include "ERM.h"
#include "FIL.h"
#include "GLI/Specif/GLI_Drivers.h"
#include "RM3.h"
#include "RM3/Specif/sdl_gameitf.h"
#include "RM3/exitcode.h"

/* start of the program */
int main(int argc, char *argv[])
{
    char szCmdLine[256] = "";
    char szLanguage[256];
    char szGliMode[256];
    char szRenderer[64];
    int i;

    SDL_SetAppMetadata("Rayman 3", NULL, "io.github.torisutan.rayman3_pc_sdl");      /* the name of tools/linux/*.desktop: the desktop finds the icon by it */
    if (!DPT_fn_bFindGameFolder())
    {
        Erm_fn_vShowError("Rayman 3 Error", "The data of Rayman 3 was not found. Please choose the folder of the installed game, the one with Gamedatabin, or put this program into it.");
        return GAM_E_ExitNoGameFolder;
    }
    DPT_fn_vInitUserFolder();
    FIL_fn_ulGetProfileString("Rayman3", "Language", "English", szLanguage, sizeof(szLanguage), DPT_fn_szGetUbiIniFile());
    GAM_fn_vInitTexts(szLanguage);
    if (GAM_fn_bIsSecondGame())
        return GAM_E_ExitSecondGame;
    FIL_fn_ulGetProfileString("Rayman3", "Gli_Mode", "", szGliMode, sizeof(szGliMode), DPT_fn_szGetUbiIniFile());
    FIL_fn_ulGetProfileString("Rayman3", "Renderer", "", szRenderer, sizeof(szRenderer), DPT_fn_szGetUbiIniFile());
    GLI_fn_vSelectDriver(szRenderer);
    for (i = 1; i < argc; i++)
    {
        SDL_strlcat(szCmdLine, argv[i], sizeof(szCmdLine));
        SDL_strlcat(szCmdLine, " ", sizeof(szCmdLine));
    }
    return GAM_fn_iRunGame(szCmdLine, szGliMode[0] != '0');
}
