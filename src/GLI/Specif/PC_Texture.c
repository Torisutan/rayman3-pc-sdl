/* the textures as the driver knows them */
#include <windows.h>
#include <string.h>
#include "GLI.h"
#include "TMP.h"
#include "MTH.h"
#include "GLI/Specif/GLI_Drivers.h"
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
#include "GAM/Basic.h"

void __cdecl GLI_fn_vOpenBigFileTextures(char *p_szArchivePath)
{
    while ((GLI_g_hConcatTexturesFile = FIL_fn_vOpenConcatFile(p_szArchivePath)) == NULL)
    {
        if (Erm_fn_iMessageBox("Please insert the CD", "Please insert the CD", Erm_C_uiMessageExclamation | Erm_C_uiMessageRetryCancel) == Erm_C_iMessageCancel)
            exit(-1);
    }
}

void GLI_vDeleteMaterialAndTexture(ACP_tdxHandleOfMaterial hMaterial)
{
    struct GLI_tdstTexture_ *p_stTexture;

    p_stTexture = GLI_Material_fn_hGetTexture(hMaterial, 0);
    if (p_stTexture != NULL)
    {
        if (p_stTexture->p_stSpecParam != NULL)
        {
            GLI_g_p_stDriver->vReleaseTexture(p_stTexture->p_stSpecParam);
            p_stTexture->p_stSpecParam = NULL;
        }
        TMP_M_Free(p_stTexture);
    }
    GLI_xDeleteMaterial(hMaterial);
}

BOOL GLI_bLoadSnapShotTexture(char *p_szFileName, ACP_tdxHandleOfMaterial *p_hMaterial)
{
    struct GLI_tdstDriverTexture_ *p_stDriverTexture;
    struct GLI_tdstTexture_ *p_stTexture;
    unsigned long ulWidth, ulHeight;

    p_stDriverTexture = GLI_g_p_stDriver->p_stLoadTextureFromFile(p_szFileName, &ulWidth, &ulHeight);
    if (p_stDriverTexture != NULL)
    {
        if (*p_hMaterial == NULL)
            GLI_xCreateMaterial(p_hMaterial);
        else
        {
            p_stTexture = GLI_Material_fn_hGetTexture(*p_hMaterial, 0);
            if (p_stTexture != NULL)
            {
                GLI_g_p_stDriver->vReleaseTexture(p_stTexture->p_stSpecParam);
                p_stTexture->p_stSpecParam = NULL;
                TMP_M_Free(p_stTexture);
            }
        }
        p_stTexture = GLI_p_stCreateTextureWithSize((unsigned short)ulHeight, (unsigned short)ulWidth);   /* FIX(BUGS.md#76) */
        GLI_Material_fn_lSetTexture(*p_hMaterial, 0, p_stTexture);
        p_stTexture->p_stSpecParam = p_stDriverTexture;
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

static enum GLI_tdeTextureFormat_ GLI_eGetFormatOfBitmap(long lFormat)
{
    switch (lFormat)
    {
    case FIL_C_ulFormat888:
        return GLI_E_Format888;
    case FIL_C_ulFormat8888:
    case FIL_C_ulFormat1888:
        return GLI_E_Format8888;
    case FIL_C_ulFormat565:
        return GLI_E_Format565;
    case FIL_C_ulFormat1555:
        return GLI_E_Format1555;
    case FIL_C_ulFormat4444:
        return GLI_E_Format4444;
    }
    return GLI_E_FormatNone;
}

static __inline void GLI_fn_vGetPixelFormat(long lFormat, enum GLI_tdeTextureFormat_ *p_eFormat)
{
    if (GLI_g_bTexturesCompressed && GLI_g_p_stDriver->bIsTextureFormatSupported(GLI_E_FormatDXT3) && GLI_g_p_stDriver->bIsTextureFormatSupported(GLI_E_FormatDXT1))
    {
        if (lFormat == FIL_C_ulFormat8888 || lFormat == FIL_C_ulFormat1888 || lFormat == FIL_C_ulFormat4444 || lFormat == FIL_C_ulFormat1555)
            *p_eFormat = GLI_E_FormatDXT3;
        else if (lFormat == FIL_C_ulFormat888 || lFormat == FIL_C_ulFormat565)
            *p_eFormat = GLI_E_FormatDXT1;
        else
            GLI_vPrintTextureError(NULL, 0, "GLI_fn_vGetPixelFormat : Invalid format");
    }
    else
    {
        if (lFormat == FIL_C_ulFormat8888 || lFormat == FIL_C_ulFormat1888)
            *p_eFormat = GLI_g_p_stDriver->bIsTextureFormatSupported(GLI_E_Format8888) ? GLI_E_Format8888 : GLI_E_Format4444;
        else if (lFormat == FIL_C_ulFormat4444)
            *p_eFormat = GLI_E_Format4444;
        else if (lFormat == FIL_C_ulFormat1555)
            *p_eFormat = GLI_E_Format1555;
        else if (lFormat == FIL_C_ulFormat888)
        {
            if (GLI_g_p_stDriver->bIsTextureFormatSupported(GLI_E_Format888))
                *p_eFormat = GLI_E_Format888;
            else
                *p_eFormat = GLI_g_p_stDriver->bIsTextureFormatSupported(GLI_E_Format8888) ? GLI_E_Format8888 : GLI_E_Format565;
        }
        else if (lFormat == FIL_C_ulFormat565)
            *p_eFormat = GLI_E_Format565;
        else
            GLI_vPrintTextureError(NULL, 0, "GLI_fn_vGetPixelFormat : Invalid format");
    }
}

/* reads the file of a texture; *p_eFormat stays as it is when the file has no known format */
static void GLI_vReadBitMapOfTexture(struct GLI_tdstTexture_ *p_stTexture, void *p_vBuffer, enum GLI_tdeTextureFormat_ *p_eFormat)
{
    if (!(GLI_g_stCaps.ulTextureCaps & GLI_C_ulCapsMipMapping) || p_stTexture->lNumberOfLod == 0)
        p_stTexture->lNumberOfLod = 1;
    p_stTexture->uwWidth = p_stTexture->uwRealWidth;
    p_stTexture->uwHeight = p_stTexture->uwRealHeight;
    p_stTexture->bIsAvailable = GLI_lReadTexture(p_stTexture, p_vBuffer);
    GLI_fn_vGetPixelFormat(p_stTexture->bIsAvailable, p_eFormat);
}

static void GLI_vCreateDriverTexture(struct GLI_tdstTexture_ *p_stTexture, enum GLI_tdeTextureFormat_ eFormat)
{
    unsigned char *p_ucBitMap = p_stTexture->p_vBitMap;
    unsigned long ulWidth = p_stTexture->uwRealWidth;
    unsigned long ulHeight = p_stTexture->uwRealHeight;
    unsigned long ulPitch;
    enum GLI_tdeTextureFormat_ eFormatOfBitmap = GLI_eGetFormatOfBitmap(p_stTexture->bIsAvailable);
    long lLod;

    p_stTexture->p_stSpecParam = GLI_g_p_stDriver->p_stCreateTexture(p_stTexture->uwWidth, p_stTexture->uwHeight, p_stTexture->lNumberOfLod, eFormat);
    if (p_stTexture->p_stSpecParam == NULL)                             /* FIX(BUGS.md#75) */
    {
        p_stTexture->ucIsLoaded = FALSE;
        return;
    }
    for (lLod = 0; lLod < p_stTexture->lNumberOfLod; lLod++)
    {
        if (p_ucBitMap == NULL || eFormatOfBitmap == GLI_E_FormatNone)
            GLI_vPrintTextureError(p_stTexture, 5, "Copy bitmap failed");
        else
        {
            ulPitch = ulWidth * GLI_lGetPixelSize(p_stTexture->bIsAvailable);
            GLI_g_p_stDriver->vCopyInTexture(p_stTexture->p_stSpecParam, lLod, p_ucBitMap, ulPitch, eFormatOfBitmap);
            p_ucBitMap += ulPitch * ulHeight;
            if (ulWidth != 1)
                ulWidth /= 2;
            if (ulHeight != 1)
                ulHeight /= 2;
        }
    }
    p_stTexture->ucIsLoaded = TRUE;
}

void GLI_DRV_vDownLoadAllTextures(void *p_vBuffer)
{
    long i;
    unsigned long ulMaterial;
    enum GLI_tdeTextureFormat_ eFormat = GLI_E_FormatNone;
    struct GLI_tdstMaterial_ *p_stMaterial;

    for (i = 0; i < GLI_C_lNbMaxTextures; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] != GLI_C_ulNoMemoryChannel && GLI_gs_aDEFTableOfTextureAlreadyRead[i] != NULL)
        {
            GLI_vReadBitMapOfTexture(GLI_gs_aDEFTableOfTextureAlreadyRead[i], p_vBuffer, &eFormat);
            GLI_vCreateDriverTexture(GLI_gs_aDEFTableOfTextureAlreadyRead[i], eFormat);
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
    enum GLI_tdeTextureFormat_ eFormat = GLI_E_FormatNone;

    for (i = 0; i < GLI_C_lNbMaxTextures; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] == ucChannel && GLI_gs_aDEFTableOfTextureAlreadyRead[i] != NULL)
        {
            GLI_vReadBitMapOfTexture(GLI_gs_aDEFTableOfTextureAlreadyRead[i], p_vBuffer, &eFormat);
            GLI_vCreateDriverTexture(GLI_gs_aDEFTableOfTextureAlreadyRead[i], eFormat);
        }
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
    }
}

