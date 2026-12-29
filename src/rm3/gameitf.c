#include <windows.h>
#include <stdlib.h>
#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "GLI/Init_Gli.h"
#include "GLI.h"
#include "GLI/Specif/DispMode.h"
#include "GMT.h"
#include "IPT.h"
#include "MMG.h"
#include "MOR.h"
#include "RM3.h"
#include "SND.h"
#include "SPO.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DllInterface.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "VIG/Specif/PC_Vignette.h"

void Erm_fn_vSetWndHdl4Request(HWND hWin);
LRESULT CALLBACK GAM_fn_WndProc(HWND hWnd, UINT uiMsg, WPARAM wParam, LPARAM lParam);

HINSTANCE GAM_PC_g_hInstance;
HWND g_hWnd;
HANDLE GAM_PC_g_hMainThread;
HANDLE GAM_PC_g_hSemDraw;
char GAM_g_szCmdLine[256];
char GAM_PC_g_szWindowTitle[256];
char GAM_PC_g_szPauseTitle[256];
char GAM_PC_g_szRestoreTitle[256];
char GAM_PC_g_szRestoreText[256];
unsigned char GAM_PC_g_bClipCursor = 0;
HWND GAM_PC_g_hMessageBoxWindow = NULL;
HBITMAP GAM_PC_g_hRestoreBitmap = NULL;
int GAM_PC_g_bFullScreenBeforePause;
extern int GAM_PC_g_bFullScreen;
extern int GAM_PC_g_bApplicationActive;
extern int GAM_PC_g_bApplicationRunning;
extern int VID_g_bIsPlaying;

void FUN_00401100(unsigned char);
long FUN_00485bd0(void);
void VID_fn_vReleaseVideoTexture(void);
void VID_fn_vRestoreVideoTexture(void);
void fn_vCreateVertexBuffersOfFamilies(long _lViewport);
void fn_vCreateVertexBuffersOfSectors(long _lViewport);
void GLI_vReleaseAllD3DTextures(void);
void GLI_vDownLoadAllTextures(void);
void SHW_fn_vCloseShadow(short _hDevice);
unsigned char fn_eGetEngineMode(void);
void SHW_fn_vInitShadow(short _hGLDDevice, int bMustAlloc);
int GLD_bCreateDevice(struct GLD_tdstDeviceAttributes_ *_p_stAttrib, short *_p_hDevice);

HWND GAM_fn_hGetWindowHandle(void);
BOOL fn_bCreateMainDisplayScreen(void);
HBITMAP GAM_fn_hLoadRestoreBitmap(HWND hWnd);
void GAM_fn_vDrawRestoreScreen(HWND hWnd);

int GAM_PC_g_bMainWindowCreated;
unsigned int g_ulWidth;
unsigned int g_ulHeigh;
short g_h_AllCm_MainDisplayDevice;
short g_h_AllCm_MainDisplayViewPort;
struct GLI_tdstSpecificAttributesFor3D_ g_st_AllCm_Attributes3D;

void fn_v_EngMain_EmptyFunction__Fv(void)
{
}

short fn_hGetGLDDevice(unsigned long _ulValue)
{
    return g_h_AllCm_MainDisplayDevice;
}

HANDLE GAM_fn_hGetMainThread(void)
{
    return GAM_PC_g_hMainThread;
}

char *GAM_PC_fn_szGetCmdLine(void)
{
    return GAM_g_szCmdLine;
}

void GAM_fn_vSetDisplaySize(unsigned int _ulWidth, unsigned int _ulHeight)
{
    g_ulWidth = _ulWidth;
    g_ulHeigh = _ulHeight;
}

unsigned int GAM_PC_fn_ulGetDisplayWidth(void)
{
    return g_ulWidth;
}

unsigned int GAM_PC_fn_ulGetDisplayHeight(void)
{
    return g_ulHeigh;
}

int GAM_fn_bIsApplicationRunning(void)
{
    if (GAM_PC_g_bApplicationActive && GAM_PC_g_bApplicationRunning)
        return 1;
    return 0;
}

HWND GAM_fn_hGetMainWindow(void)
{
    return GAM_fn_hGetWindowHandle();
}

void GAM_fn_vActivateClipCursor(void)
{
    GAM_PC_g_bClipCursor = 1;
}

