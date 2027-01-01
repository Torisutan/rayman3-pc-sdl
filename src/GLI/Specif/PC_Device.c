#include <float.h>
#include <stdio.h>
#include "DPT.h"
#include "GLI.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Init_Gli.h"
#include "FIL.h"
#include "HMU.h"
#include "FIL/Specif/PC_Pict.h"
#include "GLI/Specif/DispMode.h"
#include "GLI/Specif/GLI_Drivers.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GAM.h"
#include "GEO.h"
#include "TXT.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include <string.h>

#include "TMR.h"
#include "MTH.h"
#include "FIL/Specif/PC_ConcatFile.h"
#include "FIL/Specif/PC_File.h"
#include "RM3/gameitf.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/Specif/PC_DrawBuf.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Specif/PC_DeviceCaps.h"
#include "GLI/Specif/PC_Stencil.h"
#include "PLD/pld_call.h"
#include "GLI/Specif/PC_FireFx.h"
#include "GLI/Specif/PC_GrassFx.h"
#include "GLI/Specif/PC_WaterFx.h"
#include "RM3/Specif/sdl_gameitf.h"
#include "RM3/exitcode.h"

#define GLI_C_lNbFrameRates 60
int                         GLI_g_lDeviceIsFullScreen = 1;
static unsigned char         gs_ucFirstFrame = 1;
static unsigned int         gs_ulTimerFrequency;
static MTH_tdxReal                 gs_xRefreshRate;
static MTH_tdxReal                 gs_a_xFrameRates[GLI_C_lNbFrameRates];
static int                  gs_lDeviceWidth;
static int                  gs_lDeviceHeight;
int                         GLI_g_lDeviceBPP;
GLI_tdstRenderStates GLI_g_stRenderStates;
struct GLI_tdstDriverMaterial_                 GLI_g_stDriverMaterial;
GLI_tdstTextureStage GLI_g_a_stTextureStages[GLI_C_lNbTextureStages];
unsigned int GLI_g_ulAdapter;
ACP_tdxBool GLI_g_bTnL;
ACP_tdxBool GLI_g_bTexturesCompressed;
ACP_tdxBool GLI_g_bTrilinear;
static struct _stTimerCount  gs_stLastFrameCount;
static struct _stTimerCount  gs_stCurrentFrameCount;
static short                 gs_wFrameTimer;
static int                  gs_lFrameRateIndex;

static __inline int GLI_lGetTextureEffect(char* p_szName);

GLI_tdstDisplayMode  GLI_g_stWantedDisplayMode;
char                 GLI_g_szSnapShotFormat[] = "Bmp";
struct FIL_tdstGF_   GLI_g_stSnapShot;


static ACP_tdxBool GLI_bCreateDriverDevice(int bFullScreen, unsigned int ulWidth, unsigned int ulHeight, int lBPP);
void __cdecl GLI_vEnd2DSpritesWithUVs(void);

static __inline int GLI_lGetTextureEffect(char* p_szName)
{
    if (p_szName != NULL && *p_szName != 0)
    {
        if (strstr(p_szName, "_reflect1") != NULL)
            return GLI_C_lTextureEffectReflectionMask;
        if (strstr(p_szName, "_REFLECT1") != NULL)
            return GLI_C_lTextureEffectReflectionMask;
        if (strstr(p_szName, "_reflect2") != NULL)
            return GLI_C_lTextureEffectReflection;
        if (strstr(p_szName, "_REFLECT2") != NULL)
            return GLI_C_lTextureEffectReflection;
        if (strstr(p_szName, "_heatfx") != NULL)
            return GLI_C_lTextureEffectHeat;
        if (strstr(p_szName, "_HEATFX") != NULL)
            return GLI_C_lTextureEffectHeat;
    }
    return GLI_C_lTextureEffectNone;
}

