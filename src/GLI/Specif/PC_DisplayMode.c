#include "GAM/specif/PC/DrawSem.h"
#include "GLI.h"
#include "GLD.h"
#include "GAM.h"
#include "GLI/PixFmt.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/DispMode.h"
#include "GLI/Specif/GLI_Drivers.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Specif/PC_ShadowVol.h"
#include "GLI/Specif/PC_Surface.h"
#include "RM3/engmain.h"
#include "RM3/gameitf.h"
#include "GLI/DevVpt.h"

GLI_tdstDisplayMode      GLI_g_stDisplayMode;
unsigned long            GLI_g_ulFadeCurrentFrameOut;
unsigned long            GLI_g_ulFadeNumberOfFrameOut;
unsigned long            GLI_g_ulFadeCurrentFrameIn;
unsigned long            GLI_g_ulFadeNumberOfFrameIn;


void GLI_vStartFadeOut(unsigned long ulNumberOfFrame);
void GLI_vDrawFadeOut(void);


long GLI_fn_lIsFullScreenMode(void)
{
    return GLI_g_stDisplayMode.bFullScreen;
}

long GLI_fn_lDisplayModeWidth(void)
{
    return GLI_g_stDisplayMode.lWidth;
}

long GLI_fn_lDisplayModeHeight(void)
{
    return GLI_g_stDisplayMode.lHeight;
}

long GLI_fn_lDisplayModeBPP(void)
{
    return GLI_g_stDisplayMode.lBitsPerPixel;
}

void GLI_fn_vDoCompleteFadeOut(unsigned long ulNumberOfFrame)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;
    struct GLI_tdstPicture_ *p_stPicture;

    if (fn_bIsEngineInPause())
        return;
    GLI_vStartFadeOut(ulNumberOfFrame);
    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    GAM_fn_vWaitDrawSemaphore(g_stEngineStructure.hDrawSem);
    p_stPicture = GLI_g_p_stDriver->p_stGetShownPicture();
    while (GLI_g_ulFadeCurrentFrameOut < GLI_g_ulFadeNumberOfFrameOut)
    {
        GAM_fn_vTreatMessages();
        fn_vCheckIfApplicationIsActive();
        if (fn_bIsEngineInPause())
        {
            GLI_g_ulFadeCurrentFrameOut = GLI_g_ulFadeNumberOfFrameOut;
            break;
        }
        if (p_stPicture != NULL)
            GLI_g_p_stDriver->vDrawPicture(p_stPicture, 0, 0, stViewAttrib.dwWidth, stViewAttrib.dwHeight);
        GLI_vDrawFadeOut();
        GLD_bFlipDeviceWithSynchro(fn_hGetGLDDevice(0), C_DefaultSynchro);
    }
    if (p_stPicture != NULL)
        GLI_fn_vFreePicture(&p_stPicture);
    GAM_fn_vReleaseDrawSemaphore(g_stEngineStructure.hDrawSem);
}

void GLI_vStartFadeOut(unsigned long ulNumberOfFrame)
{
    GLI_g_ulFadeNumberOfFrameOut = ulNumberOfFrame;
    GLI_g_ulFadeCurrentFrameOut = 0;
}

void GLI_vDrawFadeOut(void)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;

    if (GLI_g_ulFadeCurrentFrameOut < GLI_g_ulFadeNumberOfFrameOut)
    {
        GLI_g_ulFadeCurrentFrameOut++;
        if (fn_bIsEngineInPause())
            return;
        GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
        if (GLI_g_ulFadeCurrentFrameOut == GLI_g_ulFadeNumberOfFrameOut)
        {
            GLI_vDraw2DRectangleWithColor(0.0f, (float)stViewAttrib.dwWidth, 0.0f, (float)stViewAttrib.dwHeight, GLI_g_hShadowMaterial, 0xFF000000);
            GLD_bFlipDeviceWithSynchro(fn_hGetGLDDevice(0), C_DefaultSynchro);
            GLI_vDraw2DRectangleWithColor(0.0f, (float)stViewAttrib.dwWidth, 0.0f, (float)stViewAttrib.dwHeight, GLI_g_hShadowMaterial, 0xFF000000);
        }
        else
            GLI_vDraw2DRectangleWithColor(0.0f, (float)stViewAttrib.dwWidth, 0.0f, (float)stViewAttrib.dwHeight, GLI_g_hShadowMaterial, ((GLI_g_ulFadeCurrentFrameOut * 255) / GLI_g_ulFadeNumberOfFrameOut) << 24);
    }
}

void GLI_fn_vDoCompleteFadeIn(unsigned long ulNumberOfFrame)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;
    struct GLD_stPixelFormat stPixelFormat;
    struct GLI_tdstPicture_ *p_stPicture;

    if (fn_bIsEngineInPause())
        return;
    GLI_fn_vInitInstantFadeIn(ulNumberOfFrame);
    GLI_BIG_GLOBALS->p_stCurrentCamera = NULL;
    GAM_fn_vWaitDrawSemaphore(g_stEngineStructure.hDrawSem);
    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    GLD_bGetPixelFormatOfDevice(&stPixelFormat, 0, 0);
    p_stPicture = GLI_fn_p_stCreatePicture(stViewAttrib.dwWidth, stViewAttrib.dwHeight, (unsigned char)stPixelFormat.lPixelNbBits);
    GLI_g_p_stDriver->bReadDrawnPicture(p_stPicture, 0, 0, stViewAttrib.dwWidth, stViewAttrib.dwHeight);
    while (GLI_g_ulFadeCurrentFrameIn < GLI_g_ulFadeNumberOfFrameIn)
    {
        GAM_fn_vTreatMessages();
        fn_vCheckIfApplicationIsActive();
        if (fn_bIsEngineInPause())
        {
            GLI_g_ulFadeCurrentFrameIn = GLI_g_ulFadeNumberOfFrameIn;
            break;
        }
        GLI_g_p_stDriver->vDrawPicture(p_stPicture, 0, 0, stViewAttrib.dwWidth, stViewAttrib.dwHeight);
        GLI_fn_vDoInstantFadeIn();
        GLD_bFlipDeviceWithSynchro(fn_hGetGLDDevice(0), C_DefaultSynchro);
    }
    GLI_fn_vFreePicture(&p_stPicture);
    GAM_fn_vReleaseDrawSemaphore(g_stEngineStructure.hDrawSem);
}

void GLI_fn_vInitInstantFadeIn(unsigned int ulNumberOfFrame)
{
    GLI_g_ulFadeNumberOfFrameIn = ulNumberOfFrame;
    GLI_g_ulFadeCurrentFrameIn = 0;
}

void GLI_fn_vDoInstantFadeIn(void)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;

    if (GLI_g_ulFadeCurrentFrameIn < GLI_g_ulFadeNumberOfFrameIn)
    {
        GLI_g_ulFadeCurrentFrameIn++;
        if (fn_bIsEngineInPause())
            return;
        GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
        GLI_vDraw2DRectangleWithColor(0.0f, (float)stViewAttrib.dwWidth, 0.0f, (float)stViewAttrib.dwHeight, GLI_g_hShadowMaterial, ((GLI_g_ulFadeNumberOfFrameIn * 255 - GLI_g_ulFadeCurrentFrameIn * 255) / GLI_g_ulFadeNumberOfFrameIn) << 24);
    }
}
