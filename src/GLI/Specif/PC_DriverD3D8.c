/* PC_DriverD3D8.c : the driver that passes everything on to Direct3D 8, as retail did */
#include <string.h>
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/DispMode.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/Specif/GLI_Drivers.h"

static void fn_vSetRenderState(enum GLI_tdeRenderState_ eState, unsigned long ulValue)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, eState, ulValue);
}

static void fn_vSetStageState(unsigned long ulStage, enum GLI_tdeStageState_ eState, unsigned long ulValue)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, ulStage, eState, ulValue);
}

/* the structures of the table are Direct3D's with other names */
static void fn_vSetTransform(unsigned long eTransform, const struct GLI_tdstMatrix_ *p_stMatrix)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, eTransform, (const D3DMATRIX *)p_stMatrix);
}

static void fn_vSetMaterial(const struct GLI_tdstDriverMaterial_ *p_stMaterial)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetMaterial(GLI_g_p_stD3DDevice, (const D3DMATERIAL8 *)p_stMaterial);
}

static void fn_vSetLight(unsigned long ulLight, const struct GLI_tdstDriverLight_ *p_stLight)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetLight(GLI_g_p_stD3DDevice, ulLight, (const D3DLIGHT8 *)p_stLight);
}

static void fn_vEnableLight(unsigned long ulLight, ACP_tdxBool bOn)
{
    GLI_g_p_stD3DDevice->lpVtbl->LightEnable(GLI_g_p_stD3DDevice, ulLight, bOn);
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
    GLI_g_p_stD3DDevice->lpVtbl->SetViewport(GLI_g_p_stD3DDevice, &stViewport);
}

/* the texture of the table is Direct3D's own */
#define fn_p_stD3D(p_stTexture) ((IDirect3DTexture8 *)(p_stTexture))

static IDirect3DTexture8 *gs_p_stRenderTexture;
static IDirect3DSurface8 *gs_p_stRenderSurface, *gs_p_stRenderDepth;    /* of gs_p_stRenderTexture */
static IDirect3DSurface8 *gs_p_stScreenDepth;                           /* while something is rendered in the texture */

static enum GLI_tdeTextureFormat_ fn_eGetScreenFormat(void)
{
    D3DSURFACE_DESC stDesc;

    GLI_g_p_stBackBuffer->lpVtbl->GetDesc(GLI_g_p_stBackBuffer, &stDesc);
    return (enum GLI_tdeTextureFormat_)stDesc.Format;
}

static ACP_tdxBool fn_bIsTextureFormatSupported(enum GLI_tdeTextureFormat_ eFormat)
{
    return GLI_g_p_stD3D->lpVtbl->CheckDeviceFormat(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, GLI_g_eAdapterFormat, 0, D3DRTYPE_TEXTURE, (D3DFORMAT)eFormat) == 0;
}

static struct GLI_tdstDriverTexture_ *fn_p_stCreateTexture(unsigned long ulWidth, unsigned long ulHeight, unsigned long ulNbLevels, enum GLI_tdeTextureFormat_ eFormat)
{
    IDirect3DTexture8 *p_stTexture = NULL;
    HRESULT hr = GLI_g_p_stD3DDevice->lpVtbl->CreateTexture(GLI_g_p_stD3DDevice, ulWidth, ulHeight, ulNbLevels, 0, (D3DFORMAT)eFormat, D3DPOOL_MANAGED, &p_stTexture);

    if (FAILED(hr))
    {
        GLI_vReportD3DError(hr);
        return NULL;
    }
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
    HRESULT hr = GLI_g_p_stD3DDevice->lpVtbl->CreateTexture(GLI_g_p_stD3DDevice, ulWidth, ulHeight, 1, D3DUSAGE_RENDERTARGET, (D3DFORMAT)fn_eGetScreenFormat(), D3DPOOL_DEFAULT, &gs_p_stRenderTexture);