void GAM_fn_vClipCursor(void)
{
    RECT stWindow;
    RECT stClient;
    RECT stClip;

    if (GAM_PC_g_bClipCursor)
    {
        GetWindowRect(GAM_fn_hGetMainWindow(), &stWindow);
        GetClientRect(GAM_fn_hGetMainWindow(), &stClient);
        stClip.left = stWindow.left + 5;
        stClip.top = stWindow.bottom - stClient.bottom;
        stClip.right = stClip.left + stClient.right - 5;
        stClip.bottom = stClip.top + stClient.bottom - 5;
        ClipCursor(&stClip);
        ShowCursor(FALSE);
    }
}

void GAM_fn_vUnclipCursor(void)
{
    SetCursor(LoadCursor(NULL, IDC_ARROW));
    ClipCursor(NULL);
    ShowCursor(TRUE);
}

void fn_vInitSoundStruct(unsigned long *p_aContext)
{
    p_aContext[0] = (unsigned long)GAM_PC_g_hInstance;
    p_aContext[1] = (unsigned long)g_hWnd;
    p_aContext[2] = 0;
}

void *fn_hGetDrawSemaphore(void)
{
    return GAM_PC_g_hSemDraw;
}

HINSTANCE GAM_PC_fn_hGetAppInstance(void)
{
    return GAM_PC_g_hInstance;
}

HWND GAM_fn_hGetWindowHandle(void)
{
    return g_hWnd;
}

int GAM_fn_iPauseApplication(int _iReason)
{
    HWND hWnd;

    if (GAM_PC_g_bApplicationRunning)
    {
        GLI_vResetCurrentCamera();
        p_fn_vDisplayAll = FUN_00401100;
        p_fn_vReadInput = fn_v_EngMain_EmptyFunction__Fv;
        IPT_fn_vResetInputEntry();
        IPT_fn_vDesactivateAllEntryElements();
        hWnd = g_hWnd;
        GAM_PC_g_bFullScreenBeforePause = GAM_PC_g_bFullScreen;
        g_stEngineStructure.eInputMode = 1;
        if (hWnd != NULL)
        {
            SetWindowText(hWnd, GAM_PC_g_szPauseTitle);
            UpdateWindow(hWnd);
        }
        VID_fn_vReleaseVideoTexture();
        SND_fn_vPauseSound();
        GAM_fn_vUnclipCursor();
    }
    return 0;
}

int GAM_fn_iRestoreApplication(int _iReason)
{
    HWND hWnd;

    if (!GAM_PC_g_bApplicationRunning && (hWnd = g_hWnd) != NULL)
    {
        SetWindowText(hWnd, GAM_PC_g_szRestoreTitle);
        UpdateWindow(hWnd);
        SetForegroundWindow(hWnd);
        if (p_fn_vDisplayAll == FUN_00401100)
            p_fn_vDisplayAll = fn_vDisplayAll;
        if (p_fn_vReadInput == fn_v_EngMain_EmptyFunction__Fv)
        {
            p_fn_vReadInput = fn_vEngineReadInput;
            IPT_fn_vActivateAllEntryElements();
        }
        if (GLI_fn_lIsFullScreenMode())
        {
            if (WaitForSingleObject(GAM_PC_g_hSemDraw, 500) == WAIT_TIMEOUT)
                return 0;
            GLI_vReleaseDynamicBuffers();
            if (!VID_g_bIsPlaying)
                GLI_vFreeVertexBuffersOfAllObjects();
            SHW_fn_vCloseShadow(g_stEngineStructure.hGLDDevice);
            MOR_fn_vRemoveAllMorphedObjects();
            fn_vLastDeinitMorphTaskList();
            VIG_fn_vFreeVignette();
            GLI_vReleaseAllD3DTextures();
            GLI_vCloseGli();
            GAM_fn_vSetEngineInFixMode();
            GLI_xInitGli();
            GAM_fn_vSetEngineInLevelMode();
            GAM_fn_vDrawRestoreScreen(hWnd);
            SHW_fn_vInitShadow(g_stEngineStructure.hGLDDevice, 0);
            if (!VID_g_bIsPlaying)
            {
                fn_vCreateVertexBuffersOfFamilies(0);
                fn_vCreateVertexBuffersOfSectors(0);
                fn_vCreateVertexBuffersOfFamilies(1);
                fn_vCreateVertexBuffersOfSectors(1);
                GLI_vCreateVertexBuffersOfAllObjects();
            }
            if (VID_g_bIsPlaying)
                GAM_fn_vSetEngineInFixMode();
            GLI_vDownLoadAllTextures();
            switch (fn_eGetEngineMode())
            {
            case 1:
            case 3:
            case 5:
                VIG_fn_vRefreshActualVignette();
                break;
            }
            GLI_fn_vCloseBigFileTextures();
            ReleaseSemaphore(GAM_PC_g_hSemDraw, 1, NULL);
        }
        g_stEngineStructure.eInputMode = 0;
        SetWindowText(hWnd, GAM_PC_g_szWindowTitle);
        UpdateWindow(hWnd);
        SetForegroundWindow(hWnd);
        VID_fn_vRestoreVideoTexture();
        SND_fn_vResumeSound();
        GAM_fn_vClipCursor();
    }
    return 0;
}