void GLI_vCreateDevice(int bFullScreen, unsigned int ulWidth, unsigned int ulHeight, unsigned int ulBPP)
{

    GAM_fn_vPushAllocMode(0);
    if (GLI_BIG_GLOBALS->p_stSortedDrawList == NULL)
        GLI_BIG_GLOBALS->p_stSortedDrawList = HMU_fn_p_vMalloc(sizeof(struct GLI_tdstDrawList_), 1);
    if (GLI_BIG_GLOBALS->p_stReflectionMaskDrawList == NULL)
        GLI_BIG_GLOBALS->p_stReflectionMaskDrawList = HMU_fn_p_vMalloc(sizeof(struct GLI_tdstDrawList_), 1);
    memset(GLI_BIG_GLOBALS->p_stReflectionMaskDrawList, 0, sizeof(struct GLI_tdstDrawList_));
    if (GLI_BIG_GLOBALS->p_stReflectionDrawList == NULL)
        GLI_BIG_GLOBALS->p_stReflectionDrawList = HMU_fn_p_vMalloc(sizeof(struct GLI_tdstDrawList_), 1);
    memset(GLI_BIG_GLOBALS->p_stReflectionDrawList, 0, sizeof(struct GLI_tdstDrawList_));
    GAM_fn_vPopAllocMode();
    memset(GLI_BIG_GLOBALS->p_stSortedDrawList, 0, sizeof(struct GLI_tdstDrawList_));
    GLI_vResetDrawLists();
    while (!GLI_bCreateDriverDevice(bFullScreen, ulWidth, ulHeight, ulBPP))     /* FIX(BUGS.md#114) */
    {
        GLI_g_p_stDriver->vReleaseDevice();
        if (GAM_fn_bTakeOtherDriver())
            continue;
        Erm_fn_vShowError("Rayman 3 Error", "Rayman 3 cannot draw with this graphics card, its driver or the display mode chosen (Gli_Mode and Renderer in Ubi.ini).");
        exit(GAM_E_ExitNoDevice);
    }
    /* Direct3D 8 leaves the x87 at 24 bits, and the game has always counted like that: some functions of the C library still use it */
#ifdef _M_IX86
    _controlfp(_PC_24, _MCW_PC);
#endif
    GLI_vCreateDynamicBuffers();
    GLI_g_p_stDriver->vSetViewport(0, 0, ulWidth, ulHeight);
}

