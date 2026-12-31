/* PC_DriverD3D8.c : the driver that passes everything on to Direct3D 8, as retail did */
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_Device.h"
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
    fn_vEndRenderInTexture
};
