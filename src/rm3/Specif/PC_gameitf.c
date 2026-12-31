#define SDL_MAIN_HANDLED
#include <windows.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_video.h>
#include <direct.h>
#include <process.h>
#include <stdio.h>
#include <string.h>
#include "AI.h"
#include "DPT.h"
#include "ERM.h"
#include "FIL.h"
#include "GAM.h"
#include "RM3.h"
#include "RM3/Specif/PC_gameitf.h"
#include "RM3/Specif/sdl_gameitf.h"

static HINSTANCE GAM_PC_g_hInstance;

HINSTANCE GAM_PC_fn_hGetAppInstance(void)
{
    return GAM_PC_g_hInstance;
}

HWND GAM_fn_hGetMainWindow(void)
{
    return (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(GAM_fn_p_stGetWindow()), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR p_szCmdLine, int iShowCmd)
{
    char szPath[260];
    char szLanguage[256];
    char szSetup[260];
    char szAdapter[256];
    char szGliMode[256];
    char szIdentifier[256];
    HMODULE hLibrary;
    FILE *fp;

    strcpy(szPath, GetCommandLine() + 1);
    if (strrchr(szPath, '\\'))
    {
        *strrchr(szPath, '\\') = 0;
        if (_chdir(szPath) == -1)
        {
            FIL_fn_ulGetProfileString("Rayman3", "Directory", "None", szPath, 255, DPT_fn_szGetUbiIniFile());
            if (stricmp(szPath, "None"))
                _chdir(szPath);
        }
    }
    else
    {
        FIL_fn_ulGetProfileString("Rayman3", "Directory", "None", szPath, 255, DPT_fn_szGetUbiIniFile());
        if (stricmp(szPath, "None"))
            _chdir(szPath);
    }
    strcpy(GAM_g_szGameDirectory, szPath);
    _strlwr(GAM_g_szGameDirectory);
    while (strlen(GAM_g_szGameDirectory) && GAM_g_szGameDirectory[strlen(GAM_g_szGameDirectory) - 1] == '\\')
        GAM_g_szGameDirectory[strlen(GAM_g_szGameDirectory) - 1] = 0;

    fp = fopen(DPT_fn_szGetUbiIniFile(), "rt");
    FIL_fn_ulGetProfileString("Rayman3", "Adapter", "", szAdapter, 255, DPT_fn_szGetUbiIniFile());
    if (fp == NULL || szAdapter[0] == 0)
    {
        strcpy(szSetup, GAM_g_szGameDirectory);
        strcat(szSetup, "\\R3_Setup_DX8.exe");
        fp = fopen(szSetup, "rb");
        if (fp == NULL)
        {
            Erm_fn_vShowError("Rayman 3 Error", "Unable to find R3_Setup_DX8.exe. Please reinstall the game.");
            return -1;
        }
        fclose(fp);
        _spawnl(_P_WAIT, szSetup, szSetup, NULL);
        fp = fopen(DPT_fn_szGetUbiIniFile(), "rt");
        if (fp == NULL)
            return -1;
    }
    fclose(fp);

    FIL_fn_ulGetProfileString("Rayman3", "Language", "English", szLanguage, 255, DPT_fn_szGetUbiIniFile());
    GAM_fn_vInitTexts(szLanguage);

    if (hPrevInstance)
        return -1;

    hLibrary = LoadLibrary("dpnhpast.dll");
    if (hLibrary == NULL)
    {
        if (!stricmp(szLanguage, "French"))
        {
            Erm_fn_vShowError("Erreur Rayman 3 ", "Vérifiez votre version de DirectX. La version 8.1 minimum est nécessaire.");
            return -1;
        }
        else if (!stricmp(szLanguage, "Spanish"))
        {
            Erm_fn_vShowError("Rayman 3", "Comprueba tu versión de DirectX. Se necesita la versión 8.1 o superior.");
            return -1;
        }
        else if (!stricmp(szLanguage, "Italian"))
        {
            Erm_fn_vShowError("Rayman 3", "Controlla la tua versione di DirectX. È necessaria la versione 8.1 o superiore.");
            return -1;
        }
        else if (!stricmp(szLanguage, "German"))
        {
            Erm_fn_vShowError("Rayman 3", "Überprüfen Sie, welche DirectX-Version auf Ihrem PC derzeit installiert ist. Sie benötigen DirectX 8.1 oder höher.");
            return -1;
        }
        else
        {
            Erm_fn_vShowError("Rayman 3 Error", "Check your version of DirectX. Version 8.1 or higher is required.");
            return -1;
        }
    }
    FreeLibrary(hLibrary);

    CreateMutex(NULL, TRUE, "Rayman3");
    if (GetLastError() == ERROR_ALREADY_EXISTS)
        return -1;

    FIL_fn_ulGetProfileString("Rayman3", "Adapter", "", szAdapter, 255, DPT_fn_szGetUbiIniFile());
    FIL_fn_ulGetProfileString("Rayman3", "Identifier", "", szIdentifier, 255, DPT_fn_szGetUbiIniFile());
    FIL_fn_ulGetProfileString("Rayman3", "Gli_Mode", "", szGliMode, 255, DPT_fn_szGetUbiIniFile());
    if (szAdapter[0] == 0 || szIdentifier[0] == 0 || szGliMode[0] == 0)
    {
        sprintf(szPath, "Please run the %s setup.", "Rayman III");
        sprintf(szSetup, "%s not initialized.", "Rayman III");
        Erm_fn_iMessageBox(szPath, szSetup, Erm_C_uiMessageOk);
        exit(-1);
    }
    GAM_PC_g_hInstance = hInstance;
    if (strstr(p_szCmdLine, "-cc"))
        return 0;
    SDL_SetMainReady();
    return GAM_fn_iRunGame(p_szCmdLine, szGliMode[0] != '0');
}

void GAM_fn_vGoToProgramDirectory(void)
{
    char szPath[256];
    char szDirectory[256];
    long i;

    GetModuleFileName(NULL, szPath, 255);
    for (i = strlen(szPath); i >= 0 && szPath[i] != '\\'; i--)
        ;
    strncpy(szDirectory, szPath, i);
    szDirectory[i] = 0;
    SetCurrentDirectory(szDirectory);
}