#include <stdio.h>
#include <string.h>
#include <direct.h>
#include <process.h>
#include <io.h>
extern char GAM_g_szGameDirectory[];
extern long GAM_g_bCompleteInstall;
extern char Erm_g_szQuitText[];
extern char Erm_g_szQuitButton[];
void fn_v_EngMain_ModuleInit(void);
void fn_v_EngMain_MainLoop(void);
void fn_vCreateOneTrameThread(void);
void fn_vClearMainDisplayScreen(void);
char GAM_PC_g_szMutexName[256];

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR p_szCmdLine, int iShowCmd)
{
    BOOL bScreenSaverRunning;
    HKEY hKey;
    HANDLE hThread;
    BOOL bScreenSaverActive;
    DWORD dwValue;
    DWORD dwSize;
    DWORD dwType;
    RECT stRect;
    char szPath[260];
    char szLanguage[256];
    char szIniFile[260];
    char szSetup[260];
    char szIniPath[260];
    char szAdapter[256];
    char szGliMode[256];
    char szIdentifier[256];
    HMODULE hLibrary;
    FILE *fp;

    GetWindowsDirectory(szIniFile, MAX_PATH);
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    strcpy(szPath, GetCommandLine() + 1);
    if (strrchr(szPath, '\\'))
    {
        *strrchr(szPath, '\\') = 0;
        if (_chdir(szPath) == -1)
        {
            GetPrivateProfileString("Rayman3", "Directory", "None", szPath, 255, szIniFile);
            if (stricmp(szPath, "None"))
                _chdir(szPath);
        }
    }
    else
    {
        GetPrivateProfileString("Rayman3", "Directory", "None", szPath, 255, szIniFile);
        if (stricmp(szPath, "None"))
            _chdir(szPath);
    }
    strcpy(GAM_g_szGameDirectory, szPath);
    _strlwr(GAM_g_szGameDirectory);
    while (strlen(GAM_g_szGameDirectory) && GAM_g_szGameDirectory[strlen(GAM_g_szGameDirectory) - 1] == '\\')
        GAM_g_szGameDirectory[strlen(GAM_g_szGameDirectory) - 1] = 0;

    fp = fopen(szIniFile, "rt");
    GetPrivateProfileString("Rayman3", "Adapter", "", szAdapter, 255, szIniFile);
    if (fp == NULL || szAdapter[0] == 0)
    {
        strcpy(szSetup, GAM_g_szGameDirectory);
        strcat(szSetup, "\\R3_Setup_DX8.exe");
        fp = fopen(szSetup, "rb");
        if (fp == NULL)
        {
            MessageBox(NULL, "Unable to find R3_Setup_DX8.exe. Please reinstall the game.", "Rayman 3 Error", MB_ICONHAND);
            return -1;
        }
        fclose(fp);
        _spawnl(_P_WAIT, szSetup, szSetup, NULL);
        fp = fopen(szIniFile, "rt");
        if (fp == NULL)
            return -1;
    }
    fclose(fp);

    if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, "SOFTWARE\\UBI SOFT\\RAYMAN 3", 0, KEY_READ, &hKey) == ERROR_SUCCESS)
    {
        GAM_g_bCompleteInstall = RegQueryValueEx(hKey, "CompleteInstall", NULL, &dwType, (BYTE *)&dwValue, &dwSize) == ERROR_SUCCESS;
        if (hKey)
            RegCloseKey(hKey);
    }
    else
        GAM_g_bCompleteInstall = 0;

    GetPrivateProfileString("Rayman3", "Language", "English", szLanguage, 255, szIniFile);
    sprintf(GAM_PC_g_szMutexName, "%s", "Rayman3");
    sprintf(GAM_PC_g_szWindowTitle, "%s", "Rayman III");
    if (!stricmp(szLanguage, "French"))
    {
        sprintf(GAM_PC_g_szRestoreTitle, "%s - Restauration des données...", "Rayman III");
        strcpy(Erm_g_szQuitText, "ou appuyez sur Echap pour quitter Rayman 3.");
        strcpy(Erm_g_szQuitButton, "QUITTER");
        sprintf(GAM_PC_g_szPauseTitle, "%s - Pause", "Rayman III");
        strcpy(GAM_PC_g_szRestoreText, "Restauration des données...");
    }
    else if (!stricmp(szLanguage, "Spanish"))
    {
        sprintf(GAM_PC_g_szRestoreTitle, "%s - Restablecer datos...", "Rayman III");
        strcpy(Erm_g_szQuitText, "Pulsa ESC para salir Rayman 3.");
        strcpy(Erm_g_szQuitButton, "SALIR");
        sprintf(GAM_PC_g_szPauseTitle, "%s - Rotura", "Rayman III");
        strcpy(GAM_PC_g_szRestoreText, "Restablecer datos...");
    }
    else if (!stricmp(szLanguage, "Italian"))
    {
        sprintf(GAM_PC_g_szRestoreTitle, "%s - Ripristino dati...", "Rayman III");
        strcpy(Erm_g_szQuitText, "Premi ESC per uscire da Rayman 3.");
        strcpy(Erm_g_szQuitButton, "USCIRE");
        sprintf(GAM_PC_g_szPauseTitle, "%s - Pausa", "Rayman III");
        strcpy(GAM_PC_g_szRestoreText, "Ripristino dati...");
    }
    else if (!stricmp(szLanguage, "German"))
    {
        sprintf(GAM_PC_g_szRestoreTitle, "%s - Daten-Reparatur...", "Rayman III");
        strcpy(Erm_g_szQuitText, "ESC drücken, um Rayman 3 zu beendigen.");
        strcpy(Erm_g_szQuitButton, "BEENDIGEN");
        sprintf(GAM_PC_g_szPauseTitle, "%s - Pause", "Rayman III");
        strcpy(GAM_PC_g_szRestoreText, "Daten-Reparatur...");
    }
    else
    {
        sprintf(GAM_PC_g_szRestoreTitle, "%s - Restoring data...", "Rayman III");
        strcpy(Erm_g_szQuitText, "or press ESC to quit Rayman 3.");
        strcpy(Erm_g_szQuitButton, "QUIT");
        sprintf(GAM_PC_g_szPauseTitle, "%s - Pause", "Rayman III");
        strcpy(GAM_PC_g_szRestoreText, "Restoring data ...");
    }

    GAM_PC_g_hSemDraw = CreateSemaphore(NULL, 1, 1, "DRAWSEM");
    if (hPrevInstance)
        return -1;

    hLibrary = LoadLibrary("dpnhpast.dll");
    if (hLibrary == NULL)
    {
        if (!stricmp(szLanguage, "French"))
        {
            MessageBox(NULL, "Vérifiez votre version de DirectX. La version 8.1 minimum est nécessaire.", "Erreur Rayman 3 ", MB_ICONHAND);
            return -1;
        }
        else if (!stricmp(szLanguage, "Spanish"))
        {
            MessageBox(NULL, "Comprueba tu versión de DirectX. Se necesita la versión 8.1 o superior.", "Rayman 3", MB_ICONHAND);
            return -1;
        }
        else if (!stricmp(szLanguage, "Italian"))
        {
            MessageBox(NULL, "Controlla la tua versione di DirectX. È necessaria la versione 8.1 o superiore.", "Rayman 3", MB_ICONHAND);
            return -1;
        }
        else if (!stricmp(szLanguage, "German"))
        {
            MessageBox(NULL, "Überprüfen Sie, welche DirectX-Version auf Ihrem PC derzeit installiert ist. Sie benötigen DirectX 8.1 oder höher.", "Rayman 3", MB_ICONHAND);
            return -1;
        }
        else
        {
            MessageBox(NULL, "Check your version of DirectX. Version 8.1 or higher is required.", "Rayman 3 Error", MB_ICONHAND);
            return -1;
        }
    }
    FreeLibrary(hLibrary);

    CreateMutex(NULL, TRUE, GAM_PC_g_szMutexName);
    if (GetLastError() == ERROR_ALREADY_EXISTS)
        return -1;

    GetWindowsDirectory(szIniPath, MAX_PATH);
    strcat(szIniPath, "/UbiSoft/Ubi.ini");
    GetPrivateProfileString("Rayman3", "Adapter", "", szAdapter, 255, szIniPath);
    GetPrivateProfileString("Rayman3", "Identifier", "", szIdentifier, 255, szIniPath);
    GetPrivateProfileString("Rayman3", "Gli_Mode", "", szGliMode, 255, szIniPath);
    if (szAdapter[0] == 0 || szIdentifier[0] == 0 || szGliMode[0] == 0)
    {
        sprintf(szPath, "Please run the %s setup.", "Rayman III");
        sprintf(szSetup, "%s not initialized.", "Rayman III");
        Erm_fn_iMessageBox(szPath, szSetup, 0);
        exit(-1);
    }
    GAM_PC_g_bFullScreen = szGliMode[0] != '0';
    GAM_PC_g_hInstance = hInstance;
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &hThread, THREAD_ALL_ACCESS, FALSE, 0);
    GAM_PC_g_hMainThread = hThread;
    strcpy(GAM_g_szCmdLine, p_szCmdLine);
    SetErrorMode(SEM_FAILCRITICALERRORS);
    if (strstr(p_szCmdLine, "-cc"))
        return 0;

    fn_v_EngMain_ModuleInit();
    if (!GAM_fn_bCreateMainWindow(hInstance, iShowCmd, GAM_PC_g_bFullScreen))
        return -1;
    GAM_fn_vActivateClipCursor();
    GAM_fn_vClipCursor();
    fn_vCreateOneTrameThread();
    GLI_xInitGli();
    GetWindowRect(GetDesktopWindow(), &stRect);
    MoveWindow(g_hWnd, (stRect.right - (long)GLI_fn_lDisplayModeWidth()) / 2, (stRect.bottom - (long)GLI_fn_lDisplayModeHeight()) / 2,
               GLI_fn_lDisplayModeWidth() + 12, GLI_fn_lDisplayModeHeight() + 32, TRUE);
    fn_vClearMainDisplayScreen();
    SystemParametersInfo(SPI_GETSCREENSAVEACTIVE, 0, &bScreenSaverActive, 0);
    SystemParametersInfo(SPI_SETSCREENSAVEACTIVE, 0, NULL, 0);
    ShowCursor(FALSE);
    bScreenSaverRunning = 0;
    SystemParametersInfo(SPI_SCREENSAVERRUNNING, TRUE, &bScreenSaverRunning, 0);
    GAM_PC_g_bApplicationRunning = 1;
    fn_v_EngMain_MainLoop();
    GLI_vReleaseDynamicBuffers();
    MOR_fn_vRemoveAllMorphedObjects();
    fn_vLastDeinitMorphTaskList();
    VIG_fn_vFreeVignette();
    GLI_vReleaseAllD3DTextures();
    GLI_vCloseGli();
    bScreenSaverRunning = 0;
    SystemParametersInfo(SPI_SCREENSAVERRUNNING, FALSE, &bScreenSaverRunning, 0);
    ShowCursor(TRUE);
    SystemParametersInfo(SPI_SETSCREENSAVEACTIVE, bScreenSaverActive, NULL, 0);
    CloseHandle(hThread);
    return 0;
}

