/* the textures as Direct3D knows them */
#include <windows.h>
#include <string.h>
#include "GLI.h"
#include "TMP.h"
#include "MTH.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/mater_st.h"
#include "GEO.h"
#include "HMU.h"
#include "ERM.h"
#include "ENG.h"
#include "FIL/Specif/PC_Pict.h"
#include "FIL/Specif/PC_ConcatFile.h"
#include "FIL/Specif/PC_File.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DeviceCaps.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/Specif/PC_Texture.h"
#include "GLI/Specif/PC_TextureCompression.h"
#include "GLI/Specif/PC_TextureFormat.h"
#include "GLI/Specif/PC_DrawBuf.h"
#include "GAM/transition.h"
#include "GAM/specif/PC/PC_OneTrame.h"
#include "SVG/mc_menu.h"
#include "GAM/Basic.h"

void __cdecl GLI_fn_vOpenBigFileTextures(char *p_szArchivePath)
{
    char szOriginalPath[256];

    fn_vEnterOneTrameCriticalSection();
    GLI_g_hConcatTexturesFile = FIL_fn_vOpenConcatFile(p_szArchivePath);
    if (GLI_g_hConcatTexturesFile == NULL)
    {
        strcpy(szOriginalPath, p_szArchivePath);
        sprintf(p_szArchivePath, "%s\\%s", g_szCDRomPath, szOriginalPath);
        GLI_g_hConcatTexturesFile = FIL_fn_vOpenConcatFile(p_szArchivePath);
        while (GLI_g_hConcatTexturesFile == NULL)
        {
            if (Erm_fn_iMessageBox("Please insert the CD", "Please insert the CD", MB_TOPMOST | MB_ICONEXCLAMATION | MB_RETRYCANCEL) == IDCANCEL)
                exit(-1);
            GLI_g_hConcatTexturesFile = FIL_fn_vOpenConcatFile(p_szArchivePath);
        }
        strcpy(p_szArchivePath, szOriginalPath);
    }
    fn_vLeaveOneTrameCriticalSection();
}

void GLI_vDeleteMaterialAndTexture(ACP_tdxHandleOfMaterial hMaterial)
{
    struct GLI_tdstTexture_ *p_stTexture;

    p_stTexture = GLI_Material_fn_hGetTexture(hMaterial, 0);
    if (p_stTexture != NULL)
    {
        if (p_stTexture->p_stSpecParam != NULL)
        {
            ((IDirect3DTexture8 *)p_stTexture->p_stSpecParam)->lpVtbl->Release((IDirect3DTexture8 *)p_stTexture->p_stSpecParam);
            p_stTexture->p_stSpecParam = NULL;
        }
        TMP_M_Free(p_stTexture);
    }
    GLI_xDeleteMaterial(hMaterial);
}

BOOL GLI_bLoadSnapShotTexture(char *p_szFileName, ACP_tdxHandleOfMaterial *p_hMaterial)
{
    IDirect3DTexture8       *p_stD3DTexture = NULL;
    struct _D3DSURFACE_DESC          stDesc;
    struct GLI_tdstTexture_ *p_stTexture;

    if (SUCCEEDED(D3DXCreateTextureFromFileA(GLI_g_p_stD3DDevice, p_szFileName, &p_stD3DTexture)))
    {
        if (*p_hMaterial == NULL)
            GLI_xCreateMaterial(p_hMaterial);
        else
        {
            p_stTexture = GLI_Material_fn_hGetTexture(*p_hMaterial, 0);
            if (p_stTexture != NULL)
            {
                ((IDirect3DTexture8 *)p_stTexture->p_stSpecParam)->lpVtbl->Release((IDirect3DTexture8 *)p_stTexture->p_stSpecParam);
                p_stTexture->p_stSpecParam = NULL;
                TMP_M_Free(p_stTexture);
            }
        }
        p_stD3DTexture->lpVtbl->GetLevelDesc(p_stD3DTexture, 0, &stDesc);
        p_stTexture = GLI_p_stCreateTextureWithSize((unsigned short)stDesc.Height, (unsigned short)stDesc.Width);   /* FIX(BUGS.md#76) */
        GLI_Material_fn_lSetTexture(*p_hMaterial, 0, p_stTexture);
        p_stTexture->p_stSpecParam = p_stD3DTexture;
        p_stTexture->ucIsLoaded = TRUE;
        return TRUE;
    }
    if (*p_hMaterial != NULL)
    {
        GLI_vDeleteMaterialAndTexture(*p_hMaterial);
        *p_hMaterial = NULL;
    }
    return FALSE;
}

