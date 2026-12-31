#include "GLI.h"
#include "HMU/Scr/HMU_Mem.h"
#include "TEX.H"
#include "GAM.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/GLI_Drivers.h"
#include "GLI/PixFmt.h"
#include "GLI/Specif/textu_st.h"

#include "ago.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/Specif/PC_TextureFormat.h"
#include "GLI/Specif/PC_DrawObj.h"

struct GLI_tdstTexture_          *GLI_g_p_stRenderTexture;

IDirect3DSurface8        *GLI_g_p_stBackBuffer;
struct GLI_tdstTexture_          *GLI_g_p_stBlitTexture;
static enum GLI_tdeTextureFormat_ GLI_gs_eFormatOfBlitTexture;
static BOOL              GLI_gs_bRendersInTexture;

ACP_tdxHandleOfMaterial   GLI_g_hBlitMaterial;

long __cdecl GLI_lGetBitsPerPixelOfFormat(D3DFORMAT eFormat)
{
    if (eFormat == D3DFMT_X1R5G5B5 || eFormat == D3DFMT_R5G6B5)
        return 16;
    if (eFormat == D3DFMT_X8R8G8B8 || eFormat == D3DFMT_A8R8G8B8)
        return 32;
    return 0;
}

void __cdecl GLI_fn_vCopySurface(IDirect3DSurface8 *p_stDst, RECT *p_stDstRect, IDirect3DSurface8 *p_stSrc, RECT *p_stSrcRect, unsigned long ulFlags, long lParam1, long lParam2)
{
    D3DXLoadSurfaceFromSurface(p_stDst, NULL, p_stDstRect, p_stSrc, NULL, p_stSrcRect, D3DX_FILTER_LINEAR, 0);
}

unsigned char __cdecl GLI_fn_ucCreateSurfaceForBlit(IDirect3DSurface8 **pp_stSurface, long lWidth, long lHeight, unsigned char ucBitsPerPixelWanted)
{
    IDirect3DSurface8 *p_stSurface;
    struct _D3DSURFACE_DESC    stDesc;
    unsigned char      ucBitsPerPixel = 0;
    HRESULT            hr;
    D3DFORMAT          eFormat;

    GLI_g_p_stBackBuffer->lpVtbl->GetDesc(GLI_g_p_stBackBuffer, &stDesc);
    if (ucBitsPerPixelWanted == 16)
        eFormat = D3DFMT_R5G6B5;
    else
        eFormat = D3DFMT_A8R8G8B8;
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateImageSurface(GLI_g_p_stD3DDevice, lWidth, lHeight, eFormat, &p_stSurface);
    if (hr < 0)
        GLI_vReportD3DError(hr);
    hr = p_stSurface->lpVtbl->GetDesc(p_stSurface, &stDesc);
    if (stDesc.Format == D3DFMT_X8R8G8B8 || stDesc.Format == D3DFMT_A8R8G8B8)
        ucBitsPerPixel = 32;
    else if (stDesc.Format == D3DFMT_R5G6B5)
        ucBitsPerPixel = 16;
    if (hr == 0 && p_stSurface != NULL)
        *pp_stSurface = p_stSurface;
    else
        *pp_stSurface = NULL;
    return ucBitsPerPixel;
}

void GLI_fn_vFreeSurfaceForBlit(IDirect3DSurface8 **pp_stSurface)
{
    (*pp_stSurface)->lpVtbl->Release(*pp_stSurface);
    *pp_stSurface = NULL;
}

unsigned char *__cdecl GLI_fn_p_ucLockSurfaceForBlit(IDirect3DSurface8 *p_stSurface)
{
    struct _D3DLOCKED_RECT stLockedRect;

    if (p_stSurface->lpVtbl->LockRect(p_stSurface, &stLockedRect, NULL, D3DLOCK_NOSYSLOCK | D3DLOCK_NO_DIRTY_UPDATE) < 0)
        return NULL;
    return (unsigned char *)stLockedRect.pBits;
}

