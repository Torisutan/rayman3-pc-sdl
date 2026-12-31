/* PC_DriverD3D8.c : the driver that passes everything on to Direct3D 8, as retail did */
#include <string.h>
#include <SDL3/SDL_log.h>
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/DispMode.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/Specif/GLI_Drivers.h"
#include "RM3/Specif/PC_gameitf.h"

static HWND gs_hWindow;
static unsigned long gs_ulAdapter;
static IDirect3D8 *gs_p_stD3D;
static IDirect3DDevice8 *gs_p_stDevice;
static IDirect3DSurface8 *gs_p_stBackBuffer;

static long fn_lGetBitsPerPixel(D3DFORMAT eFormat)
{
    if (eFormat == D3DFMT_X1R5G5B5 || eFormat == D3DFMT_R5G6B5)
        return 16;
    if (eFormat == D3DFMT_X8R8G8B8 || eFormat == D3DFMT_A8R8G8B8)
        return 32;
    return 0;
}

static ACP_tdxBool fn_bIsDepthFormatSupported(D3DFORMAT eAdapterFormat, D3DFORMAT eFormat)
{
    return gs_p_stD3D->lpVtbl->CheckDeviceFormat(gs_p_stD3D, gs_ulAdapter, D3DDEVTYPE_HAL, eAdapterFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, eFormat) == D3D_OK;
}

static ACP_tdxBool fn_bCreateDevice(struct GLI_tdstDriverDevice_ *p_stDevice)
{
    D3DPRESENT_PARAMETERS stParameters;
    D3DDISPLAYMODE stMode;
    D3DFORMAT eAdapterFormat;
    HRESULT hr = E_FAIL;

    gs_hWindow = GAM_fn_hGetMainWindow();
    gs_ulAdapter = p_stDevice->ulAdapter;
    gs_p_stD3D = Direct3DCreate8(D3D_SDK_VERSION);
    if (gs_p_stD3D == NULL)
        return FALSE;
    if (FAILED(gs_p_stD3D->lpVtbl->GetAdapterDisplayMode(gs_p_stD3D, D3DADAPTER_DEFAULT, &stMode)))
        return FALSE;

    memset(&stParameters, 0, sizeof(stParameters));
    if (p_stDevice->bFullScreen)
    {
        stParameters.SwapEffect = D3DSWAPEFFECT_FLIP;
        stParameters.FullScreen_PresentationInterval = D3DPRESENT_INTERVAL_ONE;
        eAdapterFormat = p_stDevice->lBitsPerPixel == 16 ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
        stParameters.BackBufferFormat = p_stDevice->lBitsPerPixel == 16 ? D3DFMT_R5G6B5 : D3DFMT_A8R8G8B8;
    }
    else
    {
        stParameters.Windowed = TRUE;
        stParameters.SwapEffect = D3DSWAPEFFECT_COPY_VSYNC;
        stParameters.FullScreen_PresentationInterval = D3DPRESENT_INTERVAL_DEFAULT;
        stParameters.BackBufferFormat = eAdapterFormat = stMode.Format;
        p_stDevice->lBitsPerPixel = fn_lGetBitsPerPixel(stMode.Format);
    }
    stParameters.BackBufferWidth = p_stDevice->ulWidth;
    stParameters.BackBufferHeight = p_stDevice->ulHeight;
    stParameters.BackBufferCount = 1;
    stParameters.Flags = D3DPRESENTFLAG_LOCKABLE_BACKBUFFER;
    stParameters.EnableAutoDepthStencil = TRUE;
    stParameters.AutoDepthStencilFormat = D3DFMT_D16;
    if (p_stDevice->lBitsPerPixel > 16)
    {
        if (fn_bIsDepthFormatSupported(eAdapterFormat, D3DFMT_D24S8))
            stParameters.AutoDepthStencilFormat = D3DFMT_D24S8;
        else if (fn_bIsDepthFormatSupported(eAdapterFormat, D3DFMT_D32))
            stParameters.AutoDepthStencilFormat = D3DFMT_D32;
    }
    p_stDevice->bHasStencil = stParameters.AutoDepthStencilFormat == D3DFMT_D24S8;

    if (p_stDevice->bTnL)
        hr = gs_p_stD3D->lpVtbl->CreateDevice(gs_p_stD3D, gs_ulAdapter, D3DDEVTYPE_HAL, gs_hWindow, D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED, &stParameters, &gs_p_stDevice);
    if (FAILED(hr))
        hr = gs_p_stD3D->lpVtbl->CreateDevice(gs_p_stD3D, gs_ulAdapter, D3DDEVTYPE_HAL, gs_hWindow, D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED, &stParameters, &gs_p_stDevice);
    if (FAILED(hr))
        return FALSE;
    SetFocus(gs_hWindow);
    gs_p_stDevice->lpVtbl->GetBackBuffer(gs_p_stDevice, 0, D3DBACKBUFFER_TYPE_MONO, &gs_p_stBackBuffer);
    gs_p_stDevice->lpVtbl->BeginScene(gs_p_stDevice);
    return TRUE;
}

