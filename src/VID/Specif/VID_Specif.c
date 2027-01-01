#include <stdio.h>
#include "VID.h"

#include "SND.h"
#include "GLD.h"
#include "GAM.h"
#include "RM3.h"

#include "IPT.h"
#include "GLI/PixFmt.h"
#include "VID/Specif/video.h"
#include "INO.h"
#include "INO/Keyboard.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Specif/PC_Surface.h"
#include "DPT/DPT.h"
#include "GLI/Specif/DispMode.h"
#include "GLI/Specif/PC_DllInterface.h"
#include "GLI/DevVpt.h"
#include "GAM/specif/PC/DrawSem.h"
#include "DPT.h"
#include "FIL.h"
#include "GLI/Area2D.h"


#define C_lVolumeUnit        206       /* for one unit of the sound options */
#define C_lDefaultVolume     -1
#define C_ulNbFadeFrames     4
#define C_ulRestTime         1         /* in ms, while nothing is to be done */
#define C_ulPauseTime        10

struct GLI_tdstDriverTexture_;

struct VID_tdstVideo_ *gs_p_stVideo;
struct IPT_tdstEntryElement_ *gs_hStopVideo;
struct GLI_tdstDriverTexture_ *gs_p_stTexture;
int gs_lVideoVolume;
struct VID_tdstRect_ gs_stVideoRect;
unsigned char gs_bStopVideo;
unsigned char gs_ucVideoBPP;
void *gs_hDrawSemaphore = NULL;
unsigned int gs_ulKeySequence = 0;

void VIDSPE_fn_vPlayFrames(void);
void VIDSPE_fn_vDoFrame(int iNbDue);
void VIDSPE_fn_vDisplayFrame(void);

void VIDSPE_fn_vSetVideoSoundVolume(unsigned int ulVideoSoundVolume)
{
    gs_lVideoVolume = ulVideoSoundVolume * C_lVolumeUnit;
}

void VIDSPE_fn_vPlayVideoNow(char *p_szDirectFileName, unsigned char bStopSound, int lVolume)
{
    char szFileName[260];
    struct GLD_tdstViewportAttributes_ stViewAttrib;
    unsigned char ucVideoNumber = VID_g_stGeneralVideos.stNextVideoToPlay.ucVideoNumber;
    float fRatio;
    unsigned int ulWidth, ulHeight;

    gs_hDrawSemaphore = fn_hGetDrawSemaphore();
    gs_hStopVideo = IPT_fn_hGetEntryActionHandle("StopVideo");
    if (bStopSound)
        SND_fn_vKillAllObjectSound();
    if (p_szDirectFileName == NULL)
        sprintf(szFileName, "%s\\%s", fn_szGetVideosDataPath(), VID_g_stGeneralVideos.p_stVideos[ucVideoNumber].p_szVideoFileName);
    else
        sprintf(szFileName, "%s\\%s", "Videos", p_szDirectFileName);
    /* the videos with speech have a track for each language */
    gs_p_stVideo = VID_fn_p_stOpenVideo(szFileName, fn_iGetCurrentLanguage() + 1, lVolume == C_lDefaultVolume ? gs_lVideoVolume : lVolume);
    if (gs_p_stVideo == NULL)
        return;                                                         /* FIX(BUGS.md#122) */
    gs_bStopVideo = 0;
    gs_ucVideoBPP = GLI_ucCreateVideoTexture(&gs_p_stTexture, gs_p_stVideo->ulWidth, gs_p_stVideo->ulHeight, 32);
    if (gs_p_stTexture == NULL)
    {
        VID_fn_vCloseVideo();                                           /* FIX(BUGS.md#78) */
        gs_p_stVideo = NULL;
        return;
    }
    GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
    GLD_bClearViewportWithChoice(0, 0, GLD_C_sClearPicture);
    GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
    GLD_bClearViewportWithChoice(0, 0, GLD_C_sClearPicture);
    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    /* the videos have half the width */
    fRatio = (float)((double)stViewAttrib.dwWidth / (double)(gs_p_stVideo->ulWidth * 2));
    if (gs_p_stVideo->ulHeight * fRatio > (float)stViewAttrib.dwHeight)         /* a screen wider than the video */
        fRatio = (float)stViewAttrib.dwHeight / (float)gs_p_stVideo->ulHeight;
    ulWidth = (unsigned int)(MTH_tdllInteger)(gs_p_stVideo->ulWidth * fRatio * 2.0f);
    ulHeight = (unsigned int)(MTH_tdllInteger)(gs_p_stVideo->ulHeight * fRatio);
    gs_stVideoRect.ulTop = (stViewAttrib.dwHeight - ulHeight) / 2;
    gs_stVideoRect.ulLeft = (stViewAttrib.dwWidth - ulWidth) / 2;
    gs_stVideoRect.ulBottom = gs_stVideoRect.ulTop + ulHeight;
    gs_stVideoRect.ulRight = gs_stVideoRect.ulLeft + ulWidth;
    GLI_fn_vInitInstantFadeIn(C_ulNbFadeFrames);
    GLI_vResetCurrentCamera();
    VIDSPE_fn_vPlayFrames();
    GLI_vReleaseVideoTexture(&gs_p_stTexture);
    VID_fn_vCloseVideo();
    gs_p_stVideo = NULL;
    GLI_fn_vDoCompleteFadeOut(C_ulNbFadeFrames);
    GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
    GLD_bClearViewportWithChoice(0, 0, GLD_C_sClearPicture | GLD_C_sClearZBuffer);
    GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
    GLD_bClearViewportWithChoice(0, 0, GLD_C_sClearPicture | GLD_C_sClearZBuffer);
}

