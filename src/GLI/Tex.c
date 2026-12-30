#include <string.h>
#include "GLI.h"
#include "TEX.H"
#include "MTH.h"
#include "GLI/Specif/textu_st.h"
#include "HMU.h"

#include "ERM.h"
#include "FIL/Specif/PC_Pict.h"
#include "FIL/Specif/PC_ConcatFile.h"
#include "FIL/Specif/PC_File.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/Specif/PC_Texture.h"
#include "GLI/Specif/PC_TextureCompression.h"
#include "GLI/Specif/PC_TextureFormat.h"

long GLI_gs_lConvertBufferMipMappingSizeInBytes;
void *GLI_gs_p_ConvertBufferMipMapping;

unsigned long         GLI_gsCurrentMemoryChannel;
struct FIL_tdstConcatFile_ *GLI_g_hConcatTexturesFile = NULL;

/* the key TexturesMem of the ini file; read, but nothing is done with it on the PC */
long g_lTextureMode = GLI_C_lTextureModeAgp;

void GLI_vDownLoadTexturesOfChannel(unsigned char ucChannel);

unsigned long GLI_gs_aDEFTableOfTextureMemoryChannels[GLI_C_lNbMaxTextures];
struct GLI_tdstTexture_ *GLI_gs_aDEFTableOfTextureAlreadyRead[GLI_C_lNbMaxTextures];

void __cdecl GLI_PC_fn_vParseTexturesMemIni(char *szValue)
{
    if (!_stricmp(szValue, "Vram"))
        g_lTextureMode = GLI_C_lTextureModeVram;
    else if (!_stricmp(szValue, "Vram+"))
        g_lTextureMode = GLI_C_lTextureModeVramPlus;
    else if (!_stricmp(szValue, "Vram4"))
        g_lTextureMode = GLI_C_lTextureModeVram4;
    else if (!_stricmp(szValue, "Vram8"))
        g_lTextureMode = GLI_C_lTextureModeVram8;
    else if (!_stricmp(szValue, "Agp"))
        g_lTextureMode = GLI_C_lTextureModeAgp;
    else if (!_stricmp(szValue, "Agp4"))
        g_lTextureMode = GLI_C_lTextureModeAgp4;
    else if (!_stricmp(szValue, "Agp8"))
        g_lTextureMode = GLI_C_lTextureModeAgp8;
    else
        g_lTextureMode = GLI_C_lTextureModeAgp;
}

long __cdecl GLI_lGetTextureMode(void)
{
    return g_lTextureMode;
}

void __cdecl GLI_TEX_vSignalCurrentMemoryChannel(unsigned char ucChannel)
{
    GLI_gsCurrentMemoryChannel = ucChannel;
}

void GLI_TEX_vKillMemoryChannel(unsigned char ucChannel)
{
    GLI_vUnloadTexture(ucChannel);
    GLI_fn_vUnallocTextureInChannel(ucChannel);
}

long __cdecl GLI_lGetLog2n(long lSize)
{
    if (lSize > 0x2000)
        return 13;
    if (lSize > 0x1000)
        return 12;
    if (lSize > 0x800)
        return 11;
    if (lSize > 0x400)
        return 10;
    if (lSize > 0x200)
        return 9;
    if (lSize > 0x100)
        return 8;
    if (lSize > 0x80)
        return 7;
    if (lSize > 0x40)
        return 6;
    if (lSize > 0x20)
        return 5;
    if (lSize > 0x10)
        return 4;
    if (lSize > 0x8)
        return 3;
    if (lSize > 0x4)
        return 2;
    return (lSize > 2);
}

void GLI_vResetTextures(void)
{
    GLI_fn_vUnallocAllTextures();
}

void __cdecl GLI_fn_vCloseBigFileTextures(void)
{
    FIL_fn_vCloseConcatFile(&GLI_g_hConcatTexturesFile);
}

void GLI_xCreateTexture(struct GLI_tdstTexture_ **h_stTexture)
{
    *h_stTexture = (struct GLI_tdstTexture_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstTexture_), 0);
    memset(*h_stTexture, 0, sizeof(struct GLI_tdstTexture_));
    TEX_vSetTextureQualityLevel(*h_stTexture, TEX_C_QNORMAL);
}

struct GLI_tdstTexture_ *__cdecl GLI_p_stCreateTextureWithSize(unsigned short uwHeight, unsigned short uwWidth)
{
    struct GLI_tdstTexture_ *p_stTexture;

    p_stTexture = (struct GLI_tdstTexture_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstTexture_), 1);
    memset(p_stTexture, 0, sizeof(struct GLI_tdstTexture_));
    p_stTexture->uwHeight = p_stTexture->uwRealHeight = uwHeight;
    p_stTexture->uwWidth = p_stTexture->uwRealWidth = uwWidth;
    TEX_vSetTextureQualityLevel(p_stTexture, TEX_C_QNORMAL);
    return p_stTexture;
}

