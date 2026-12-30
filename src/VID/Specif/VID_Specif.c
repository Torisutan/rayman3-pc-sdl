#include <stdio.h>
#include "VID.h"

#include "SND.h"
#include "GLD.h"
#include "GAM.h"
#include "RM3.h"

#include "IPT.h"
#include "GLI/PixFmt.h"
#include "VID/Specif/bink.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Specif/PC_Surface.h"
#include "DPT/DPT.h"
#include "GLI/Specif/DispMode.h"
#include "GLI/Specif/PC_DllInterface.h"
#include "GLI/DevVpt.h"

#define GAM_PC_M_bReleaseDrawSemaphore(hSemaphore) ReleaseSemaphore((hSemaphore), 1, 0)
#define GAM_PC_M_ulWaitDrawSemaphore(hSemaphore)   WaitForSingleObject((hSemaphore), 0xFFFFFFFF)

/* the videos keep their settings, and DPT the folder of the saved games, under the name of the game before */
#define C_szIniSection       "Rayman Arena"

#define C_ucWorstQuality     4         /* 0 is the best */
#define C_lVolumeUnit        206       /* of Bink, for one unit of the sound options */
#define C_lDefaultVolume     -1
#define C_ulNbFadeFrames     4

#define C_ulServiceTime      2000      /* in ms, between two calls */
#define C_ulRealtimeTime     250

/* BINKREALTIME.FramesTime: time the frames took, in ms for a second of video */
#define C_ulFramesTimeMin    800       /* outside of these the value is not used */
#define C_ulFramesTimeMax    2000
#define C_ulFramesTimeSlow   990
#define C_ulFramesTimeFast   960
#define C_ulMeanTimeFast     975
#define C_ulNbSlowChecks     3         /* in a row, before the quality changes */
#define C_ulNbFastChecks     10

#define C_KeyIsDown          0x8000    /* GetAsyncKeyState */

#define min(a,b)            (((a) < (b)) ? (a) : (b))

struct IDirect3DTexture8;

HBINK gs_hBink;
BINKREALTIME gs_stRealtime;
unsigned long gs_ulLastRealtimeCheck;
unsigned long gs_ulLastService;
unsigned long gs_ulCurrentTime;
unsigned long gs_ulNbRealtimeChecks;
unsigned long gs_ulMeanFramesTime;
unsigned long gs_ulNbSlowChecks;
unsigned long gs_ulNbFastChecks;
struct IPT_tdstEntryElement_ *gs_hStopVideo;
struct IDirect3DTexture8 *gs_p_stTexture;
void *gs_p_vBuffer;
long gs_lVideoVolume;
unsigned long gs_ulVideoWidth;
unsigned long gs_ulVideoHeight;
RECT gs_stRect;
unsigned char gs_bStopVideo;
struct tdstVideoQuality_ g_stVideoQuality;
HANDLE gs_hDrawSemaphore = NULL;
unsigned long gs_ulKeySequence = 0;

void VIDSPE_fn_vPlayFrames(void);
void VIDSPE_fn_vDoFrame(void);
void VIDSPE_fn_vDisplayFrame(void);

void VIDSPE_fn_vInitSound(void)
{
    BinkSetSoundSystem((BINKSNDSYSOPEN)BinkOpenDirectSound, 0);
    BinkSetSoundOnOff(NULL, 0);
    BinkSetIOSize(0x80000000);
}

void VIDSPE_fn_vReadUbiIniFile(void)
{
    char szFileName[MAX_PATH];

    GetWindowsDirectoryA(szFileName, MAX_PATH);
    strcat(szFileName, "/UbiSoft/Ubi.ini");
    g_stVideoQuality.ucWantedQuality = GetPrivateProfileIntA(C_szIniSection, "Video_WantedQuality", 0, szFileName);
    g_stVideoQuality.ucRealQuality = GetPrivateProfileIntA(C_szIniSection, "Video_RealQuality", 0, szFileName);
    g_stVideoQuality.ucBPP = GetPrivateProfileIntA(C_szIniSection, "Video_BPP", 32, szFileName);
    g_stVideoQuality.bAutoAdjustQuality = GetPrivateProfileIntA(C_szIniSection, "Video_AutoAdjustQuality", 1, szFileName);
}