static long GLI_lGetPixelSize(long lFormat)
{
    switch (lFormat)
    {
    case FIL_C_ulFormat565:
    case FIL_C_ulFormat1555:
    case FIL_C_ulFormat4444:
        return 2;
    case FIL_C_ulFormat888:
        return 3;
    case FIL_C_ulFormat8888:
    case FIL_C_ulFormat1888:
        return 4;
    }
    return 0;
}

/* one level of a texture; 0 when there is nothing to copy */
int GLI_lCopyBitmapInTexture(void *p_vBitMap, IDirect3DTexture8 *p_stD3DTexture, long lFormat, long lLod)
{
    IDirect3DSurface8 *p_stSurface;
    RECT stRect;
    struct _D3DSURFACE_DESC stDesc;
    D3DFORMAT eFormat;

    if (p_vBitMap == NULL)
        return 0;

    p_stD3DTexture->lpVtbl->GetLevelDesc(p_stD3DTexture, lLod, &stDesc);
    stRect.left = 0;
    stRect.top = 0;
    stRect.right = stDesc.Width;
    stRect.bottom = stDesc.Height;

    switch (lFormat)
    {
    case FIL_C_ulFormat888:
        eFormat = D3DFMT_R8G8B8;
        break;
    case FIL_C_ulFormat8888:
    case FIL_C_ulFormat1888:
        eFormat = D3DFMT_A8R8G8B8;
        break;
    case FIL_C_ulFormat565:
        eFormat = D3DFMT_R5G6B5;
        break;
    case FIL_C_ulFormat1555:
        eFormat = D3DFMT_A1R5G5B5;
        break;
    case FIL_C_ulFormat4444:
        eFormat = D3DFMT_A4R4G4B4;
        break;
    default:
        return 0;
    }

    p_stD3DTexture->lpVtbl->GetSurfaceLevel(p_stD3DTexture, lLod, &p_stSurface);
    D3DXLoadSurfaceFromMemory(p_stSurface, NULL, NULL, p_vBitMap, eFormat, stDesc.Width * GLI_lGetPixelSize(lFormat), NULL, &stRect, D3DX_FILTER_POINT, 0);
    p_stSurface->lpVtbl->Release(p_stSurface);
    return 1;
}

static __inline void GLI_fn_vGetPixelFormat(long lFormat, D3DFORMAT *p_eFormat)
{
    if (GLI_g_bTexturesCompressed && GLI_ucIsTextureFormatSupported(D3DFMT_DXT3) && GLI_ucIsTextureFormatSupported(D3DFMT_DXT1))
    {
        if (lFormat == FIL_C_ulFormat8888 || lFormat == FIL_C_ulFormat1888 || lFormat == FIL_C_ulFormat4444 || lFormat == FIL_C_ulFormat1555)
            *p_eFormat = D3DFMT_DXT3;
        else if (lFormat == FIL_C_ulFormat888 || lFormat == FIL_C_ulFormat565)
            *p_eFormat = D3DFMT_DXT1;
        else
            GLI_vPrintTextureError(NULL, 0, "GLI_fn_vGetPixelFormat : Invalid format");
    }
    else
    {
        if (lFormat == FIL_C_ulFormat8888 || lFormat == FIL_C_ulFormat1888)
            *p_eFormat = GLI_ucIsTextureFormatSupported(D3DFMT_A8R8G8B8) ? D3DFMT_A8R8G8B8 : D3DFMT_A4R4G4B4;
        else if (lFormat == FIL_C_ulFormat4444)
            *p_eFormat = D3DFMT_A4R4G4B4;
        else if (lFormat == FIL_C_ulFormat1555)
            *p_eFormat = D3DFMT_A1R5G5B5;
        else if (lFormat == FIL_C_ulFormat888)
        {
            if (GLI_ucIsTextureFormatSupported(D3DFMT_R8G8B8))
                *p_eFormat = D3DFMT_R8G8B8;
            else
                *p_eFormat = GLI_ucIsTextureFormatSupported(D3DFMT_A8R8G8B8) ? D3DFMT_A8R8G8B8 : D3DFMT_R5G6B5;
        }
        else if (lFormat == FIL_C_ulFormat565)
            *p_eFormat = D3DFMT_R5G6B5;
        else
            GLI_vPrintTextureError(NULL, 0, "GLI_fn_vGetPixelFormat : Invalid format");
    }
}

