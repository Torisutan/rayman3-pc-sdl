/* lnxrun.c : what run.c is on Windows, for the Linux program: LD_PRELOAD=lnxrun.so (tools/ref/lnxrun.py)
 *
 * The clock goes by 1/60 s with every picture, and so does the sound (unless R3_SOUND records it): the same run gives the same pictures, however busy
 * the computer is. The keyboard is a script, videos are skipped, pictures go to FOLDER_FRAME.bmp.
 * R3_SYMBOLS: addresses in the program, in the order of gs_a_p_vSymbol. Pictures are counted where the driver shows them. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>
#include <SDL3/SDL.h>
#include <vulkan/vulkan.h>

enum { E_MapName, E_Scancode, E_GetNbPicturesDue, E_IsKeyDown, E_ShownGL, E_ShownVK, E_FreePicture, E_NbSymbols };
struct tdstPicture { unsigned int uiWidth, uiHeight, uiFormat; unsigned char ucBits, *p_ucBits; };

#define M_Next(Name) ((__typeof__(&Name))dlsym(RTLD_NEXT, #Name))

static unsigned long gs_a_ulSymbol[E_NbSymbols];
static struct { long lFrame, lKey, lFrames; } gs_a_stKey[256];
static int gs_iNbKeys;
static struct { long lFrame, lButton, lFrames; } gs_a_stPad[256];     /* R3_PAD: SDL's number of the button, 100 + 2 * axis (+ 1: the other way) */
static int gs_iNbPad;
static SDL_Joystick *gs_p_stPad;
static int *gs_a_p_iWatch[16];              /* R3_WATCH: addresses whose values stand behind every picture */
static int gs_iNbWatch;
static long gs_lFrame, gs_lLooks, gs_lLooksFrame, gs_lEnd, gs_lShotEvery;
static long long gs_llClock;                /* 10 MHz */
static long gs_lRate = 60, gs_lKeyRate = 60;                  /* R3_RATE: pictures a second, and what the monitor says; the keys keep their time. N/M: the game makes only M of them */
#define C_lLogoPictures 220                 /* a video has one picture with every picture of the game: as many at any rate */
#define M_lAtRate(lFrame) ((lFrame) <= C_lLogoPictures ? (lFrame) : C_lLogoPictures + ((lFrame) - C_lLogoPictures) * gs_lKeyRate / 60)
static pthread_t gs_stMain;
static FILE *gs_p_stFrames;
static char gs_szFolder[512];              /* the game goes to its own folder */
static bool gs_a_bKeyboard[SDL_SCANCODE_COUNT];

/* ---- clock: as in run.c ---- */

static long long fn_llLook(int iStep)
{
    if (!pthread_equal(pthread_self(), gs_stMain))
        return gs_llClock;
    if (gs_lLooksFrame != gs_lFrame)
    {
        gs_lLooksFrame = gs_lFrame;
        gs_lLooks = 0;
    }
    if (!gs_lFrame || ++gs_lLooks > 20000)
        gs_llClock += iStep;
    return gs_llClock;
}

Uint64 SDL_GetPerformanceFrequency(void) { return 10000000; }
Uint64 SDL_GetPerformanceCounter(void) { return fn_llLook(10); }
Uint64 SDL_GetTicksNS(void) { return fn_llLook(10) * 100; }
Uint64 SDL_GetTicks(void) { return fn_llLook(10) / 10000; }
bool SDL_GetCurrentTime(SDL_Time *p_llTime) { *p_llTime = (126890000000000000LL - 116444736000000000LL + fn_llLook(0)) * 100; return true; }
time_t time(time_t *p) { time_t t = (126890000000000000LL - 116444736000000000LL + fn_llLook(0)) / 10000000; if (p) *p = t; return t; }

const SDL_DisplayMode *SDL_GetCurrentDisplayMode(SDL_DisplayID uiDisplay)
{
    static SDL_DisplayMode st;
    const SDL_DisplayMode *p_st = ((const SDL_DisplayMode *(*)(SDL_DisplayID))dlsym(RTLD_NEXT, "SDL_GetCurrentDisplayMode"))(uiDisplay);

    if (!p_st || gs_lRate == 60)
        return p_st;
    st = *p_st;
    st.refresh_rate = (float)gs_lRate;
    return &st;
}

