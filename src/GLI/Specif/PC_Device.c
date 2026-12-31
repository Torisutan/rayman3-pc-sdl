#include <stdio.h>
#include "GLI.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Init_Gli.h"
#include "FIL.h"
#include "HMU.h"
#include "FIL/Specif/PC_Pict.h"
#include "GLI/Specif/DispMode.h"
#include "GLI/Specif/d3d8.h"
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
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/Specif/PC_DrawBuf.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Specif/PC_DeviceCaps.h"
#include "PLD/pld_call.h"
#include "GLI/Specif/PC_FireFx.h"
#include "GLI/Specif/PC_GrassFx.h"
#include "GLI/Specif/PC_WaterFx.h"

#define GLI_C_lNbFrameRates 60
long                         GLI_g_lDeviceIsFullScreen = 1;
D3DFORMAT GLI_g_eAdapterFormat = D3DFMT_X8R8G8B8;
static unsigned char         gs_ucFirstFrame = 1;
static unsigned long         gs_ulTimerFrequency;
static float                 gs_xRefreshRate;
static float                 gs_a_xFrameRates[GLI_C_lNbFrameRates];
static long                  gs_lDeviceWidth;
static long                  gs_lDeviceHeight;
HWND GLI_g_hWindow = NULL;
IDirect3D8 *GLI_g_p_stD3D = NULL;
long                         GLI_g_lDeviceBPP;
GLI_tdstRenderStates GLI_g_stRenderStates;
D3DMATERIAL8                 GLI_g_stD3DMaterial;
GLI_tdstTextureStage GLI_g_a_stTextureStages[GLI_C_lNbTextureStages];
char GLI_g_szD3DError[512];
unsigned long GLI_g_ulAdapter;
unsigned char GLI_g_bTnL;
unsigned char GLI_g_bTexturesCompressed;
unsigned char GLI_g_bTrilinear;
unsigned char *GLI_g_d_ucLastObjectIsInTransition;
long GLI_g_lNbLastObjectsWithBuffers;
ACP_tdxHandleOfObject *GLI_g_d_hLastObjectsWithBuffers;
static struct _stTimerCount  gs_stLastFrameCount;
static struct _stTimerCount  gs_stCurrentFrameCount;
static unsigned char         DAT_005e6c44;
static short                 gs_wFrameTimer;
static long                  gs_lFrameRateIndex;

static __inline long GLI_lGetTextureEffect(char* p_szName);

float                DAT_007edd80;
GLI_tdstDisplayMode  GLI_g_stWantedDisplayMode;
GUID                 GLI_g_stDeviceIdentifier;
IDirect3DDevice8    *GLI_g_p_stD3DDevice;
char                 GLI_g_szSnapShotFormat[] = "Bmp";
struct FIL_tdstGF_   GLI_g_stSnapShot;


long GLI_lCreateD3DDevice(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, long lBPP);
void GLI_vReleaseD3DDevice(void);
void __cdecl GLI_vEnd2DSpritesWithUVs(void);
void GLI_vReportD3DError(HRESULT hr);

static __inline long GLI_lGetTextureEffect(char* p_szName)
{
    if (p_szName != NULL && *p_szName != 0)
    {
        if (strstr(p_szName, "_reflect1") != NULL)
            return 1;
        if (strstr(p_szName, "_REFLECT1") != NULL)
            return 1;
        if (strstr(p_szName, "_reflect2") != NULL)
            return 2;
        if (strstr(p_szName, "_REFLECT2") != NULL)
            return 2;
        if (strstr(p_szName, "_heatfx") != NULL)
            return 3;
        if (strstr(p_szName, "_HEATFX") != NULL)
            return 3;
    }
    return 0;
}

void GLI_vCreateDevice(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBPP)
{
    struct _D3DVIEWPORT8 stViewport;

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
    GLI_g_hWindow = hWnd;
    GLI_lCreateD3DDevice(hWnd, bFullScreen, ulWidth, ulHeight, ulBPP);
    SetFocus(GLI_g_hWindow);
    hWnd = 0;
    SystemParametersInfoA(97, TRUE, &hWnd, 0);
    GLI_vCreateDynamicBuffers();
    stViewport.MinZ = 0.0f;
    stViewport.MaxZ = 1.0f;
    stViewport.X = 0;
    stViewport.Y = 0;
    stViewport.Width = ulWidth;
    stViewport.Height = ulHeight;
    GLI_g_p_stD3DDevice->lpVtbl->SetViewport(GLI_g_p_stD3DDevice, &stViewport);
    GLI_g_p_stD3DDevice->lpVtbl->BeginScene(GLI_g_p_stD3DDevice);
}