/* reads the file of a texture; *p_eFormat stays as it is when the file has no known format */
static void GLI_vReadBitMapOfTexture(struct GLI_tdstTexture_ *p_stTexture, void *p_vBuffer, D3DFORMAT *p_eFormat)
{
    if (!(GLI_g_stCaps.ulTextureCaps & GLI_C_ulCapsMipMapping) || p_stTexture->lNumberOfLod == 0)
        p_stTexture->lNumberOfLod = 1;
    p_stTexture->uwWidth = p_stTexture->uwRealWidth;
    p_stTexture->uwHeight = p_stTexture->uwRealHeight;
    p_stTexture->bIsAvailable = GLI_lReadTexture(p_stTexture, p_vBuffer);
    GLI_fn_vGetPixelFormat(p_stTexture->bIsAvailable, p_eFormat);
}

static void GLI_vCreateD3DTexture(struct GLI_tdstTexture_ *p_stTexture, D3DFORMAT eFormat)
{
    IDirect3DTexture8 *p_stD3DTexture;
    unsigned char *p_ucBitMap = p_stTexture->p_vBitMap;
    unsigned long ulWidth = p_stTexture->uwRealWidth;
    unsigned long ulHeight = p_stTexture->uwRealHeight;
    long lLod;
    HRESULT hr;

    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateTexture(GLI_g_p_stD3DDevice, p_stTexture->uwWidth, p_stTexture->uwHeight, p_stTexture->lNumberOfLod, 0, eFormat, D3DPOOL_MANAGED, &p_stD3DTexture);
    if (FAILED(hr))
    {
        GLI_vReportD3DError(hr);
        p_stTexture->p_stSpecParam = NULL;                              /* FIX(BUGS.md#75) */
        p_stTexture->ucIsLoaded = FALSE;
        return;
    }
    for (lLod = 0; lLod < p_stTexture->lNumberOfLod; lLod++)
    {
        if (!GLI_lCopyBitmapInTexture(p_ucBitMap, p_stD3DTexture, p_stTexture->bIsAvailable, lLod))
            GLI_vPrintTextureError(p_stTexture, 5, "Copy bitmap failed");
        else
        {
            p_ucBitMap += ulWidth * ulHeight * GLI_lGetPixelSize(p_stTexture->bIsAvailable);
            if (ulWidth != 1)
                ulWidth /= 2;
            if (ulHeight != 1)
                ulHeight /= 2;
        }
    }
    p_stTexture->p_stSpecParam = p_stD3DTexture;
    p_stTexture->ucIsLoaded = TRUE;
}

void GLI_DRV_vDownLoadAllTextures(void *p_vBuffer)
{
    long i;
    unsigned long ulMaterial;
    D3DFORMAT eFormat = D3DFMT_UNKNOWN;
    struct GLI_tdstMaterial_ *p_stMaterial;

    for (i = 0; i < GLI_C_lNbMaxTextures; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] != GLI_C_ulNoMemoryChannel && GLI_gs_aDEFTableOfTextureAlreadyRead[i] != NULL)
        {
            GLI_vReadBitMapOfTexture(GLI_gs_aDEFTableOfTextureAlreadyRead[i], p_vBuffer, &eFormat);
            GLI_vCreateD3DTexture(GLI_gs_aDEFTableOfTextureAlreadyRead[i], eFormat);
        }
    }

    for (ulMaterial = 0; ulMaterial < GLI_g_ulNumberOfVisualMaterials; ulMaterial++)
    {
        p_stMaterial = GLI_g_pArrayOfVisualMaterial[ulMaterial];
        if ((p_stMaterial->ulNbTextureStages == 0 || p_stMaterial->ulNbTextureStages == 1) && p_stMaterial->a_stMultiMaterial[0].pst_Texture != NULL
            && (p_stMaterial->a_stMultiMaterial[0].pst_Texture->bIsAvailable == FIL_C_ulFormat1555 || p_stMaterial->a_stMultiMaterial[0].pst_Texture->bIsAvailable == FIL_C_ulFormat1888)
            && p_stMaterial->a_stMultiMaterial[0].c_Operator == GLI_C_ucOperatorTransparent)
            p_stMaterial->a_stMultiMaterial[0].c_Operator = GLI_C_ucOperatorChromaKey;
    }
}

