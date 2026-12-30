/* run.c : starts the game beside the user's work (tools/ref/run.py builds and calls it)
 *
 * RUN_DLL: loaded into the game before it starts. It replaces entries of the game's import table, so the same file serves our
 *          build and the retail program: the Windows folder is the game's own, the registry says "complete installation", the
 *          mouse, the focus and the screen saver stay the user's, message boxes and faults go to PROGRAM.log, pictures to PROGRAM_FRAME.bmp.
 * else:    run.exe SECONDS DLL PROGRAM: starts it, ends it after SECONDS. */
#define _WIN32_WINNT 0x0500
#include <windows.h>
#include <tlhelp32.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef RUN_DLL

static char gs_szFolder[MAX_PATH], gs_szProgram[MAX_PATH];     /* the program without .exe */
static CRITICAL_SECTION gs_stLock;
static DWORD gs_dwStart;
static long gs_lFrame, gs_lShotEvery, gs_lFaults, gs_lMissing;
static DWORD gs_dwWatch;             /* R3_WATCH: every write to these four bytes by the main thread is logged */
static long gs_lWrites;
static DWORD gs_dwTextLow, gs_dwTextHigh;

static void fn_vLog(const char *szFormat, ...)
{
    char szPath[MAX_PATH + 16];
    FILE *pFile;
    va_list pArgs;

    EnterCriticalSection(&gs_stLock);
    sprintf(szPath, "%s.log", gs_szProgram);
    pFile = fopen(szPath, "a");
    if (pFile)
    {
        fprintf(pFile, "%7lu f%ld ", GetTickCount() - gs_dwStart, gs_lFrame);
        va_start(pArgs, szFormat);
        vfprintf(pFile, szFormat, pArgs);
        va_end(pArgs);
        fprintf(pFile, "\n");
        fclose(pFile);
    }
    LeaveCriticalSection(&gs_stLock);
}

/* the return addresses on a stack: every value that points behind a call in the program */
static void fn_vLogStack(DWORD *p_dwStack)
{
    char szLine[1024];
    int i, n = 0;

    szLine[0] = 0;
    for (i = 0; i < 1500 && n < 40 && !IsBadReadPtr(p_dwStack + i, 4); i++)
    {
        BYTE *p = (BYTE *)p_dwStack[i];
        if ((DWORD)p < gs_dwTextLow + 8 || (DWORD)p >= gs_dwTextHigh)
            continue;
        if (p[-5] == 0xE8 || (p[-6] == 0xFF && p[-5] == 0x15) || (p[-2] == 0xFF && (p[-1] & 0x38) == 0x10) || (p[-3] == 0xFF && (p[-2] & 0x38) == 0x10))
        {
            sprintf(szLine + strlen(szLine), " %08lx", (DWORD)p);
            n++;
        }
    }
    fn_vLog("stack%s", szLine);
}