long GLI_lCreateD3DDevice(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, long lBPP)
{
    D3DPRESENT_PARAMETERS stParameters;
    D3DDISPLAYMODE        stMode;
    D3DFORMAT             eAdapterFormat;
    long                  i;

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

    GLI_g_p_stD3D = Direct3DCreate8(D3D_SDK_VERSION);
    if (GLI_g_p_stD3D == NULL)
        return 1;
    if (FAILED(GLI_g_p_stD3D->lpVtbl->GetAdapterDisplayMode(GLI_g_p_stD3D, D3DADAPTER_DEFAULT, &stMode)))
        return 1;

    memset(&stParameters, 0, sizeof(stParameters));
    stParameters.Windowed = !GLI_g_lDeviceIsFullScreen;
    if (GLI_g_lDeviceIsFullScreen)
    {
        stParameters.SwapEffect = D3DSWAPEFFECT_FLIP;
        if (lBPP == 16)
        {
            eAdapterFormat = D3DFMT_R5G6B5;
            stParameters.BackBufferFormat = D3DFMT_R5G6B5;
        }
        else
        {
            stParameters.BackBufferFormat = D3DFMT_A8R8G8B8;
            eAdapterFormat = D3DFMT_X8R8G8B8;
        }
    }
    else
    {
        stParameters.SwapEffect = D3DSWAPEFFECT_COPY_VSYNC;
        eAdapterFormat = stMode.Format;
        stParameters.BackBufferFormat = stMode.Format;
        lBPP = GLI_g_lDeviceBPP = GLI_lGetBitsPerPixelOfFormat(stMode.Format);
    }
    stParameters.BackBufferWidth = ulWidth;
    stParameters.BackBufferHeight = ulHeight;
    stParameters.BackBufferCount = 1;
    stParameters.EnableAutoDepthStencil = TRUE;
    stParameters.FullScreen_RefreshRateInHz = 0;
    stParameters.FullScreen_PresentationInterval = GLI_g_lDeviceIsFullScreen ? D3DPRESENT_INTERVAL_ONE : D3DPRESENT_INTERVAL_DEFAULT;
    if (lBPP > 16)
    {
        if (GLI_g_p_stD3D->lpVtbl->CheckDeviceFormat(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, eAdapterFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D24S8) == D3D_OK)
        {
            stParameters.AutoDepthStencilFormat = D3DFMT_D24S8;
            GLI_g_bDeviceHasStencil = TRUE;
        }
        else
        {
            if (GLI_g_p_stD3D->lpVtbl->CheckDeviceFormat(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, eAdapterFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D32) == D3D_OK)
            {
                stParameters.AutoDepthStencilFormat = D3DFMT_D32;
                GLI_g_bDeviceHasStencil = FALSE;
            }
            else
            {
                GLI_g_bDeviceHasStencil = FALSE;
                stParameters.AutoDepthStencilFormat = D3DFMT_D16;
                GLI_g_p_stD3D->lpVtbl->CheckDeviceFormat(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, eAdapterFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D16);
            }
        }
    }
    else
    {
        GLI_g_bDeviceHasStencil = FALSE;
        stParameters.AutoDepthStencilFormat = D3DFMT_D16;
        GLI_g_p_stD3D->lpVtbl->CheckDeviceFormat(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, eAdapterFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D16);
    }
    stParameters.Flags = D3DPRESENTFLAG_LOCKABLE_BACKBUFFER;

    if (GLI_g_bTnL)
    {
        if (FAILED(GLI_g_p_stD3D->lpVtbl->CreateDevice(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, hWnd, D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED, &stParameters, &GLI_g_p_stD3DDevice)))
        {
            if (FAILED(GLI_g_p_stD3D->lpVtbl->CreateDevice(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, hWnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED, &stParameters, &GLI_g_p_stD3DDevice)))
                return 1;
        }
    }
    else
    {
        if (FAILED(GLI_g_p_stD3D->lpVtbl->CreateDevice(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, hWnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED, &stParameters, &GLI_g_p_stD3DDevice)))
            return 1;
    }

    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_NORMALIZENORMALS, FALSE);
    GLI_g_stRenderStates.ulNormalizeNormals = FALSE;
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZENABLE, TRUE);
    GLI_g_stRenderStates.ulZEnable = TRUE;
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
    GLI_g_stRenderStates.ulZFunc = D3DCMP_LESSEQUAL;
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_DITHERENABLE, TRUE);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_SPECULARENABLE, FALSE);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_CULLMODE, D3DCULL_NONE);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 1, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 1, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
    GLI_vEnd2DSpritesWithUVs();
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHATESTENABLE, FALSE);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHAREF, 192);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_CLIPPING, TRUE);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_LIGHTING, FALSE);

    GLI_g_stD3DMaterial.Diffuse.r = GLI_g_stD3DMaterial.Diffuse.g = GLI_g_stD3DMaterial.Diffuse.b = GLI_g_stD3DMaterial.Diffuse.a = 1.0f;
    GLI_g_stD3DMaterial.Ambient.r = GLI_g_stD3DMaterial.Ambient.g = GLI_g_stD3DMaterial.Ambient.b = GLI_g_stD3DMaterial.Ambient.a = 1.0f;
    GLI_g_stD3DMaterial.Emissive.r = GLI_g_stD3DMaterial.Emissive.g = GLI_g_stD3DMaterial.Emissive.b = 0.0f;
    GLI_g_stD3DMaterial.Emissive.a = 1.0f;
    GLI_g_stD3DMaterial.Power = 0.0f;
    GLI_g_p_stD3DDevice->lpVtbl->SetMaterial(GLI_g_p_stD3DDevice, &GLI_g_stD3DMaterial);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);

    if (GLI_g_p_stBackBuffer != NULL || GLI_g_p_stD3DDevice->lpVtbl->GetBackBuffer(GLI_g_p_stD3DDevice, 0, D3DBACKBUFFER_TYPE_MONO, &GLI_g_p_stBackBuffer) == D3D_OK)
    {
        {
            struct _D3DDISPLAYMODE stDisplayMode;

            GLI_g_p_stD3DDevice->lpVtbl->GetDisplayMode(GLI_g_p_stD3DDevice, &stDisplayMode);
            GLI_g_stCaps.fRefreshRate = (float)stDisplayMode.RefreshRate;
        }
        GLI_lReadDeviceCaps();
    }
    return 0;
}