static ACP_tdxBool GLI_bCreateDriverDevice(int bFullScreen, unsigned int ulWidth, unsigned int ulHeight, int lBPP)
{
    struct GLI_tdstDriverDevice_ stDevice;
    int i;

    memset(&GLI_g_stRenderStates, 0, sizeof(GLI_g_stRenderStates));
    memset(GLI_g_a_stTextureStages, 0, sizeof(GLI_g_a_stTextureStages));
    for (i = 0; i < GLI_C_lNbTextureStages; i++)
        GLI_g_a_stTextureStages[i].xTexCoordIndex = -1.0f;

    GLI_g_lDeviceIsFullScreen = bFullScreen;
    if (bFullScreen)
    {
        gs_lDeviceWidth = ulWidth;
        gs_lDeviceHeight = ulHeight;
        GLI_g_lDeviceBPP = lBPP;
    }
    else
    {
        gs_lDeviceWidth = GLI_g_stWantedDisplayMode.lWidth;
        gs_lDeviceHeight = GLI_g_stWantedDisplayMode.lHeight;
        GLI_g_lDeviceBPP = GLI_g_stWantedDisplayMode.lBitsPerPixel;
        if (ulWidth == 0)
            ulWidth = gs_lDeviceWidth;
        if (ulHeight == 0)
            ulHeight = gs_lDeviceHeight;
        if (lBPP == 0)
            lBPP = GLI_g_lDeviceBPP;
    }

    stDevice.ulAdapter = GLI_g_ulAdapter;
    stDevice.ulWidth = ulWidth;
    stDevice.ulHeight = ulHeight;
    stDevice.lBitsPerPixel = lBPP;
    stDevice.bFullScreen = bFullScreen != FALSE;
    stDevice.bTnL = GLI_g_bTnL;
    stDevice.bHasStencil = FALSE;
    if (!GLI_g_p_stDriver->bCreateDevice(&stDevice))
        return FALSE;
    GLI_g_bDeviceHasStencil = stDevice.bHasStencil;
    if (!bFullScreen)
        GLI_g_lDeviceBPP = stDevice.lBitsPerPixel;

    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateNormalizeNormals, FALSE);
    GLI_g_stRenderStates.ulNormalizeNormals = FALSE;
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateZEnable, TRUE);
    GLI_g_stRenderStates.ulZEnable = TRUE;
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateZFunc, GLI_E_CompareLessEqual);
    GLI_g_stRenderStates.ulZFunc = GLI_E_CompareLessEqual;
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateDitherEnable, TRUE);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateSpecularEnable, FALSE);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateCullMode, GLI_E_CullNone);
    GLI_g_p_stDriver->vSetStageState(0, GLI_E_StageColorArg1, GLI_E_ArgTexture);
    GLI_g_p_stDriver->vSetStageState(0, GLI_E_StageColorArg2, GLI_E_ArgDiffuse);
    GLI_g_p_stDriver->vSetStageState(0, GLI_E_StageColorOp, GLI_E_OpModulate);
    GLI_g_p_stDriver->vSetStageState(0, GLI_E_StageMinFilter, GLI_E_FilterLinear);
    GLI_g_p_stDriver->vSetStageState(0, GLI_E_StageMagFilter, GLI_E_FilterLinear);
    GLI_g_p_stDriver->vSetStageState(1, GLI_E_StageMinFilter, GLI_E_FilterLinear);
    GLI_g_p_stDriver->vSetStageState(1, GLI_E_StageMagFilter, GLI_E_FilterLinear);
    GLI_vEnd2DSpritesWithUVs();
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateAlphaTestEnable, FALSE);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateAlphaFunc, GLI_E_CompareGreaterEqual);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateAlphaRef, 192);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateClipping, TRUE);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateLighting, FALSE);

    GLI_g_stDriverMaterial.stDiffuse.xR = GLI_g_stDriverMaterial.stDiffuse.xG = GLI_g_stDriverMaterial.stDiffuse.xB = GLI_g_stDriverMaterial.stDiffuse.xA = 1.0f;
    GLI_g_stDriverMaterial.stAmbient.xR = GLI_g_stDriverMaterial.stAmbient.xG = GLI_g_stDriverMaterial.stAmbient.xB = GLI_g_stDriverMaterial.stAmbient.xA = 1.0f;
    GLI_g_stDriverMaterial.stEmissive.xR = GLI_g_stDriverMaterial.stEmissive.xG = GLI_g_stDriverMaterial.stEmissive.xB = 0.0f;
    GLI_g_stDriverMaterial.stEmissive.xA = 1.0f;
    GLI_g_stDriverMaterial.xPower = 0.0f;
    GLI_g_p_stDriver->vSetMaterial(&GLI_g_stDriverMaterial);
    GLI_g_p_stDriver->vSetRenderState(GLI_E_StateFogVertexMode, GLI_E_FogLinear);

    GLI_vReadDeviceCaps();
    return TRUE;
}

void GLI_vCloseDevice(void)
{
    GLI_g_ulVertexShader = 0;
    if (GLI_g_a_stTextureStages[1].p_stTexture)
    {
        GLI_g_p_stDriver->vSetTexture(1, NULL);
        GLI_g_a_stTextureStages[1].p_stTexture = NULL;
    }
    if (GLI_g_a_stTextureStages[0].p_stTexture)
    {
        GLI_g_p_stDriver->vSetTexture(0, NULL);
        GLI_g_a_stTextureStages[0].p_stTexture = NULL;
    }
    GLI_g_p_stDriver->vReleaseDevice();
}

void GLI_vClearDevice(ACP_tdxBool bClearZBuffer, ACP_tdxBool bClearTarget, unsigned int ulColor)
{
    if (GLI_xIsGliInit())
    {
        GLI_g_p_stDriver->vClear((GLI_g_bDeviceHasStencil ? GLI_E_ClearStencil : 0) | (bClearZBuffer ? GLI_E_ClearZBuffer : 0) | (bClearTarget ? GLI_E_ClearTarget : 0), ((ulColor & 0xFF) << 16) | (ulColor & 0xFF00) | ((ulColor >> 16) & 0xFF), 1.0f, GLI_C_ulStencilStart);
        if (GLI_g_stRenderStates.ulColorWriteEnable != (GLI_E_ColorWriteRed | GLI_E_ColorWriteGreen | GLI_E_ColorWriteBlue))
        {
            GLI_g_p_stDriver->vSetRenderState(GLI_E_StateColorWriteEnable, GLI_E_ColorWriteRed | GLI_E_ColorWriteGreen | GLI_E_ColorWriteBlue);
            GLI_g_stRenderStates.ulColorWriteEnable = GLI_E_ColorWriteRed | GLI_E_ColorWriteGreen | GLI_E_ColorWriteBlue;
        }
    }
}