void GLI_DRV_vDownLoadTexturesOfChannel(unsigned char ucChannel, void *p_vBuffer)
{
    long i;
    D3DFORMAT eFormat = D3DFMT_UNKNOWN;

    for (i = 0; i < GLI_C_lNbMaxTextures; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] == ucChannel && GLI_gs_aDEFTableOfTextureAlreadyRead[i] != NULL)
        {
            GLI_vReadBitMapOfTexture(GLI_gs_aDEFTableOfTextureAlreadyRead[i], p_vBuffer, &eFormat);
            fn_vEnterOneTrameCriticalSection();
            GLI_vCreateD3DTexture(GLI_gs_aDEFTableOfTextureAlreadyRead[i], eFormat);
            fn_vLeaveOneTrameCriticalSection();
        }
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
    }
}

void GLI_vReleaseAllD3DTextures(void)
{
    struct GLI_tdstTexture_ *p_stTexture;
    IDirect3DTexture8 *p_stD3DTexture;
    long i;

    if (GLI_g_p_stD3DDevice != NULL)
    {
        GLI_g_p_stD3DDevice->lpVtbl->EndScene(GLI_g_p_stD3DDevice);
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 1, NULL);
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 2, NULL);
    }
    for (i = 0; i < GLI_C_lNbMaxTextures; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] == GLI_C_ulNoMemoryChannel)
            continue;
        p_stTexture = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
        if (p_stTexture != NULL && p_stTexture->ucIsLoaded)
        {
            p_stD3DTexture = (IDirect3DTexture8 *)p_stTexture->p_stSpecParam;
            if (p_stD3DTexture != NULL)
            {
                while (p_stD3DTexture->lpVtbl->Release(p_stD3DTexture) != 0)
                    ;
                p_stTexture->p_stSpecParam = NULL;
                p_stTexture->ucIsLoaded = FALSE;
            }
        }
    }
    GLI_g_p_stD3DDevice->lpVtbl->GetBackBuffer(GLI_g_p_stD3DDevice, 0, D3DBACKBUFFER_TYPE_MONO, &GLI_g_p_stBackBuffer);
    GLI_g_p_stD3DDevice->lpVtbl->BeginScene(GLI_g_p_stD3DDevice);
}

void GLI_vUnloadTexture(unsigned char ucChannel)
{
    int i;
    struct GLI_tdstTexture_ *p_stTexture;
    IDirect3DTexture8 *p_stD3DTexture;
    ULONG ulCount;

    fn_vEnterOneTrameCriticalSection();
    if (GLI_g_p_stD3DDevice != NULL)
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
    fn_vLeaveOneTrameCriticalSection();

    for (i = 0; i < GLI_C_lNbMaxTextures; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] == ucChannel)
        {
            p_stTexture = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
            if (p_stTexture != NULL && p_stTexture->ucIsLoaded)
            {
                p_stD3DTexture = (IDirect3DTexture8 *)p_stTexture->p_stSpecParam;
                if (p_stD3DTexture != NULL)
                {
                    do
                    {
                        fn_vEnterOneTrameCriticalSection();
                        ulCount = p_stD3DTexture->lpVtbl->Release(p_stD3DTexture);
                        fn_vLeaveOneTrameCriticalSection();
                    } while (ulCount != 0);
                    p_stTexture->p_stSpecParam = NULL;
                    p_stTexture->ucIsLoaded = 0;
                }
            }
        }
    }
}