void __cdecl GLI_fn_vUnlockSurfaceForBlit(IDirect3DSurface8 *p_stSurface, unsigned char **pp_ucBuffer)
{
    p_stSurface->lpVtbl->UnlockRect(p_stSurface);
    *pp_ucBuffer = NULL;
}

void __cdecl GLI_fn_vGetPixelFormatOfSurfaceForBlit(IDirect3DSurface8 *p_stSurface, struct GLD_stPixelFormat *p_stPixelFormat)
{
    struct _D3DSURFACE_DESC stDesc;

    p_stSurface->lpVtbl->GetDesc(p_stSurface, &stDesc);
    if (stDesc.Format == D3DFMT_X8R8G8B8)
    {
        p_stPixelFormat->bAlpha = TRUE;
        p_stPixelFormat->lPixelNbBits = 32;
        p_stPixelFormat->ulPixelMask = 0xFFFFFFFF;
        p_stPixelFormat->lPixelNbBytes = 4;
        p_stPixelFormat->lRedNbBits = 8;
        p_stPixelFormat->lRedShift = 16;
        p_stPixelFormat->ulRedMask = 0x00FF0000;
        p_stPixelFormat->lGreenNbBits = 8;
        p_stPixelFormat->lGreenShift = 8;
        p_stPixelFormat->ulGreenMask = 0x0000FF00;
        p_stPixelFormat->lBlueNbBits = 8;
        p_stPixelFormat->lBlueShift = 0;
        p_stPixelFormat->ulBlueMask = 0x000000FF;
        p_stPixelFormat->lAlphaNbBits = 8;
        p_stPixelFormat->lAlphaShift = 24;
        p_stPixelFormat->ulAlphaMask = 0xFF000000;
    }
    else if (stDesc.Format == D3DFMT_R5G6B5)
    {
        p_stPixelFormat->bAlpha = FALSE;
        p_stPixelFormat->lPixelNbBits = 16;
        p_stPixelFormat->ulPixelMask = 0xFFFF;
        p_stPixelFormat->lPixelNbBytes = 2;
        p_stPixelFormat->lRedNbBits = 5;
        p_stPixelFormat->lRedShift = 11;
        p_stPixelFormat->ulRedMask = 0xF800;
        p_stPixelFormat->lGreenNbBits = 6;
        p_stPixelFormat->lGreenShift = 5;
        p_stPixelFormat->ulGreenMask = 0xF7E0;
        p_stPixelFormat->lBlueNbBits = 5;
        p_stPixelFormat->lBlueShift = 0;
        p_stPixelFormat->ulBlueMask = 0x1F;
        p_stPixelFormat->lAlphaNbBits = 0;
        p_stPixelFormat->lAlphaShift = 0;
        p_stPixelFormat->ulAlphaMask = 0;
    }
}

void __cdecl GLI_fn_vBlitSurfaceForBlitInBackBuffer(IDirect3DSurface8 *p_stSurface, long lWidth, long lHeight, long lLeft, long lTop, long lRight, long lBottom, long lParam)
{
    RECT stSrcRect;
    RECT stDstRect;

    stSrcRect.left = 0;
    stSrcRect.top = 0;
    stSrcRect.right = lWidth;
    stSrcRect.bottom = lHeight;
    stDstRect.left = lLeft;
    stDstRect.top = lTop;
    stDstRect.right = lRight;
    stDstRect.bottom = lBottom;
    GLI_fn_vCopySurface(GLI_g_p_stBackBuffer, &stDstRect, p_stSurface, &stSrcRect, GLI_C_ulBlitDoNotWait, 0, lParam);
}