static bool gs_bSound;
static long long fn_llRealTime(void)        /* nanoseconds, as in paced.c */
{
    struct timespec st;

    clock_gettime(CLOCK_MONOTONIC, &st);
    return st.tv_sec * 1000000000LL + st.tv_nsec;
}

/* ---- input ---- */

const bool *SDL_GetKeyboardState(int *p_iNb)
{
    int i;

    memset(gs_a_bKeyboard, 0, sizeof(gs_a_bKeyboard));
    for (i = 0; i < gs_iNbKeys; i++)
        if (gs_lFrame >= gs_a_stKey[i].lFrame && gs_lFrame < gs_a_stKey[i].lFrame + gs_a_stKey[i].lFrames)
            gs_a_bKeyboard[((int *)gs_a_ulSymbol[E_Scancode])[gs_a_stKey[i].lKey]] = true;
    if (p_iNb)
        *p_iNb = SDL_SCANCODE_COUNT;
    return gs_a_bKeyboard;
}
static void fn_vMovePad(void)
{
    int i;

    for (i = 0; i < SDL_GAMEPAD_AXIS_COUNT; i++)
        SDL_SetJoystickVirtualAxis(gs_p_stPad, i, i < SDL_GAMEPAD_AXIS_LEFT_TRIGGER ? 0 : -32768);
    for (i = 0; i < SDL_GAMEPAD_BUTTON_COUNT; i++)
        SDL_SetJoystickVirtualButton(gs_p_stPad, i, false);
    for (i = 0; i < gs_iNbPad; i++)
        if (gs_lFrame >= gs_a_stPad[i].lFrame && gs_lFrame < gs_a_stPad[i].lFrame + gs_a_stPad[i].lFrames)
        {
            if (gs_a_stPad[i].lButton < 100)
                SDL_SetJoystickVirtualButton(gs_p_stPad, gs_a_stPad[i].lButton, true);
            else
                SDL_SetJoystickVirtualAxis(gs_p_stPad, (gs_a_stPad[i].lButton - 100) / 2, gs_a_stPad[i].lButton & 1 ? -32768 : 32767);
        }
}
bool SDL_InitSubSystem(SDL_InitFlags ulFlags)
{
    SDL_VirtualJoystickDesc stPad;
    bool bDone = M_Next(SDL_InitSubSystem)(ulFlags);

    if (bDone && (ulFlags & SDL_INIT_GAMEPAD) && gs_iNbPad && !gs_p_stPad)
    {
        SDL_INIT_INTERFACE(&stPad);
        stPad.type = SDL_JOYSTICK_TYPE_GAMEPAD;
        stPad.naxes = SDL_GAMEPAD_AXIS_COUNT;
        stPad.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
        stPad.name = "lnxrun";
        gs_p_stPad = SDL_OpenJoystick(SDL_AttachVirtualJoystick(&stPad));
        fn_vMovePad();
    }
    return bDone;
}
SDL_MouseButtonFlags SDL_GetRelativeMouseState(float *p_x, float *p_y) { *p_x = *p_y = 0; return 0; }
SDL_Window *SDL_GetKeyboardFocus(void)      /* the only window has it, without a window manager too */
{
    SDL_Window **d_p_stWindow = SDL_GetWindows(NULL), *p_stWindow = d_p_stWindow ? d_p_stWindow[0] : NULL;

    SDL_free(d_p_stWindow);
    return p_stWindow;
}
static int fn_iOneIsDue(void) { return 1; }
static unsigned char fn_ucSpaceIsDown(unsigned char ucKey) { return ucKey == 0x39; }