/* until nothing holds them any more: full screen can only begin again when the old device is really gone */
static void fn_vReleaseDevice(void)
{
    unsigned long ulNbLeft;

    if (gs_p_stDevice != NULL)
    {
        gs_p_stDevice->lpVtbl->EndScene(gs_p_stDevice);
        gs_p_stBackBuffer->lpVtbl->Release(gs_p_stBackBuffer);
        gs_p_stBackBuffer = NULL;
        ulNbLeft = gs_p_stDevice->lpVtbl->Release(gs_p_stDevice);
        if (ulNbLeft != 0)
            SDL_LogWarn(SDL_LOG_CATEGORY_RENDER, "Direct3D: %lu textures and buffers were never released", ulNbLeft);
        while (ulNbLeft != 0)
            ulNbLeft = gs_p_stDevice->lpVtbl->Release(gs_p_stDevice);
        gs_p_stDevice = NULL;
    }
    if (gs_p_stD3D != NULL)
        while (gs_p_stD3D->lpVtbl->Release(gs_p_stD3D) != 0)
            ;
    gs_p_stD3D = NULL;
}

static void fn_vGetCaps(struct GLI_tdstDriverCaps_ *p_stCaps)
{
    const unsigned long ulAddSignedAndSubtract = D3DTEXOPCAPS_ADDSIGNED | D3DTEXOPCAPS_SUBTRACT;
    D3DDISPLAYMODE stMode;
    D3DCAPS8 stCaps;

    memset(&stMode, 0, sizeof(stMode));
    memset(&stCaps, 0, sizeof(stCaps));
    gs_p_stDevice->lpVtbl->GetDisplayMode(gs_p_stDevice, &stMode);
    gs_p_stD3D->lpVtbl->GetDeviceCaps(gs_p_stD3D, gs_ulAdapter, D3DDEVTYPE_HAL, &stCaps);
    p_stCaps->ulRefreshRate = stMode.RefreshRate;
    p_stCaps->ulMaxStreams = stCaps.MaxStreams;
    p_stCaps->bMipMapping = (stCaps.TextureCaps & D3DPTEXTURECAPS_PERSPECTIVE) != 0;       /* so does retail */
    p_stCaps->bCanEndStages = (stCaps.TextureOpCaps & D3DTEXOPCAPS_DISABLE) != 0;
    p_stCaps->bCanAddSignedAndSubtract = (stCaps.TextureOpCaps & ulAddSignedAndSubtract) == ulAddSignedAndSubtract;
}

static void fn_vClear(unsigned long ulClear, unsigned long ulColor, MTH_tdxReal xZ, unsigned long ulStencil)
{
    gs_p_stDevice->lpVtbl->Clear(gs_p_stDevice, 0, NULL, ulClear, ulColor, xZ, ulStencil);
}

static void fn_vShowPicture(void)
{
    gs_p_stDevice->lpVtbl->EndScene(gs_p_stDevice);
    gs_p_stDevice->lpVtbl->Present(gs_p_stDevice, NULL, NULL, NULL, NULL);
    gs_p_stDevice->lpVtbl->BeginScene(gs_p_stDevice);
}