void GLI_vCloseDevice(void)
{
    GLI_g_ulVertexShader = 0;
    GLI_vReleaseD3DDevice();
}

void GLI_vReleaseD3DDevice(void)
{
    if (GLI_g_p_stD3DDevice)
        GLI_g_p_stD3DDevice->lpVtbl->EndScene(GLI_g_p_stD3DDevice);
    if (GLI_g_p_stBackBuffer)
    {
        while (GLI_g_p_stBackBuffer->lpVtbl->Release(GLI_g_p_stBackBuffer) != 0)
            ;
        GLI_g_p_stBackBuffer = NULL;
    }
    if (GLI_g_a_stTextureStages[1].p_stTexture)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 1, NULL);
        GLI_g_a_stTextureStages[1].p_stTexture = NULL;
    }
    if (GLI_g_a_stTextureStages[0].p_stTexture)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
        GLI_g_a_stTextureStages[0].p_stTexture = NULL;
    }
    while (GLI_g_p_stD3DDevice->lpVtbl->Release(GLI_g_p_stD3DDevice) != 0)
        ;
    while (GLI_g_p_stD3D->lpVtbl->Release(GLI_g_p_stD3D) != 0)
        ;
}

void GLI_vClearDevice(BOOL bClearZBuffer, BOOL bClearTarget, unsigned long ulColor)
{
    if (GLI_xIsGliInit())
    {
        GLI_g_p_stD3DDevice->lpVtbl->Clear(GLI_g_p_stD3DDevice, 0, NULL, (GLI_g_bDeviceHasStencil ? D3DCLEAR_STENCIL : 0) | (bClearZBuffer ? D3DCLEAR_ZBUFFER : 0) | (bClearTarget ? D3DCLEAR_TARGET : 0), (((ulColor & 0xFF) << 16) | (ulColor & 0xFF00) | ((ulColor >> 16) & 0xFF)), 1.0f, 127);
        if (GLI_g_stRenderStates.ulColorWriteEnable != (D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE))
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_COLORWRITEENABLE, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE);
            GLI_g_stRenderStates.ulColorWriteEnable = D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE;
        }
    }
}

void GLI_vClearZBuffer(long lParam1, long lParam2, long lParam3, long lParam4)
{
    GLI_vClearDevice(TRUE, FALSE, 0);
}