BOOL GAM_fn_bCreateMainWindow(HINSTANCE hInstance, int iShowCmd, BOOL bFullScreen)
{
    WNDCLASS stWndClass;
    HWND hWnd;
    int iWidth;
    int iHeight;

    GAM_PC_g_bMainWindowCreated = 1;
    stWndClass.style = CS_BYTEALIGNCLIENT | CS_BYTEALIGNWINDOW | CS_HREDRAW | CS_VREDRAW;
    stWndClass.lpfnWndProc = GAM_fn_WndProc;
    stWndClass.cbClsExtra = 0;
    stWndClass.cbWndExtra = 0;
    stWndClass.hInstance = hInstance;
    stWndClass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(101));
    stWndClass.hCursor = LoadCursor(NULL, IDC_ARROW);
    stWndClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    stWndClass.lpszMenuName = NULL;
    stWndClass.lpszClassName = GAM_PC_g_szWindowTitle;
    if (!RegisterClass(&stWndClass))
        return 0;

    if (bFullScreen)
        hWnd = CreateWindow(GAM_PC_g_szWindowTitle, GAM_PC_g_szWindowTitle, WS_POPUP | WS_VISIBLE | WS_MAXIMIZE, 0, 0, 320, 240, NULL, NULL, hInstance, NULL);
    else
    {
        iWidth = 320 + 2 * GetSystemMetrics(SM_CXFRAME);
        iHeight = 240 + 2 * GetSystemMetrics(SM_CYFRAME) + GetSystemMetrics(SM_CYCAPTION);
        hWnd = CreateWindow(GAM_PC_g_szWindowTitle, GAM_PC_g_szWindowTitle, WS_POPUP | WS_VISIBLE | WS_OVERLAPPEDWINDOW, 1, 1, iWidth, iHeight, NULL, NULL, hInstance, NULL);
    }
    GAM_PC_g_hMessageBoxWindow = hWnd;
    if (hWnd == NULL)
        return 0;

    g_hWnd = hWnd;
    SetWindowText(hWnd, "Rayman III");
    if (bFullScreen)
    {
        ShowWindow(hWnd, SW_SHOWMAXIMIZED);
        SetWindowPos(hWnd, NULL, 0, 0, 0, 0, SWP_SHOWWINDOW | SWP_NOMOVE | SWP_NOSIZE);
    }
    else
    {
        ShowWindow(hWnd, SW_SHOWNORMAL);
        SetWindowPos(hWnd, NULL, 0, 0, 0, 0, SWP_SHOWWINDOW | SWP_NOMOVE | SWP_NOSIZE);
    }
    EnableWindow(hWnd, TRUE);
    SetFocus(hWnd);
    UpdateWindow(hWnd);
    SetForegroundWindow(hWnd);
    while (GetFocus() != hWnd)
    {
        SetWindowPos(hWnd, NULL, 0, 0, 0, 0, SWP_SHOWWINDOW | SWP_NOMOVE | SWP_NOSIZE);
        EnableWindow(hWnd, TRUE);
        SetFocus(hWnd);
        UpdateWindow(hWnd);
        SetForegroundWindow(hWnd);
    }
    Erm_fn_vSetWndHdl4Request(hWnd);
    GAM_fn_hLoadRestoreBitmap(hWnd);
    GAM_PC_g_bMainWindowCreated = 1;
    return fn_bCreateMainDisplayScreen();
}