static void fn_vSetRenderState(enum GLI_tdeRenderState_ eState, unsigned long ulValue)
{
    gs_p_stDevice->lpVtbl->SetRenderState(gs_p_stDevice, eState, ulValue);
}

static void fn_vSetStageState(unsigned long ulStage, enum GLI_tdeStageState_ eState, unsigned long ulValue)
{
    gs_p_stDevice->lpVtbl->SetTextureStageState(gs_p_stDevice, ulStage, eState, ulValue);
}

/* the structures of the table are Direct3D's with other names */
static void fn_vSetTransform(unsigned long eTransform, const struct GLI_tdstMatrix_ *p_stMatrix)
{
    gs_p_stDevice->lpVtbl->SetTransform(gs_p_stDevice, eTransform, (const D3DMATRIX *)p_stMatrix);
}

static void fn_vSetMaterial(const struct GLI_tdstDriverMaterial_ *p_stMaterial)
{
    gs_p_stDevice->lpVtbl->SetMaterial(gs_p_stDevice, (const D3DMATERIAL8 *)p_stMaterial);
}

static void fn_vSetLight(unsigned long ulLight, const struct GLI_tdstDriverLight_ *p_stLight)
{
    gs_p_stDevice->lpVtbl->SetLight(gs_p_stDevice, ulLight, (const D3DLIGHT8 *)p_stLight);
}

static void fn_vEnableLight(unsigned long ulLight, ACP_tdxBool bOn)
{
    gs_p_stDevice->lpVtbl->LightEnable(gs_p_stDevice, ulLight, bOn);
}

static void fn_vSetViewport(unsigned long ulLeft, unsigned long ulTop, unsigned long ulWidth, unsigned long ulHeight)
{
    D3DVIEWPORT8 stViewport;

    stViewport.X = ulLeft;
    stViewport.Y = ulTop;
    stViewport.Width = ulWidth;
    stViewport.Height = ulHeight;
    stViewport.MinZ = 0.0f;
    stViewport.MaxZ = 1.0f;
    gs_p_stDevice->lpVtbl->SetViewport(gs_p_stDevice, &stViewport);
}

/* the texture of the table is Direct3D's own */
#define fn_p_stD3D(p_stTexture) ((IDirect3DTexture8 *)(p_stTexture))

static IDirect3DTexture8 *gs_p_stRenderTexture;
static IDirect3DSurface8 *gs_p_stRenderSurface, *gs_p_stRenderDepth;    /* of gs_p_stRenderTexture */
static IDirect3DSurface8 *gs_p_stScreenDepth;                           /* while something is rendered in the texture */

static enum GLI_tdeTextureFormat_ fn_eGetScreenFormat(void)
{
    D3DSURFACE_DESC stDesc;

    gs_p_stBackBuffer->lpVtbl->GetDesc(gs_p_stBackBuffer, &stDesc);
    return (enum GLI_tdeTextureFormat_)stDesc.Format;
}

static ACP_tdxBool fn_bIsTextureFormatSupported(enum GLI_tdeTextureFormat_ eFormat)
{
    return gs_p_stD3D->lpVtbl->CheckDeviceFormat(gs_p_stD3D, gs_ulAdapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, 0, D3DRTYPE_TEXTURE, (D3DFORMAT)eFormat) == 0;
}

static struct GLI_tdstDriverTexture_ *fn_p_stCreateTexture(unsigned long ulWidth, unsigned long ulHeight, unsigned long ulNbLevels, enum GLI_tdeTextureFormat_ eFormat)
{
    IDirect3DTexture8 *p_stTexture = NULL;
    HRESULT hr = gs_p_stDevice->lpVtbl->CreateTexture(gs_p_stDevice, ulWidth, ulHeight, ulNbLevels, 0, (D3DFORMAT)eFormat, D3DPOOL_MANAGED, &p_stTexture);

    if (FAILED(hr))
        return NULL;
    return (struct GLI_tdstDriverTexture_ *)p_stTexture;
}