void GLI_vClearZBuffer(int lParam1, int lParam2, int lParam3, int lParam4)
{
    GLI_vClearDevice(TRUE, FALSE, 0);
}

void GLI_DRV_vFlipDeviceWithSyncro(void)
{
    MTH_tdxReal xMaxRate = 60.0f;

    if (!GLI_xIsGliInit())
        return;
    if (gs_ucFirstFrame)
    {
        int i;

        gs_ucFirstFrame = FALSE;
        gs_a_xFrameRates[0] = gs_xRefreshRate = GLI_g_stCaps.fRefreshRate;
        for (i = 1; i < GLI_C_lNbFrameRates - 1; i++)
            gs_a_xFrameRates[i] = gs_a_xFrameRates[i - 1];
        gs_wFrameTimer = TMR_fn_wCreateTimer(C_wTimerFrequencyMedium);
        TMR_fn_wGetTimerFrequency(gs_wFrameTimer, &gs_ulTimerFrequency);
        TMR_fn_wResetTimer(gs_wFrameTimer);
        TMR_fn_wStartTimer(gs_wFrameTimer);
        TMR_fn_wReadTimer(gs_wFrameTimer, &gs_stCurrentFrameCount);
        gs_stLastFrameCount = gs_stCurrentFrameCount;
    }
    else
    {
        MTH_tdxReal xFrameTime;

        TMR_fn_wReadTimer(gs_wFrameTimer, &gs_stCurrentFrameCount);
        xFrameTime = (float)(gs_stCurrentFrameCount.m_ulLowPart - gs_stLastFrameCount.m_ulLowPart) / gs_ulTimerFrequency;
        if (g_stEngineStructure.eEngineMode == EM_ModePlaying)
        {
            MTH_tdxReal xMinRate = gs_xRefreshRate;
            MTH_tdxReal xHalfRate;
            unsigned int i;

            for (i = 0; i < GLI_C_lNbFrameRates - 1; i++)
                xMinRate = MTH_M_xMin(xMinRate, gs_a_xFrameRates[i]);
            xMaxRate = xMinRate * 1.2f;
            xHalfRate = gs_xRefreshRate * 0.5f;
            if (xMaxRate < xHalfRate)
                xMaxRate = xHalfRate * 1.2f;
            if (xMaxRate > xHalfRate && xMaxRate < gs_xRefreshRate)
                xMaxRate = xHalfRate * 1.2f;
            if (GLI_g_ulRefreshesPerPicture > 1 && xMaxRate > gs_xRefreshRate)      /* the monitor does not hold it back */
                xMaxRate = gs_xRefreshRate;
            if (xFrameTime != 0.0)
            {
                MTH_tdxReal xRate = 1.0f / xFrameTime;

                if (xRate > gs_xRefreshRate * 0.1f)
                {
                    gs_a_xFrameRates[gs_lFrameRateIndex++] = xRate;
                    if (gs_lFrameRateIndex > GLI_C_lNbFrameRates - 1)
                        gs_lFrameRateIndex = 0;
                }
            }
        }
        while (1.0f / xFrameTime > xMaxRate && g_stEngineStructure.eEngineMode == EM_ModePlaying)
        {
            TMR_fn_wReadTimer(gs_wFrameTimer, &gs_stCurrentFrameCount);
            xFrameTime = (float)(gs_stCurrentFrameCount.m_ulLowPart - gs_stLastFrameCount.m_ulLowPart) / gs_ulTimerFrequency;
        }
        gs_stLastFrameCount = gs_stCurrentFrameCount;
    }
    GLI_BIG_GLOBALS->lAMirrorIsDetected = 0;
    GLI_BIG_GLOBALS->lDisplayMenuIsDetected = 0;
    GLI_g_p_stDriver->vShowPicture();
}

unsigned int GLI_ulIsObjectInTransition(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxHandleOfObject *p_hObject;
    ACP_tdxHandleOfObject *p_hLast;
    short i;

    p_hLast = GLI_g_d_hObjectsWithBuffers + GLI_g_lNbObjectsWithBuffers;
    for (i = 0, p_hObject = GLI_g_d_hObjectsWithBuffers; p_hObject < p_hLast; i++, p_hObject++)
    {
        if (hObject == *p_hObject)
            return GLI_g_d_ucObjectIsInTransition[i];
    }
    return 0;
}