    if (SUCCEEDED(hr))
    {
        hr = GLI_g_p_stD3DDevice->lpVtbl->CreateDepthStencilSurface(GLI_g_p_stD3DDevice, ulWidth, ulHeight, D3DFMT_D16, 0, &gs_p_stRenderDepth);
        if (SUCCEEDED(hr))
        {
            gs_p_stRenderTexture->lpVtbl->GetSurfaceLevel(gs_p_stRenderTexture, 0, &gs_p_stRenderSurface);
            return (struct GLI_tdstDriverTexture_ *)gs_p_stRenderTexture;
        }
        fn_vReleaseTexture((struct GLI_tdstDriverTexture_ *)gs_p_stRenderTexture);
    }
    GLI_vReportD3DError(hr);
    return NULL;
}

static struct GLI_tdstDriverTexture_ *fn_p_stLoadTextureFromFile(const char *p_szFileName, unsigned long *p_ulWidth, unsigned long *p_ulHeight)
{
    IDirect3DTexture8 *p_stTexture = NULL;
    D3DSURFACE_DESC stDesc;

    if (FAILED(D3DXCreateTextureFromFileA(GLI_g_p_stD3DDevice, p_szFileName, &p_stTexture)))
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
    GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, ulStage, fn_p_stD3D(p_stTexture));
}

/* Direct3D has the alpha in peFlags */
static void fn_vSetPalette(unsigned long ulPalette, const struct GLI_tdstPaletteColor_ *a_stColors)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetPaletteEntries(GLI_g_p_stD3DDevice, ulPalette, (const PALETTEENTRY *)a_stColors);
}

static void fn_vSelectPalette(unsigned long ulPalette)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetCurrentTexturePalette(GLI_g_p_stD3DDevice, ulPalette);
}

static ACP_tdxBool fn_bBeginRenderInTexture(struct GLI_tdstDriverTexture_ *p_stTexture)
{
    if (fn_p_stD3D(p_stTexture) != gs_p_stRenderTexture)
        return FALSE;
    GLI_g_p_stD3DDevice->lpVtbl->GetDepthStencilSurface(GLI_g_p_stD3DDevice, &gs_p_stScreenDepth);
    GLI_g_p_stD3DDevice->lpVtbl->EndScene(GLI_g_p_stD3DDevice);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderTarget(GLI_g_p_stD3DDevice, gs_p_stRenderSurface, gs_p_stRenderDepth);
    GLI_g_p_stD3DDevice->lpVtbl->BeginScene(GLI_g_p_stD3DDevice);
    return TRUE;
}

static void fn_vEndRenderInTexture(void)
{
    GLI_g_p_stD3DDevice->lpVtbl->EndScene(GLI_g_p_stD3DDevice);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderTarget(GLI_g_p_stD3DDevice, GLI_g_p_stBackBuffer, gs_p_stScreenDepth);
    /* FIX(BUGS.md#68): GetDepthStencilSurface counted one user more */
    if (gs_p_stScreenDepth != NULL)
    {
        gs_p_stScreenDepth->lpVtbl->Release(gs_p_stScreenDepth);
        gs_p_stScreenDepth = NULL;
    }
    GLI_g_p_stD3DDevice->lpVtbl->BeginScene(GLI_g_p_stD3DDevice);
}

