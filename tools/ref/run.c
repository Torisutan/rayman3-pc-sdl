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

/* an address, and how it is written: as in the program's .map. The 32-bit programs stand where they were linked for, the 64-bit one anywhere */
#ifdef _WIN64
typedef unsigned __int64 tdxAddress;
#define C_xLinkedFor 0x140000000
#define M_Reg(Name) R##Name
#else
typedef DWORD tdxAddress;
#define M_Reg(Name) E##Name
#endif
static tdxAddress gs_xMoved;        /* by so much */
#define M_Shown(x) ((unsigned __int64)((tdxAddress)(x) - gs_xMoved))
#define F "%08I64x"

/* "ADDRESS,ADDRESS,..." of the .map: how many */
static int fn_iReadAddresses(const char *sz, tdxAddress *p, int iMax)
{
    unsigned __int64 x;
    int n = 0;

    while (n < iMax && sscanf(sz, "%I64x", &x) == 1)
    {
        p[n++] = (tdxAddress)x + gs_xMoved;
        sz = strchr(sz, ',');
        if (!sz++)
            break;
    }
    return n;
}

#ifdef RUN_DLL

static char gs_szFolder[MAX_PATH], gs_szProgram[MAX_PATH];     /* the program without .exe */
static CRITICAL_SECTION gs_stLock;
static DWORD gs_dwStart;
static long gs_lEnd;                /* R3_FRAMES: the program ends after so many pictures */
static long gs_lFrame, gs_lShotEvery, gs_lFaults, gs_lMissing;
static tdxAddress gs_xWatch;            /* R3_WATCH: every write to these four bytes by the main thread is logged */
static long gs_lWrites;
static tdxAddress gs_a_xCalled[3];      /* R3_CALLS: every call to these functions by the main thread, see fn_vLogCall, in PROGRAM.calls */
static FILE *gs_pCalls, *gs_pTrace;
static tdxAddress gs_xTextLow, gs_xTextHigh;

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
static void fn_vLogStack(void *pvStack)
{
    tdxAddress *p_xStack = (tdxAddress *)((tdxAddress)pvStack & ~(tdxAddress)(sizeof(tdxAddress) - 1));
    char szLine[1024];
    int i, n = 0;

    szLine[0] = 0;
    for (i = 0; i < 1500 && n < 40 && !IsBadReadPtr(p_xStack + i, sizeof(tdxAddress)); i++)
    {
        BYTE *p = (BYTE *)p_xStack[i];
        if ((tdxAddress)p < gs_xTextLow + 8 || (tdxAddress)p >= gs_xTextHigh)
            continue;
        if (p[-5] == 0xE8 || (p[-6] == 0xFF && p[-5] == 0x15) || (p[-2] == 0xFF && (p[-1] & 0x38) == 0x10) || (p[-3] == 0xFF && (p[-2] & 0x38) == 0x10))
        {
            sprintf(szLine + strlen(szLine), " " F, M_Shown(p));
            n++;
        }
    }
    fn_vLog("stack%s", szLine);
}

static __int64 fn_i64Look(int iStep);
static BYTE *gs_a_pRdtsc[8];
static int gs_iRdtsc;
static long gs_lTraceFirst = -1, gs_lTraceLast = -2;
/* the function, who called, six arguments, and for those that are addresses the sixteen floats there */
static void fn_vLogCall(CONTEXT *c)
{
    tdxAddress *p = (tdxAddress *)c->M_Reg(sp), a_x[7];
    int i, k;

    if (!gs_pCalls || (gs_lTraceFirst >= 0 && (gs_lFrame + 1 < gs_lTraceFirst || gs_lFrame + 1 > gs_lTraceLast)))
        return;
    memcpy(a_x, p, sizeof(a_x));
#ifdef _WIN64
    a_x[1] = c->Rcx, a_x[2] = c->Rdx, a_x[3] = c->R8, a_x[4] = c->R9;       /* numbers with a point are in xmm0 to xmm3, not shown */
#endif
    fprintf(gs_pCalls, "%ld " F " " F " esp=" F, gs_lFrame + 1, M_Shown(c->M_Reg(ip)), M_Shown(a_x[0]), (unsigned __int64)(tdxAddress)p);
    for (i = 1; i < 7; i++)
    {
        if (a_x[i] < 0x10000 || IsBadReadPtr((void *)a_x[i], 64) || (a_x[i] >= gs_xTextLow && a_x[i] < gs_xTextHigh))
            fprintf(gs_pCalls, " " F "=%.9g", (unsigned __int64)a_x[i], *(float *)&a_x[i]);
        else
        {
            fprintf(gs_pCalls, " {");
            for (k = 0; k < 16; k++)
                fprintf(gs_pCalls, k ? " %.9g" : "%.9g", ((float *)a_x[i])[k]);
            fprintf(gs_pCalls, "}");
        }
    }
    fprintf(gs_pCalls, "\n");
    fflush(gs_pCalls);
}