void GLI_vDetectTextureEffectsOfObject(ACP_tdxHandleOfObject hObject)
{
    struct GEO_tdstElementIndexedTriangles_* p_stElement;
    struct GLI_tdstMaterial_* p_stMaterial;
    int  bFound = FALSE;
    int  i;
    short xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        if (hObject->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
        {
            p_stElement = (struct GEO_tdstElementIndexedTriangles_*)hObject->d_stListOfElements[xElement];
            p_stMaterial = p_stElement->hVisualMaterial;
            for (i = 0; i < 4; i++)
            {
                if (p_stMaterial->a_stMultiMaterial[i].pst_Texture != NULL)
                {
                    switch (GLI_lGetTextureEffect(p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName))
                    {
                        case GLI_C_lTextureEffectReflectionMask:
                            hObject->ulSpecialDrawFlags |= GEO_C_ulDrawReflectionMask;
                            p_stMaterial->a_stMultiMaterial[i].c_Operator = GLI_C_ucOperatorNotDrawn;
                            bFound = TRUE;
                            break;
                        case GLI_C_lTextureEffectReflection:
                            hObject->ulSpecialDrawFlags |= GEO_C_ulDrawReflection;
                            bFound = TRUE;
                            break;
                        case GLI_C_lTextureEffectHeat:
                            hObject->ulSpecialDrawFlags |= GEO_C_ulDrawHeat;
                            p_stMaterial->a_stMultiMaterial[i].c_Operator = GLI_C_ucOperatorNotDrawn;
                            bFound = TRUE;
                            break;
                    }
                }
            }
            if (bFound)
                break;
        }
    }
}

void GLI_vCreateVertexBuffersOfAllObjects(void)
{
    ACP_tdxHandleOfObject *p_hObject;
    ACP_tdxHandleOfObject *p_hLast;
    void         **p_hRLI;
    unsigned char  ucModeChanged;
    short          i;

    p_hRLI = GLI_g_d_hRLIsOfObjectsWithBuffers;
    p_hLast = GLI_g_d_hObjectsWithBuffers + GLI_g_lNbObjectsWithBuffers;
    i = 0;
    for (p_hObject = GLI_g_d_hObjectsWithBuffers; p_hObject < p_hLast; i++, p_hObject++, p_hRLI++)
    {
        ucModeChanged = FALSE;
        if (fn_bLevelHasTransitionMemory() && GLI_g_d_ucObjectIsInTransition[i])
        {
            GAM_fn_vSetEngineInTransitionMode();
            ucModeChanged = TRUE;
        }
        GLI_lCreateObjectBuffers(*p_hObject, *p_hRLI);
        if (GLI_M_bIsEffectActive(GLI_C_lEffectLightReflection))
            GLI_vDetectTextureEffectsOfObject(*p_hObject);
        if (ucModeChanged)
            GAM_fn_vSetEngineInLevelMode();
    }
}

void GLI_vFreeVertexBuffersOfAllObjects(void)
{
    ACP_tdxHandleOfObject *p_hObject;
    ACP_tdxHandleOfObject *p_hLast;
    int i;

    p_hLast = GLI_g_d_hObjectsWithBuffers + GLI_g_lNbObjectsWithBuffers;
    for (i = 0, p_hObject = GLI_g_d_hObjectsWithBuffers; p_hObject < p_hLast; i++, p_hObject++)
    {
        if (*p_hObject != NULL)
            GLI_DRV_vFreeVertexBuffersForElementsInObject(*p_hObject, 1);
    }
    GLI_g_p_stDriver->vSetVertexStream(0, NULL, 0);
    GLI_g_p_stDriver->vSetVertexStream(1, NULL, 0);
    GLI_vClearWaterFx();
    GLI_vClearGrassFx();
    GLI_vClearFireFx();
}