static void fn_vDrawPicture(const struct GLI_tdstPicture_ *p_stPicture, long lLeft, long lTop, long lRight, long lBottom)
{
    RECT stSource, stDest;

    SetRect(&stSource, 0, 0, p_stPicture->ulWidth, p_stPicture->ulHeight);
    SetRect(&stDest, lLeft, lTop, lRight, lBottom);
    D3DXLoadSurfaceFromMemory(GLI_g_p_stBackBuffer, NULL, &stDest, p_stPicture->p_ucPixels, (D3DFORMAT)p_stPicture->eFormat,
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

    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateImageSurface(GLI_g_p_stD3DDevice, p_stPicture->ulWidth, p_stPicture->ulHeight, (D3DFORMAT)p_stPicture->eFormat, &p_stSurface)))
        return FALSE;
    GLI_g_p_stBackBuffer->lpVtbl->GetDesc(GLI_g_p_stBackBuffer, &stDesc);
    SetRect(&stDest, lLeft, lTop, lRight, lBottom);
    bSameSize = lRight - lLeft == (long)stDesc.Width && lBottom - lTop == (long)stDesc.Height;
    D3DXLoadSurfaceFromSurface(p_stSurface, NULL, &stDest, GLI_g_p_stBackBuffer, NULL, NULL, bSameSize ? D3DX_FILTER_LINEAR : D3DX_DEFAULT, 0);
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
        GLI_g_p_stBackBuffer->lpVtbl->GetDesc(GLI_g_p_stBackBuffer, &stDesc);
        stMode.Width = stDesc.Width;
        stMode.Height = stDesc.Height;
        SetRect(&stRect, 0, 0, stMode.Width, stMode.Height);
    }
    else
    {
        if (FAILED(GLI_g_p_stD3D->lpVtbl->GetAdapterDisplayMode(GLI_g_p_stD3D, 0, &stMode)))
            return NULL;
        GetWindowRect(GLI_g_hWindow, &stRect);
    }
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateImageSurface(GLI_g_p_stD3DDevice, stMode.Width, stMode.Height, D3DFMT_A8R8G8B8, &p_stSurface)))
        return NULL;
    if (SUCCEEDED(GLI_g_p_stD3DDevice->lpVtbl->GetFrontBuffer(GLI_g_p_stD3DDevice, p_stSurface)))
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
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, ulSize, ulUsage, ulFormat, D3DPOOL_DEFAULT, &p_stBuffer);
    if (FAILED(hr))
    {
        GLI_vReportD3DError(hr);
        return NULL;
    }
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
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateIndexBuffer(GLI_g_p_stD3DDevice, ulSize, ulUsage, D3DFMT_INDEX16, bCanBeRead ? D3DPOOL_SYSTEMMEM : D3DPOOL_DEFAULT, &p_stBuffer);
    if (FAILED(hr))
    {
        GLI_vReportD3DError(hr);
        return NULL;
    }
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
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexShader(GLI_g_p_stD3DDevice, a16_ulDeclaration, NULL, &ulFormatOfDevice, 0);
    if (FAILED(hr))
    {
        GLI_vReportD3DError(hr);
        return 0;
    }
    return ulFormatOfDevice;
}

static void fn_vDeleteVertexFormat(unsigned long ulFormat)
{
    GLI_g_p_stD3DDevice->lpVtbl->DeleteVertexShader(GLI_g_p_stD3DDevice, ulFormat);
}

static void fn_vSetVertexFormat(unsigned long ulFormat)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, ulFormat);
}

static void fn_vSetVertexStream(unsigned long ulStream, struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned long ulVertexSize)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, ulStream, fn_p_stBuffer(p_stBuffer), ulVertexSize);
}

static void fn_vSetIndices(struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned long ulFirstVertex)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, (IDirect3DIndexBuffer8 *)p_stBuffer, ulFirstVertex);
}

static void fn_vDrawPrimitives(enum GLI_tdePrimitive_ ePrimitive, unsigned long ulFirstVertex, unsigned long ulNbPrimitives)
{
    GLI_g_p_stD3DDevice->lpVtbl->DrawPrimitive(GLI_g_p_stD3DDevice, (D3DPRIMITIVETYPE)ePrimitive, ulFirstVertex, ulNbPrimitives);
}

static void fn_vDrawIndexedPrimitives(enum GLI_tdePrimitive_ ePrimitive, unsigned long ulNbVertices, unsigned long ulFirstIndex, unsigned long ulNbPrimitives)
{
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, (D3DPRIMITIVETYPE)ePrimitive, 0, ulNbVertices, ulFirstIndex, ulNbPrimitives);
}

const GLI_tdstDriver GLI_g_stDriverD3D8 =
{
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