long GLI_lReadTextureFile(struct GLI_tdstTexture_ *p_stTexture, char *szFileName, void *p_vBuffer)
{
    struct FIL_tdstGF_ stGF;
    struct FIL_tdstGF_ stReduced;
    char szName[260];
    long lFormat;
    long lLod;
    unsigned long ulWidth, ulHeight, ulSize, ulNumberOfPixels, x, y, ulValue;
    unsigned char *p_ucBuffer;
    unsigned long *p_ulDest;

    if (p_stTexture->ulTextureCaps & GLI_C_ulTextureIsGradient)
        p_stTexture->uwRealHeight = p_stTexture->uwHeight = 1;

    strcpy(szName, szFileName);
    strcpy(strrchr(szName, '.'), ".gf");
    FIL_fn_vLoadGFFromConcatFile(GLI_g_hConcatTexturesFile, GLI_fn_p_szGetTexturesPath(), szName, &stGF);
    if (stGF.ucBytesPerPixel == 0)
        return 0;

    p_stTexture->uwRealWidth = p_stTexture->uwWidth = (unsigned short)stGF.ulWidth;
    p_stTexture->uwRealHeight = p_stTexture->uwHeight = (unsigned short)stGF.ulHeight;
    ulNumberOfPixels = FIL_fn_ulGetNumberOfPixels(&stGF);
    p_ucBuffer = (unsigned char *)p_vBuffer;
    memcpy(p_ucBuffer, stGF.p_ucBitMap, stGF.ucBytesPerPixel * ulNumberOfPixels);

    if (!(p_stTexture->ulTextureCaps & GLI_C_ulTextureIsGradient))
    {
        if (p_stTexture->lNumberOfLod != 0)
        {
            if (stGF.ucNumberOfLod == 0)
            {
                ulWidth = stGF.ulWidth;
                ulHeight = stGF.ulHeight;
                p_ucBuffer += stGF.ucBytesPerPixel * ulHeight * ulWidth;
                for (lLod = 1; lLod < p_stTexture->lNumberOfLod; lLod++)
                {
                    if (ulWidth != 1)
                        ulWidth /= 2;
                    if (ulHeight != 1)
                        ulHeight /= 2;
                    if (p_stTexture->ulTextureCaps & GLI_C_ulTextureIsChromaKeyed)
                        FIL_fn_vHalvePicture(&stReduced, &stGF, FIL_C_ulFormat1555);
                    else
                        FIL_fn_vHalvePicture(&stReduced, &stGF, 0);
                    memcpy(p_ucBuffer, stReduced.p_ucBitMap, stReduced.ucBytesPerPixel * stReduced.ulHeight * stReduced.ulWidth);
                    p_ucBuffer += stReduced.ucBytesPerPixel * ulHeight * ulWidth;
                    FIL_fn_vFreePicture(&stGF);
                    stGF = stReduced;
                }
            }
            else
                p_stTexture->lNumberOfLod = stGF.ucNumberOfLod;
        }
    }

    if (p_stTexture->ulTextureCaps & GLI_C_ulTextureIsGradient)
    {
        p_stTexture->uwRealHeight = p_stTexture->uwRealWidth;
        p_stTexture->uwHeight = p_stTexture->uwWidth;
        if (stGF.ulFormat == FIL_C_ulFormat888 || stGF.ulFormat == FIL_C_ulFormat8888)
        {
            ulSize = p_stTexture->uwRealWidth;
            p_ulDest = ((unsigned long *)p_vBuffer) + ulSize;
            for (y = 1; y < ulSize; y++)
            {
                for (x = 0; x < ulSize; x++)
                {
                    ulValue = (((unsigned long *)p_vBuffer)[x] & 0xff) - (((unsigned long *)p_vBuffer)[0] & 0xff) + (((unsigned long *)p_vBuffer)[y] & 0xff);
                    if (ulValue > 0xff)
                        ulValue = 0xff;
                    *p_ulDest++ = ((((0xffffff00 | ulValue) << 8) | ulValue) << 8) | ulValue;
                }
            }
        }
    }

    p_stTexture->bIsAvailable = stGF.ulFormat;
    switch (stGF.ulFormat)
    {
    case FIL_C_ulFormat1555:
    case FIL_C_ulFormat1888:
        p_stTexture->ulTextureCaps &= ~GLI_C_ulTextureIsTransparent;
        p_stTexture->ulTextureCaps |= GLI_C_ulTextureIsChromaKeyed;
        break;
    case FIL_C_ulFormat4444:
    case FIL_C_ulFormat8888:
        if (!(p_stTexture->ulTextureCaps & GLI_C_ulTextureIsChromaKeyed))
            p_stTexture->ulTextureCaps |= GLI_C_ulTextureIsTransparent;
        break;
    }
    lFormat = stGF.ulFormat;
    FIL_fn_vFreePicture(&stGF);
    return lFormat;
}