void __cdecl GLI_vParseDisplayMode(char *p_szMode)
{
    char *p_cParse;
    int iWidth, iHeight;

    if (!_stricmp(p_szMode, "Desktop"))      /* not in the original: full screen in the size of the desktop */
    {
        if (!GAM_fn_bGetDesktopSize(&iWidth, &iHeight))
        {
            iWidth = 800;
            iHeight = 600;
        }
        if (iHeight * 4 > iWidth * 3)       /* the 2D display is out of place on screens narrower than 4:3, in the original too */
            iHeight = iWidth * 3 / 4;
        GLI_g_stDisplayMode.bFullScreen = GLI_g_stWantedDisplayMode.bFullScreen = TRUE;
        GLI_g_stDisplayMode.lWidth = GLI_g_stWantedDisplayMode.lWidth = iWidth;
        GLI_g_stDisplayMode.lHeight = GLI_g_stWantedDisplayMode.lHeight = iHeight;
        GLI_g_stDisplayMode.lBitsPerPixel = GLI_g_stWantedDisplayMode.lBitsPerPixel = 32;
        return;
    }
    GLI_g_stDisplayMode.bFullScreen = GLI_g_stWantedDisplayMode.bFullScreen = (*p_szMode == '1');
    if ((p_cParse = strchr(p_szMode, '-')) != NULL)
    {
        GLI_g_stDisplayMode.lWidth = GLI_g_stWantedDisplayMode.lWidth = atoi(p_cParse + 1);
        if ((p_cParse = strchr(p_cParse + 1, 'x')) != NULL)
        {
            GLI_g_stDisplayMode.lHeight = GLI_g_stWantedDisplayMode.lHeight = atoi(p_cParse + 1);
            if ((p_cParse = strchr(p_cParse + 1, 'x')) != NULL)
                GLI_g_stDisplayMode.lBitsPerPixel = GLI_g_stWantedDisplayMode.lBitsPerPixel = atoi(p_cParse + 1);
        }
    }
}

void __cdecl GLI_vSetTnL(unsigned char ucValue)
{
    GLI_g_bTnL = ucValue;
}

void __cdecl GLI_vSetTrilinear(unsigned char ucValue)
{
    GLI_g_bTrilinear = ucValue;
}

void __cdecl GLI_vSetAdapter(unsigned int ulAdapter)
{
    GLI_g_ulAdapter = ulAdapter;
}

void __cdecl GLI_vSetTexturesCompressed(unsigned char ucValue)
{
    GLI_g_bTexturesCompressed = ucValue;
}

unsigned char __cdecl GLI_bIsTnL(void)
{
    return GLI_g_bTnL;
}

void GLI_vDisplayWorldTriangle(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *a3_stPoint, struct GLI_tdst2DUVValues_ *a3_stUV, ACP_tdxHandleOfMaterial hMaterial)
{
    GLI_vDrawWorldTriangleWithUVs(p_stVpt, a3_stPoint, a3_stUV, hMaterial);
}

static void GLI_vCopy32To24BitsPerPixel(unsigned char *p_ucDest, const unsigned char *p_ucSource, unsigned int ulNbPixels)
{
    for (; ulNbPixels > 0; ulNbPixels--)
    {
        *p_ucDest++ = *p_ucSource++;
        *p_ucDest++ = *p_ucSource++;
        *p_ucDest++ = *p_ucSource++;
        p_ucSource++;
    }
}

ACP_tdxBool GLI_bGetFrontBuffer(unsigned int ulWidth, unsigned int ulHeight, unsigned char *p_ucBuffer)
{
    struct GLI_tdstPicture_ *p_stPicture;
    unsigned int       ulLine;

    if (p_ucBuffer == NULL)
        return FALSE;
    p_stPicture = GLI_g_p_stDriver->p_stGetShownPicture();
    if (p_stPicture == NULL)
        return FALSE;
    for (ulLine = 0; ulLine < ulHeight && ulLine < p_stPicture->ulHeight; ulLine++)
        GLI_vCopy32To24BitsPerPixel(p_ucBuffer + ulLine * ulWidth * 3, p_stPicture->p_ucPixels + ulLine * p_stPicture->ulWidth * 4, ulWidth < p_stPicture->ulWidth ? ulWidth : p_stPicture->ulWidth);
    GLI_fn_vFreePicture(&p_stPicture);
    return TRUE;
}