/* the keys E, S, C one after the other stop any video */
static void fn_vReadStopKeys(void)
{
    if (VID_g_stGeneralVideos.stNextVideoToPlay.bCanBeInterrupt)
    {
        IPT_fn_vReadInput(0);
        if ((gs_hStopVideo && IPT_fn_bIsJustValidated(gs_hStopVideo)) || INO_fn_bIsKeyDown(DIK_ESCAPE) || INO_fn_bIsKeyDown(DIK_SPACE))
            gs_bStopVideo = 1;
    }
    if (INO_fn_bIsKeyDown(DIK_E) && gs_ulKeySequence == 0)
        gs_ulKeySequence = 1;
    else if (INO_fn_bIsKeyDown(DIK_S) && gs_ulKeySequence == 1)
        gs_ulKeySequence = 2;
    else if (INO_fn_bIsKeyDown(DIK_C) && gs_ulKeySequence == 2)
        gs_ulKeySequence = 3;
    else if (gs_ulKeySequence == 3)
    {
        gs_ulKeySequence = 0;
        gs_bStopVideo = 1;
    }
}

/* the last picture is not shown, as with Bink */
void VIDSPE_fn_vPlayFrames(void)
{
    while (!gs_bStopVideo)
    {
        VID_fn_vStartVideo();
        while (!gs_bStopVideo && gs_p_stVideo->ulPicture + 1 < gs_p_stVideo->ulNbPictures)
        {
            GAM_fn_vTreatMessages();
            if (GAM_PC_g_bQuitApplication)                              /* FIX(BUGS.md#111) */
                gs_bStopVideo = 1;
            fn_vCheckIfApplicationIsActive();
            if (fn_bIsEngineInPause())
                VID_fn_vRest(C_ulPauseTime);
            else
            {
                int iNbDue = VID_fn_iGetNbPicturesDue();

                if (iNbDue > 0)
                    VIDSPE_fn_vDoFrame(iNbDue);
                else
                    VID_fn_vRest(C_ulRestTime);
                fn_vReadStopKeys();
            }
        }
        if (!VID_g_stGeneralVideos.stNextVideoToPlay.bLoop)
            gs_bStopVideo = 1;
    }
}

/* late ones are decoded, but not shown */
void VIDSPE_fn_vDoFrame(int iNbDue)
{
    int lPitch;
    void *p_vBuffer;

    do
    {
        if (!VID_fn_bNextPicture())
        {
            gs_bStopVideo = 1;
            return;
        }
    } while (--iNbDue > 0 && gs_p_stVideo->ulPicture + 1 < gs_p_stVideo->ulNbPictures);
    GAM_fn_vWaitDrawSemaphore(gs_hDrawSemaphore);
    p_vBuffer = GLI_p_vLockVideoTexture(gs_p_stTexture, &lPitch);
    if (p_vBuffer != NULL)
    {
        VID_fn_vCopyPicture(p_vBuffer, lPitch, gs_ucVideoBPP);
        GLI_vUnlockVideoTexture(gs_p_stTexture, &p_vBuffer);
    }
    GAM_fn_vReleaseDrawSemaphore(gs_hDrawSemaphore);
    VIDSPE_fn_vDisplayFrame();
}

void VIDSPE_fn_vDisplayFrame(void)
{
    GAM_fn_vWaitDrawSemaphore(gs_hDrawSemaphore);
    GLD_bClearViewportWithChoice(0, 0, GLD_C_sClearPicture);
    GLI_vDrawVideoTexture(gs_p_stTexture, gs_p_stVideo->ulWidth, gs_p_stVideo->ulHeight, gs_stVideoRect.ulLeft, gs_stVideoRect.ulTop, gs_stVideoRect.ulRight, gs_stVideoRect.ulBottom, 1);
    GLI_fn_vDoInstantFadeIn();
    GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
    GAM_fn_vReleaseDrawSemaphore(gs_hDrawSemaphore);
}

void VID_fn_vReleaseVideoTexture(void)
{
    VID_fn_vPauseVideo(TRUE);
    if (gs_p_stVideo && gs_p_stTexture)
    {
        GLI_vReleaseVideoTexture(&gs_p_stTexture);
        gs_p_stTexture = NULL;
    }
}

void VID_fn_vRestoreVideoTexture(void)
{
    if (gs_p_stVideo && !gs_p_stTexture)
    {
        gs_ucVideoBPP = GLI_ucCreateVideoTexture(&gs_p_stTexture, gs_p_stVideo->ulWidth, gs_p_stVideo->ulHeight, 32);
        GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
        GLD_bClearViewportWithChoice(0, 0, GLD_C_sClearPicture | GLD_C_sClearZBuffer);
        GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
        GLD_bClearViewportWithChoice(0, 0, GLD_C_sClearPicture | GLD_C_sClearZBuffer);
    }
    VID_fn_vPauseVideo(FALSE);
}