void GLI_DRV_vFlipDeviceWithSyncro(void)
{
    float xMaxRate = 60.0f;
    struct _D3DDISPLAYMODE stMode;

    if (!GLI_xIsGliInit())
        return;
    if (gs_ucFirstFrame)
    {
        long i;

        gs_ucFirstFrame = FALSE;
        GLI_g_p_stD3DDevice->lpVtbl->GetDisplayMode(GLI_g_p_stD3DDevice, &stMode);
        gs_a_xFrameRates[0] = gs_xRefreshRate = (stMode.RefreshRate == 0) ? 60.0f : (float)stMode.RefreshRate;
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
        float xFrameTime;

        TMR_fn_wReadTimer(gs_wFrameTimer, &gs_stCurrentFrameCount);
        DAT_005e6c44 = FALSE;
        xFrameTime = (float)(gs_stCurrentFrameCount.m_ulLowPart - gs_stLastFrameCount.m_ulLowPart) / gs_ulTimerFrequency;
        if (g_stEngineStructure.eEngineMode == EM_ModePlaying)
        {
            float xMinRate = gs_xRefreshRate;
            float xHalfRate;
            unsigned long i;

            for (i = 0; i < GLI_C_lNbFrameRates - 1; i++)
                xMinRate = MTH_M_xMin(xMinRate, gs_a_xFrameRates[i]);
            xMaxRate = xMinRate * 1.2f;
            xHalfRate = gs_xRefreshRate * 0.5f;
            if (xMaxRate < xHalfRate)
                xMaxRate = xHalfRate * 1.2f;
            if (xMaxRate > xHalfRate && xMaxRate < gs_xRefreshRate)
                xMaxRate = xHalfRate * 1.2f;
            if (xFrameTime != 0.0)
            {
                float xRate = 1.0f / xFrameTime;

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
            DAT_005e6c44 = TRUE;
            xFrameTime = (float)(gs_stCurrentFrameCount.m_ulLowPart - gs_stLastFrameCount.m_ulLowPart) / gs_ulTimerFrequency;
        }
        gs_stLastFrameCount = gs_stCurrentFrameCount;
    }
    GLI_BIG_GLOBALS->lAMirrorIsDetected = 0;
    GLI_BIG_GLOBALS->lDisplayMenuIsDetected = 0;
    GLI_g_p_stD3DDevice->lpVtbl->EndScene(GLI_g_p_stD3DDevice);
    GLI_g_p_stD3DDevice->lpVtbl->Present(GLI_g_p_stD3DDevice, NULL, NULL, NULL, NULL);
    GLI_g_p_stD3DDevice->lpVtbl->BeginScene(GLI_g_p_stD3DDevice);
}

unsigned long GLI_ulIsObjectInTransition(ACP_tdxHandleOfObject hObject)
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
    long  bFound = FALSE;
    long  i;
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
                        case 1:
                            hObject->ulSpecialDrawFlags |= GEO_C_ulDrawReflectionMask;
                            p_stMaterial->a_stMultiMaterial[i].c_Operator = GLI_C_ucOperatorNotDrawn;
                            bFound = TRUE;
                            break;
                        case 2:
                            hObject->ulSpecialDrawFlags |= GEO_C_ulDrawReflection;
                            bFound = TRUE;
                            break;
                        case 3:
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
    long i;

    p_hLast = GLI_g_d_hObjectsWithBuffers + GLI_g_lNbObjectsWithBuffers;
    for (i = 0, p_hObject = GLI_g_d_hObjectsWithBuffers; p_hObject < p_hLast; i++, p_hObject++)
    {
        if (fn_bLevelHasTransitionMemory() && GLI_g_d_ucObjectIsInTransition[i] && fn_bDoTransition())
            continue;
        if (*p_hObject != NULL)
            GLI_DRV_vFreeVertexBuffersForElementsInObject(*p_hObject, 1);
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, NULL, 0);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 1, NULL, 0);
    GLI_vClearWaterFx();
    GLI_vClearGrassFx();
    GLI_vClearFireFx();
}

void GLI_vFreeVertexBuffersOfLastTransition(void)
{
    ACP_tdxHandleOfObject *p_hObject;
    ACP_tdxHandleOfObject *p_hLast;
    long i;

    i = 0;
    p_hObject = GLI_g_d_hLastObjectsWithBuffers;
    p_hLast = p_hObject + GLI_g_lNbLastObjectsWithBuffers;
    for (; p_hObject < p_hLast; p_hObject++, i++)
    {
        if (GLI_g_d_ucLastObjectIsInTransition[i] && *p_hObject != NULL)
            GLI_DRV_vFreeVertexBuffersForElementsInObject(*p_hObject, 1);
    }
}