static void fn_vJump(unsigned long ulFrom, void *p_vTo)
{
    unsigned char *p = (unsigned char *)ulFrom;

    unsigned long ulPage = sysconf(_SC_PAGESIZE);

    mprotect((void *)(ulFrom & ~(ulPage - 1)), 2 * ulPage, PROT_READ | PROT_WRITE | PROT_EXEC);
#ifdef __aarch64__
    ((unsigned int *)p)[0] = 0x58000050;        /* ldr x16, the address behind the next instruction */
    ((unsigned int *)p)[1] = 0xD61F0200;        /* br x16 */
    *(void **)(p + 8) = p_vTo;
    __builtin___clear_cache((char *)p, (char *)p + 16);
#elif defined(__LP64__)             /* this library is further away than a relative jump reaches */
    memcpy(p, "\x48\xB8", 2);                      /* mov rax, p_vTo */
    memcpy(p + 2, &p_vTo, 8);
    memcpy(p + 10, "\xFF\xE0", 2);                 /* jmp rax */
#else
    p[0] = 0xE9;
    *(int *)(p + 1) = (int)((unsigned char *)p_vTo - (p + 5));
#endif
}

/* ---- pictures ---- */

static void fn_vPut(FILE *p_stFile, unsigned int uiValue, int iSize) { fwrite(&uiValue, iSize, 1, p_stFile); }

static void fn_vShown(int eGetPicture)
{
    char szPath[600];
    FILE *p_stFile;
    struct tdstPicture *p;

    int i;

    fprintf(gs_p_stFrames, "%ld clock %lld at %lld", gs_lFrame, gs_llClock / 10000, fn_llRealTime() / 1000000);
    for (i = 0; i < gs_iNbWatch; i++)
        fprintf(gs_p_stFrames, " %d", *gs_a_p_iWatch[i]);
    fputc('\n', gs_p_stFrames);
    fflush(gs_p_stFrames);
    if (gs_lShotEvery && gs_lFrame % gs_lShotEvery == 0 && (p = ((struct tdstPicture *(*)(void))gs_a_ulSymbol[eGetPicture])()) != NULL)
    {
        snprintf(szPath, sizeof(szPath), "%s/lnx_%05ld.bmp", gs_szFolder, gs_lFrame);
        p_stFile = fopen(szPath, "wb");
        fn_vPut(p_stFile, 0x4D42, 2); fn_vPut(p_stFile, 54 + p->uiWidth * p->uiHeight * 4, 4); fn_vPut(p_stFile, 0, 4); fn_vPut(p_stFile, 54, 4);
        fn_vPut(p_stFile, 40, 4); fn_vPut(p_stFile, p->uiWidth, 4); fn_vPut(p_stFile, -p->uiHeight, 4); fn_vPut(p_stFile, 1 | 32 << 16, 4);
        fn_vPut(p_stFile, 0, 4); fn_vPut(p_stFile, 0, 4); fn_vPut(p_stFile, 0, 4); fn_vPut(p_stFile, 0, 4); fn_vPut(p_stFile, 0, 4); fn_vPut(p_stFile, 0, 4);
        fwrite(p->p_ucBits, 4, p->uiWidth * p->uiHeight, p_stFile);
        fclose(p_stFile);
        ((void (*)(struct tdstPicture **))gs_a_ulSymbol[E_FreePicture])(&p);
    }
    if (gs_lFrame == gs_lEnd)
    {
        fflush(NULL);
        _exit(0);
    }
}
/* R3_SOUND: the sound is recorded; no more than 60 pictures a second then. If it is the .frames of another recording, every picture comes when it came
 * there: music goes on while a level loads, and that takes longer elsewhere */
static void fn_vKeepPace(void)
{
    static long long s_llNext;
    static long long s_llFirst, s_llFirstThere;
    static FILE *s_p_stOther;
    char szLine[200], *p;
    long long llNow = fn_llRealTime();

    if (!gs_lFrame)
        s_p_stOther = fopen(getenv("R3_SOUND"), "r");
    if (s_p_stOther && fgets(szLine, sizeof(szLine), s_p_stOther) && (p = strstr(szLine, " at ")) != NULL)
    {
        if (!s_llFirst)
        {
            s_llFirst = llNow;
            s_llFirstThere = atoll(p + 4);
        }
        s_llNext = s_llFirst + (atoll(p + 4) - s_llFirstThere) * 1000000;
    }
    for (; llNow < s_llNext; llNow = fn_llRealTime())
        usleep((s_llNext - llNow) / 1000 + 1);
    s_llNext = (s_llNext > llNow - 1000000000 / 60 ? s_llNext : llNow - 1000000000 / 60) + 1000000000 / 60;
}