static void fn_vReleaseTexture(struct GLI_tdstDriverTexture_ *p_stTexture)
{
    if (fn_p_stD3D(p_stTexture) == gs_p_stRenderTexture)
    {
        if (gs_p_stRenderDepth != NULL)
            gs_p_stRenderDepth->lpVtbl->Release(gs_p_stRenderDepth);
        if (gs_p_stRenderSurface != NULL)
            gs_p_stRenderSurface->lpVtbl->Release(gs_p_stRenderSurface);
        gs_p_stRenderDepth = gs_p_stRenderSurface = NULL;
        gs_p_stRenderTexture = NULL;
    }
    fn_p_stD3D(p_stTexture)->lpVtbl->Release(fn_p_stD3D(p_stTexture));
}

static struct GLI_tdstDriverTexture_ *fn_p_stCreateRenderTexture(unsigned long ulWidth, unsigned long ulHeight)
{
    HRESULT hr = gs_p_stDevice->lpVtbl->CreateTexture(gs_p_stDevice, ulWidth, ulHeight, 1, D3DUSAGE_RENDERTARGET, (D3DFORMAT)fn_eGetScreenFormat(), D3DPOOL_DEFAULT, &gs_p_stRenderTexture);

    if (SUCCEEDED(hr))
    {
        hr = gs_p_stDevice->lpVtbl->CreateDepthStencilSurface(gs_p_stDevice, ulWidth, ulHeight, D3DFMT_D16, 0, &gs_p_stRenderDepth);
        if (SUCCEEDED(hr))
        {
            gs_p_stRenderTexture->lpVtbl->GetSurfaceLevel(gs_p_stRenderTexture, 0, &gs_p_stRenderSurface);
            return (struct GLI_tdstDriverTexture_ *)gs_p_stRenderTexture;
        }
        fn_vReleaseTexture((struct GLI_tdstDriverTexture_ *)gs_p_stRenderTexture);
    }
    return NULL;
}

static struct GLI_tdstDriverTexture_ *fn_p_stLoadTextureFromFile(const char *p_szFileName, unsigned long *p_ulWidth, unsigned long *p_ulHeight)
{
    IDirect3DTexture8 *p_stTexture = NULL;
    D3DSURFACE_DESC stDesc;

    if (FAILED(D3DXCreateTextureFromFileA(gs_p_stDevice, p_szFileName, &p_stTexture)))
        return NULL;
    p_stTexture->lpVtbl->GetLevelDesc(p_stTexture, 0, &stDesc);
    *p_ulWidth = stDesc.Width;
    *p_ulHeight = stDesc.Height;
    return (struct GLI_tdstDriverTexture_ *)p_stTexture;
}

static void fn_vCopyInTexture(struct GLI_tdstDriverTexture_ *p_stTexture, unsigned long ulLevel, const void *p_vPixels, unsigned long ulPitch, enum GLI_tdeTextureFormat_ eFormat)
{
    IDirect3DSurface8 *p_stSurface;
    D3DSURFACE_DESC stDesc;
    RECT stRect;

    fn_p_stD3D(p_stTexture)->lpVtbl->GetLevelDesc(fn_p_stD3D(p_stTexture), ulLevel, &stDesc);
    stRect.left = 0;
    stRect.top = 0;
    stRect.right = stDesc.Width;
    stRect.bottom = stDesc.Height;
    fn_p_stD3D(p_stTexture)->lpVtbl->GetSurfaceLevel(fn_p_stD3D(p_stTexture), ulLevel, &p_stSurface);
    D3DXLoadSurfaceFromMemory(p_stSurface, NULL, NULL, p_vPixels, (D3DFORMAT)eFormat, ulPitch, NULL, &stRect, D3DX_FILTER_POINT, 0);
    p_stSurface->lpVtbl->Release(p_stSurface);
}

static void *fn_p_vLockTexture(struct GLI_tdstDriverTexture_ *p_stTexture, long *p_lPitch)
{
    D3DLOCKED_RECT stRect;

    if (FAILED(fn_p_stD3D(p_stTexture)->lpVtbl->LockRect(fn_p_stD3D(p_stTexture), 0, &stRect, NULL, 0)))
        return NULL;
    *p_lPitch = stRect.Pitch;
    return stRect.pBits;
}