void __cdecl GLI_vParseDisplayMode(char *p_szMode)
{
    char *p_cParse;

    GLI_g_stDisplayMode.bFullScreen = GLI_g_stWantedDisplayMode.bFullScreen = (*p_szMode == '1');
    DAT_007edd80 = 1.0f;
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

void __cdecl GLI_vParseDeviceIdentifier(char *p_szIdentifier)
{
    unsigned long a_ulValue[11];

    sscanf(p_szIdentifier, "%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X", &a_ulValue[0], &a_ulValue[1], &a_ulValue[2], &a_ulValue[3], &a_ulValue[4], &a_ulValue[5], &a_ulValue[6], &a_ulValue[7], &a_ulValue[8], &a_ulValue[9], &a_ulValue[10]);
    GLI_g_stDeviceIdentifier.Data1 = a_ulValue[0];
    GLI_g_stDeviceIdentifier.Data2 = (unsigned short)a_ulValue[1];
    GLI_g_stDeviceIdentifier.Data3 = (unsigned short)a_ulValue[2];
    GLI_g_stDeviceIdentifier.Data4[0] = (unsigned char)a_ulValue[3];
    GLI_g_stDeviceIdentifier.Data4[1] = (unsigned char)a_ulValue[4];
    GLI_g_stDeviceIdentifier.Data4[2] = (unsigned char)a_ulValue[5];
    GLI_g_stDeviceIdentifier.Data4[3] = (unsigned char)a_ulValue[6];
    GLI_g_stDeviceIdentifier.Data4[4] = (unsigned char)a_ulValue[7];
    GLI_g_stDeviceIdentifier.Data4[5] = (unsigned char)a_ulValue[8];
    GLI_g_stDeviceIdentifier.Data4[6] = (unsigned char)a_ulValue[9];
    GLI_g_stDeviceIdentifier.Data4[7] = (unsigned char)a_ulValue[10];
}

void __cdecl GLI_vSetTnL(unsigned char ucValue)
{
    GLI_g_bTnL = ucValue;
}

void __cdecl GLI_vSetTrilinear(unsigned char ucValue)
{
    GLI_g_bTrilinear = ucValue;
}

void __cdecl GLI_vSetAdapter(unsigned long ulAdapter)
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

void GLI_vDisplayWorldTriangle(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *a3_stPoint, struct GLI_tdst2DUVValues_ *a3_stUV, struct GLI_tdstMaterial_ *hMaterial)
{
    GLI_vDrawWorldTriangleWithUVs(p_stVpt, a3_stPoint, a3_stUV, hMaterial);
}

BOOL GLI_bGetFrontBuffer(unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer)
{
    struct _D3DLOCKED_RECT      stLockedRect;
    struct _D3DDISPLAYMODE      stMode;
    RECT                stRect;
    IDirect3DSurface8  *p_stSurface;
    HRESULT             hr;
    unsigned char      *p_ucDest;
    unsigned char      *p_ucSource;
    unsigned char      *p_ucLine;
    unsigned long       i, j;

    if (p_ucBuffer == NULL)
        return FALSE;
    if (GLI_g_stDisplayMode.bFullScreen)
        hr = GLI_g_p_stD3DDevice->lpVtbl->CreateImageSurface(GLI_g_p_stD3DDevice, ulWidth, ulHeight, D3DFMT_A8R8G8B8, &p_stSurface);
    else
    {
        if (FAILED(GLI_g_p_stD3D->lpVtbl->GetAdapterDisplayMode(GLI_g_p_stD3D, 0, &stMode)))
            return FALSE;
        hr = GLI_g_p_stD3DDevice->lpVtbl->CreateImageSurface(GLI_g_p_stD3DDevice, stMode.Width, stMode.Height, D3DFMT_A8R8G8B8, &p_stSurface);
    }
    if (FAILED(hr))
        GLI_vReportD3DError(hr);
    if (hr != D3D_OK)
        return FALSE;
    if (GLI_g_p_stD3DDevice->lpVtbl->GetFrontBuffer(GLI_g_p_stD3DDevice, p_stSurface) != D3D_OK)
        return FALSE;
    if (GLI_g_stDisplayMode.bFullScreen)
    {
        if (p_stSurface->lpVtbl->LockRect(p_stSurface, &stLockedRect, NULL, D3DLOCK_READONLY) == D3D_OK)
        {
            p_ucDest = p_ucBuffer;
            p_ucSource = (unsigned char *)stLockedRect.pBits;
            for (i = 0; i < ulWidth * ulHeight; i++)
            {
                *p_ucDest++ = *p_ucSource++;
                *p_ucDest++ = *p_ucSource++;
                *p_ucDest++ = *p_ucSource++;
                p_ucSource++;
            }
            p_stSurface->lpVtbl->UnlockRect(p_stSurface);
        }
    }
    else
    {
        GetWindowRect(GLI_g_hWindow, &stRect);
        if (p_stSurface->lpVtbl->LockRect(p_stSurface, &stLockedRect, &stRect, D3DLOCK_READONLY) == D3D_OK)
        {
            p_ucLine = (unsigned char *)stLockedRect.pBits;
            p_ucDest = p_ucBuffer;
            for (j = 0; j < ulHeight; j++)
            {
                p_ucSource = p_ucLine;
                for (i = 0; i < ulWidth; i++)
                {
                    *p_ucDest++ = *p_ucSource++;
                    *p_ucDest++ = *p_ucSource++;
                    *p_ucDest++ = *p_ucSource++;
                    p_ucSource++;
                }
                p_ucLine += stLockedRect.Pitch;
            }
            p_stSurface->lpVtbl->UnlockRect(p_stSurface);
        }
    }
    p_stSurface->lpVtbl->Release(p_stSurface);
    return TRUE;
}

BOOL GLI_bGetReducedBackBuffer(unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer)
{
    struct _D3DLOCKED_RECT      stLockedRect;
    RECT                stRect;
    IDirect3DSurface8  *p_stSurface;
    IDirect3DSurface8  *p_stBackBuffer;
    unsigned char      *p_ucDest;
    unsigned char      *p_ucSource;
    unsigned long       ulBorder;
    unsigned long       i;

    if (p_ucBuffer == NULL)
        return FALSE;
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateImageSurface(GLI_g_p_stD3DDevice, ulWidth, ulHeight, D3DFMT_A8R8G8B8, &p_stSurface)))
        return FALSE;
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->GetBackBuffer(GLI_g_p_stD3DDevice, 0, D3DBACKBUFFER_TYPE_MONO, &p_stBackBuffer)))
    {
        p_stSurface->lpVtbl->Release(p_stSurface);
        return FALSE;
    }
    ulBorder = (unsigned long)(MTH_tdllInteger)((float)ulHeight - (float)gs_lDeviceHeight / (float)gs_lDeviceWidth * (float)ulHeight);
    stRect.left = 0;
    stRect.right = ulWidth - 1;
    stRect.top = ulBorder / 2;
    stRect.bottom = ulHeight - ulBorder + ulBorder / 2;
    D3DXLoadSurfaceFromSurface(p_stSurface, NULL, &stRect, p_stBackBuffer, NULL, NULL, D3DX_DEFAULT, 0);
    if (p_stSurface->lpVtbl->LockRect(p_stSurface, &stLockedRect, NULL, D3DLOCK_READONLY) == D3D_OK)
    {
        p_ucDest = p_ucBuffer;
        p_ucSource = (unsigned char *)stLockedRect.pBits;
        for (i = 0; i < ulWidth * ulHeight; i++)
        {
            *p_ucDest++ = *p_ucSource++;
            *p_ucDest++ = *p_ucSource++;
            *p_ucDest++ = *p_ucSource++;
            p_ucSource++;
        }
        p_stSurface->lpVtbl->UnlockRect(p_stSurface);
    }
    p_stSurface->lpVtbl->Release(p_stSurface);
    return TRUE;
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

BOOL GLI_bDoesSnapShotExist(char *p_szName)
{
    char szPath[24];

    sprintf(szPath, "%s%s.%s", "SnapShot\\", p_szName, GLI_g_szSnapShotFormat);
    return FIL_fn_bIsFileExist(szPath) != FALSE;
}

void GLI_vSaveSnapShot(char *p_szName)
{
    char szPath[24];

    sprintf(szPath, "%s%s.%s", "SnapShot\\", p_szName, GLI_g_szSnapShotFormat);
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
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_MIPFILTER, 0);
}

void __cdecl GLI_vEnd2DSpritesWithUVs(void)
{
    if (!GLI_g_bTrilinear)
        GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_MIPFILTER, D3DTEXF_POINT);
    else
        GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_MIPFILTER, D3DTEXF_LINEAR);
}

void GLI_vReportD3DError(HRESULT hr)
{
    D3DXGetErrorStringA(hr, GLI_g_szD3DError, 512);
}