/* ---- sound in step with the pictures ---- */

static SDL_AudioStream *gs_p_stStream;
static SDL_AudioStreamCallback gs_pfnGetSound;
static void *gs_p_vSoundParam;
static int gs_iBytesAPicture;
static pthread_mutex_t gs_stStep = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t gs_stStepped = PTHREAD_COND_INITIALIZER, gs_stAsleep = PTHREAD_COND_INITIALIZER;
enum { E_ThreadSound, E_ThreadReadAhead, E_NbThreads };   /* they work in this order */
static long long gs_a_llWake[E_NbThreads];  /* the threads of the game sleep until then, 0: running */
static bool gs_a_bStarted[E_NbThreads];
static bool gs_bEnd;                        /* the game waits for its threads to end */

static void fn_vWaitAtMost(pthread_cond_t *p_stCond, int iSeconds, int *p_iError)
{
    struct timespec st;

    clock_gettime(CLOCK_REALTIME, &st);
    st.tv_sec += iSeconds;
    *p_iError = pthread_cond_timedwait(p_stCond, &gs_stStep, &st);
}
static bool fn_bAsleep(int iThread) { return !gs_a_bStarted[iThread] || gs_a_llWake[iThread] > gs_llClock; }
/* the threads of the game work while the main thread changes the picture, one after the other with it, never beside it */
void SDL_Delay(Uint32 uiMilliSeconds)
{
    int iError = 0, iThread;
    char a_cName[16];

    if (gs_bSound || gs_bEnd || pthread_equal(pthread_self(), gs_stMain))
    {
        M_Next(SDL_Delay)(uiMilliSeconds);
        return;
    }
    pthread_getname_np(pthread_self(), a_cName, sizeof(a_cName));
    iThread = strcmp(a_cName, "sound") ? E_ThreadReadAhead : E_ThreadSound;
    pthread_mutex_lock(&gs_stStep);
    gs_a_llWake[iThread] = gs_llClock + (uiMilliSeconds ? uiMilliSeconds : 1) * 10000LL;
    pthread_cond_signal(&gs_stAsleep);
    pthread_cond_broadcast(&gs_stStepped);
    while ((gs_llClock < gs_a_llWake[iThread] || (iThread > 0 && !fn_bAsleep(iThread - 1))) && !gs_bEnd)
        fn_vWaitAtMost(&gs_stStepped, 1, &iError);
    gs_a_llWake[iThread] = 0;
    pthread_mutex_unlock(&gs_stStep);
}
SDL_Thread *SDL_CreateThreadRuntime(SDL_ThreadFunction pfn, const char *czName, void *p_vData, SDL_FunctionPointer pfnBegin, SDL_FunctionPointer pfnEnd)
{
    if (!strcmp(czName, "sound"))
        gs_a_bStarted[E_ThreadSound] = true;
    else if (!strcmp(czName, "read ahead"))
        gs_a_bStarted[E_ThreadReadAhead] = true;
    return M_Next(SDL_CreateThreadRuntime)(pfn, czName, p_vData, pfnBegin, pfnEnd);
}
void SDL_WaitThread(SDL_Thread *p_stThread, int *p_iStatus)
{
    gs_bEnd = true;
    M_Next(SDL_WaitThread)(p_stThread, p_iStatus);
}
SDL_AudioStream *SDL_OpenAudioDeviceStream(SDL_AudioDeviceID uiDevice, const SDL_AudioSpec *p_stSpec, SDL_AudioStreamCallback pfn, void *p_vParam)
{
    if (gs_bSound || !pfn)
        return M_Next(SDL_OpenAudioDeviceStream)(uiDevice, p_stSpec, pfn, p_vParam);
    gs_pfnGetSound = pfn;
    gs_p_vSoundParam = p_vParam;
    gs_iBytesAPicture = p_stSpec->freq / gs_lRate * SDL_AUDIO_FRAMESIZE(*p_stSpec);
    return gs_p_stStream = SDL_CreateAudioStream(p_stSpec, p_stSpec);
}
bool SDL_ResumeAudioStreamDevice(SDL_AudioStream *p_stStream) { return p_stStream == gs_p_stStream || M_Next(SDL_ResumeAudioStreamDevice)(p_stStream); }
void SDL_DestroyAudioStream(SDL_AudioStream *p_stStream)
{
    if (p_stStream == gs_p_stStream)
        gs_p_stStream = NULL;
    M_Next(SDL_DestroyAudioStream)(p_stStream);
}
static void fn_vStepSound(void)
{
    int iError = 0;

    pthread_mutex_lock(&gs_stStep);
    gs_llClock += gs_lRate == 60 ? 166667 : 10000000 / gs_lRate;
    pthread_cond_broadcast(&gs_stStepped);
    while (!(fn_bAsleep(E_ThreadSound) && fn_bAsleep(E_ThreadReadAhead)) && !gs_bEnd && !iError)
        fn_vWaitAtMost(&gs_stAsleep, 60, &iError);
    if (iError)
    {
        fprintf(stderr, "lnxrun: a thread of the game does not come to rest\n");
        gs_bEnd = true;
    }
    pthread_mutex_unlock(&gs_stStep);
    if (gs_p_stStream)
    {
        gs_pfnGetSound(gs_p_vSoundParam, gs_p_stStream, gs_iBytesAPicture, gs_iBytesAPicture);
        SDL_ClearAudioStream(gs_p_stStream);
    }
}
static void fn_vCount(void)
{
    if (gs_bSound)
        fn_vKeepPace();
    gs_lFrame++;
    if (gs_bSound)
        gs_llClock += gs_lRate == 60 ? 166667 : 10000000 / gs_lRate;
    else
        fn_vStepSound();
    if (gs_p_stPad)
        fn_vMovePad();
}