/* the picture drawn, in the shape of the screen in the middle of ulWidth x ulHeight; of a screen wider than 4:3 only the middle, the frame of the album is 4:3 */
ACP_tdxBool GLI_bGetReducedBackBuffer(unsigned int ulWidth, unsigned int ulHeight, unsigned char *p_ucBuffer)
{
    struct GLI_tdstPicture_ *p_stPicture;
    unsigned int       ulBorder, ulLine, ulWholeWidth = ulWidth;
    ACP_tdxBool                bDone;

    if (p_ucBuffer == NULL)
        return FALSE;
    if (gs_lDeviceWidth * 3 > gs_lDeviceHeight * 4)
    {
        ulBorder = ulHeight / 4;
        ulWholeWidth = (unsigned int)((float)gs_lDeviceWidth / (float)gs_lDeviceHeight * 0.75f * (float)ulWidth);
    }
    else
        ulBorder = (unsigned int)(MTH_tdllInteger)((float)ulHeight - (float)gs_lDeviceHeight / (float)gs_lDeviceWidth * (float)ulHeight);
    p_stPicture = GLI_fn_p_stCreatePicture(ulWholeWidth, ulHeight, 32);
    if (p_stPicture == NULL)
        return FALSE;
    bDone = GLI_g_p_stDriver->bReadDrawnPicture(p_stPicture, 0, ulBorder / 2, ulWholeWidth - 1, ulHeight - ulBorder + ulBorder / 2);
    for (ulLine = 0; bDone && ulLine < ulHeight; ulLine++)
        GLI_vCopy32To24BitsPerPixel(p_ucBuffer + ulLine * ulWidth * 3, p_stPicture->p_ucPixels + (ulLine * ulWholeWidth + (ulWholeWidth - ulWidth) / 2) * 4, ulWidth);
    GLI_fn_vFreePicture(&p_stPicture);
    return bDone;
}

void GLI_vAskToTakePicture(void)
{
    GLI_g_stSnapShot.ulWidth = 512;
    GLI_g_stSnapShot.ulHeight = 512;
    GLI_g_stSnapShot.ucNumberOfLod = 0;
    GLI_g_stSnapShot.ucBytesPerPixel = 3;
    GLI_g_stSnapShot.ulFormat = FIL_C_ulFormat888;
    GLI_g_stSnapShot.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(512 * 512 * 3, 1);
    GLD_bGetReducedBackBuffer(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[4], GLI_g_stSnapShot.ulWidth, GLI_g_stSnapShot.ulHeight, GLI_g_stSnapShot.p_ucBitMap);
}

ACP_tdxBool GLI_bDoesSnapShotExist(char *p_szName)
{
    char szPath[260];

    sprintf(szPath, "%s\\%s.%s", DPT_fn_szGetSnapShotFolder(), p_szName, GLI_g_szSnapShotFormat);
    return FIL_fn_bIsFileExist(szPath) != FALSE;
}

void GLI_vSaveSnapShot(char *p_szName)
{
    char szPath[260];

    sprintf(szPath, "%s\\%s.%s", DPT_fn_szGetSnapShotFolder(), p_szName, GLI_g_szSnapShotFormat);
    if (!_stricmp(GLI_g_szSnapShotFormat, "Bmp"))
        FIL_fn_vSaveBMP(szPath, &GLI_g_stSnapShot);
    else if (!_stricmp(GLI_g_szSnapShotFormat, "Jpg"))
        FIL_fn_vSaveJPG(szPath, &GLI_g_stSnapShot);
    else if (!_stricmp(GLI_g_szSnapShotFormat, "Png"))
        FIL_fn_vSavePNG(szPath, &GLI_g_stSnapShot);
    else if (!_stricmp(GLI_g_szSnapShotFormat, "Gf"))
        FIL_fn_vSaveGF(szPath, &GLI_g_stSnapShot);
}

void GLI_vFreeSnapShot(void)
{
    HMU_fn_vFree((void **)&GLI_g_stSnapShot.p_ucBitMap, 1);
}

void GLI_vDisableMipMapping(void)
{
    GLI_g_p_stDriver->vSetStageState(0, GLI_E_StageMipFilter, GLI_E_FilterNone);
}

void __cdecl GLI_vEnd2DSpritesWithUVs(void)
{
    if (!GLI_g_bTrilinear)
        GLI_g_p_stDriver->vSetStageState(0, GLI_E_StageMipFilter, GLI_E_FilterPoint);
    else
        GLI_g_p_stDriver->vSetStageState(0, GLI_E_StageMipFilter, GLI_E_FilterLinear);
}