static void fn_vUnlockTexture(struct GLI_tdstDriverTexture_ *p_stTexture)
{
    fn_p_stD3D(p_stTexture)->lpVtbl->UnlockRect(fn_p_stD3D(p_stTexture), 0);
}

static void fn_vSetTexture(unsigned long ulStage, struct GLI_tdstDriverTexture_ *p_stTexture)
{
    gs_p_stDevice->lpVtbl->SetTexture(gs_p_stDevice, ulStage, fn_p_stD3D(p_stTexture));
}

/* Direct3D has the alpha in peFlags */
static void fn_vSetPalette(unsigned long ulPalette, const struct GLI_tdstPaletteColor_ *a_stColors)
{
    gs_p_stDevice->lpVtbl->SetPaletteEntries(gs_p_stDevice, ulPalette, (const PALETTEENTRY *)a_stColors);
}

static void fn_vSelectPalette(unsigned long ulPalette)
{
    gs_p_stDevice->lpVtbl->SetCurrentTexturePalette(gs_p_stDevice, ulPalette);
}

static ACP_tdxBool fn_bBeginRenderInTexture(struct GLI_tdstDriverTexture_ *p_stTexture)
{
    if (fn_p_stD3D(p_stTexture) != gs_p_stRenderTexture)
        return FALSE;
    gs_p_stDevice->lpVtbl->GetDepthStencilSurface(gs_p_stDevice, &gs_p_stScreenDepth);
    gs_p_stDevice->lpVtbl->EndScene(gs_p_stDevice);
    gs_p_stDevice->lpVtbl->SetRenderTarget(gs_p_stDevice, gs_p_stRenderSurface, gs_p_stRenderDepth);
    gs_p_stDevice->lpVtbl->BeginScene(gs_p_stDevice);
    return TRUE;
}

static void fn_vEndRenderInTexture(void)
{
    gs_p_stDevice->lpVtbl->EndScene(gs_p_stDevice);
    gs_p_stDevice->lpVtbl->SetRenderTarget(gs_p_stDevice, gs_p_stBackBuffer, gs_p_stScreenDepth);
    /* FIX(BUGS.md#68): GetDepthStencilSurface counted one user more */
    if (gs_p_stScreenDepth != NULL)
    {
        gs_p_stScreenDepth->lpVtbl->Release(gs_p_stScreenDepth);
        gs_p_stScreenDepth = NULL;
    }
    gs_p_stDevice->lpVtbl->BeginScene(gs_p_stDevice);
}

static void fn_vDrawPicture(const struct GLI_tdstPicture_ *p_stPicture, long lLeft, long lTop, long lRight, long lBottom)
{
    RECT stSource, stDest;

    SetRect(&stSource, 0, 0, p_stPicture->ulWidth, p_stPicture->ulHeight);
    SetRect(&stDest, lLeft, lTop, lRight, lBottom);
    D3DXLoadSurfaceFromMemory(gs_p_stBackBuffer, NULL, &stDest, p_stPicture->p_ucPixels, (D3DFORMAT)p_stPicture->eFormat,
                              p_stPicture->ulWidth * p_stPicture->ucBitsPerPixel / 8, NULL, &stSource, D3DX_FILTER_LINEAR, 0);
}

/* p_stRect: the part of the surface that is as big as the picture, NULL for all of it */
static ACP_tdxBool fn_bCopySurfaceToPicture(IDirect3DSurface8 *p_stSurface, const RECT *p_stRect, struct GLI_tdstPicture_ *p_stPicture)
{
    D3DLOCKED_RECT stLockedRect;
    unsigned long ulPitch = p_stPicture->ulWidth * p_stPicture->ucBitsPerPixel / 8;
    unsigned long i;

    if (FAILED(p_stSurface->lpVtbl->LockRect(p_stSurface, &stLockedRect, p_stRect, D3DLOCK_READONLY)))
        return FALSE;
    for (i = 0; i < p_stPicture->ulHeight; i++)
        memcpy(p_stPicture->p_ucPixels + i * ulPitch, (unsigned char *)stLockedRect.pBits + i * stLockedRect.Pitch, ulPitch);
    p_stSurface->lpVtbl->UnlockRect(p_stSurface);
    return TRUE;
}