void __cdecl GLI_vCreateBlitTexture(void)
{
    struct GEO_tdstColor_      stColor = { 1.0f, 1.0f, 1.0f, 1.0f };

    if (GLI_g_p_stBlitTexture == NULL || GLI_g_p_stBlitTexture->p_stSpecParam == NULL)
    {
        if (GLI_g_p_stBlitTexture == NULL)
        {
            GLI_xCreateTexture(&GLI_g_p_stBlitTexture);
            TEX_vSetTextureCyclingMode(GLI_g_p_stBlitTexture, 0);
            TEX_vSetTextureQualityLevel(GLI_g_p_stBlitTexture, TEX_C_QHIGH);
            TEX_vSetTextureTilingMode(GLI_g_p_stBlitTexture, FALSE, FALSE);
            strcpy(GLI_g_p_stBlitTexture->szFileName, "BlitTexture");
            GLI_g_p_stBlitTexture->lNumberOfLod = 1;
            GLI_g_p_stBlitTexture->uwWidth = GLI_C_lSizeOfBlitTexture;
            GLI_g_p_stBlitTexture->uwRealWidth = GLI_C_lSizeOfBlitTexture;
            GLI_g_p_stBlitTexture->uwHeight = GLI_C_lSizeOfBlitTexture;
            GLI_g_p_stBlitTexture->uwRealHeight = GLI_C_lSizeOfBlitTexture;
            GLI_xCreateMaterial(&GLI_g_hBlitMaterial);
            GLI_xSetMaterialType(GLI_g_hBlitMaterial, 0xFFFFFFF7);
            GLI_xSetMaterialTexture(GLI_g_hBlitMaterial, GLI_g_p_stBlitTexture);
            GLI_Material_fn_lSetTextureOp(GLI_g_hBlitMaterial, 0, GLI_C_ucOperatorOpaque);
            GLI_xSetMaterialAmbientCoef(GLI_g_hBlitMaterial, &stColor);
        }
        GLI_gs_eFormatOfBlitTexture = GLI_g_p_stDriver->eGetScreenFormat();
        GLI_g_p_stBlitTexture->p_stSpecParam = GLI_g_p_stDriver->p_stCreateTexture(GLI_C_lSizeOfBlitTexture, GLI_C_lSizeOfBlitTexture, 1, GLI_gs_eFormatOfBlitTexture);
        GLI_g_p_stBlitTexture->ucIsLoaded = 1;
    }
}

void __cdecl GLI_vReleaseBlitTexture(void)
{
    if (GLI_g_p_stBlitTexture->p_stSpecParam != NULL)
        GLI_g_p_stDriver->vReleaseTexture(GLI_g_p_stBlitTexture->p_stSpecParam);
    GLI_g_p_stBlitTexture->p_stSpecParam = NULL;
    GLI_g_p_stBlitTexture->ucIsLoaded = 0;
}

unsigned char __cdecl GLI_ucCreateVideoTexture(struct GLI_tdstDriverTexture_ **pp_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned char ucBPP)
{
    if (ulWidth > GLI_C_lSizeOfBlitTexture || ulHeight > GLI_C_lSizeOfBlitTexture)
        return 0;
    *pp_stTexture = GLI_g_p_stBlitTexture->p_stSpecParam;
    if (GLI_gs_eFormatOfBlitTexture == GLI_E_FormatX888 || GLI_gs_eFormatOfBlitTexture == GLI_E_Format8888)
        return 32;
    return GLI_gs_eFormatOfBlitTexture == GLI_E_Format565 ? 16 : 0;
}

void __cdecl GLI_vReleaseVideoTexture(struct GLI_tdstDriverTexture_ **pp_stTexture)
{
    *pp_stTexture = NULL;
}

void *__cdecl GLI_p_vLockVideoTexture(struct GLI_tdstDriverTexture_ *p_stTexture, long *p_lPitch)
{
    return GLI_g_p_stDriver->p_vLockTexture(p_stTexture, p_lPitch);
}

void __cdecl GLI_vUnlockVideoTexture(struct GLI_tdstDriverTexture_ *p_stTexture, void **pp_vBuffer)
{
    GLI_g_p_stDriver->vUnlockTexture(p_stTexture);
    *pp_vBuffer = NULL;
}

void __cdecl GLI_vDrawVideoTexture(struct GLI_tdstDriverTexture_ *p_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulLeft, unsigned long ulTop, unsigned long ulRight, unsigned long ulBottom, unsigned long ulFlags)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;

    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    GLI_vDraw2DSpriteWithUVWithOptimization(&stViewAttrib, (float)ulLeft, (float)ulRight, (float)ulTop, (float)ulBottom, ulWidth * (1.0f / (float)GLI_C_lSizeOfBlitTexture), 0.0f, ulHeight * (1.0f / (float)GLI_C_lSizeOfBlitTexture), 0.0f, GLI_g_hBlitMaterial);
}