bool SDL_GL_SwapWindow(SDL_Window *p_stWindow)
{
    bool bDone;

    fn_vCount();
    bDone = M_Next(SDL_GL_SwapWindow)(p_stWindow);
    fn_vShown(E_ShownGL);
    return bDone;
}
bool SDL_GL_SetSwapInterval(int iInterval) { return M_Next(SDL_GL_SetSwapInterval)(0); }

static PFN_vkGetInstanceProcAddr gs_pfnInstance;
static PFN_vkGetDeviceProcAddr gs_pfnDevice;
static PFN_vkQueuePresentKHR gs_pfnPresent;
static VkResult fn_ePresent(VkQueue hQueue, const VkPresentInfoKHR *p_stInfo)
{
    VkResult eResult;

    fn_vCount();
    eResult = gs_pfnPresent(hQueue, p_stInfo);
    fn_vShown(E_ShownVK);
    return eResult;
}
static PFN_vkVoidFunction fn_pfnGetDevice(VkDevice hDevice, const char *szName)
{
    PFN_vkVoidFunction pfn = gs_pfnDevice(hDevice, szName);

    if (strcmp(szName, "vkQueuePresentKHR"))
        return pfn;
    gs_pfnPresent = (PFN_vkQueuePresentKHR)pfn;
    return (PFN_vkVoidFunction)fn_ePresent;
}
static PFN_vkVoidFunction fn_pfnGetInstance(VkInstance hInstance, const char *szName)
{
    PFN_vkVoidFunction pfn = gs_pfnInstance(hInstance, szName);

    if (!strcmp(szName, "vkGetDeviceProcAddr"))
    {
        gs_pfnDevice = (PFN_vkGetDeviceProcAddr)pfn;
        return (PFN_vkVoidFunction)fn_pfnGetDevice;
    }
    if (!strcmp(szName, "vkQueuePresentKHR"))
    {
        gs_pfnPresent = (PFN_vkQueuePresentKHR)pfn;
        return (PFN_vkVoidFunction)fn_ePresent;
    }
    return pfn;
}
SDL_FunctionPointer SDL_Vulkan_GetVkGetInstanceProcAddr(void)
{
    gs_pfnInstance = (PFN_vkGetInstanceProcAddr)M_Next(SDL_Vulkan_GetVkGetInstanceProcAddr)();
    return gs_pfnInstance ? (SDL_FunctionPointer)fn_pfnGetInstance : NULL;
}