void GLI_vReleaseAllD3DTextures(void)
{
    struct GLI_tdstTexture_ *p_stTexture;
    long i;

    if (GLI_g_p_stD3DDevice != NULL)
    {
        GLI_g_p_stD3DDevice->lpVtbl->EndScene(GLI_g_p_stD3DDevice);
        GLI_g_p_stDriver->vSetTexture(0, NULL);
        GLI_g_p_stDriver->vSetTexture(1, NULL);
        GLI_g_p_stDriver->vSetTexture(2, NULL);
    }
    for (i = 0; i < GLI_C_lNbMaxTextures; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] == GLI_C_ulNoMemoryChannel)
            continue;
        p_stTexture = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
        if (p_stTexture != NULL && p_stTexture->ucIsLoaded)
        {
            if (p_stTexture->p_stSpecParam != NULL)
            {
                GLI_g_p_stDriver->vReleaseTexture(p_stTexture->p_stSpecParam);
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

    if (GLI_g_p_stD3DDevice != NULL)
        GLI_g_p_stDriver->vSetTexture(0, NULL);

    for (i = 0; i < GLI_C_lNbMaxTextures; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] == ucChannel)
        {
            p_stTexture = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
            if (p_stTexture != NULL && p_stTexture->ucIsLoaded)
            {
                if (p_stTexture->p_stSpecParam != NULL)
                {
                    GLI_g_p_stDriver->vReleaseTexture(p_stTexture->p_stSpecParam);
                    p_stTexture->p_stSpecParam = NULL;
                    p_stTexture->ucIsLoaded = FALSE;
                }
            }
        }
    }
}