void __cdecl GLI_vBeginRenderInTexture(void)
{
    struct GLI_tdstDriverTexture_ *p_stTexture;

    if (GLI_g_p_stRenderTexture == NULL || GLI_g_p_stRenderTexture->p_stSpecParam == NULL)
    {
        p_stTexture = GLI_g_p_stDriver->p_stCreateRenderTexture(GLI_C_lSizeOfBlitTexture, GLI_C_lSizeOfBlitTexture);
        if (p_stTexture == NULL)
            return;
        if (GLI_g_p_stRenderTexture == NULL)
        {
            GLI_g_p_stRenderTexture = GLI_p_stCreateTextureWithSize(GLI_C_lSizeOfBlitTexture, GLI_C_lSizeOfBlitTexture);
            TEX_vSetTextureCyclingMode(GLI_g_p_stRenderTexture, 0);
            TEX_vSetTextureQualityLevel(GLI_g_p_stRenderTexture, TEX_C_QHIGH);
            TEX_vSetTextureTilingMode(GLI_g_p_stRenderTexture, FALSE, FALSE);
            strcpy(GLI_g_p_stRenderTexture->szFileName, "RenderingTexture");
            GLI_g_p_stRenderTexture->lNumberOfLod = 1;
        }
        GLI_g_p_stRenderTexture->p_stSpecParam = p_stTexture;
        GLI_g_p_stRenderTexture->ucIsLoaded = 1;
    }
    GLI_gs_bRendersInTexture = GLI_g_p_stDriver->bBeginRenderInTexture(GLI_g_p_stRenderTexture->p_stSpecParam);
    if (GLI_gs_bRendersInTexture)
        GLI_vClearZBuffer(0, 0, 0, 0);
}

void __cdecl GLI_vEndRenderInTexture(void)
{
    if (GLI_gs_bRendersInTexture)
        GLI_g_p_stDriver->vEndRenderInTexture();
    GLI_gs_bRendersInTexture = FALSE;
}

struct GLI_tdstTexture_ *__cdecl GLI_p_stGetRenderTexture(void)
{
    return GLI_g_p_stRenderTexture;
}

void __cdecl GLI_vReleaseRenderSurface(void)
{
    if (GLI_g_p_stRenderTexture != NULL)
    {
        if (GLI_g_p_stRenderTexture->p_stSpecParam != NULL)
            GLI_g_p_stDriver->vReleaseTexture(GLI_g_p_stRenderTexture->p_stSpecParam);
        HMU_fn_vFree((void **)&GLI_g_p_stRenderTexture, 1);
        GLI_g_p_stRenderTexture = NULL;
    }
}

void __cdecl GLI_vCopy24To32BitsPerPixel(unsigned char *p_ucDst, unsigned char *p_ucSrc, long lWidth, long lHeight)
{
    long lNbPixels;

    for (lNbPixels = lWidth * lHeight; lNbPixels > 0; lNbPixels--)
    {
        *p_ucDst++ = *p_ucSrc++;
        *p_ucDst++ = *p_ucSrc++;
        *p_ucDst = *p_ucSrc++;
        p_ucDst += 2;
    }
}

BOOL GLD_bGetFrontBuffer(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer)
{
    return GLI_bGetFrontBuffer(ulWidth, ulHeight, p_ucBuffer);
}

BOOL GLD_bGetReducedBackBuffer(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer)
{
    return GLI_bGetReducedBackBuffer(ulWidth, ulHeight, p_ucBuffer);
}

long GLI_lComputeSizeOfTexture(signed char cPixelSize, signed char cNumberOfLod, long lHeight, long lWidth)
{
    long lSize = 0;
    signed char i;

    for (i = 0; i < cNumberOfLod; i++)
    {
        lSize += cPixelSize * lHeight * lWidth;
        if (lHeight > 1)
            lHeight /= 2;
        if (lWidth > 1)   /* FIX(BUGS.md#69) */
            lWidth /= 2;
    }
    return lSize;
}