static ACP_tdxBool fn_bReadDrawnPicture(struct GLI_tdstPicture_ *p_stPicture, long lLeft, long lTop, long lRight, long lBottom)
{
    IDirect3DSurface8 *p_stSurface;
    D3DSURFACE_DESC stDesc;
    RECT stDest;
    ACP_tdxBool bSameSize, bDone;

    if (FAILED(gs_p_stDevice->lpVtbl->CreateImageSurface(gs_p_stDevice, p_stPicture->ulWidth, p_stPicture->ulHeight, (D3DFORMAT)p_stPicture->eFormat, &p_stSurface)))
        return FALSE;
    gs_p_stBackBuffer->lpVtbl->GetDesc(gs_p_stBackBuffer, &stDesc);
    SetRect(&stDest, lLeft, lTop, lRight, lBottom);
    bSameSize = lRight - lLeft == (long)stDesc.Width && lBottom - lTop == (long)stDesc.Height;
    D3DXLoadSurfaceFromSurface(p_stSurface, NULL, &stDest, gs_p_stBackBuffer, NULL, NULL, bSameSize ? D3DX_FILTER_LINEAR : D3DX_DEFAULT, 0);
    bDone = fn_bCopySurfaceToPicture(p_stSurface, NULL, p_stPicture);
    p_stSurface->lpVtbl->Release(p_stSurface);
    return bDone;
}

/* in a window Direct3D gives the whole desktop */
static struct GLI_tdstPicture_ *fn_p_stGetShownPicture(void)
{
    IDirect3DSurface8 *p_stSurface;
    struct GLI_tdstPicture_ *p_stPicture = NULL;
    D3DDISPLAYMODE stMode;
    D3DSURFACE_DESC stDesc;
    RECT stRect;

    if (GLI_g_stDisplayMode.bFullScreen)
    {
        gs_p_stBackBuffer->lpVtbl->GetDesc(gs_p_stBackBuffer, &stDesc);
        stMode.Width = stDesc.Width;
        stMode.Height = stDesc.Height;
        SetRect(&stRect, 0, 0, stMode.Width, stMode.Height);
    }
    else
    {
        if (FAILED(gs_p_stD3D->lpVtbl->GetAdapterDisplayMode(gs_p_stD3D, 0, &stMode)))
            return NULL;
        GetWindowRect(gs_hWindow, &stRect);
    }
    if (FAILED(gs_p_stDevice->lpVtbl->CreateImageSurface(gs_p_stDevice, stMode.Width, stMode.Height, D3DFMT_A8R8G8B8, &p_stSurface)))
        return NULL;
    if (SUCCEEDED(gs_p_stDevice->lpVtbl->GetFrontBuffer(gs_p_stDevice, p_stSurface)))
    {
        p_stPicture = GLI_fn_p_stCreatePicture(stRect.right - stRect.left, stRect.bottom - stRect.top, 32);
        if (p_stPicture != NULL && !fn_bCopySurfaceToPicture(p_stSurface, &stRect, p_stPicture))
            GLI_fn_vFreePicture(&p_stPicture);
    }
    p_stSurface->lpVtbl->Release(p_stSurface);
    return p_stPicture;
}

/* the buffer of the table is Direct3D's own. The interfaces of both kinds have the same entries in the same order. */
#define fn_p_stBuffer(p_stBuffer) ((IDirect3DVertexBuffer8 *)(p_stBuffer))

static struct GLI_tdstDriverBuffer_ *fn_p_stCreateVertexBuffer(unsigned long ulSize, unsigned long ulFormat, ACP_tdxBool bCanBeRead)
{
    IDirect3DVertexBuffer8 *p_stBuffer;
    unsigned long ulUsage = D3DUSAGE_DYNAMIC;
    HRESULT hr;