BOOL fn_bCreateMainDisplayScreen(void)
{
    struct GLD_tdstDeviceAttributes_ stDevAttrib;
    struct GLD_tdstViewportAttributes_ stVpAttrib;
    RECT rect;

    if (!FUN_00485bd0())
        exit(-1);
    if (!FUN_00485bd0())
        exit(-1);

    GAM_fn_vSetDisplaySize(GLI_fn_lDisplayModeWidth(), GLI_fn_lDisplayModeHeight());
    GetClientRect(g_hWnd, &rect);

    stDevAttrib.bFullScreen = 1;
    stDevAttrib.dwFullScreenModeX = GAM_PC_fn_ulGetDisplayWidth();
    stDevAttrib.dwFullScreenModeY = GAM_PC_fn_ulGetDisplayHeight();
    stDevAttrib.dwFullScreenModeBpp = 16;
    stDevAttrib.hFullScreenModeWnd = (int)g_hWnd;
    stDevAttrib.hNormalModeWnd = (int)g_hWnd;
    stDevAttrib.uiTypeDriver = 10;

    if (GLD_bCreateDevice(&stDevAttrib, &g_h_AllCm_MainDisplayDevice))
    {
        stVpAttrib.dwClipRightInPerMille = 1000;
        stVpAttrib.dwClipBottomInPerMille = 1000;
        stVpAttrib.dwClipLeftInPerMille = 0;
        stVpAttrib.dwClipTopInPerMille = 0;
        stVpAttrib.dwWidthInPercent = 100;
        stVpAttrib.dwHeightInPercent = 100;
        stVpAttrib.iOffsetPosX = 0;
        stVpAttrib.iOffsetPosY = 0;

        if (GLD_bCreateViewport(g_h_AllCm_MainDisplayDevice, &stVpAttrib, &g_h_AllCm_MainDisplayViewPort)
            && GLD_bGiveSpecificAttributesToViewport(g_h_AllCm_MainDisplayDevice, g_h_AllCm_MainDisplayViewPort, &g_st_AllCm_Attributes3D))
        {
            if (g_st_AllCm_Attributes3D.p_stCam != 0)
                GLI_xAdjustCameraToViewport(g_h_AllCm_MainDisplayDevice, g_h_AllCm_MainDisplayViewPort, (struct GLI_tdstCamera_*)g_st_AllCm_Attributes3D.p_stCam);
            return 1;
        }
    }
    return 0;
}