static LONG WINAPI fn_lFault(EXCEPTION_POINTERS *p)
{
    EXCEPTION_RECORD *e = p->ExceptionRecord;
    CONTEXT *c = p->ContextRecord;

    if (e->ExceptionCode == EXCEPTION_SINGLE_STEP && gs_dwWatch)
    {
        if (InterlockedIncrement(&gs_lWrites) <= 40)
        {
            fn_vLog("WATCH stack %08lx wrote %08lx", c->Eip, *(DWORD *)gs_dwWatch);
            fn_vLogStack((DWORD *)c->Esp);
        }
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if ((e->ExceptionCode & 0xF0000000) != 0xC0000000 && e->ExceptionCode != EXCEPTION_BREAKPOINT)
        return EXCEPTION_CONTINUE_SEARCH;
    if (InterlockedIncrement(&gs_lFaults) <= 10)
    {
        fn_vLog("FAULT %08lx at %08lx (%s %08lx) eax %08lx ebx %08lx ecx %08lx edx %08lx esi %08lx edi %08lx ebp %08lx esp %08lx",
                e->ExceptionCode, c->Eip, e->NumberParameters ? e->ExceptionInformation[0] ? "write" : "read" : "-",
                e->NumberParameters > 1 ? e->ExceptionInformation[1] : 0, c->Eax, c->Ebx, c->Ecx, c->Edx, c->Esi, c->Edi, c->Ebp, c->Esp);
        fn_vLogStack((DWORD *)c->Esp);
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

/* where every thread stands R3_WHERE seconds after the start; nothing is written while a thread is stopped, it may own a lock */
static DWORD gs_a_dwStack[1500];
static DWORD WINAPI fn_dwWhere(void *pvSeconds)
{
    HANDLE (WINAPI *pfnOpen)(DWORD, BOOL, DWORD) = (HANDLE (WINAPI *)(DWORD, BOOL, DWORD))GetProcAddress(GetModuleHandleA("kernel32"), "OpenThread");
    HANDLE hSnap, hThread;
    THREADENTRY32 t;
    CONTEXT c;
    DWORD dwDone;
    int i;

    Sleep((DWORD)pvSeconds * 1000);
    hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    t.dwSize = sizeof(t);
    for (i = Thread32First(hSnap, &t); i; i = Thread32Next(hSnap, &t))
    {
        if (t.th32OwnerProcessID != GetCurrentProcessId() || t.th32ThreadID == GetCurrentThreadId())
            continue;
        hThread = pfnOpen(THREAD_ALL_ACCESS, FALSE, t.th32ThreadID);
        memset(gs_a_dwStack, 0, sizeof(gs_a_dwStack));
        c.ContextFlags = CONTEXT_CONTROL;
        SuspendThread(hThread);
        GetThreadContext(hThread, &c);
        for (i = sizeof(gs_a_dwStack); i > 0 && !ReadProcessMemory(GetCurrentProcess(), (void *)c.Esp, gs_a_dwStack, i, &dwDone); i -= 256)
            ;
        ResumeThread(hThread);
        CloseHandle(hThread);
        fn_vLog("thread %lu stands at stack %08lx", t.th32ThreadID, c.Eip);
        fn_vLogStack(gs_a_dwStack);
    }
    return 0;
}

/* ---- pictures ---- */

typedef HRESULT (WINAPI *tdfnPresent)(void *, const RECT *, const RECT *, HWND, const void *);
typedef HRESULT (WINAPI *tdfnCreateDevice)(void *, UINT, DWORD, HWND, DWORD, DWORD *, void **);
static tdfnPresent gs_pfnPresent;
static tdfnCreateDevice gs_pfnCreateDevice;
#define M_Method(pObject, lIndex) ((*(void ***)(pObject))[lIndex])

static void *fn_pvPatch(void **p_pvSlot, void *pvNew)
{
    DWORD dwOld;
    void *pvOld = *p_pvSlot;

    VirtualProtect(p_pvSlot, 4, PAGE_EXECUTE_READWRITE, &dwOld);
    *p_pvSlot = pvNew;
    VirtualProtect(p_pvSlot, 4, dwOld, &dwOld);
    return pvOld;
}

static void fn_vShot(void *pDevice)
{
    struct { DWORD dwFormat, dwType, dwUsage, dwPool; UINT uiSize; DWORD dwMulti; UINT uiWidth, uiHeight; } d;
    struct { INT iPitch; BYTE *pBits; } r;
    void *pBack = NULL, *pCopy = NULL;
    char szPath[MAX_PATH + 32];
    BITMAPFILEHEADER f;
    BITMAPINFOHEADER h;
    FILE *pFile;
    UINT y;

    if (((HRESULT (WINAPI *)(void *, UINT, DWORD, void **))M_Method(pDevice, 16))(pDevice, 0, 0, &pBack) < 0)
        return;
    ((HRESULT (WINAPI *)(void *, void *))M_Method(pBack, 8))(pBack, &d);
    if (((HRESULT (WINAPI *)(void *, UINT, UINT, DWORD, void **))M_Method(pDevice, 27))(pDevice, d.uiWidth, d.uiHeight, d.dwFormat, &pCopy) >= 0)
    {
        ((HRESULT (WINAPI *)(void *, void *, void *, UINT, void *, void *))M_Method(pDevice, 28))(pDevice, pBack, NULL, 0, pCopy, NULL);
        if ((d.dwFormat == 21 || d.dwFormat == 22) && ((HRESULT (WINAPI *)(void *, void *, void *, DWORD))M_Method(pCopy, 9))(pCopy, &r, NULL, 0x10) >= 0)
        {
            sprintf(szPath, "%s_%05ld.bmp", gs_szProgram, gs_lFrame);
            memset(&f, 0, sizeof(f));
            memset(&h, 0, sizeof(h));
            f.bfType = 0x4D42;
            f.bfOffBits = sizeof(f) + sizeof(h);
            f.bfSize = f.bfOffBits + d.uiWidth * d.uiHeight * 4;
            h.biSize = sizeof(h);
            h.biWidth = d.uiWidth;
            h.biHeight = -(LONG)d.uiHeight;
            h.biPlanes = 1;
            h.biBitCount = 32;
            pFile = fopen(szPath, "wb");
            if (pFile)
            {
                fwrite(&f, sizeof(f), 1, pFile);
                fwrite(&h, sizeof(h), 1, pFile);
                for (y = 0; y < d.uiHeight; y++)
                    fwrite(r.pBits + y * r.iPitch, 4, d.uiWidth, pFile);
                fclose(pFile);
            }
            ((HRESULT (WINAPI *)(void *))M_Method(pCopy, 10))(pCopy);
        }
        ((ULONG (WINAPI *)(void *))M_Method(pCopy, 2))(pCopy);
    }
    ((ULONG (WINAPI *)(void *))M_Method(pBack, 2))(pBack);
}

static HRESULT WINAPI h_Present(void *pDevice, const RECT *a, const RECT *b, HWND hWnd, const void *c)
{
    static HRESULT hrLast;
    HRESULT hr;

    gs_lFrame++;
    if (gs_lShotEvery && gs_lFrame % gs_lShotEvery == 0)
        fn_vShot(pDevice);
    hr = gs_pfnPresent(pDevice, a, b, hWnd, c);
    if (hr != hrLast)
        fn_vLog("Present %08lx", hr);
    hrLast = hr;
    return hr;
}

static HRESULT WINAPI h_CreateDevice(void *pD3D, UINT uiAdapter, DWORD dwType, HWND hWnd, DWORD dwFlags, DWORD *p, void **ppDevice)
{
    HRESULT hr = gs_pfnCreateDevice(pD3D, uiAdapter, dwType, hWnd, dwFlags, p, ppDevice);

    fn_vLog("CreateDevice %lux%lu format %lu windowed %lu flags %lx -> %08lx", p[0], p[1], p[2], p[7], dwFlags, hr);
    if (hr >= 0 && M_Method(*ppDevice, 15) != (void *)h_Present)
        gs_pfnPresent = (tdfnPresent)fn_pvPatch(&M_Method(*ppDevice, 15), h_Present);
    return hr;
}

static BOOL gs_bVisible;
static void fn_vMute(void);
static void *(WINAPI *o_Direct3DCreate8)(UINT);
static void *WINAPI h_Direct3DCreate8(UINT uiVersion)
{
    void *p = o_Direct3DCreate8(uiVersion);

    fn_vLog("Direct3DCreate8 %p", p);
    if (!gs_bVisible)
        fn_vMute();
    if (p && M_Method(p, 15) != (void *)h_CreateDevice)
        gs_pfnCreateDevice = (tdfnCreateDevice)fn_pvPatch(&M_Method(p, 15), h_CreateDevice);
    return p;
}

/* ---- what belongs to the user or to the installation ---- */

static UINT WINAPI h_GetWindowsDirectoryA(char *szPath, UINT uiSize)
{
    lstrcpynA(szPath, gs_szFolder, uiSize);
    return strlen(gs_szFolder);
}

static int WINAPI h_MessageBoxA(HWND hWnd, const char *szText, const char *szTitle, UINT uiType)
{
    DWORD dwMark;

    fn_vLog("MESSAGE [%s] %s", szTitle ? szTitle : "", szText ? szText : "");
    fn_vLogStack(&dwMark);
    switch (uiType & 0xF)
    {
    case MB_ABORTRETRYIGNORE: return IDABORT;
    case MB_YESNO:            return IDNO;
    case MB_OK:               return IDOK;
    }
    return IDCANCEL;
}

static BOOL WINAPI h_ClipCursor(const RECT *p) { return TRUE; }
static BOOL WINAPI h_SetCursorPos(int x, int y) { return TRUE; }
static BOOL WINAPI h_SetForegroundWindow(HWND hWnd) { return TRUE; }
/* The window exists but is never shown (Direct3D 8 makes no device on another desktop), and never gets the focus. The game waits
 * in a loop until it has it, so it is told so. R3_VISIBLE: an ordinary window. */
static BOOL gs_bVisible;
static HWND gs_hFocus;
static HWND WINAPI h_CreateWindowExA(DWORD dwEx, const char *a, const char *b, DWORD dwStyle, int x, int y, int w, int h, HWND c, HMENU d, HINSTANCE e, void *f)
{
    HWND hWnd;

    if (!gs_bVisible)
    {
        dwStyle &= ~(WS_VISIBLE | WS_MAXIMIZE);
        dwEx |= WS_EX_TOOLWINDOW | 0x08000000;      /* WS_EX_NOACTIVATE */
    }
    hWnd = CreateWindowExA(dwEx, a, b, dwStyle, x, y, w, h, c, d, e, f);
    if (hWnd && !gs_bVisible)
        SendMessageA(hWnd, WM_ACTIVATEAPP, TRUE, 0);        /* else the game rests like a minimized one */
    return hWnd;
}
/* The user's keys are not for a hidden game. R3_SKIP: the space bar, which ends a video, is always down */
static BOOL gs_bSkip;
static SHORT WINAPI h_GetAsyncKeyState(int iKey) { return gs_bSkip && iKey == VK_SPACE ? (SHORT)0x8000 : gs_bVisible ? GetAsyncKeyState(iKey) : 0; }
static SHORT WINAPI h_GetKeyState(int iKey) { return gs_bVisible ? GetKeyState(iKey) : 0; }
/* the volume of this program alone */
static void fn_vMute(void)
{
    UINT (WINAPI *pfn)(UINT, DWORD) = (UINT (WINAPI *)(UINT, DWORD))GetProcAddress(LoadLibraryA("winmm.dll"), "waveOutSetVolume");

    fn_vLog("mute %u", pfn ? pfn(0, 0) : 99);
}
static BOOL WINAPI h_ShowWindow(HWND hWnd, int i) { return gs_bVisible ? ShowWindow(hWnd, i) : TRUE; }
static BOOL WINAPI h_SetWindowPos(HWND hWnd, HWND a, int x, int y, int w, int h, UINT uiFlags)
{
    return SetWindowPos(hWnd, a, x, y, w, h, gs_bVisible ? uiFlags : (uiFlags & ~SWP_SHOWWINDOW) | SWP_NOACTIVATE | SWP_NOZORDER);
}
static HWND WINAPI h_SetFocus(HWND hWnd)
{
    HWND hOld = gs_hFocus;

    gs_hFocus = hWnd;
    if (gs_bVisible)
        SetFocus(hWnd);
    return hOld;
}
static HWND WINAPI h_GetFocus(void) { return gs_hFocus; }
static BOOL WINAPI h_SystemParametersInfoA(UINT a, UINT b, void *p, UINT c)
{
    if (p && (a == SPI_GETSCREENSAVEACTIVE || a == SPI_SCREENSAVERRUNNING))
        *(BOOL *)p = FALSE;
    return TRUE;
}

static HINSTANCE WINAPI h_ShellExecuteA(HWND h, const char *a, const char *szFile, const char *b, const char *c, int i)
{
    fn_vLog("refused: open %s", szFile);
    return (HINSTANCE)2;
}

static UINT WINAPI h_WinExec(const char *sz, UINT u)
{
    fn_vLog("refused: run %s", sz);
    return 2;
}

static BOOL WINAPI h_CreateProcessA(const char *a, char *b, void *c, void *d, BOOL e, DWORD f, void *g, const char *h, void *i, void *j)
{
    fn_vLog("refused: start %s %s", a ? a : "", b ? b : "");
    SetLastError(ERROR_ACCESS_DENIED);
    return FALSE;
}

#define C_hGameKey ((HKEY)0x00523300)
static LONG (WINAPI *o_RegOpenKeyExA)(HKEY, const char *, DWORD, REGSAM, HKEY *);
static LONG WINAPI h_RegOpenKeyExA(HKEY hKey, const char *szKey, DWORD a, REGSAM b, HKEY *p_hKey)
{
    if (szKey && !lstrcmpiA(szKey, "SOFTWARE\\UBI SOFT\\RAYMAN 3"))
    {
        *p_hKey = C_hGameKey;
        return ERROR_SUCCESS;
    }
    return o_RegOpenKeyExA(hKey, szKey, a, b, p_hKey);
}

static LONG (WINAPI *o_RegQueryValueExA)(HKEY, const char *, DWORD *, DWORD *, BYTE *, DWORD *);
static LONG WINAPI h_RegQueryValueExA(HKEY hKey, const char *szName, DWORD *a, DWORD *b, BYTE *c, DWORD *d)
{
    if (hKey == C_hGameKey)
        return lstrcmpiA(szName, "CompleteInstall") ? ERROR_FILE_NOT_FOUND : ERROR_SUCCESS;
    return o_RegQueryValueExA(hKey, szName, a, b, c, d);
}

static LONG (WINAPI *o_RegCloseKey)(HKEY);
static LONG WINAPI h_RegCloseKey(HKEY hKey) { return hKey == C_hGameKey ? ERROR_SUCCESS : o_RegCloseKey(hKey); }

/* ---- what the program does ---- */

/* the game loads a part of DirectPlay only to see whether DirectX is 8.1; Windows would offer the user to install it */
static HMODULE (WINAPI *o_LoadLibraryA)(const char *);
static HMODULE WINAPI h_LoadLibraryA(const char *szName)
{
    HMODULE h = o_LoadLibraryA(lstrcmpiA(szName, "dpnhpast.dll") ? szName : "kernel32.dll");

    fn_vLog("library %s %p", szName, h);
    return h;
}

/* without their names, so that two programs run side by side */
static HANDLE WINAPI h_CreateMutexA(SECURITY_ATTRIBUTES *a, BOOL b, const char *sz) { return CreateMutexA(a, b, NULL); }
static HANDLE WINAPI h_CreateSemaphoreA(SECURITY_ATTRIBUTES *a, LONG b, LONG c, const char *sz) { return CreateSemaphoreA(a, b, c, NULL); }

static HANDLE (WINAPI *o_CreateFileA)(const char *, DWORD, DWORD, void *, DWORD, DWORD, HANDLE);
static HANDLE WINAPI h_CreateFileA(const char *szName, DWORD dwAccess, DWORD b, void *c, DWORD d, DWORD e, HANDLE f)
{
    HANDLE h = o_CreateFileA(szName, dwAccess, b, c, d, e, f);
    DWORD dwError = GetLastError();

    if (h == INVALID_HANDLE_VALUE)
    {
        if (InterlockedIncrement(&gs_lMissing) <= 60)
            fn_vLog("no file %s (%lu)", szName, dwError);
    }
    else
        fn_vLog("%s %s", dwAccess & GENERIC_WRITE ? "write" : "read", szName);
    SetLastError(dwError);
    return h;
}

static void (WINAPI *o_ExitProcess)(UINT);
static void WINAPI h_ExitProcess(UINT uiCode)
{
    DWORD dwMark;

    fn_vLog("exit %d", uiCode);
    fn_vLogStack(&dwMark);
    o_ExitProcess(uiCode);
}

static void WINAPI h_OutputDebugStringA(const char *sz) { fn_vLog("debug %s", sz); }

static struct { const char *szName; void *pvNew; void **p_pvOld; } gs_a_stHook[] =
{
    { "GetWindowsDirectoryA", h_GetWindowsDirectoryA }, { "MessageBoxA", h_MessageBoxA }, { "ClipCursor", h_ClipCursor },
    { "CreateWindowExA", h_CreateWindowExA }, { "ShowWindow", h_ShowWindow }, { "SetWindowPos", h_SetWindowPos },
    { "GetAsyncKeyState", h_GetAsyncKeyState }, { "GetKeyState", h_GetKeyState }, { "SetFocus", h_SetFocus }, { "GetFocus", h_GetFocus }, { "SetCursorPos", h_SetCursorPos }, { "SetForegroundWindow", h_SetForegroundWindow },
    { "SystemParametersInfoA", h_SystemParametersInfoA }, { "ShellExecuteA", h_ShellExecuteA }, { "WinExec", h_WinExec },
    { "CreateProcessA", h_CreateProcessA }, { "OutputDebugStringA", h_OutputDebugStringA },
    { "RegOpenKeyExA", h_RegOpenKeyExA, (void **)&o_RegOpenKeyExA },
    { "RegQueryValueExA", h_RegQueryValueExA, (void **)&o_RegQueryValueExA },
    { "RegCloseKey", h_RegCloseKey, (void **)&o_RegCloseKey }, { "CreateFileA", h_CreateFileA, (void **)&o_CreateFileA },
    { "LoadLibraryA", h_LoadLibraryA, (void **)&o_LoadLibraryA }, { "CreateMutexA", h_CreateMutexA },
    { "CreateSemaphoreA", h_CreateSemaphoreA }, { "ExitProcess", h_ExitProcess, (void **)&o_ExitProcess }, { "Direct3DCreate8", h_Direct3DCreate8, (void **)&o_Direct3DCreate8 }
};

static void fn_vInstall(void)
{
    BYTE *pBase = (BYTE *)GetModuleHandleA(NULL);
    IMAGE_NT_HEADERS *pNt = (IMAGE_NT_HEADERS *)(pBase + ((IMAGE_DOS_HEADER *)pBase)->e_lfanew);
    IMAGE_IMPORT_DESCRIPTOR *pImport = (IMAGE_IMPORT_DESCRIPTOR *)(pBase + pNt->OptionalHeader.DataDirectory[1].VirtualAddress);
    IMAGE_SECTION_HEADER *pSection = IMAGE_FIRST_SECTION(pNt);
    void *(WINAPI *pfnAdd)(ULONG, void *) = (void *(WINAPI *)(ULONG, void *))GetProcAddress(GetModuleHandleA("kernel32"), "AddVectoredExceptionHandler");
    int i, n = 0;

    gs_dwTextLow = (DWORD)pBase + pSection->VirtualAddress;
    gs_dwTextHigh = gs_dwTextLow + pSection->Misc.VirtualSize;
    for (; pImport->Name; pImport++)
    {
        DWORD *pName = (DWORD *)(pBase + (pImport->OriginalFirstThunk ? pImport->OriginalFirstThunk : pImport->FirstThunk));
        void **p_pvSlot = (void **)(pBase + pImport->FirstThunk);

        for (; *pName; pName++, p_pvSlot++)
        {
            if (*pName & 0x80000000)
                continue;
            for (i = 0; i < sizeof(gs_a_stHook) / sizeof(gs_a_stHook[0]); i++)
                if (!strcmp((char *)pBase + *pName + 2, gs_a_stHook[i].szName))
                {
                    void *pvOld = *p_pvSlot;
                    if (gs_a_stHook[i].p_pvOld)
                        *gs_a_stHook[i].p_pvOld = pvOld;
                    fn_pvPatch(p_pvSlot, gs_a_stHook[i].pvNew);
                    n++;
                }
        }
    }
    if (pfnAdd)
        pfnAdd(1, fn_lFault);
    fn_vLog("%d imports replaced, code %08lx-%08lx", n, gs_dwTextLow, gs_dwTextHigh);
}

BOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, void *pvUnused)
{
    char szValue[32];

    if (dwReason == DLL_PROCESS_ATTACH)
    {
        InitializeCriticalSection(&gs_stLock);
        gs_dwStart = GetTickCount();
        GetModuleFileNameA(NULL, gs_szFolder, MAX_PATH);
        strcpy(gs_szProgram, gs_szFolder);
        *strrchr(gs_szProgram, '.') = 0;
        *strrchr(gs_szFolder, '\\') = 0;
        if (GetEnvironmentVariableA("R3_SHOTS", szValue, sizeof(szValue)))
            gs_lShotEvery = atol(szValue);
        if (GetEnvironmentVariableA("R3_WATCH", szValue, sizeof(szValue)))
            gs_dwWatch = strtoul(szValue, NULL, 16);
        gs_bVisible = GetEnvironmentVariableA("R3_VISIBLE", szValue, sizeof(szValue)) != 0;
        gs_bSkip = GetEnvironmentVariableA("R3_SKIP", szValue, sizeof(szValue)) != 0;
        fn_vInstall();
        if (GetEnvironmentVariableA("R3_WHERE", szValue, sizeof(szValue)))
        {
            DWORD dwId;
            CloseHandle(CreateThread(NULL, 0, fn_dwWhere, (void *)atol(szValue), 0, &dwId));
        }
    }
    return TRUE;
}

#else

int main(int argc, char **argv)
{
    STARTUPINFOA stStart;
    PROCESS_INFORMATION stProcess;
    char szCommand[MAX_PATH + 4], szFolder[MAX_PATH];
    HANDLE hThread;
    void *pvRemote;
    DWORD dwDone, dwCode;

    if (argc < 4)
        return 2;
    memset(&stStart, 0, sizeof(stStart));
    stStart.cb = sizeof(stStart);
    sprintf(szCommand, "\"%s\"", argv[3]);
    strcpy(szFolder, argv[3]);
    *strrchr(szFolder, '\\') = 0;
    if (!CreateProcessA(argv[3], szCommand, NULL, NULL, FALSE, CREATE_SUSPENDED | IDLE_PRIORITY_CLASS, NULL, szFolder, &stStart, &stProcess))
    {
        printf("does not start: %lu\n", GetLastError());
        return 2;
    }
    pvRemote = VirtualAllocEx(stProcess.hProcess, NULL, MAX_PATH, MEM_COMMIT, PAGE_READWRITE);
    WriteProcessMemory(stProcess.hProcess, pvRemote, argv[2], strlen(argv[2]) + 1, &dwDone);
    hThread = CreateRemoteThread(stProcess.hProcess, NULL, 0, (LPTHREAD_START_ROUTINE)GetProcAddress(GetModuleHandleA("kernel32"), "LoadLibraryA"), pvRemote, 0, &dwDone);
    WaitForSingleObject(hThread, 20000);
    GetExitCodeThread(hThread, &dwCode);
    if (!dwCode || dwCode == STILL_ACTIVE)
    {
        printf("run.dll was not loaded\n");
        TerminateProcess(stProcess.hProcess, 1);
        return 2;
    }
    if (getenv("R3_WATCH"))
    {
        CONTEXT c;

        c.ContextFlags = CONTEXT_DEBUG_REGISTERS;
        GetThreadContext(stProcess.hThread, &c);
        c.Dr0 = strtoul(getenv("R3_WATCH"), NULL, 16);
        c.Dr7 = 0x000D0001;                                 /* four bytes, writes */
        SetThreadContext(stProcess.hThread, &c);
    }
    ResumeThread(stProcess.hThread);
    if (WaitForSingleObject(stProcess.hProcess, atol(argv[1]) * 1000) == WAIT_TIMEOUT)
    {
        TerminateProcess(stProcess.hProcess, 0);
        WaitForSingleObject(stProcess.hProcess, 5000);
        printf("still running after %s s, ended\n", argv[1]);
        return 0;
    }
    GetExitCodeProcess(stProcess.hProcess, &dwCode);
    printf("ended by itself, code %08lx\n", dwCode);
    return 1;
}

#endif