    if (!GLI_bIsTnL())
        ulUsage |= D3DUSAGE_SOFTWAREPROCESSING;
    if (!bCanBeRead)
        ulUsage |= D3DUSAGE_WRITEONLY;
    hr = gs_p_stDevice->lpVtbl->CreateVertexBuffer(gs_p_stDevice, ulSize, ulUsage, ulFormat, D3DPOOL_DEFAULT, &p_stBuffer);
    if (FAILED(hr))
        return NULL;
    return (struct GLI_tdstDriverBuffer_ *)p_stBuffer;
}

static struct GLI_tdstDriverBuffer_ *fn_p_stCreateIndexBuffer(unsigned long ulSize, ACP_tdxBool bCanBeRead)
{
    IDirect3DIndexBuffer8 *p_stBuffer;
    unsigned long ulUsage = D3DUSAGE_WRITEONLY;
    HRESULT hr;

    if (bCanBeRead)
    {
        ulUsage = D3DUSAGE_DYNAMIC;
        if (!GLI_bIsTnL())
            ulUsage |= D3DUSAGE_SOFTWAREPROCESSING;
    }
    hr = gs_p_stDevice->lpVtbl->CreateIndexBuffer(gs_p_stDevice, ulSize, ulUsage, D3DFMT_INDEX16, bCanBeRead ? D3DPOOL_SYSTEMMEM : D3DPOOL_DEFAULT, &p_stBuffer);
    if (FAILED(hr))
        return NULL;
    return (struct GLI_tdstDriverBuffer_ *)p_stBuffer;
}

static void fn_vReleaseBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    fn_p_stBuffer(p_stBuffer)->lpVtbl->Release(fn_p_stBuffer(p_stBuffer));
}

static unsigned long fn_ulGetBufferSize(struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    D3DVERTEXBUFFER_DESC stDesc;        /* that of indices is the same without its end */

    return SUCCEEDED(fn_p_stBuffer(p_stBuffer)->lpVtbl->GetDesc(fn_p_stBuffer(p_stBuffer), &stDesc)) ? stDesc.Size : 0;
}

static void *fn_p_vLockBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned long ulOffset, unsigned long ulSize, enum GLI_tdeLock_ eLock)
{
    BYTE *p_ucData;

    if (FAILED(fn_p_stBuffer(p_stBuffer)->lpVtbl->Lock(fn_p_stBuffer(p_stBuffer), ulOffset, ulSize, &p_ucData, eLock)))
        return NULL;
    return p_ucData;
}

static ACP_tdxBool fn_bUnlockBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    return SUCCEEDED(fn_p_stBuffer(p_stBuffer)->lpVtbl->Unlock(fn_p_stBuffer(p_stBuffer)));
}

/* registers of a vertex and what is in them */
#define C_ulRegisterPosition 0
#define C_ulRegisterNormal 3
#define C_ulRegisterColor 5
#define C_ulRegisterTexCoord0 7
#define C_ulRegisterFloat2 1
#define C_ulRegisterFloat3 2
#define C_ulRegisterColorBytes 4

static unsigned long fn_ulCreateVertexFormat(unsigned long ulFormat)
{
    DWORD a16_ulDeclaration[16], *p_ulNext = a16_ulDeclaration, ulFormatOfDevice;
    unsigned long i, ulNbTexCoords = (ulFormat & GLI_C_ulVertexTexCountMask) >> GLI_C_ulVertexTexCountShift;
    HRESULT hr;

    *p_ulNext++ = D3DVSD_STREAM(0);
    *p_ulNext++ = D3DVSD_REG(C_ulRegisterPosition, C_ulRegisterFloat3);
    if (ulFormat & GLI_E_VertexNormal)
        *p_ulNext++ = D3DVSD_REG(C_ulRegisterNormal, C_ulRegisterFloat3);
    if (ulFormat & GLI_E_VertexColor)
        *p_ulNext++ = D3DVSD_REG(C_ulRegisterColor, C_ulRegisterColorBytes);
    if (ulFormat & GLI_E_VertexTexInStream1)
        *p_ulNext++ = D3DVSD_STREAM(1);
    for (i = 0; i < ulNbTexCoords; i++)
        *p_ulNext++ = D3DVSD_REG(C_ulRegisterTexCoord0 + i, C_ulRegisterFloat2);
    if (ulFormat & GLI_E_VertexColorInStream1)
    {
        *p_ulNext++ = D3DVSD_STREAM(1);
        *p_ulNext++ = D3DVSD_REG(C_ulRegisterColor, C_ulRegisterColorBytes);
    }
    *p_ulNext = D3DVSD_END();
    hr = gs_p_stDevice->lpVtbl->CreateVertexShader(gs_p_stDevice, a16_ulDeclaration, NULL, &ulFormatOfDevice, 0);
    if (FAILED(hr))
    {
            return 0;
    }
    return ulFormatOfDevice;
}