HBITMAP GAM_fn_hLoadRestoreBitmap(HWND hWnd)
{
    if (GAM_PC_g_hRestoreBitmap == NULL)
        GAM_PC_g_hRestoreBitmap = LoadBitmap(GAM_PC_g_hInstance, MAKEINTRESOURCE(129));
    return GAM_PC_g_hRestoreBitmap;
}

void GAM_fn_vDrawRestoreScreen(HWND hWnd)
{
    PAINTSTRUCT stPaint;
    BITMAP stBitmap;
    RECT stRect;
    HDC hDC;
    HDC hMemDC;
    HGDIOBJ hOldBitmap;

    hDC = BeginPaint(hWnd, &stPaint);
    hMemDC = CreateCompatibleDC(NULL);
    hOldBitmap = SelectObject(hMemDC, GAM_PC_g_hRestoreBitmap);
    GetObject(GAM_PC_g_hRestoreBitmap, sizeof(BITMAP), &stBitmap);
    stRect.left = 0;
    stRect.right = GLI_fn_lDisplayModeWidth();
    stRect.top = 0;
    stRect.bottom = GLI_fn_lDisplayModeHeight();
    BitBlt(hDC, GLI_fn_lDisplayModeWidth() / 2 - 160, GLI_fn_lDisplayModeHeight() / 2 - 120, stBitmap.bmWidth, stBitmap.bmHeight, hMemDC, 0, 0, SRCCOPY);
    SetTextColor(hDC, RGB(255, 0, 0));
    DrawText(hDC, GAM_PC_g_szRestoreText, -1, &stRect, DT_CENTER);
    SelectObject(hMemDC, hOldBitmap);
    DeleteDC(hMemDC);
    EndPaint(hWnd, &stPaint);
}