/* ---- start ---- */

__attribute__((constructor)) static void fn_vStart(void)
{
    static char gs_szLevel[64];
    char *p, *szSymbols = getenv("R3_SYMBOLS");
    int i;

    if (!szSymbols)             /* a program the game or SDL starts */
        return;
    gs_stMain = pthread_self();
    if (!getcwd(gs_szFolder, sizeof(gs_szFolder)))
        return;
    for (i = 0, p = szSymbols; i < E_NbSymbols; i++, p++)
        gs_a_ulSymbol[i] = strtoul(p, &p, 16);
    if (getenv("R3_FRAMES"))
        gs_lEnd = atol(getenv("R3_FRAMES"));
    if (getenv("R3_SHOTS"))
        gs_lShotEvery = atol(getenv("R3_SHOTS"));
    gs_bSound = getenv("R3_SOUND") != NULL;
    if (getenv("R3_CLOCK"))
        gs_llClock = atoll(getenv("R3_CLOCK"));
    if (getenv("R3_RATE"))
        gs_lKeyRate = sscanf(getenv("R3_RATE"), "%ld/%ld", &gs_lRate, &gs_lKeyRate) == 2 ? gs_lKeyRate : gs_lRate;
    for (p = getenv("R3_KEYS"); p && gs_iNbKeys < 256; p = strchr(p, ','))
        if (sscanf(p += *p == ',', "%ld:%ld:%ld", &gs_a_stKey[gs_iNbKeys].lFrame, &gs_a_stKey[gs_iNbKeys].lKey, &gs_a_stKey[gs_iNbKeys].lFrames) == 3)
        {
            gs_a_stKey[gs_iNbKeys].lFrames = gs_a_stKey[gs_iNbKeys].lFrames * gs_lKeyRate / 60;
            gs_a_stKey[gs_iNbKeys].lFrame = M_lAtRate(gs_a_stKey[gs_iNbKeys].lFrame);
            gs_iNbKeys++;
        }
    for (p = getenv("R3_PAD"); p && gs_iNbPad < 256; p = strchr(p, ','))
        if (sscanf(p += *p == ',', "%ld:%ld:%ld", &gs_a_stPad[gs_iNbPad].lFrame, &gs_a_stPad[gs_iNbPad].lButton, &gs_a_stPad[gs_iNbPad].lFrames) == 3)
        {
            gs_a_stPad[gs_iNbPad].lFrames = gs_a_stPad[gs_iNbPad].lFrames * gs_lKeyRate / 60;
            gs_a_stPad[gs_iNbPad].lFrame = M_lAtRate(gs_a_stPad[gs_iNbPad].lFrame);
            gs_iNbPad++;
        }
    for (p = getenv("R3_WATCH"); p && *p && gs_iNbWatch < 16; p += *p == ',')
        gs_a_p_iWatch[gs_iNbWatch++] = (int *)strtoul(p, &p, 16);
    if (getenv("R3_LEVEL"))
    {
        strncpy(gs_szLevel, getenv("R3_LEVEL"), sizeof(gs_szLevel) - 1);
        ((char **)gs_a_ulSymbol[E_MapName])[1] = gs_szLevel;
    }
    fn_vJump(gs_a_ulSymbol[E_GetNbPicturesDue], fn_iOneIsDue);
    fn_vJump(gs_a_ulSymbol[E_IsKeyDown], fn_ucSpaceIsDown);
    gs_p_stFrames = fopen("lnx.frames", "w");
    unsetenv("LD_PRELOAD");
}