long GLI_lReadTexture(struct GLI_tdstTexture_ *p_stTexture, void *p_vBuffer)
{
    long lFormat;

    if (p_stTexture != NULL && (p_stTexture->ulTextureCaps & GLI_C_ulTextureIsInFile))
    {
        lFormat = GLI_lReadTextureFile(p_stTexture, p_stTexture->szFileName, p_vBuffer);
        p_stTexture->p_vBitMap = p_vBuffer;
        return lFormat;
    }
    return 0;
}

void __cdecl GLI_vRealyComputeLod(struct GLI_tdstTexture_ *p_stTexture)
{
    if ((p_stTexture->uwHeight > 1) && (p_stTexture->uwWidth > 1))
    {
        long lLodH = GLI_lGetLog2n(p_stTexture->uwHeight);
        long lLodW = GLI_lGetLog2n(p_stTexture->uwWidth);

        if (lLodH > lLodW)
            p_stTexture->lNumberOfLod = GLI_lGetLog2n(p_stTexture->uwHeight) + 1;
        else
            p_stTexture->lNumberOfLod = GLI_lGetLog2n(p_stTexture->uwWidth) + 1;
    }
}

void TEX_fn_vComputeLODForAllTextures(unsigned char ucChannel)
{
    long lIdx;

    for (lIdx = 0; lIdx < GLI_C_lNbMaxTextures; lIdx++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[lIdx] == ucChannel &&
            GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->lNumberOfLod != 0)
            GLI_vRealyComputeLod(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]);
    }
}

void GLI_vComputeTextures(unsigned char ucChannel)
{
    GLI_vUnloadTexture(ucChannel);
    TEX_lComputeCompression(ucChannel);
    TEX_fn_vComputeLODForAllTextures(ucChannel);
    GLI_vDownLoadTexturesOfChannel(ucChannel);
}

void GLI_vAllocLoadingBloc(void)
{
    GLI_gs_lConvertBufferMipMappingSizeInBytes = GLI_lGetBigestSizeOfTexture();
    if (GLI_gs_lConvertBufferMipMappingSizeInBytes != 0)
        GLI_gs_p_ConvertBufferMipMapping = HMU_fn_p_vMalloc(GLI_gs_lConvertBufferMipMappingSizeInBytes, 1);
}

void GLI_vAllocLoadingBlocOfChannel(unsigned char ucChannel)
{
    GLI_gs_lConvertBufferMipMappingSizeInBytes = GLI_lGetBigestSizeOfTextureInChannel(ucChannel);
    if (GLI_gs_lConvertBufferMipMappingSizeInBytes != 0)
        GLI_gs_p_ConvertBufferMipMapping = HMU_fn_p_vMalloc(GLI_gs_lConvertBufferMipMappingSizeInBytes, 1);
}

void GLI_vUnAllocLoadingBloc(void)
{
    if (GLI_gs_lConvertBufferMipMappingSizeInBytes != 0)
        HMU_fn_vFree(&GLI_gs_p_ConvertBufferMipMapping, 1);
}

void GLI_vDownLoadTexturesOfChannel(unsigned char ucChannel)
{
    GLI_vAllocLoadingBlocOfChannel(ucChannel);
    GLI_DRV_vDownLoadTexturesOfChannel(ucChannel, GLI_gs_p_ConvertBufferMipMapping);
    GLI_vUnAllocLoadingBloc();
}

void GLI_vDownLoadAllTextures(void)
{
    GLI_vAllocLoadingBloc();
    GLI_DRV_vDownLoadAllTextures(GLI_gs_p_ConvertBufferMipMapping);
    GLI_vUnAllocLoadingBloc();
}

long GLI_DRV_lGetTextureSize(struct GLI_tdstTexture_ *p_stTexture, long lFormat)
{
    signed char cPixelSize = 0;
    signed char cNumberOfLod;

    if (lFormat == 8)
        cPixelSize = 1;
    else if (lFormat == FIL_C_ulFormat1888 || lFormat == FIL_C_ulFormat8888 || lFormat == FIL_C_ulFormat4444 || lFormat == FIL_C_ulFormat1555 || lFormat == FIL_C_ulFormat888 || lFormat == FIL_C_ulFormat565)
        cPixelSize = 2;
    else
        GLI_vPrintTextureError(p_stTexture, 0, "GLI_DRV_lGetTextureSize : Invalid format");
    cNumberOfLod = p_stTexture->lNumberOfLod != 0;
    return GLI_lComputeSizeOfTexture(cPixelSize, cNumberOfLod, p_stTexture->uwWidth, p_stTexture->uwHeight);
}

void GLI_vPrintTextureError(struct GLI_tdstTexture_ *p_stTexture, long lError, char *szText)
{
    char szMessage[128];

    sprintf(szMessage, "texture.c :%s : %X -> ", szText, lError);
    if (p_stTexture)
        Erm_fn_v_PrintErrMsg(szMessage, p_stTexture->szFileName);
    else
        Erm_fn_v_PrintErrMsg(szMessage, "Unknown texture name");
}