void GAM_fn_vTreatMessages(void)
{
    MSG stMsg;
    BOOL bMessage;

    bMessage = PeekMessage(&stMsg, NULL, 0, 0, PM_REMOVE);
    while (bMessage)
    {
        TranslateMessage(&stMsg);
        DispatchMessage(&stMsg);
        bMessage = PeekMessage(&stMsg, NULL, 0, 0, PM_REMOVE);
        if (!GAM_PC_g_bApplicationActive && !GAM_PC_g_bApplicationRunning)
            Sleep(0);
    }
}
extern int GAM_PC_g_bQuitApplication;
LRESULT CALLBACK GAM_fn_WndProc(HWND hWnd, UINT uiMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uiMsg)
    {
    case WM_ACTIVATEAPP:
        GAM_PC_g_bApplicationActive = wParam;
        break;
    case WM_CLOSE:
        GAM_fn_vUnclipCursor();
        GAM_PC_g_bQuitApplication = 1;
        if (GAM_PC_g_hSemDraw)
            CloseHandle(GAM_PC_g_hSemDraw);
        GAM_PC_g_hSemDraw = NULL;
        PostQuitMessage(0);
        return 0;
    case WM_SETCURSOR:
        if (GAM_PC_g_bApplicationActive && GAM_PC_g_bApplicationRunning && GAM_PC_g_bFullScreen)
        {
            GAM_fn_vClipCursor();
            return 1;
        }
        break;
    case WM_SYSCOMMAND:
        switch (wParam)
        {
        case SC_SIZE:
        case SC_MOVE:
        case SC_MAXIMIZE:
        case SC_KEYMENU:
        case SC_MONITORPOWER:
            if (GAM_PC_g_bFullScreen)
                return 1;
            break;
        }
        break;
    case WM_NCHITTEST:
        if (GAM_PC_g_bFullScreen)
            return 1;
        break;
    }
    return DefWindowProc(hWnd, uiMsg, wParam, lParam);
}