void VIDSPE_fn_vWriteUbiIniFile(void)
{
    char szFileName[MAX_PATH];
    char szValue[256];

    GetWindowsDirectoryA(szFileName, MAX_PATH);
    strcat(szFileName, "/UbiSoft/Ubi.ini");
    sprintf(szValue, "%d", g_stVideoQuality.ucWantedQuality);
    WritePrivateProfileStringA(C_szIniSection, "Video_WantedQuality", szValue, szFileName);
    sprintf(szValue, "%d", g_stVideoQuality.ucRealQuality);
    WritePrivateProfileStringA(C_szIniSection, "Video_RealQuality", szValue, szFileName);
    sprintf(szValue, "%d", g_stVideoQuality.ucBPP);
    WritePrivateProfileStringA(C_szIniSection, "Video_BPP", szValue, szFileName);
    sprintf(szValue, "%d", g_stVideoQuality.bAutoAdjustQuality);
    WritePrivateProfileStringA(C_szIniSection, "Video_AutoAdjustQuality", szValue, szFileName);
}

void VIDSPE_fn_vFirstInit(void)
{
    VIDSPE_fn_vReadUbiIniFile();
    VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, g_stVideoQuality.ucWantedQuality);
}

void VIDSPE_fn_vSetVideoQuality(unsigned char ucBPP, unsigned char ucVideoQuality)
{
    ucVideoQuality = max(g_stVideoQuality.ucWantedQuality, min(C_ucWorstQuality, ucVideoQuality));
    g_stVideoQuality.ucRealQuality = ucVideoQuality;
    g_stVideoQuality.ulNbFramesToDo = ucVideoQuality + 1;
    g_stVideoQuality.ucBPP = ucBPP;
    g_stVideoQuality.ulCopyFlags = (g_stVideoQuality.ulNbFramesToDo - 1) ? BINKCOPYALL : 0;
}

void VIDSPE_fn_vSetSurfaceType(struct GLD_stPixelFormat *p_stPixelFormat)
{
    g_stVideoQuality.lSurfaceType = p_stPixelFormat->lPixelNbBits == 16 ? BINKSURFACE565 : BINKSURFACE32;
}

void VIDSPE_fn_vSetVideoSoundVolume(unsigned long ulVideoSoundVolume)
{
    gs_lVideoVolume = ulVideoSoundVolume * C_lVolumeUnit;
}

/* the others have one for each language */
BOOL VIDSPE_fn_bHasOneSoundTrack(char *p_szFileName)
{
    if (strstr(p_szFileName, "ubi.bik")
     || strstr(p_szFileName, "intro.bik")
     || strstr(p_szFileName, "trailer.bik")
     || strstr(p_szFileName, "mount4x.bik")
     || strstr(p_szFileName, "toilet.bik")
     || strstr(p_szFileName, "james.bik")
     || strstr(p_szFileName, "satyr.bik")
     || strstr(p_szFileName, "harry.bik")
     || strstr(p_szFileName, "hammer.bik")
     || strstr(p_szFileName, "crzplier.bik")
     || strstr(p_szFileName, "bulb.bik")
     || strstr(p_szFileName, "brkplier.bik")
     || strstr(p_szFileName, "balloon.bik"))
        return TRUE;
    return FALSE;
}

/* p_szFileName is made lower case */
HBINK VIDSPE_fn_hOpenVideo(char *p_szFileName, unsigned long ulFlags)
{
    FILE *p_stFile;
    char a_cBuffer[2560];

    p_stFile = fopen(p_szFileName, "rb");
    if (p_stFile == NULL)
        return NULL;
    fread(a_cBuffer, 1, sizeof(a_cBuffer), p_stFile);
    fclose(p_stFile);                                                   /* FIX(BUGS.md#77) */
    if (!VIDSPE_fn_bHasOneSoundTrack(_strlwr(p_szFileName)))
        ulFlags |= BINKSNDTRACK;
    return BinkOpen(p_szFileName, ulFlags);
}