static void fn_vDeleteVertexFormat(unsigned long ulFormat)
{
    gs_p_stDevice->lpVtbl->DeleteVertexShader(gs_p_stDevice, ulFormat);
}

static void fn_vSetVertexFormat(unsigned long ulFormat)
{
    gs_p_stDevice->lpVtbl->SetVertexShader(gs_p_stDevice, ulFormat);
}

static void fn_vSetVertexStream(unsigned long ulStream, struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned long ulVertexSize)
{
    gs_p_stDevice->lpVtbl->SetStreamSource(gs_p_stDevice, ulStream, fn_p_stBuffer(p_stBuffer), ulVertexSize);
}

static void fn_vSetIndices(struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned long ulFirstVertex)
{
    gs_p_stDevice->lpVtbl->SetIndices(gs_p_stDevice, (IDirect3DIndexBuffer8 *)p_stBuffer, ulFirstVertex);
}

static void fn_vDrawPrimitives(enum GLI_tdePrimitive_ ePrimitive, unsigned long ulFirstVertex, unsigned long ulNbPrimitives)
{
    gs_p_stDevice->lpVtbl->DrawPrimitive(gs_p_stDevice, (D3DPRIMITIVETYPE)ePrimitive, ulFirstVertex, ulNbPrimitives);
}

static void fn_vDrawIndexedPrimitives(enum GLI_tdePrimitive_ ePrimitive, unsigned long ulNbVertices, unsigned long ulFirstIndex, unsigned long ulNbPrimitives)
{
    gs_p_stDevice->lpVtbl->DrawIndexedPrimitive(gs_p_stDevice, (D3DPRIMITIVETYPE)ePrimitive, 0, ulNbVertices, ulFirstIndex, ulNbPrimitives);
}

const GLI_tdstDriver GLI_g_stDriverD3D8 =
{
    "Direct3D8",
    GLI_E_WindowAny,
    fn_bCreateDevice,
    fn_vReleaseDevice,
    fn_vGetCaps,
    fn_vClear,
    fn_vShowPicture,
    fn_vSetRenderState,
    fn_vSetStageState,
    fn_vSetTransform,
    fn_vSetMaterial,
    fn_vSetLight,
    fn_vEnableLight,
    fn_vSetViewport,
    fn_eGetScreenFormat,
    fn_bIsTextureFormatSupported,
    fn_p_stCreateTexture,
    fn_p_stCreateRenderTexture,
    fn_p_stLoadTextureFromFile,
    fn_vReleaseTexture,
    fn_vCopyInTexture,
    fn_p_vLockTexture,
    fn_vUnlockTexture,
    fn_vSetTexture,
    fn_vSetPalette,
    fn_vSelectPalette,
    fn_bBeginRenderInTexture,
    fn_vEndRenderInTexture,
    fn_p_stCreateVertexBuffer,
    fn_p_stCreateIndexBuffer,
    fn_vReleaseBuffer,
    fn_ulGetBufferSize,
    fn_p_vLockBuffer,
    fn_bUnlockBuffer,
    fn_ulCreateVertexFormat,
    fn_vDeleteVertexFormat,
    fn_vSetVertexFormat,
    fn_vSetVertexStream,
    fn_vSetIndices,
    fn_vDrawPrimitives,
    fn_vDrawIndexedPrimitives,
    fn_vDrawPicture,
    fn_bReadDrawnPicture,
    fn_p_stGetShownPicture
};