#define WATCH_NOW 0xE0525733
static BOOL gs_bWatching;
static LONG WINAPI fn_lFault(EXCEPTION_POINTERS *p)
{
    EXCEPTION_RECORD *e = p->ExceptionRecord;
    CONTEXT *c = p->ContextRecord;

    if (e->ExceptionCode == WATCH_NOW)      /* the thread's own debug registers can only be set from here */
    {
        if (e->NumberParameters == 1)       /* raised by the program itself while something is looked for: with the address */
            gs_xWatch = (tdxAddress)e->ExceptionInformation[0];
        gs_bWatching = TRUE;
        c->ContextFlags |= CONTEXT_DEBUG_REGISTERS;
        c->Dr0 = gs_xWatch;
        c->Dr7 |= 0x000D0001;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (e->ExceptionCode == EXCEPTION_BREAKPOINT)
    {
        int i;

        for (i = 0; i < gs_iRdtsc; i++)
            if (gs_a_pRdtsc[i] == (BYTE *)c->M_Reg(ip))
            {
                __int64 t = fn_i64Look(10) * 300;

                c->M_Reg(ax) = (DWORD)t;
                c->M_Reg(dx) = (DWORD)(t >> 32);
                c->M_Reg(ip) += 2;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
    }
    if (e->ExceptionCode == EXCEPTION_SINGLE_STEP && c->M_Reg(ip) && (c->M_Reg(ip) == gs_a_xCalled[0] || c->M_Reg(ip) == gs_a_xCalled[1] || c->M_Reg(ip) == gs_a_xCalled[2]))
    {
        fn_vLogCall(c);
        c->EFlags |= 0x10000;                               /* go on behind the breakpoint */
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (e->ExceptionCode == EXCEPTION_SINGLE_STEP && gs_xWatch)
    {
        if ((gs_lTraceFirst < 0 || (gs_lFrame + 1 >= gs_lTraceFirst && gs_lFrame + 1 <= gs_lTraceLast)) && InterlockedIncrement(&gs_lWrites) <= 400)
        {
            fn_vLog("WATCH stack " F " wrote %08lx", M_Shown(c->M_Reg(ip)), *(DWORD *)gs_xWatch);
            fn_vLogStack((void *)c->M_Reg(sp));
        }
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if ((e->ExceptionCode & 0xF0000000) != 0xC0000000 && e->ExceptionCode != EXCEPTION_BREAKPOINT)
        return EXCEPTION_CONTINUE_SEARCH;
    if (e->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && e->ExceptionInformation[1] >= 0x30000000 && e->ExceptionInformation[1] < 0x50000000 && GetModuleHandleA("clang_rt.asan_dynamic-i386"))
        return EXCEPTION_CONTINUE_SEARCH;                   /* AddressSanitizer fills its table in when it is first used */
    if (InterlockedIncrement(&gs_lFaults) <= 10)
    {
        if (gs_pTrace)
            fflush(gs_pTrace);
        fn_vLog("FAULT %08lx at " F " (%s " F ") ax " F " bx " F " cx " F " dx " F " si " F " di " F " bp " F " sp " F,
                e->ExceptionCode, M_Shown(c->M_Reg(ip)), e->NumberParameters ? e->ExceptionInformation[0] ? "write" : "read" : "-",
                (unsigned __int64)(e->NumberParameters > 1 ? e->ExceptionInformation[1] : 0), (unsigned __int64)c->M_Reg(ax), (unsigned __int64)c->M_Reg(bx), (unsigned __int64)c->M_Reg(cx), (unsigned __int64)c->M_Reg(dx),
                (unsigned __int64)c->M_Reg(si), (unsigned __int64)c->M_Reg(di), (unsigned __int64)c->M_Reg(bp), (unsigned __int64)c->M_Reg(sp));
        fn_vLogStack((void *)c->M_Reg(sp));
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

/* where every thread stands R3_WHERE seconds after the start; nothing is written while a thread is stopped, it may own a lock */
static tdxAddress gs_a_xStack[1500];
static DWORD WINAPI fn_dwWhere(void *pvSeconds)
{
    HANDLE (WINAPI *pfnOpen)(DWORD, BOOL, DWORD) = (HANDLE (WINAPI *)(DWORD, BOOL, DWORD))GetProcAddress(GetModuleHandleA("kernel32"), "OpenThread");
    HANDLE hSnap, hThread;
    THREADENTRY32 t;
    CONTEXT c;
    SIZE_T dwDone;
    int i;

    Sleep((DWORD)(tdxAddress)pvSeconds * 1000);
    hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    t.dwSize = sizeof(t);
    for (i = Thread32First(hSnap, &t); i; i = Thread32Next(hSnap, &t))
    {
        if (t.th32OwnerProcessID != GetCurrentProcessId() || t.th32ThreadID == GetCurrentThreadId())
            continue;
        hThread = pfnOpen(THREAD_ALL_ACCESS, FALSE, t.th32ThreadID);
        memset(gs_a_xStack, 0, sizeof(gs_a_xStack));
        c.ContextFlags = CONTEXT_CONTROL;
        SuspendThread(hThread);
        GetThreadContext(hThread, &c);
        for (i = sizeof(gs_a_xStack); i > 0 && !ReadProcessMemory(GetCurrentProcess(), (void *)c.M_Reg(sp), gs_a_xStack, i, &dwDone); i -= 256)
            ;
        ResumeThread(hThread);
        CloseHandle(hThread);
        fn_vLog("thread %lu stands at stack " F, t.th32ThreadID, M_Shown(c.M_Reg(ip)));
        fn_vLogStack(gs_a_xStack);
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

    VirtualProtect(p_pvSlot, sizeof(void *), PAGE_EXECUTE_READWRITE, &dwOld);
    *p_pvSlot = pvNew;
    VirtualProtect(p_pvSlot, sizeof(void *), dwOld, &dwOld);
    return pvOld;
}

static HWND gs_hGame;

/* 32 bits a pixel, the first line is the top one */
static void fn_vWriteShot(const BYTE *pBits, INT iPitch, UINT uiWidth, UINT uiHeight)
{
    char szPath[MAX_PATH + 32];
    BITMAPFILEHEADER f;
    BITMAPINFOHEADER h;
    FILE *pFile;
    UINT y;

    sprintf(szPath, "%s_%05ld.bmp", gs_szProgram, gs_lFrame);
    memset(&f, 0, sizeof(f));
    memset(&h, 0, sizeof(h));
    f.bfType = 0x4D42;
    f.bfOffBits = sizeof(f) + sizeof(h);
    f.bfSize = f.bfOffBits + uiWidth * uiHeight * 4;
    h.biSize = sizeof(h);
    h.biWidth = uiWidth;
    h.biHeight = -(LONG)uiHeight;
    h.biPlanes = 1;
    h.biBitCount = 32;
    pFile = fopen(szPath, "wb");
    if (!pFile)
        return;
    fwrite(&f, sizeof(f), 1, pFile);
    fwrite(&h, sizeof(h), 1, pFile);
    for (y = 0; y < uiHeight; y++)
        fwrite(pBits + y * iPitch, 4, uiWidth, pFile);
    fclose(pFile);
}

/* the OpenGL driver has its own picture, a texture, bound for reading when it shows it, the top line first */
static void fn_vShotOfGL(void)
{
    HMODULE hGL = GetModuleHandleA("opengl32.dll");
    void (WINAPI *pfnRead)(int, int, int, int, unsigned, unsigned, void *) = (void (WINAPI *)(int, int, int, int, unsigned, unsigned, void *))GetProcAddress(hGL, "glReadPixels");
    void (WINAPI *pfnGetInteger)(unsigned, int *) = (void (WINAPI *)(unsigned, int *))GetProcAddress(hGL, "glGetIntegerv");
    void (WINAPI *pfnBind)(unsigned, unsigned) = (void (WINAPI *)(unsigned, unsigned))GetProcAddress(hGL, "glBindTexture");
    void (WINAPI *pfnGetLevel)(unsigned, int, unsigned, int *) = (void (WINAPI *)(unsigned, int, unsigned, int *))GetProcAddress(hGL, "glGetTexLevelParameteriv");
    PROC (WINAPI *pfnGet)(const char *) = (PROC (WINAPI *)(const char *))GetProcAddress(hGL, "wglGetProcAddress");
    void (WINAPI *pfnGetAttachment)(unsigned, unsigned, unsigned, int *) = (void (WINAPI *)(unsigned, unsigned, unsigned, int *))pfnGet("glGetFramebufferAttachmentParameteriv");
    int iBound = 0, iTexture = 0, iWidth = 0, iHeight = 0;
    BYTE *pBits;

    if (!pfnGetAttachment)
        return;
    pfnGetAttachment(0x8CA8, 0x8CE0, 0x8CD1, &iTexture);        /* GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, ..._OBJECT_NAME */
    pfnGetInteger(0x8069, &iBound);                             /* GL_TEXTURE_BINDING_2D */
    pfnBind(0x0DE1, iTexture);                                  /* GL_TEXTURE_2D */
    pfnGetLevel(0x0DE1, 0, 0x1000, &iWidth);                    /* GL_TEXTURE_WIDTH, GL_TEXTURE_HEIGHT */
    pfnGetLevel(0x0DE1, 0, 0x1001, &iHeight);
    pfnBind(0x0DE1, iBound);
    pBits = (BYTE *)calloc(iWidth * 4, iHeight);
    if (pBits)
    {
        pfnRead(0, 0, iWidth, iHeight, 0x80E1, 0x1401, pBits);  /* GL_BGRA, GL_UNSIGNED_BYTE */
        fn_vWriteShot(pBits, iWidth * 4, iWidth, iHeight);
    }
    free(pBits);
}

static void fn_vShot(void *pDevice)
{
    struct { DWORD dwFormat, dwType, dwUsage, dwPool; UINT uiSize; DWORD dwMulti; UINT uiWidth, uiHeight; } d;
    struct { INT iPitch; BYTE *pBits; } r;
    void *pBack = NULL, *pCopy = NULL;

    if (((HRESULT (WINAPI *)(void *, UINT, DWORD, void **))M_Method(pDevice, 16))(pDevice, 0, 0, &pBack) < 0)
        return;
    ((HRESULT (WINAPI *)(void *, void *))M_Method(pBack, 8))(pBack, &d);
    if (((HRESULT (WINAPI *)(void *, UINT, UINT, DWORD, void **))M_Method(pDevice, 27))(pDevice, d.uiWidth, d.uiHeight, d.dwFormat, &pCopy) >= 0)
    {
        ((HRESULT (WINAPI *)(void *, void *, void *, UINT, void *, void *))M_Method(pDevice, 28))(pDevice, pBack, NULL, 0, pCopy, NULL);
        if ((d.dwFormat == 21 || d.dwFormat == 22) && ((HRESULT (WINAPI *)(void *, void *, void *, DWORD))M_Method(pCopy, 9))(pCopy, &r, NULL, 0x10) >= 0)
        {
            fn_vWriteShot(r.pBits, r.iPitch, d.uiWidth, d.uiHeight);
            ((HRESULT (WINAPI *)(void *))M_Method(pCopy, 10))(pCopy);
        }
        ((ULONG (WINAPI *)(void *))M_Method(pCopy, 2))(pCopy);
    }
    ((ULONG (WINAPI *)(void *))M_Method(pBack, 2))(pBack);
}

static BOOL gs_bVisible;
/* ---- time and chance: a clock that only the game's own thread moves, by 1/60 s with every picture, by a little with every look ---- */

static BOOL gs_bVirtual;
static DWORD gs_dwMainThread;
static __int64 gs_i64Clock;             /* 10 MHz */

static long gs_lTimesFirst = -1, gs_lTimesLast = -2;        /* R3_TIMES=FIRST-LAST: who asks for the time in these pictures */
static BOOL fn_bMain(void) { return GetCurrentThreadId() == gs_dwMainThread || !gs_dwMainThread; }
static long gs_lLooks, gs_lLooksFrame;
/* A look moves the clock only when there were very many in one picture, so that something waits for it: how often a program looks depends on
 * its other threads and differs between ours and retail. */
static __int64 fn_i64Look(int iStep)
{
    if (!fn_bMain())
        return gs_i64Clock;
    if (gs_lLooksFrame != gs_lFrame)
    {
        gs_lLooksFrame = gs_lFrame;
        gs_lLooks = 0;
    }
    if (++gs_lLooks > 20000)
        gs_i64Clock += iStep;
    return gs_i64Clock;
}

/* a box of SDL's: its description is the parameter (flags, window, title, text, number of buttons, buttons); answered with the last button */
static INT_PTR WINAPI h_DialogBoxIndirectParamW(HINSTANCE hInstance, const void *pvTemplate, HWND hWnd, DLGPROC pfn, LPARAM lParam)
{
    struct tdstBox { DWORD dwFlags; void *pvWindow; const char *szTitle, *szText; int iButtons; } *p = (struct tdstBox *)lParam;

    fn_vLog("MESSAGE [%s] %s", p->szTitle, p->szText);
    return 100 + p->iButtons - 1;
}
static BOOL WINAPI h_QueryPerformanceFrequency(LARGE_INTEGER *p) { if (!gs_bVirtual) return QueryPerformanceFrequency(p); p->QuadPart = 10000000; return TRUE; }
static BOOL WINAPI h_QueryPerformanceCounter(LARGE_INTEGER *p) { if (!gs_bVirtual) return QueryPerformanceCounter(p); p->QuadPart = fn_i64Look(10); return TRUE; }
static DWORD WINAPI h_GetTickCount(void) { return gs_bVirtual ? (DWORD)(fn_i64Look(100) / 10000) + 1000000 : GetTickCount(); }
static void WINAPI h_GetSystemTimeAsFileTime(FILETIME *p)
{
    if (gs_bVirtual)
    {
        *(__int64 *)p = 126890000000000000i64 + fn_i64Look(0);      /* in February 2003 */
        if (gs_lFrame >= gs_lTimesFirst && gs_lFrame <= gs_lTimesLast)
        {
            fn_vLog("time %lu, looks %ld", (DWORD)(gs_i64Clock / 10), gs_lLooks);
            fn_vLogStack((void *)&p);
        }
    }
    else
        GetSystemTimeAsFileTime(p);
}
/* the C library and SDL ask for the newer clock by its name; without it they take the one above */
static BOOL gs_bVisible;
static void fn_vMute(void);
/* nobody sees it, no waiting for the monitor */
static BOOL (WINAPI *o_SwapInterval)(int);
static BOOL WINAPI h_SwapInterval(int iInterval) { return o_SwapInterval(0); }
static PROC (WINAPI *o_wglGetProcAddress)(const char *);
static PROC WINAPI h_wglGetProcAddress(const char *szName)
{
    PROC pfn = o_wglGetProcAddress(szName);

    if (!pfn || gs_bVisible || strcmp(szName, "wglSwapIntervalEXT"))
        return pfn;
    o_SwapInterval = (BOOL (WINAPI *)(int))pfn;
    return (PROC)h_SwapInterval;
}
/* ---- Vulkan: SDL loads it by name and the driver asks for every function; some of the answers are the harness's ---- */

typedef void (WINAPI *tdfnVulkan)(void);
static tdfnVulkan (WINAPI *o_vkGetInstanceProcAddr)(void *, const char *);
static tdfnVulkan (WINAPI *o_vkGetDeviceProcAddr)(void *, const char *);
static int (WINAPI *o_vkCreateSwapchainKHR)(void *, void *, void *, void *);
static int (WINAPI *o_vkQueuePresentKHR)(void *, void *);
static int WINAPI h_vkQueuePresentKHR(void *, void *);
static int WINAPI h_vkCreateSwapchainKHR(void *pDevice, void *pInfo, void *pMemory, void *pSwapchain)
{
    if (!gs_bVisible)
        *(int *)((BYTE *)pInfo + (sizeof(void *) == 8 ? 88 : 72)) = 0;       /* presentMode: VK_PRESENT_MODE_IMMEDIATE_KHR, nobody sees it, no waiting for the monitor */
    return o_vkCreateSwapchainKHR(pDevice, pInfo, pMemory, pSwapchain);
}
static tdfnVulkan WINAPI h_vkGetDeviceProcAddr(void *pDevice, const char *szName)
{
    tdfnVulkan pfn = o_vkGetDeviceProcAddr(pDevice, szName);

    if (pfn && !strcmp(szName, "vkQueuePresentKHR"))
    {
        *(tdfnVulkan *)&o_vkQueuePresentKHR = pfn;
        return (tdfnVulkan)h_vkQueuePresentKHR;
    }
    if (pfn && !strcmp(szName, "vkCreateSwapchainKHR"))
    {
        *(tdfnVulkan *)&o_vkCreateSwapchainKHR = pfn;
        return (tdfnVulkan)h_vkCreateSwapchainKHR;
    }
    return pfn;
}
static int (WINAPI *o_vkCreateWin32SurfaceKHR)(void *, void *, void *, void *);
static void fn_vSetGame(HWND hWnd);
static int WINAPI h_vkCreateWin32SurfaceKHR(void *pInstance, void *pInfo, void *pMemory, void *pSurface)
{
    fn_vSetGame(*(HWND *)((BYTE *)pInfo + (sizeof(void *) == 8 ? 32 : 16)));
    return o_vkCreateWin32SurfaceKHR(pInstance, pInfo, pMemory, pSurface);
}
static tdfnVulkan WINAPI h_vkGetInstanceProcAddr(void *pInstance, const char *szName)
{
    tdfnVulkan pfn = o_vkGetInstanceProcAddr(pInstance, szName);

    if (pfn && !strcmp(szName, "vkCreateWin32SurfaceKHR"))
    {
        *(tdfnVulkan *)&o_vkCreateWin32SurfaceKHR = pfn;
        return (tdfnVulkan)h_vkCreateWin32SurfaceKHR;
    }
    if (!pfn || strcmp(szName, "vkGetDeviceProcAddr"))
        return pfn;
    *(tdfnVulkan *)&o_vkGetDeviceProcAddr = pfn;
    return (tdfnVulkan)h_vkGetDeviceProcAddr;
}
static FARPROC WINAPI h_GetProcAddress(HMODULE hModule, const char *szName)
{
    if ((tdxAddress)szName >= 0x10000 && !strcmp(szName, "vkGetInstanceProcAddr"))
    {
        fn_vLog("Vulkan");
        gs_dwMainThread = GetCurrentThreadId();
        if (!gs_bVisible)
            fn_vMute();
        *(FARPROC *)&o_vkGetInstanceProcAddr = GetProcAddress(hModule, szName);
        return (FARPROC)h_vkGetInstanceProcAddr;
    }
    if ((tdxAddress)szName >= 0x10000 && !strcmp(szName, "wglCreateContext"))        /* SDL gets ready for OpenGL: what Direct3DCreate8 is for the others */
    {
        fn_vLog("OpenGL");
        gs_dwMainThread = GetCurrentThreadId();
        if (!gs_bVisible)
            fn_vMute();
    }
    if ((tdxAddress)szName >= 0x10000 && !strcmp(szName, "wglGetProcAddress"))
    {
        o_wglGetProcAddress = (PROC (WINAPI *)(const char *))GetProcAddress(hModule, szName);
        return (FARPROC)h_wglGetProcAddress;
    }
    if (gs_bVirtual && (tdxAddress)szName >= 0x10000 && !strcmp(szName, "GetSystemTimePreciseAsFileTime"))
        return NULL;
    if ((tdxAddress)szName >= 0x10000 && !strcmp(szName, "TaskDialogIndirect"))      /* SDL then shows its boxes through the function below */
        return NULL;
    return GetProcAddress(hModule, szName);
}
static void WINAPI h_GetSystemTime(SYSTEMTIME *p)
{
    FILETIME f;

    h_GetSystemTimeAsFileTime(&f);
    FileTimeToSystemTime(&f, p);
}
static void WINAPI h_GetLocalTime(SYSTEMTIME *p)            /* time() of the old runtime starts from it, that of the new one from the time above */
{
    FILETIME f, l;

    if (!gs_bVirtual)
    {
        GetLocalTime(p);
        return;
    }
    h_GetSystemTimeAsFileTime(&f);
    FileTimeToLocalFileTime(&f, &l);
    FileTimeToSystemTime(&l, p);
}
static LONG WINAPI h_BinkWait(void *p) { return 0; }       /* the next picture of a video is always due */
static LONG (WINAPI *o_BinkWait)(void *);
static LONG WINAPI h_BinkWaitReal(void *p) { return gs_bVirtual ? h_BinkWait(p) : o_BinkWait(p); }

/* ---- every call to Direct3D by the game's own thread: a hash per picture in PROGRAM.frames, the calls of the pictures
 * R3_TRACE=FIRST-LAST in PROGRAM.trace. Objects have the number of their first use, so two programs can be compared. ---- */

static DWORD gs_dwHash = 2166136261u, gs_dwDraws, gs_dwCalls;
static FILE *gs_pFrames;
/* textures and buffers: a number at the first use, and what they were made as. An address that is given out again is a new object. */
static struct { void *pv; int iNumber; char szWhat[28]; } gs_a_stObjects[16384];
static int gs_iObjects, gs_iUsed;

static DWORD fn_dwHash(DWORD h, const void *pv, UINT n)
{
    const BYTE *p = (const BYTE *)pv;

    while (n--)
        h = (h ^ *p++) * 16777619u;
    return h;
}

static void fn_vCreated(HRESULT hr, void **ppv, const char *szFormat, ...)
{
    va_list pArgs;
    int i;

    if (hr < 0 || !ppv || (i = InterlockedIncrement((long *)&gs_iObjects) - 1) >= 16384)
        return;
    va_start(pArgs, szFormat);
    _vsnprintf(gs_a_stObjects[i].szWhat, sizeof(gs_a_stObjects[i].szWhat) - 1, szFormat, pArgs);
    va_end(pArgs);
    gs_a_stObjects[i].pv = *ppv;
}

static const char *fn_szObject(void *pv)
{
    static char a_sz[4][48];
    static int k;
    int i;

    if (!pv)
        return "none";
    for (i = min(gs_iObjects, 16384) - 1; i >= 0 && gs_a_stObjects[i].pv != pv; i--)     /* the youngest with this address */
        ;
    if (i < 0)
        return "unknown";
    if (!gs_a_stObjects[i].iNumber)
        gs_a_stObjects[i].iNumber = ++gs_iUsed;
    sprintf(a_sz[k = (k + 1) & 3], "#%d:%s", gs_a_stObjects[i].iNumber, gs_a_stObjects[i].szWhat);
    return a_sz[k];
}

static long gs_lStackFrame, gs_lStackFirst, gs_lStackCall;     /* R3_STACK=PICTURE:LINE: who made a call and the two after it */
static void fn_vTrace(const char *szFormat, ...)
{
    char sz[640];
    va_list pArgs;
    int n;

    if (!gs_pFrames || !fn_bMain())
        return;
    va_start(pArgs, szFormat);
    n = _vsnprintf(sz, sizeof(sz) - 2, szFormat, pArgs);
    va_end(pArgs);
    gs_dwHash = fn_dwHash(gs_dwHash, sz, n);
    gs_dwCalls++;
    if (gs_lFrame + 1 >= gs_lTraceFirst && gs_lFrame + 1 <= gs_lTraceLast && gs_pTrace)
        fprintf(gs_pTrace, "%ld %s\n", gs_lFrame + 1, sz);
    if (gs_lFrame + 1 == gs_lStackFrame && ++gs_lStackCall >= gs_lStackFirst && gs_lStackCall < gs_lStackFirst + 3)
    {
        fn_vLog("call %ld %s", gs_lStackCall, sz);
        fn_vLogStack((void *)&szFormat);
    }
}

static const char *fn_szFloats(const float *p, int n)
{
    static char a_sz[4][500];
    static int i;
    char *sz = a_sz[i = (i + 1) & 3];
    int k, o = 0;

    if (!p)
        return "-";
    for (k = 0; k < n; k++)
        o += sprintf(sz + o, " %.9g", p[k]);
    return sz;
}

/* without the fields Direct3D does not read: the game leaves in them what lay on the stack (BUGS.md 18). Nothing turns specular on. */
static const char *fn_szLight(const DWORD *l)
{
    float a[25];

    memcpy(a, l + 1, sizeof(a));
    a[3] = 0;                                       /* alpha of the light */
    memset(a + 4, 0, 4 * sizeof(float));            /* specular */
    if (l[0] == 1)                                  /* point */
        memset(a + 15, 0, 3 * sizeof(float));
    if (l[0] == 3)                                  /* directional */
        memset(a + 20, 0, 3 * sizeof(float));
    if (l[0] != 2)                                  /* spot */
        a[19] = a[23] = a[24] = 0;
    return fn_szFloats(a, 25);
}

static void *gs_a_pvDevice[100];
static BYTE gs_a_ucPrims[] = { 0, 1, 2, 2, 3, 1, 1 }, gs_a_ucFirst[] = { 0, 0, 0, 1, 0, 2, 2 };
static UINT fn_uiVertices(DWORD t, UINT n) { return t < 7 ? n * gs_a_ucPrims[t] + gs_a_ucFirst[t] : 0; }
#define M_Hook(iIndex, Name, Params, Args, Trace) \
    static HRESULT WINAPI t_##Name Params { Trace; return ((HRESULT (WINAPI *) Params)gs_a_pvDevice[iIndex]) Args; }

static long gs_lBuffers;
static void fn_vBuffer(const char *szWhat, UINT a, DWORD b, DWORD c, DWORD *p)
{
    if (gs_lTraceLast >= 0 && InterlockedIncrement(&gs_lBuffers) <= 400)
    {
        fn_vLog("%s %u usage %lx %lx", szWhat, a, b, c);
        fn_vLogStack(p);
    }
}
static HRESULT WINAPI t_CreateTexture(void *d, UINT w, UINT h, UINT l, DWORD u, DWORD f, DWORD p, void **pp)
{
    HRESULT hr = ((HRESULT (WINAPI *)(void *, UINT, UINT, UINT, DWORD, DWORD, DWORD, void **))gs_a_pvDevice[20])(d, w, h, l, u, f, p, pp);

    fn_vCreated(hr, pp, "%ux%u/%u.%lx", w, h, l, f);
    return hr;
}
static HRESULT WINAPI t_CreateVertexBuffer(void *d, UINT n, DWORD u, DWORD f, DWORD p, void **pp)
{
    HRESULT hr = ((HRESULT (WINAPI *)(void *, UINT, DWORD, DWORD, DWORD, void **))gs_a_pvDevice[23])(d, n, u, f, p, pp);

    fn_vBuffer("vertices", n, u, f, (DWORD *)&d);
    fn_vCreated(hr, pp, "%u.%lx", n, f);
    return hr;
}
static HRESULT WINAPI t_CreateIndexBuffer(void *d, UINT n, DWORD u, DWORD f, DWORD p, void **pp)
{
    HRESULT hr = ((HRESULT (WINAPI *)(void *, UINT, DWORD, DWORD, DWORD, void **))gs_a_pvDevice[24])(d, n, u, f, p, pp);

    fn_vBuffer("indices", n, u, f, (DWORD *)&d);
    fn_vCreated(hr, pp, "%u.%lx", n, f);
    return hr;
}
M_Hook(31, SetRenderTarget, (void *d, void *a, void *b), (d, a, b), fn_vTrace("SetRenderTarget"))
M_Hook(36, Clear, (void *d, DWORD n, void *r, DWORD f, DWORD c, float z, DWORD s), (d, n, r, f, c, z, s), fn_vTrace("Clear %lu %lx %08lx %g %lu", n, f, c, z, s))
M_Hook(37, SetTransform, (void *d, DWORD t, const float *m), (d, t, m), fn_vTrace("SetTransform %lu%s", t, fn_szFloats(m, 16)))
M_Hook(40, SetViewport, (void *d, DWORD *v), (d, v), fn_vTrace("SetViewport %lu %lu %lu %lu%s", v[0], v[1], v[2], v[3], fn_szFloats((float *)v + 4, 2)))
M_Hook(42, SetMaterial, (void *d, const float *m), (d, m), fn_vTrace("SetMaterial%s", fn_szFloats(m, 17)))
M_Hook(44, SetLight, (void *d, DWORD i, const DWORD *l), (d, i, l), fn_vTrace("SetLight %lu type %lu%s", i, l[0], fn_szLight(l)))
M_Hook(46, LightEnable, (void *d, DWORD i, BOOL b), (d, i, b), fn_vTrace("LightEnable %lu %d", i, b))
M_Hook(50, SetRenderState, (void *d, DWORD t, DWORD v), (d, t, v), fn_vTrace("SetRenderState %lu %lx", t, v))
/* what is in a texture when it is used first, all levels: a line in PROGRAM.textures. The calls do not show it. */
static FILE *gs_pTextures;
static void fn_vContents(void *pvTexture, const char *szObject)
{
    void **pfn = *(void ***)pvTexture;
    DWORD a_dwDesc[8], dwHash = 2166136261u, dwLevels = ((DWORD (WINAPI *)(void *))pfn[13])(pvTexture), l, x, y, dwRow, dwRows;
    struct { int iPitch; BYTE *p; } stLock;

    for (l = 0; l < dwLevels; l++)
    {
        if (((HRESULT (WINAPI *)(void *, DWORD, DWORD *))pfn[14])(pvTexture, l, a_dwDesc) < 0 || a_dwDesc[2] & 3)
            return;                                 /* drawn into: nothing to read */
        dwRow = a_dwDesc[6], dwRows = a_dwDesc[7];
        switch (a_dwDesc[0])
        {
        case 20: dwRow *= 3; break;                                         /* R8G8B8 */
        case 21: case 22: dwRow *= 4; break;                                /* A8R8G8B8, X8R8G8B8 */
        case 23: case 24: case 25: case 26: dwRow *= 2; break;              /* 16 bits */
        case 41: break;                                                     /* P8 */
        case 0x31545844: dwRow = (dwRow + 3) / 4 * 8, dwRows = (dwRows + 3) / 4; break;                     /* DXT1 */
        case 0x33545844: case 0x35545844: dwRow = (dwRow + 3) / 4 * 16, dwRows = (dwRows + 3) / 4; break;   /* DXT3, DXT5 */
        default: fprintf(gs_pTextures, "%s format not read\n", szObject); return;
        }
        if (((HRESULT (WINAPI *)(void *, DWORD, void *, void *, DWORD))pfn[16])(pvTexture, l, &stLock, NULL, 0x8010) < 0)   /* READONLY, NO_DIRTY_UPDATE */
        {
            fprintf(gs_pTextures, "%s cannot be locked\n", szObject);
            return;
        }
        for (y = 0; y < dwRows; y++)
            if (a_dwDesc[0] == 22)                  /* the fourth byte of X8R8G8B8 means nothing */
                for (x = 0; x < dwRow; x += 4)
                    dwHash = fn_dwHash(dwHash, stLock.p + y * stLock.iPitch + x, 3);
            else
                dwHash = fn_dwHash(dwHash, stLock.p + y * stLock.iPitch, dwRow);
        ((HRESULT (WINAPI *)(void *, DWORD))pfn[17])(pvTexture, l);
    }
    fprintf(gs_pTextures, "%s %08lx\n", szObject, dwHash);
    fflush(gs_pTextures);
}
static const char *fn_szTexture(void *pvTexture)
{
    int iUsed = gs_iUsed;
    const char *sz = fn_szObject(pvTexture);

    if (pvTexture && gs_iUsed != iUsed && gs_pTextures && fn_bMain())
        fn_vContents(pvTexture, sz);
    return sz;
}
M_Hook(61, SetTexture, (void *d, DWORD i, void *t), (d, i, t), fn_vTrace("SetTexture %lu %s", i, fn_szTexture(t)))
M_Hook(63, SetTextureStageState, (void *d, DWORD i, DWORD t, DWORD v), (d, i, t, v), fn_vTrace("SetTextureStageState %lu %lu %lx", i, t, v))
M_Hook(70, DrawPrimitive, (void *d, DWORD t, UINT f, UINT n), (d, t, f, n), gs_dwDraws++; fn_vTrace("DrawPrimitive %lu %u %u", t, f, n))
M_Hook(71, DrawIndexedPrimitive, (void *d, DWORD t, UINT m, UINT v, UINT f, UINT n), (d, t, m, v, f, n), gs_dwDraws++; fn_vTrace("DrawIndexedPrimitive %lu %u %u %u %u", t, m, v, f, n))
M_Hook(72, DrawPrimitiveUP, (void *d, DWORD t, UINT n, const void *p, UINT s), (d, t, n, p, s), gs_dwDraws++; fn_vTrace("DrawPrimitiveUP %lu %u %u %08lx", t, n, s, fn_dwHash(0, p, s * fn_uiVertices(t, n))))
M_Hook(73, DrawIndexedPrimitiveUP, (void *d, DWORD t, UINT m, UINT v, UINT n, const void *x, DWORD f, const void *p, UINT s), (d, t, m, v, n, x, f, p, s),
       gs_dwDraws++; fn_vTrace("DrawIndexedPrimitiveUP %lu %u %u %u %u %08lx %08lx", t, m, v, n, s, fn_dwHash(0, x, (f == 101 ? 2 : 4) * fn_uiVertices(t, n)), fn_dwHash(0, (const BYTE *)p + m * s, s * v)))
M_Hook(76, SetVertexShader, (void *d, DWORD h), (d, h), fn_vTrace("SetVertexShader %lx", h))
M_Hook(79, SetVertexShaderConstant, (void *d, DWORD r, const float *p, DWORD n), (d, r, p, n), fn_vTrace("SetVertexShaderConstant %lu %lu%s", r, n, fn_szFloats(p, n > 4 ? 16 : n * 4)))
M_Hook(83, SetStreamSource, (void *d, UINT i, void *b, UINT s), (d, i, b, s), fn_vTrace("SetStreamSource %u %s %u", i, fn_szObject(b), s))
M_Hook(85, SetIndices, (void *d, void *b, UINT v), (d, b, v), fn_vTrace("SetIndices %s %u", fn_szObject(b), v))
M_Hook(88, SetPixelShader, (void *d, DWORD h), (d, h), fn_vTrace("SetPixelShader %lx", h))
M_Hook(91, SetPixelShaderConstant, (void *d, DWORD r, const float *p, DWORD n), (d, r, p, n), fn_vTrace("SetPixelShaderConstant %lu %lu%s", r, n, fn_szFloats(p, n > 4 ? 16 : n * 4)))

static struct { int iIndex; void *pvNew; } gs_a_stTrace[] =
{
    { 20, t_CreateTexture }, { 23, t_CreateVertexBuffer }, { 24, t_CreateIndexBuffer }, { 31, t_SetRenderTarget }, { 36, t_Clear }, { 37, t_SetTransform }, { 40, t_SetViewport }, { 42, t_SetMaterial }, { 44, t_SetLight },
    { 46, t_LightEnable }, { 50, t_SetRenderState }, { 61, t_SetTexture }, { 63, t_SetTextureStageState }, { 70, t_DrawPrimitive },
    { 71, t_DrawIndexedPrimitive }, { 72, t_DrawPrimitiveUP }, { 73, t_DrawIndexedPrimitiveUP }, { 76, t_SetVertexShader },
    { 79, t_SetVertexShaderConstant }, { 83, t_SetStreamSource }, { 85, t_SetIndices }, { 88, t_SetPixelShader }, { 91, t_SetPixelShaderConstant }
};

/* ---- the keyboard from a script: R3_KEYS=FRAME:DIK_CODE:FRAMES,... ; no other device ---- */

static BYTE gs_a16_ucKeyboard[16] = { 0x61, 0x2B, 0x1D, 0x6F, 0xA0, 0xD5, 0xCF, 0x11, 0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 };
static struct { long lFrame, lKey, lFrames; } gs_a_stKeys[256];
static int gs_iKeys;
static void *gs_pvKeyboard;

static HRESULT WINAPI h_GetDeviceState(void *pDevice, DWORD dwSize, BYTE *p)
{
    int i;

    memset(p, 0, dwSize);
    if (pDevice == gs_pvKeyboard)
        for (i = 0; i < gs_iKeys; i++)
            if (gs_lFrame >= gs_a_stKeys[i].lFrame && gs_lFrame < gs_a_stKeys[i].lFrame + gs_a_stKeys[i].lFrames && (DWORD)gs_a_stKeys[i].lKey < dwSize)
                p[gs_a_stKeys[i].lKey] = 0x80;
    return 0;
}
static HRESULT WINAPI h_Acquire(void *pDevice) { return 0; }
static HRESULT (WINAPI *o_EnumDevices)(void *, DWORD, void *, void *, DWORD);
static BOOL (WINAPI *gs_pfnFound)(const DWORD *, void *);
static BOOL WINAPI fn_bFound(const DWORD *p_stDevice, void *pvRef)       /* the user's joysticks are not there, the mouse rests */
{
    return (p_stDevice[9] & 0xFF) == 0x13 || (p_stDevice[9] & 0xFF) == 0x12 ? gs_pfnFound(p_stDevice, pvRef) : TRUE;
}
static HRESULT WINAPI h_EnumDevices(void *p, DWORD a, void *b, void *c, DWORD d)
{
    gs_pfnFound = (BOOL (WINAPI *)(const DWORD *, void *))b;
    return o_EnumDevices(p, a, fn_bFound, c, d);
}
static HRESULT (WINAPI *o_InputDevice)(void *, const BYTE *, void **, void *);
static HRESULT WINAPI h_InputDevice(void *p, const BYTE *pGuid, void **ppDevice, void *q)
{
    HRESULT hr = o_InputDevice(p, pGuid, ppDevice, q);

    if (hr >= 0)
    {
        if (!memcmp(pGuid, gs_a16_ucKeyboard, 16))
            gs_pvKeyboard = *ppDevice;
        fn_pvPatch(&M_Method(*ppDevice, 9), h_GetDeviceState);
        fn_pvPatch(&M_Method(*ppDevice, 7), h_Acquire);
    }
    fn_vLog("input device -> %08lx", hr);
    return hr;
}
static HRESULT (WINAPI *o_DirectInput8Create)(HINSTANCE, DWORD, const void *, void **, void *);
static HRESULT WINAPI h_DirectInput8Create(HINSTANCE a, DWORD b, const void *c, void **pp, void *d)
{
    HRESULT hr = o_DirectInput8Create(a, b, c, pp, d);

    if (hr >= 0 && !gs_bVisible && M_Method(*pp, 3) != (void *)h_InputDevice)
    {
        o_InputDevice = (HRESULT (WINAPI *)(void *, const BYTE *, void **, void *))fn_pvPatch(&M_Method(*pp, 3), h_InputDevice);
        o_EnumDevices = (HRESULT (WINAPI *)(void *, DWORD, void *, void *, DWORD))fn_pvPatch(&M_Method(*pp, 4), h_EnumDevices);
    }
    return hr;
}

/* What a hidden window of SDL takes for the one in front. R3_AWAY: at this picture another one is, for a second and a half of real time;
 * R3_CLOSE: at this picture the window is closed */
static BOOL gs_bInFront;
static long gs_lAway, gs_lClose;
static HWND WINAPI h_GetForegroundWindow(void) { return gs_bVisible || !gs_hGame ? GetForegroundWindow() : gs_bInFront ? gs_hGame : NULL; }
static BOOL gs_bSDL;
static void fn_vSetInFront(BOOL bInFront)
{
    gs_bInFront = bInFront;
    fn_vLog("window %s", bInFront ? "in front" : "behind");
    PostMessageA(gs_hGame, WM_ACTIVATE, bInFront ? WA_ACTIVE : WA_INACTIVE, 0);
    PostMessageA(gs_hGame, WM_ACTIVATEAPP, bInFront, 0);        /* for retail */
}
static DWORD WINAPI fn_dwComeBack(void *pv)
{
    Sleep(1500);
    fn_vSetInFront(TRUE);
    return 0;
}
/* the port has its keys from the messages of its window */
static void fn_vSendKeys(void)
{
    int i;

    for (i = 0; i < gs_iKeys; i++)
    {
        BOOL bPause = gs_a_stKeys[i].lKey == 0xC5, bNumLock = gs_a_stKeys[i].lKey == 0x45;     /* DirectInput has them the other way round */
        UINT uiScan = bPause ? 0x45 : gs_a_stKeys[i].lKey & 0x7F;
        LPARAM lParam = 1 | uiScan << 16 | ((gs_a_stKeys[i].lKey & 0x80 && !bPause) || bNumLock ? 1 << 24 : 0);
        WPARAM wKey = MapVirtualKeyA(uiScan, 1);

        if (gs_lFrame >= gs_a_stKeys[i].lFrame && gs_lFrame < gs_a_stKeys[i].lFrame + gs_a_stKeys[i].lFrames)
            PostMessageA(gs_hGame, WM_KEYDOWN, wKey, lParam);
        else if (gs_lFrame == gs_a_stKeys[i].lFrame + gs_a_stKeys[i].lFrames)
            PostMessageA(gs_hGame, WM_KEYUP, wKey, lParam | 3 << 30);
    }
}

static void fn_vStageEvents(void)
{
    static HWND s_hLast;
    char szClass[32];

    /* a new one when the renderer changes */
    if (gs_hGame != s_hLast && (s_hLast = gs_hGame) != NULL && GetClassNameA(gs_hGame, szClass, sizeof(szClass)) && !strcmp(szClass, "SDL_app"))
    {
        gs_bSDL = TRUE;
        if (!gs_bVisible)
            fn_vSetInFront(TRUE);
    }
    if (gs_bSDL)
        fn_vSendKeys();
    if (gs_lAway && gs_lFrame == gs_lAway)
    {
        fn_vSetInFront(FALSE);
        CloseHandle(CreateThread(NULL, 0, fn_dwComeBack, NULL, 0, NULL));
    }
    if (gs_lClose && gs_lFrame == gs_lClose)
        PostMessageA(gs_hGame, WM_CLOSE, 0, 0);
}

/* R3_SOUND: the sound is recorded; no more than 60 pictures a second then, as long as the clock above says they take. R3_PACE: another number, where
 * the computer does not manage 60: the slower of two programs else is further in its sounds */
static BOOL gs_bSound;
static long gs_lPace = 60;
static void fn_vKeepPace(void)
{
    static LARGE_INTEGER s_llNext;
    LARGE_INTEGER llNow, llFrequency;

    QueryPerformanceFrequency(&llFrequency);
    for (;;)
    {
        QueryPerformanceCounter(&llNow);
        if (llNow.QuadPart >= s_llNext.QuadPart)
            break;
        Sleep(1);
    }
    s_llNext.QuadPart = max(s_llNext.QuadPart, llNow.QuadPart - llFrequency.QuadPart / gs_lPace) + llFrequency.QuadPart / gs_lPace;
}

/* a picture is finished */
static void fn_vCountPicture(void)
{
    if (gs_bSound)
        fn_vKeepPace();
    gs_lFrame++;
    gs_i64Clock += 166667;
    fn_vStageEvents();
    if (gs_xWatch && gs_lTraceFirst > 0 && gs_lFrame + 1 >= gs_lTraceFirst && !gs_bWatching)
        RaiseException(WATCH_NOW, 0, 0, NULL);
    if (gs_pFrames)
    {
        fprintf(gs_pFrames, "%ld draws %lu calls %lu hash %08lx clock %lu.%04lu at %lu\n", gs_lFrame, gs_dwDraws, gs_dwCalls, gs_dwHash, (DWORD)(gs_i64Clock / 10000), (DWORD)(gs_i64Clock % 10000), GetTickCount());
        fflush(gs_pFrames);
        if (gs_pTrace)
            fflush(gs_pTrace);
        gs_dwHash = 2166136261u;
        gs_dwDraws = gs_dwCalls = 0;
    }
}

static HRESULT WINAPI h_Present(void *pDevice, const RECT *a, const RECT *b, HWND hWnd, const void *c)
{
    static HRESULT hrLast;
    HRESULT hr;

    if (!fn_bMain())                    /* the pictures while a level loads are drawn by another thread, as many as there is time for */
        return gs_pfnPresent(pDevice, a, b, hWnd, c);
    fn_vCountPicture();
    if (gs_lShotEvery && gs_lFrame % gs_lShotEvery == 0)
        fn_vShot(pDevice);
    hr = gs_pfnPresent(pDevice, a, b, hWnd, c);
    if (gs_lFrame == gs_lEnd)
        TerminateProcess(GetCurrentProcess(), 0);
    if (hr != hrLast)
        fn_vLog("Present %08lx", hr);
    hrLast = hr;
    return hr;
}

/* the port with its OpenGL driver */
static BOOL WINAPI h_SwapBuffers(HDC hDC)
{
    BOOL bDone;

    if (!fn_bMain())
        return SwapBuffers(hDC);
    gs_hGame = WindowFromDC(hDC);
    fn_vCountPicture();
    if (gs_lShotEvery && gs_lFrame % gs_lShotEvery == 0)
        fn_vShotOfGL();
    bDone = SwapBuffers(hDC);
    if (gs_lFrame == gs_lEnd)
        TerminateProcess(GetCurrentProcess(), 0);
    return bDone;
}

static void fn_vSetGame(HWND hWnd) { gs_hGame = hWnd; }
/* the same with its Vulkan driver. The picture is read by the driver itself: GLI_VK_fn_p_stGetShownPicture, GLI_fn_vFreePicture */
struct tdstPicture { DWORD dwWidth, dwHeight, dwFormat; BYTE ucBits; BYTE *pBits; };
static struct tdstPicture *(*gs_pfnGetShown)(void);
static void (*gs_pfnFreePicture)(struct tdstPicture **);
static int WINAPI h_vkQueuePresentKHR(void *pQueue, void *pInfo)
{
    int iResult;

    fn_vCountPicture();
    iResult = o_vkQueuePresentKHR(pQueue, pInfo);
    if (gs_lShotEvery && gs_lFrame % gs_lShotEvery == 0 && gs_pfnGetShown)
    {
        struct tdstPicture *p = gs_pfnGetShown();

        if (p)
        {
            fn_vWriteShot(p->pBits, p->dwWidth * 4, p->dwWidth, p->dwHeight);
            gs_pfnFreePicture(&p);
        }
    }
    if (gs_lFrame == gs_lEnd)
        TerminateProcess(GetCurrentProcess(), 0);
    return iResult;
}

static HRESULT WINAPI h_CreateDevice(void *pD3D, UINT uiAdapter, DWORD dwType, HWND hWnd, DWORD dwFlags, DWORD *p, void **ppDevice)
{
    HRESULT hr;

    if (!gs_bVisible)
        p[5] = 3;                       /* D3DSWAPEFFECT_COPY: nobody sees it, no waiting for the monitor */
    gs_hGame = hWnd;
    hr = gs_pfnCreateDevice(pD3D, uiAdapter, dwType, hWnd, dwFlags, p, ppDevice);

    fn_vLog("CreateDevice %lux%lu format %lu windowed %lu flags %lx -> %08lx", p[0], p[1], p[2], p[7], dwFlags, hr);
    if (hr >= 0 && M_Method(*ppDevice, 15) != (void *)h_Present)
    {
        int i;

        gs_pfnPresent = (tdfnPresent)fn_pvPatch(&M_Method(*ppDevice, 15), h_Present);
        for (i = 0; gs_pFrames && i < sizeof(gs_a_stTrace) / sizeof(gs_a_stTrace[0]); i++)
            gs_a_pvDevice[gs_a_stTrace[i].iIndex] = fn_pvPatch(&M_Method(*ppDevice, gs_a_stTrace[i].iIndex), gs_a_stTrace[i].pvNew);
    }
    return hr;
}

static void fn_vMute(void);
static void *(WINAPI *o_Direct3DCreate8)(UINT);
static void *WINAPI h_Direct3DCreate8(UINT uiVersion)
{
    void *p = o_Direct3DCreate8(uiVersion);

    fn_vLog("Direct3DCreate8 %p", p);
    gs_dwMainThread = GetCurrentThreadId();
    if (!gs_bVisible)
        fn_vMute();
    if (p && M_Method(p, 15) != (void *)h_CreateDevice)
        gs_pfnCreateDevice = (tdfnCreateDevice)fn_pvPatch(&M_Method(p, 15), h_CreateDevice);
    return p;
}

/* ---- what belongs to the user or to the installation ---- */

static BOOL WINAPI h_SetCurrentDirectoryA(const char *szPath)
{
    char szHome[MAX_PATH];

    fn_vLog("folder %s", szPath);
    return SetCurrentDirectoryA(GetEnvironmentVariableA("R3_HOME", szHome, sizeof(szHome)) && strchr(szPath, ':') ? szHome : szPath);
}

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
/* the window of SDL; the others SDL makes are never seen */
static HWND WINAPI h_CreateWindowExW(DWORD dwEx, const WCHAR *a, const WCHAR *b, DWORD dwStyle, int x, int y, int w, int h, HWND c, HMENU d, HINSTANCE e, void *f)
{
    if (!gs_bVisible)
    {
        dwStyle &= ~(WS_VISIBLE | WS_MAXIMIZE);
        dwEx |= WS_EX_TOOLWINDOW | 0x08000000;      /* WS_EX_NOACTIVATE */
    }
    return CreateWindowExW(dwEx, a, b, dwStyle, x, y, w, h, c, d, e, f);
}
/* The user's keys are not for a hidden game. R3_SKIP: the space bar, which ends a video, is always down */
static BOOL gs_bSkip;
static SHORT WINAPI h_GetAsyncKeyState(int iKey) { return gs_bSkip && iKey == VK_SPACE ? (SHORT)0x8000 : gs_bVisible ? GetAsyncKeyState(iKey) : 0; }
static SHORT WINAPI h_GetKeyState(int iKey) { return gs_bVisible ? GetKeyState(iKey) : 0; }
/* the volume of this program alone */
static void fn_vMute(void)
{
    UINT (WINAPI *pfn)(UINT, DWORD) = (UINT (WINAPI *)(UINT, DWORD))GetProcAddress(LoadLibraryA("winmm.dll"), "waveOutSetVolume");

    if (gs_bSound)              /* wine.py gives it a device that writes to a file */
        return;
    SetEnvironmentVariableA("SDL_AUDIO_DRIVER", "dummy");       /* SDL keeps the time and plays nothing */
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

static HINSTANCE WINAPI h_ShellExecuteW(HWND h, const WCHAR *a, const WCHAR *szFile, const WCHAR *b, const WCHAR *c, int i)
{
    fn_vLog("refused: open %S", szFile);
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

/* the port has no Bink and does not ask Windows for keys: R3_VIDEO=ADDRESS,ADDRESS are its functions for the same, replaced here */
static int h_iGetNbPicturesDue(void) { return 1; }
static BYTE h_bIsKeyDown(BYTE ucKey) { return gs_bSkip && ucKey == 0x39; }      /* the space bar */
static void fn_vJump(tdxAddress xFrom, void *pvTo)
{
    BYTE *p = (BYTE *)xFrom;
    DWORD dwOld;

    if (!p)
        return;
    VirtualProtect(p, 16, PAGE_EXECUTE_READWRITE, &dwOld);
#ifdef _WIN64
    p[0] = 0xFF, p[1] = 0x25;       /* jmp to the address behind it; functions begin every 16 bytes */
    *(DWORD *)(p + 2) = 0;
    *(void **)(p + 6) = pvTo;
#else
    p[0] = 0xE9;
    *(DWORD *)(p + 1) = (DWORD)pvTo - xFrom - 5;
#endif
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
static void WINAPI h_OutputDebugStringW(const WCHAR *wsz) { fn_vLog("debug %ls", wsz); }

static struct { const char *szName; void *pvNew; void **p_pvOld; } gs_a_stHook[] =
{
    { "GetWindowsDirectoryA", h_GetWindowsDirectoryA }, { "SetCurrentDirectoryA", h_SetCurrentDirectoryA }, { "MessageBoxA", h_MessageBoxA }, { "ClipCursor", h_ClipCursor },
    { "CreateWindowExA", h_CreateWindowExA }, { "CreateWindowExW", h_CreateWindowExW }, { "GetForegroundWindow", h_GetForegroundWindow }, { "ShowWindow", h_ShowWindow }, { "SetWindowPos", h_SetWindowPos },
    { "QueryPerformanceFrequency", h_QueryPerformanceFrequency }, { "QueryPerformanceCounter", h_QueryPerformanceCounter },
    { "GetTickCount", h_GetTickCount }, { "timeGetTime", h_GetTickCount }, { "GetLocalTime", h_GetLocalTime }, { "GetSystemTime", h_GetSystemTime }, { "GetProcAddress", h_GetProcAddress }, { "DialogBoxIndirectParamW", h_DialogBoxIndirectParamW },
    { "GetSystemTimeAsFileTime", h_GetSystemTimeAsFileTime }, { "_BinkWait@4", h_BinkWaitReal, (void **)&o_BinkWait },
    { "DirectInput8Create", h_DirectInput8Create, (void **)&o_DirectInput8Create }, { "GetAsyncKeyState", h_GetAsyncKeyState }, { "GetKeyState", h_GetKeyState }, { "SetFocus", h_SetFocus }, { "GetFocus", h_GetFocus }, { "SetCursorPos", h_SetCursorPos }, { "SetForegroundWindow", h_SetForegroundWindow },
    { "SystemParametersInfoA", h_SystemParametersInfoA }, { "ShellExecuteA", h_ShellExecuteA }, { "ShellExecuteW", h_ShellExecuteW }, { "WinExec", h_WinExec },
    { "CreateProcessA", h_CreateProcessA }, { "OutputDebugStringA", h_OutputDebugStringA }, { "OutputDebugStringW", h_OutputDebugStringW },
    { "RegOpenKeyExA", h_RegOpenKeyExA, (void **)&o_RegOpenKeyExA },
    { "RegQueryValueExA", h_RegQueryValueExA, (void **)&o_RegQueryValueExA },
    { "RegCloseKey", h_RegCloseKey, (void **)&o_RegCloseKey }, { "CreateFileA", h_CreateFileA, (void **)&o_CreateFileA },
    { "LoadLibraryA", h_LoadLibraryA, (void **)&o_LoadLibraryA }, { "CreateMutexA", h_CreateMutexA },
    { "CreateSemaphoreA", h_CreateSemaphoreA }, { "ExitProcess", h_ExitProcess, (void **)&o_ExitProcess }, { "SwapBuffers", h_SwapBuffers }, { "Direct3DCreate8", h_Direct3DCreate8, (void **)&o_Direct3DCreate8 }
};

static void fn_vInstall(void)
{
    BYTE *pBase = (BYTE *)GetModuleHandleA(NULL);
    IMAGE_NT_HEADERS *pNt = (IMAGE_NT_HEADERS *)(pBase + ((IMAGE_DOS_HEADER *)pBase)->e_lfanew);
    IMAGE_IMPORT_DESCRIPTOR *pImport = (IMAGE_IMPORT_DESCRIPTOR *)(pBase + pNt->OptionalHeader.DataDirectory[1].VirtualAddress);
    IMAGE_SECTION_HEADER *pSection = IMAGE_FIRST_SECTION(pNt);
    void *(WINAPI *pfnAdd)(ULONG, void *) = (void *(WINAPI *)(ULONG, void *))GetProcAddress(GetModuleHandleA("kernel32"), "AddVectoredExceptionHandler");
    int i, n = 0;

    gs_xTextLow = (tdxAddress)pBase + pSection->VirtualAddress;
    gs_xTextHigh = gs_xTextLow + pSection->Misc.VirtualSize;
    for (; pImport->Name; pImport++)
    {
        tdxAddress *pName = (tdxAddress *)(pBase + (pImport->OriginalFirstThunk ? pImport->OriginalFirstThunk : pImport->FirstThunk));
        void **p_pvSlot = (void **)(pBase + pImport->FirstThunk);

        for (; *pName; pName++, p_pvSlot++)
        {
            if (*pName >> (sizeof(tdxAddress) * 8 - 1))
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
    if (gs_bVirtual)        /* the processor's counter: a breakpoint in its place, answered in fn_lFault */
    {
        BYTE *pCode = (BYTE *)gs_xTextLow;
        DWORD dwOld;

        VirtualProtect(pCode, (SIZE_T)(gs_xTextHigh - gs_xTextLow), PAGE_EXECUTE_READWRITE, &dwOld);
        /* the same two bytes also occur inside addresses; behind the instruction eax is stored, edx popped, edi or edx pushed; with 64 bits rdx is shifted.
           The log says how many were found: 3 in retail and in the port */
        for (; pCode < (BYTE *)gs_xTextHigh - 5; pCode++)
            if (pCode[0] == 0x0F && pCode[1] == 0x31 && (pCode[2] == 0x89 || (pCode[2] == 0x48 && pCode[3] == 0xC1 && pCode[4] == 0xE2) || pCode[2] == 0x5A || pCode[2] == 0x57 || pCode[2] == 0x52) && gs_iRdtsc < 8)
            {
                gs_a_pRdtsc[gs_iRdtsc++] = pCode;
                pCode[0] = 0xCC;
                pCode[1] = 0x90;
            }
    }
    fn_vLog("%d imports and %d rdtsc replaced, code " F "-" F, n, gs_iRdtsc, M_Shown(gs_xTextLow), M_Shown(gs_xTextHigh));
}

BOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, void *pvUnused)
{
    static char gs_szKeys[4096];
    char szValue[128], szPath[MAX_PATH + 16];

    if (dwReason == DLL_PROCESS_ATTACH)
    {
        InitializeCriticalSection(&gs_stLock);
        gs_dwStart = GetTickCount();
#ifdef _WIN64
        gs_xMoved = (tdxAddress)GetModuleHandleA(NULL) - C_xLinkedFor;
#endif
        GetModuleFileNameA(NULL, gs_szFolder, MAX_PATH);
        strcpy(gs_szProgram, gs_szFolder);
        *strrchr(gs_szProgram, '.') = 0;
        *strrchr(gs_szFolder, '\\') = 0;
        if (GetEnvironmentVariableA("R3_SHOTS", szValue, sizeof(szValue)))
            gs_lShotEvery = atol(szValue);
        if (GetEnvironmentVariableA("R3_WATCH", szValue, sizeof(szValue)))
            fn_iReadAddresses(szValue, &gs_xWatch, 1);
        if (GetEnvironmentVariableA("R3_CALLS", szValue, sizeof(szValue)))
        {
            fn_iReadAddresses(szValue, gs_a_xCalled, 3);
            sprintf(szPath, "%s.calls", gs_szProgram);
            gs_pCalls = fopen(szPath, "w");
        }
        gs_bVisible = GetEnvironmentVariableA("R3_VISIBLE", szValue, sizeof(szValue)) != 0;
        SetEnvironmentVariableA("SDL_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT", "0x0000/0x0000");      /* no pad */
        gs_bSound = GetEnvironmentVariableA("R3_SOUND", szValue, sizeof(szValue)) != 0;
        if (GetEnvironmentVariableA("R3_PACE", szValue, sizeof(szValue)) && atol(szValue) > 0)
            gs_lPace = atol(szValue);
        if (GetEnvironmentVariableA("R3_AWAY", szValue, sizeof(szValue)))
            gs_lAway = atol(szValue);
        if (GetEnvironmentVariableA("R3_CLOSE", szValue, sizeof(szValue)))
            gs_lClose = atol(szValue);
        gs_bSkip = GetEnvironmentVariableA("R3_SKIP", szValue, sizeof(szValue)) != 0;
        if (GetEnvironmentVariableA("R3_FRAMES", szValue, sizeof(szValue)))
            gs_lEnd = atol(szValue);
        if (GetEnvironmentVariableA("R3_TIMES", szValue, sizeof(szValue)))
            sscanf(szValue, "%ld-%ld", &gs_lTimesFirst, &gs_lTimesLast);
        if (GetEnvironmentVariableA("R3_CLOCK", szValue, sizeof(szValue)))       /* the clock starts that many microseconds later (or earlier) */
            gs_i64Clock = atol(szValue) * 10;
        gs_bVirtual = !GetEnvironmentVariableA("R3_REAL_TIME", szValue, sizeof(szValue));
        if (GetEnvironmentVariableA("R3_KEYS", gs_szKeys, sizeof(gs_szKeys)))
        {
            char *p = strtok(gs_szKeys, ",");

            for (; p && gs_iKeys < 256; p = strtok(NULL, ","))
                if (sscanf(p, "%ld:%ld:%ld", &gs_a_stKeys[gs_iKeys].lFrame, &gs_a_stKeys[gs_iKeys].lKey, &gs_a_stKeys[gs_iKeys].lFrames) == 3)
                    gs_iKeys++;
        }
        sprintf(szPath, "%s.frames", gs_szProgram);
        gs_pFrames = fopen(szPath, "w");
        sprintf(szPath, "%s.textures", gs_szProgram);
        gs_pTextures = fopen(szPath, "w");
        if (GetEnvironmentVariableA("R3_STACK", szValue, sizeof(szValue)))
            sscanf(szValue, "%ld:%ld", &gs_lStackFrame, &gs_lStackFirst);
        if (GetEnvironmentVariableA("R3_TRACE", szValue, sizeof(szValue)) && sscanf(szValue, "%ld-%ld", &gs_lTraceFirst, &gs_lTraceLast) == 2)
        {
            sprintf(szPath, "%s.trace", gs_szProgram);
            gs_pTrace = fopen(szPath, "w");
        }
        if (GetEnvironmentVariableA("R3_LEVEL", szValue, sizeof(szValue)))      /* ADDRESS:NAME, the first level of a new game */
        {
            static char gs_szLevel[64];
            tdxAddress xNames = 0;

            strcpy(gs_szLevel, strchr(szValue, ':') + 1);
            fn_iReadAddresses(szValue, &xNames, 1);
            fn_vLog("level %s instead of %s", gs_szLevel, ((char **)xNames)[1]);
            ((char **)xNames)[1] = gs_szLevel;
        }
        if (GetEnvironmentVariableA("R3_VIDEO", szValue, sizeof(szValue)))
        {
            tdxAddress a_x[4] = { 0, 0, 0, 0 };

            fn_iReadAddresses(szValue, a_x, 4);
            *(tdxAddress *)&gs_pfnGetShown = a_x[2];
            *(tdxAddress *)&gs_pfnFreePicture = a_x[3];
            if (gs_bVirtual)
                fn_vJump(a_x[0], h_iGetNbPicturesDue);
            if (!gs_bVisible)
                fn_vJump(a_x[1], h_bIsKeyDown);
        }
        fn_vInstall();
        if (GetEnvironmentVariableA("R3_WHERE", szValue, sizeof(szValue)))
        {
            DWORD dwId;
            CloseHandle(CreateRemoteThread(GetCurrentProcess(), NULL, 0, fn_dwWhere, (void *)(tdxAddress)atol(szValue), 0, &dwId));     /* AddressSanitizer's CreateThread waits for the thread, which cannot start in here */
        }
    }
    return TRUE;
}

#else

/* R3_DEBUG: an end the program itself cannot see (damaged stack, abort) is printed with the addresses on the stack */
static void fn_vDebug(HANDLE hProcess, DWORD dwSeconds)
{
    DWORD dwEnd = GetTickCount() + dwSeconds * 1000;
    DEBUG_EVENT e;

    while ((int)(dwEnd - GetTickCount()) > 0)
    {
        DWORD dwAnswer = DBG_CONTINUE;

        if (!WaitForDebugEvent(&e, 1000))
            continue;
        if (e.dwDebugEventCode == EXIT_PROCESS_DEBUG_EVENT)
        {
            ContinueDebugEvent(e.dwProcessId, e.dwThreadId, DBG_CONTINUE);
            return;
        }
        if (e.dwDebugEventCode == CREATE_PROCESS_DEBUG_EVENT)
        {
#ifdef _WIN64
            gs_xMoved = (tdxAddress)e.u.CreateProcessInfo.lpBaseOfImage - C_xLinkedFor;
#endif
        }
        if (e.dwDebugEventCode == EXCEPTION_DEBUG_EVENT && e.u.Exception.ExceptionRecord.ExceptionCode != EXCEPTION_BREAKPOINT)
        {
            dwAnswer = DBG_EXCEPTION_NOT_HANDLED;
            if (!e.u.Exception.dwFirstChance || e.u.Exception.ExceptionRecord.ExceptionCode == 0xC0000409)
            {
                HANDLE (WINAPI *pfnOpen)(DWORD, BOOL, DWORD) = (HANDLE (WINAPI *)(DWORD, BOOL, DWORD))GetProcAddress(GetModuleHandleA("kernel32"), "OpenThread");
                HANDLE hThread = pfnOpen(THREAD_ALL_ACCESS, FALSE, e.dwThreadId);
                tdxAddress a_x[512];
                SIZE_T dwDone = 0;
                CONTEXT c;
                int i;

                c.ContextFlags = CONTEXT_CONTROL;
                GetThreadContext(hThread, &c);
                memset(a_x, 0, sizeof(a_x));
                ReadProcessMemory(hProcess, (void *)c.M_Reg(sp), a_x, sizeof(a_x), &dwDone);
                printf("STOPPED %08lx parameter %lx stack " F, e.u.Exception.ExceptionRecord.ExceptionCode, (DWORD)e.u.Exception.ExceptionRecord.ExceptionInformation[0], M_Shown(c.M_Reg(ip)));
                for (i = 0; i < 512; i++)
                    if (M_Shown(a_x[i]) >= (sizeof(void *) == 8 ? 0x140001000 : 0x401000) && M_Shown(a_x[i]) < (sizeof(void *) == 8 ? 0x140600000 : 0xA00000))
                        printf(" " F, M_Shown(a_x[i]));
                printf("\n");
                fflush(stdout);
            }
        }
        ContinueDebugEvent(e.dwProcessId, e.dwThreadId, dwAnswer);
    }
}

int main(int argc, char **argv)
{
    STARTUPINFOA stStart;
    PROCESS_INFORMATION stProcess;
    char szCommand[MAX_PATH + 4], szFolder[MAX_PATH];
    HANDLE hThread;
    void *pvRemote;
    DWORD dwCode, dwId;
    SIZE_T dwDone;

    if (argc < 4)
        return 2;
    memset(&stStart, 0, sizeof(stStart));
    stStart.cb = sizeof(stStart);
    sprintf(szCommand, "\"%s\"", argv[3]);
    strcpy(szFolder, argv[3]);
    *strrchr(szFolder, '\\') = 0;
    if (getenv("R3_HOME"))
        strcpy(szFolder, getenv("R3_HOME"));
    if (!CreateProcessA(argv[3], szCommand, NULL, NULL, FALSE, CREATE_SUSPENDED | IDLE_PRIORITY_CLASS | (getenv("R3_DEBUG") ? DEBUG_ONLY_THIS_PROCESS : 0), NULL, szFolder, &stStart, &stProcess))
    {
        printf("does not start: %lu\n", GetLastError());
        return 2;
    }
    pvRemote = VirtualAllocEx(stProcess.hProcess, NULL, MAX_PATH, MEM_COMMIT, PAGE_READWRITE);
    WriteProcessMemory(stProcess.hProcess, pvRemote, argv[2], strlen(argv[2]) + 1, &dwDone);
    if (getenv("R3_SANITIZER") || getenv("R3_DEBUG"))     /* its start hangs in a foreign thread: the main thread loads run.dll, before the program begins */
        dwCode = QueueUserAPC((void *)GetProcAddress(GetModuleHandleA("kernel32"), "LoadLibraryA"), stProcess.hThread, (tdxAddress)pvRemote);
    else
    {
        hThread = CreateRemoteThread(stProcess.hProcess, NULL, 0, (LPTHREAD_START_ROUTINE)GetProcAddress(GetModuleHandleA("kernel32"), "LoadLibraryA"), pvRemote, 0, &dwId);
        WaitForSingleObject(hThread, 20000);
        GetExitCodeThread(hThread, &dwCode);
    }
    if (!dwCode || dwCode == STILL_ACTIVE)
    {
        printf("run.dll was not loaded\n");
        TerminateProcess(stProcess.hProcess, 1);
        return 2;
    }
    if (getenv("R3_WATCH") || getenv("R3_CALLS"))
    {
        tdxAddress a_x[3] = { 0, 0, 0 };
        CONTEXT c;

#ifdef _WIN64
        c.ContextFlags = CONTEXT_INTEGER;
        GetThreadContext(stProcess.hThread, &c);                /* before it runs rdx points to its PEB, where it stands is 16 bytes further */
        ReadProcessMemory(stProcess.hProcess, (void *)(c.Rdx + 16), &gs_xMoved, sizeof(gs_xMoved), &dwDone);
        gs_xMoved -= C_xLinkedFor;
#endif
        c.ContextFlags = CONTEXT_DEBUG_REGISTERS;
        GetThreadContext(stProcess.hThread, &c);
        c.Dr7 = 0;
        if (getenv("R3_WATCH") && !getenv("R3_TRACE"))     /* else from the first traced picture on */
        {
            fn_iReadAddresses(getenv("R3_WATCH"), a_x, 1);
            c.Dr0 = a_x[0];
            c.Dr7 |= 0x000D0001;                            /* four bytes, writes */
        }
        if (getenv("R3_CALLS"))
        {
            int n = fn_iReadAddresses(getenv("R3_CALLS"), a_x, 3);

            c.Dr1 = a_x[0], c.Dr2 = a_x[1], c.Dr3 = a_x[2];
            c.Dr7 |= n == 3 ? 0x54 : n == 2 ? 0x14 : 0x04;  /* the instructions there */
        }
        SetThreadContext(stProcess.hThread, &c);
    }
    ResumeThread(stProcess.hThread);
    if (getenv("R3_DEBUG"))
        fn_vDebug(stProcess.hProcess, atol(argv[1]));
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