void VIDSPE_fn_vPlayVideoNow(char *p_szDirectFileName, unsigned char bStopSound, long lVolume)
{
    char szFileName[MAX_PATH];
    struct GLD_stPixelFormat stPixelFormat;
    struct GLD_tdstViewportAttributes_ stViewAttrib;
    unsigned char ucVideoNumber = VID_g_stGeneralVideos.stNextVideoToPlay.ucVideoNumber;

    gs_hDrawSemaphore = fn_hGetDrawSemaphore();
    g_stVideoQuality.ucDisplayBPP = (unsigned char)GLI_fn_lDisplayModeBPP();
    gs_hStopVideo = IPT_fn_hGetEntryActionHandle("StopVideo");
    if (bStopSound)
        SND_fn_vKillAllObjectSound();
    VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, g_stVideoQuality.ucRealQuality);
    BinkSetSoundTrack(fn_iGetCurrentLanguage() + 1);
    if (p_szDirectFileName == NULL)
    {
        sprintf(szFileName, "%s\\%s", fn_szGetVideosDataPath(), VID_g_stGeneralVideos.p_stVideos[ucVideoNumber].p_szVideoFileName);
        gs_hBink = VIDSPE_fn_hOpenVideo(szFileName, BINKIOSIZE | BINKNOSKIP);
        if (gs_hBink == NULL)
        {
            sprintf(szFileName, "%s\\%s\\%s", g_szCDRomPath, fn_szGetVideosDataPath(), VID_g_stGeneralVideos.p_stVideos[ucVideoNumber].p_szVideoFileName);
            gs_hBink = VIDSPE_fn_hOpenVideo(szFileName, BINKNOSKIP | BINKPRELOADALL);
            if (gs_hBink == NULL)
                return;
        }
    }
    else
    {
        sprintf(szFileName, "%s\\%s", "Videos", p_szDirectFileName);
        gs_hBink = VIDSPE_fn_hOpenVideo(szFileName, BINKIOSIZE | BINKNOSKIP);
        if (gs_hBink == NULL && g_szCDRomPath[0])
        {
            sprintf(szFileName, "%s\\%s\\%s", g_szCDRomPath, "Videos", p_szDirectFileName);
            gs_hBink = VIDSPE_fn_hOpenVideo(szFileName, BINKNOSKIP | BINKPRELOADALL);
            if (gs_hBink == NULL)
                return;
        }
    }
    gs_bStopVideo = 0;
    gs_ulNbSlowChecks = 0;
    gs_ulNbFastChecks = 0;
    gs_ulNbRealtimeChecks = 0;
    gs_ulMeanFramesTime = 0;
    g_stVideoQuality.ulNbFramesLate = 1;
    if (gs_hBink)
    {
        float fRatio;
        unsigned long ulWidth, ulHeight;

        gs_ulVideoWidth = gs_hBink->Width;
        gs_ulVideoHeight = gs_hBink->Height;
        g_stVideoQuality.ucBPP = GLI_ucCreateVideoTexture(&gs_p_stTexture, gs_hBink->Width, gs_hBink->Height, g_stVideoQuality.ucBPP);
        if (gs_p_stTexture == NULL)
        {
            BinkClose(gs_hBink);                                        /* FIX(BUGS.md#78) */
            gs_hBink = NULL;
            return;
        }
        VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, g_stVideoQuality.ucRealQuality);
        GLI_vGetPixelFormatOfVideoTexture(gs_p_stTexture, &stPixelFormat);
        VIDSPE_fn_vSetSurfaceType(&stPixelFormat);
        GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
        GLD_bClearViewportWithChoice(0, 0, GLD_C_sClearPicture);
        GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
        GLD_bClearViewportWithChoice(0, 0, GLD_C_sClearPicture);
        GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
        fRatio = (float)((double)stViewAttrib.dwWidth / (double)(gs_ulVideoWidth * 2));
        ulWidth = (unsigned long)(MTH_tdllInteger)(gs_ulVideoWidth * fRatio * 2.0f);
        ulHeight = (unsigned long)(MTH_tdllInteger)(gs_ulVideoHeight * fRatio);
        gs_stRect.top = (stViewAttrib.dwHeight - ulHeight) / 2;
        gs_stRect.left = (stViewAttrib.dwWidth - ulWidth) / 2;
        gs_stRect.bottom = gs_stRect.top + ulHeight;
        gs_stRect.right = gs_stRect.left + ulWidth;
        BinkSetSoundOnOff(gs_hBink, 1);
        if (lVolume == C_lDefaultVolume)
            BinkSetVolume(gs_hBink, gs_lVideoVolume);
        else
            BinkSetVolume(gs_hBink, lVolume);
        GLI_fn_vInitInstantFadeIn(C_ulNbFadeFrames);
        GLI_vResetCurrentCamera();
        VIDSPE_fn_vPlayFrames();
        GLI_vReleaseVideoTexture(&gs_p_stTexture);
        BinkSetSoundOnOff(gs_hBink, 0);
        BinkClose(gs_hBink);
        gs_hBink = NULL;
        VIDSPE_fn_vWriteUbiIniFile();
        GLI_fn_vDoCompleteFadeOut(C_ulNbFadeFrames);
        GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
        GLD_bClearViewportWithChoice(0, 0, GLD_C_sClearPicture | GLD_C_sClearZBuffer);
        GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
        GLD_bClearViewportWithChoice(0, 0, GLD_C_sClearPicture | GLD_C_sClearZBuffer);
    }
    else
        Erm_fn_v_UpdateLastError(6, g_ucVIDModuleId, 0, 7, -1, 0xFF, 0xFF, szFileName);
}

void VIDSPE_fn_vPlayFrames(void)
{
    while (!gs_bStopVideo)
    {
        while (!gs_bStopVideo && gs_hBink->FrameNum < gs_hBink->Frames)
        {
            GAM_fn_vTreatMessages();
            fn_vCheckIfApplicationIsActive();
            if (!fn_bIsEngineInPause())
            {
                if (!BinkWait(gs_hBink))
                    VIDSPE_fn_vDoFrame();
                if (VID_g_stGeneralVideos.stNextVideoToPlay.bCanBeInterrupt)
                {
                    IPT_fn_vReadInput(0);
                    if ((gs_hStopVideo && IPT_fn_bIsJustValidated(gs_hStopVideo)) || (GetAsyncKeyState(VK_ESCAPE) & C_KeyIsDown) || (GetAsyncKeyState(VK_SPACE) & C_KeyIsDown))
                        gs_bStopVideo = 1;
                }
                /* the keys E, S, C one after the other stop any video */
                if (GetAsyncKeyState('E') && gs_ulKeySequence == 0)
                    gs_ulKeySequence = 1;
                else if (GetAsyncKeyState('S') && gs_ulKeySequence == 1)
                    gs_ulKeySequence = 2;
                else if (GetAsyncKeyState('C') && gs_ulKeySequence == 2)
                    gs_ulKeySequence = 3;
                else if (gs_ulKeySequence == 3)
                {
                    gs_ulKeySequence = 0;
                    gs_bStopVideo = 1;
                }
            }
        }
        if (VID_g_stGeneralVideos.stNextVideoToPlay.bLoop && !gs_bStopVideo)
            BinkGoto(gs_hBink, 0, 1);
        else
            gs_bStopVideo = 1;
    }
}

void VIDSPE_fn_vDoFrame(void)
{
    long lPitch;
    unsigned long ulFlags;

    while (BinkDoFrame(gs_hBink))
    {
        BinkNextFrame(gs_hBink);
        while (BinkWait(gs_hBink))
            ;
    }
    ulFlags = g_stVideoQuality.lSurfaceType | g_stVideoQuality.ulCopyFlags | (g_stVideoQuality.ulNbFramesLate == 1 ? 0 : BINKCOPYALL);
    GAM_PC_M_ulWaitDrawSemaphore(gs_hDrawSemaphore);
    gs_p_vBuffer = GLI_p_vLockVideoTexture(gs_p_stTexture, &lPitch);
    BinkCopyToBuffer(gs_hBink, gs_p_vBuffer, lPitch, gs_hBink->Height, 0, 0, ulFlags);
    GLI_vUnlockVideoTexture(gs_p_stTexture, &gs_p_vBuffer);
    GAM_PC_M_bReleaseDrawSemaphore(gs_hDrawSemaphore);
    VIDSPE_fn_vDisplayFrame();
    g_stVideoQuality.ulNbFramesLate = 1;
    BinkNextFrame(gs_hBink);
    gs_ulCurrentTime = GetTickCount();
    if (gs_ulCurrentTime - gs_ulLastService > C_ulServiceTime)
    {
        gs_ulLastService = gs_ulCurrentTime;
        BinkService(gs_hBink);
    }
    if (gs_ulCurrentTime - gs_ulLastRealtimeCheck > C_ulRealtimeTime)
    {
        gs_ulLastRealtimeCheck = gs_ulCurrentTime;
        BinkGetRealtime(gs_hBink, &gs_stRealtime, 0);
        if (gs_stRealtime.FramesTime > C_ulFramesTimeMin && gs_stRealtime.FramesTime < C_ulFramesTimeMax)
        {
            gs_ulNbRealtimeChecks++;
            gs_ulMeanFramesTime = ((gs_ulNbRealtimeChecks - 1) * gs_ulMeanFramesTime + gs_stRealtime.FramesTime) / gs_ulNbRealtimeChecks;
            if (gs_stRealtime.FramesTime > C_ulFramesTimeSlow)
            {
                BinkService(gs_hBink);
                gs_ulNbFastChecks = 0;
                gs_ulNbSlowChecks++;
                g_stVideoQuality.ulNbFramesLate = g_stVideoQuality.ulNbFramesToDo + 1;
                if (gs_ulNbSlowChecks >= C_ulNbSlowChecks && g_stVideoQuality.bAutoAdjustQuality)
                {
                    VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, (unsigned char)(g_stVideoQuality.ucRealQuality + 1));
                    gs_ulNbSlowChecks = 0;
                }
            }
            else if (gs_stRealtime.FramesTime <= C_ulFramesTimeFast && gs_ulMeanFramesTime < C_ulMeanTimeFast)
            {
                gs_ulNbSlowChecks = 0;
                gs_ulNbFastChecks++;
                if (gs_ulNbFastChecks >= C_ulNbFastChecks && g_stVideoQuality.bAutoAdjustQuality)
                {
                    if (g_stVideoQuality.ucRealQuality > 0)
                    {
                        BinkService(gs_hBink);
                        VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, (unsigned char)(g_stVideoQuality.ucRealQuality - 1));
                    }
                    gs_ulNbFastChecks = 0;
                }
            }
            else
            {
                gs_ulNbFastChecks = 0;
                gs_ulNbSlowChecks = 0;
            }
        }
    }
}

void VIDSPE_fn_vDisplayFrame(void)
{
    GAM_PC_M_ulWaitDrawSemaphore(gs_hDrawSemaphore);
    GLD_bClearViewportWithChoice(0, 0, GLD_C_sClearPicture);
    GLI_vDrawVideoTexture(gs_p_stTexture, gs_ulVideoWidth, gs_ulVideoHeight, gs_stRect.left, gs_stRect.top, gs_stRect.right, gs_stRect.bottom, 1);
    GLI_fn_vDoInstantFadeIn();
    GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
    GAM_PC_M_bReleaseDrawSemaphore(gs_hDrawSemaphore);
}

void VID_fn_vReleaseVideoTexture(void)
{
    if (gs_hBink && gs_p_stTexture)
    {
        GLI_vReleaseVideoTexture(&gs_p_stTexture);
        gs_p_stTexture = NULL;
    }
}

void VID_fn_vRestoreVideoTexture(void)
{
    if (gs_hBink && !gs_p_stTexture)
    {
        g_stVideoQuality.ucBPP = GLI_ucCreateVideoTexture(&gs_p_stTexture, gs_hBink->Width, gs_hBink->Height, g_stVideoQuality.ucBPP);
        GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
        GLD_bClearViewportWithChoice(0, 0, GLD_C_sClearPicture | GLD_C_sClearZBuffer);
        GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
        GLD_bClearViewportWithChoice(0, 0, GLD_C_sClearPicture | GLD_C_sClearZBuffer);
    }
}
