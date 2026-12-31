#include <string.h>
#include <stdio.h>
#include "FIL.h"

#include "ERM.h"
#include "FMN.h"
#include "HMU.h"
#include "FIL/Specif/PC_Pict.h"
#include "FIL/Specif/PC_PictLib.h"
#include "FIL/Specif/PC_ConcatFile.h"
#include "FIL/Specif/PC_Directory.h"
#include "FIL/Specif/PC_File.h"
#include "GAM/specif/PC/LoadGame.h"
#include "GLI/texture.h"
#include "FIL/Specif/path.h"

struct FIL_tdstRiffChunk_ FIL_g_stRiffChunk;
struct FIL_tdstRiffHeader_ FIL_g_stRiffHeader;

ACP_tdxBool FIL_g_bBigFileIsReopened;

void FIL_fn_vLoadGF(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vLoadTGA(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vLoadBMP(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
FIL_tdxHandleToFileInConcatFile __cdecl FIL_fn_hOpenFileInConcatFile( FIL_tdxHandleToConcatFile hConcatFile, char *p_szPath, char *p_szFilename);
void __cdecl FIL_fn_vCloseFileInConcatFile(FIL_tdxHandleToFileInConcatFile *hHandleToFile);
long __cdecl FIL_fn_lReadFileInConcatFile(void *p_vBuffer, long lSize, long lNumber, FIL_tdxHandleToFileInConcatFile hHandleToFile);

unsigned char g_ucFILModuleId = C_ucModuleNotInitialized;

void FIL_fn_vSaveGF(char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    FILE *pFile;
    struct FIL_tdstGFHeader_ stHeader;
    unsigned char *p_ucOldBitMap;
    unsigned long a256_ulNumber[256];
    unsigned long ulSize, ulPaletteSize, i, j;
    long lComponent;
    unsigned char ucCount;

    stHeader.ucRepeatByte = 0;
    stHeader.ulWidth = p_stGF->ulWidth;
    stHeader.ulHeight = p_stGF->ulHeight;
    stHeader.ucBytesPerPixel = p_stGF->ucBytesPerPixel;
    stHeader.ulFormat = p_stGF->ulFormat;
    stHeader.ucNumberOfLod = p_stGF->ucNumberOfLod;

    ulSize = FIL_fn_ulGetNumberOfPixels(p_stGF);
    ulPaletteSize = (p_stGF->ucBytesPerPixel == 1) ? FIL_C_ulPaletteSize : 0;
    p_ucOldBitMap = p_stGF->p_ucBitMap;
    stHeader.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(ulSize * p_stGF->ucBytesPerPixel + ulPaletteSize, 1);
    memcpy(stHeader.p_ucBitMap, p_stGF->p_ucBitMap, ulSize * p_stGF->ucBytesPerPixel + ulPaletteSize);
    p_stGF->p_ucBitMap = stHeader.p_ucBitMap;
    FIL_fn_vInvertPicture(p_stGF);

    memset(a256_ulNumber, 0, sizeof(a256_ulNumber));
    for (i = ulPaletteSize; i < ulSize * p_stGF->ucBytesPerPixel + ulPaletteSize; i++)
        a256_ulNumber[stHeader.p_ucBitMap[i]]++;
    for (i = 0; i < 256; i++)
        if (a256_ulNumber[i] < a256_ulNumber[stHeader.ucRepeatByte])
            stHeader.ucRepeatByte = (unsigned char)i;

    FIL_fn_bValidatePath("", p_szFileName);
    pFile = FIL_fn_p_stOpen(p_szFileName, "wb");
    if (pFile != NULL)
    {
        fwrite(&stHeader, FIL_C_ulGFHeaderSize, 1, pFile);
        if (p_stGF->ucBytesPerPixel == 1)
        {
            fwrite(stHeader.p_ucBitMap, 1, ulPaletteSize, pFile);
            stHeader.p_ucBitMap += ulPaletteSize;
        }

        for (lComponent = 0; lComponent < p_stGF->ucBytesPerPixel; lComponent++)
        {
            i = 0;
            while (i < ulSize)
            {
                if (stHeader.p_ucBitMap[i * p_stGF->ucBytesPerPixel + lComponent] == stHeader.ucRepeatByte)
                {
                    if (i < ulSize - 1)
                    {
                        for (j = 1; j < 256 && i + j < ulSize && stHeader.p_ucBitMap[(i + j) * p_stGF->ucBytesPerPixel + lComponent] == stHeader.p_ucBitMap[(i + j - 1) * p_stGF->ucBytesPerPixel + lComponent]; j++)
                            ;
                        if (j == 256 || i + j == ulSize)
                            j--;
                        ucCount = (unsigned char)j;
                        fwrite(&stHeader.ucRepeatByte, 1, 1, pFile);
                        fwrite(&stHeader.p_ucBitMap[i * p_stGF->ucBytesPerPixel + lComponent], 1, 1, pFile);
                        fwrite(&ucCount, 1, 1, pFile);
                        i += ucCount;
                    }
                    else
                    {
                        ucCount = 1;
                        fwrite(&stHeader.ucRepeatByte, 1, 1, pFile);
                        fwrite(&stHeader.p_ucBitMap[i * p_stGF->ucBytesPerPixel + lComponent], 1, 1, pFile);
                        fwrite(&ucCount, 1, 1, pFile);
                        i += ucCount;
                    }
                }
                else if (i < ulSize - 4)
                {
                    if (stHeader.p_ucBitMap[i * p_stGF->ucBytesPerPixel + lComponent] == stHeader.p_ucBitMap[(i + 1) * p_stGF->ucBytesPerPixel + lComponent]
                        && stHeader.p_ucBitMap[i * p_stGF->ucBytesPerPixel + lComponent] == stHeader.p_ucBitMap[(i + 2) * p_stGF->ucBytesPerPixel + lComponent]
                        && stHeader.p_ucBitMap[i * p_stGF->ucBytesPerPixel + lComponent] == stHeader.p_ucBitMap[(i + 3) * p_stGF->ucBytesPerPixel + lComponent])
                    {
                        j = 1;
                        while (stHeader.p_ucBitMap[(i + j) * p_stGF->ucBytesPerPixel + lComponent] == stHeader.p_ucBitMap[(i + j - 1) * p_stGF->ucBytesPerPixel + lComponent] && j < 256 && i + j < ulSize)
                            j++;
                        if (j == 256)
                            j = 255;
                        if (i + j == ulSize)
                            j--;
                        ucCount = (unsigned char)j;
                        fwrite(&stHeader.ucRepeatByte, 1, 1, pFile);
                        fwrite(&stHeader.p_ucBitMap[i * p_stGF->ucBytesPerPixel + lComponent], 1, 1, pFile);
                        fwrite(&ucCount, 1, 1, pFile);
                        i += ucCount;
                    }
                    else
                    {
                        fwrite(&stHeader.p_ucBitMap[i * p_stGF->ucBytesPerPixel + lComponent], 1, 1, pFile);
                        i++;
                    }
                }
                else
                {
                    fwrite(&stHeader.p_ucBitMap[i * p_stGF->ucBytesPerPixel + lComponent], 1, 1, pFile);
                    i++;
                }
            }
        }
        fclose(pFile);
        if (p_stGF->ucBytesPerPixel == 1)
            stHeader.p_ucBitMap -= ulPaletteSize;
    }
    HMU_fn_vFree((void **)&stHeader.p_ucBitMap, 1);
    p_stGF->p_ucBitMap = p_ucOldBitMap;
}

void FIL_fn_vLoadGFWithoutInvertPicture(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    FIL_fn_vLoadGF(p_szPath, p_szFileName, p_stGF);
    if (p_stGF->p_ucBitMap)
        FIL_fn_vInvertPicture(p_stGF);
}

void FIL_fn_vLoadGF(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    struct FIL_tdstPictureFile_ stFile;
    struct FIL_tdstGFHeader_ stHeader;
    unsigned long ulSize, ulPaletteSize, ulComponent, i, j;
    unsigned char ucByte, ucValue, ucCount;
    char szPath[260];

    if (p_szFileName != NULL)
    {
        if (p_szPath != NULL && *p_szPath != 0)
            sprintf(szPath, "%s\\%s", p_szPath, p_szFileName);
        else
            sprintf(szPath, "%s", p_szFileName);
        FIL_fn_vOpenPictureFile(&stFile, szPath, "rb", 0);
    }
    else
        FIL_fn_vOpenPictureFile(&stFile, p_szPath, "", 1);

    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucNumberOfLod = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->ulWidth = 0;
    p_stGF->ulHeight = 0;
    p_stGF->ulFormat = 0;

    if (stFile.p_cData != NULL)
    {
        FIL_fn_ulReadPictureFile(&stHeader, FIL_C_ulGFHeaderSize, 1, &stFile);
        if (stHeader.ulFormat != FIL_C_ulFormat1555 && stHeader.ulFormat != FIL_C_ulFormat565 && stHeader.ulFormat != FIL_C_ulFormat4444 && stHeader.ulFormat != FIL_C_ulFormat88
            && stHeader.ulFormat != FIL_C_ulFormat888 && stHeader.ulFormat != FIL_C_ulFormat8888 && stHeader.ulFormat != FIL_C_ulFormat1888)
        {
            FIL_fn_vClosePictureFile(&stFile);
            return;
        }
        p_stGF->ucNumberOfLod = stHeader.ucNumberOfLod;
        p_stGF->ucBytesPerPixel = stHeader.ucBytesPerPixel;
        p_stGF->ulWidth = stHeader.ulWidth;
        p_stGF->ulHeight = stHeader.ulHeight;
        p_stGF->ulFormat = stHeader.ulFormat;

        ulSize = FIL_fn_ulGetNumberOfPixels(p_stGF);
        ulPaletteSize = (p_stGF->ucBytesPerPixel == 1) ? FIL_C_ulPaletteSize : 0;
        stHeader.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(ulSize * p_stGF->ucBytesPerPixel + ulPaletteSize, 1);
        p_stGF->p_ucBitMap = stHeader.p_ucBitMap;
        if (p_stGF->ucBytesPerPixel == 1)
        {
            FIL_fn_ulReadPictureFile(stHeader.p_ucBitMap, 1, ulPaletteSize, &stFile);
            stHeader.p_ucBitMap += ulPaletteSize;
        }

        for (ulComponent = 0; ulComponent < stHeader.ucBytesPerPixel; ulComponent++)
        {
            i = 0;
            while (i < ulSize)
            {
                FIL_fn_ulReadPictureFile(&ucByte, 1, 1, &stFile);
                if (ucByte == stHeader.ucRepeatByte)
                {
                    FIL_fn_ulReadPictureFile(&ucValue, 1, 1, &stFile);
                    FIL_fn_ulReadPictureFile(&ucCount, 1, 1, &stFile);
                    for (j = 0; j < ucCount; j++)
                        stHeader.p_ucBitMap[(i + j) * p_stGF->ucBytesPerPixel + ulComponent] = ucValue;
                    i += ucCount;
                }
                else
                {
                    stHeader.p_ucBitMap[i * p_stGF->ucBytesPerPixel + ulComponent] = ucByte;
                    i++;
                }
            }
        }
        if (p_stGF->ucBytesPerPixel == 1)
            stHeader.p_ucBitMap -= ulPaletteSize;
        FIL_fn_vClosePictureFile(&stFile);
    }
}

void FIL_fn_vReopenBigFileTextures(void)
{
    GLI_fn_vCloseBigFileTextures();
    GLI_fn_vOpenBigFileTextures(GAM_fn_szGetTexturesPath());
}

void FIL_fn_vLoadGFFromConcatFileWithoutInvertPicture(FIL_tdxHandleToConcatFile hConcatFile, char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    FIL_fn_vLoadGFFromConcatFile(hConcatFile, p_szPath, p_szFileName, p_stGF);
    if (p_stGF->p_ucBitMap)
        FIL_fn_vInvertPicture(p_stGF);
}

void FIL_fn_vLoadGFFromConcatFile(FIL_tdxHandleToConcatFile hConcatFile, char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    FIL_tdxHandleToFileInConcatFile hFile;
    struct FIL_tdstGFHeader_ stHeader;
    unsigned long ulSize, ulPaletteSize, ulComponent, i, j;
    unsigned char ucByte, ucValue, ucCount;

    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucNumberOfLod = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->ulWidth = 0;
    p_stGF->ulHeight = 0;
    p_stGF->ulFormat = 0;

    hFile = FIL_fn_hOpenFileInConcatFile(hConcatFile, p_szPath, p_szFileName);
    if (hFile != NULL)
    {
        FIL_fn_lReadFileInConcatFile(&stHeader, FIL_C_ulGFHeaderSize, 1, hFile);
        p_stGF->ucNumberOfLod = stHeader.ucNumberOfLod;
        p_stGF->ucBytesPerPixel = stHeader.ucBytesPerPixel;
        p_stGF->ulWidth = stHeader.ulWidth;
        p_stGF->ulHeight = stHeader.ulHeight;
        p_stGF->ulFormat = stHeader.ulFormat;

        ulSize = FIL_fn_ulGetNumberOfPixels(p_stGF);
        ulPaletteSize = (p_stGF->ucBytesPerPixel == 1) ? FIL_C_ulPaletteSize : 0;
        stHeader.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(ulSize * p_stGF->ucBytesPerPixel + ulPaletteSize, 1);
        p_stGF->p_ucBitMap = stHeader.p_ucBitMap;
        if (p_stGF->ucBytesPerPixel == 1)
        {
            FIL_fn_lReadFileInConcatFile(stHeader.p_ucBitMap, 1, ulPaletteSize, hFile);
            stHeader.p_ucBitMap += ulPaletteSize;
        }

        for (ulComponent = 0; ulComponent < stHeader.ucBytesPerPixel; ulComponent++)
        {
            i = 0;
            while (i < ulSize)
            {
                FIL_fn_lReadFileInConcatFile(&ucByte, 1, 1, hFile);
                if (ucByte == stHeader.ucRepeatByte)
                {
                    FIL_fn_lReadFileInConcatFile(&ucValue, 1, 1, hFile);
                    FIL_fn_lReadFileInConcatFile(&ucCount, 1, 1, hFile);
                    for (j = 0; j < ucCount; j++)
                        stHeader.p_ucBitMap[(i + j) * p_stGF->ucBytesPerPixel + ulComponent] = ucValue;
                    i += ucCount;
                }
                else
                {
                    stHeader.p_ucBitMap[i * p_stGF->ucBytesPerPixel + ulComponent] = ucByte;
                    i++;
                }
            }
        }
        if (p_stGF->ucBytesPerPixel == 1)
            stHeader.p_ucBitMap -= ulPaletteSize;
        FIL_fn_vCloseFileInConcatFile(&hFile);
    }
    else if (!FIL_g_bBigFileIsReopened)
    {
        FIL_g_bBigFileIsReopened = 1;
        FIL_fn_vReopenBigFileTextures();
        FIL_fn_vLoadGFFromConcatFile(GLI_g_hConcatTexturesFile, p_szPath, p_szFileName, p_stGF);
    }
    FIL_g_bBigFileIsReopened = 0;
}

void FIL_fn_vLoadTGAWithoutInvertPicture(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    FIL_fn_vLoadTGA(p_szPath, p_szFileName, p_stGF);
    if (p_stGF->p_ucBitMap)
        FIL_fn_vInvertPicture(p_stGF);
}

void FIL_fn_vLoadTGA(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    struct FIL_tdstPictureFile_ stFile;
    struct FIL_tdstTGA_ stTGA;
    char szPath[260];
    unsigned char a4_ucPixel[4];
    unsigned char ucByte;
    unsigned long i, j;

    if (p_szFileName != NULL)
    {
        if (p_szPath != NULL && *p_szPath != 0)
            sprintf(szPath, "%s\\%s", p_szPath, p_szFileName);
        else
            sprintf(szPath, "%s", p_szFileName);
        FIL_fn_vOpenPictureFile(&stFile, szPath, "rb", 0);
    }
    else
        FIL_fn_vOpenPictureFile(&stFile, p_szPath, "", 1);

    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucNumberOfLod = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->ulWidth = 0;
    p_stGF->ulHeight = 0;
    p_stGF->ulFormat = 0;

    stTGA.p_ucBitMap = NULL;
    if (stFile.p_cData != NULL)
    {
        FIL_fn_ulReadPictureFile(&stTGA.stHeader, sizeof(struct FIL_tdstTGAHeader_), 1, &stFile);
        if (((stTGA.stHeader.ucBitsPerPixel == 24 && stTGA.stHeader.ucDescriptor == 0) || (stTGA.stHeader.ucBitsPerPixel == 32 && (stTGA.stHeader.ucDescriptor == 0 || stTGA.stHeader.ucDescriptor == FIL_C_ucTGAAlpha8)) || (stTGA.stHeader.ucBitsPerPixel == 8 && (stTGA.stHeader.ucDescriptor == 0 || stTGA.stHeader.ucDescriptor == FIL_C_ucTGAAlpha8)))
            && (stTGA.stHeader.ucImageType == FIL_C_ucTGAPalette || stTGA.stHeader.ucImageType == FIL_C_ucTGATrueColor || stTGA.stHeader.ucImageType == FIL_C_ucTGAGrey || stTGA.stHeader.ucImageType == FIL_C_ucTGATrueColorRLE))
        {
            p_stGF->ucBytesPerPixel = stTGA.stHeader.ucBitsPerPixel / 8;
            p_stGF->ulWidth = stTGA.stHeader.uwWidth;
            p_stGF->ulHeight = stTGA.stHeader.uwHeight;
            if (stTGA.stHeader.ucBitsPerPixel == 8)
                p_stGF->ulFormat = FIL_C_ulFormat8;
            else if (stTGA.stHeader.ucBitsPerPixel == 24)
                p_stGF->ulFormat = FIL_C_ulFormat888;
            else if (stTGA.stHeader.ucBitsPerPixel == 32)
                p_stGF->ulFormat = FIL_C_ulFormat8888;

            if (stTGA.stHeader.ucImageType == FIL_C_ucTGAPalette)
            {
                if (stTGA.stHeader.ucBitsPerPixel == 8 && stTGA.stHeader.ucColorMapEntrySize == 24)
                {
                    stTGA.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stGF->ucBytesPerPixel * p_stGF->ulHeight * p_stGF->ulWidth + stTGA.stHeader.uwColorMapLength * 4, 1);
                    FIL_fn_vSeekPictureFile(&stFile, stTGA.stHeader.ucImageIdLength + sizeof(struct FIL_tdstTGAHeader_));
                    stTGA.p_ucColorMap = (unsigned char *)HMU_fn_p_vMalloc(stTGA.stHeader.uwColorMapLength * stTGA.stHeader.ucColorMapEntrySize / 8, 1);
                    FIL_fn_ulReadPictureFile(stTGA.p_ucColorMap, stTGA.stHeader.ucColorMapEntrySize / 8, stTGA.stHeader.uwColorMapLength, &stFile);
                    for (i = 0; i < stTGA.stHeader.uwColorMapLength; i++)
                    {
                        stTGA.p_ucBitMap[i * 4] = stTGA.p_ucColorMap[i * stTGA.stHeader.ucColorMapEntrySize / 8];
                        stTGA.p_ucBitMap[i * 4 + 1] = stTGA.p_ucColorMap[i * stTGA.stHeader.ucColorMapEntrySize / 8 + 1];
                        stTGA.p_ucBitMap[i * 4 + 2] = stTGA.p_ucColorMap[i * stTGA.stHeader.ucColorMapEntrySize / 8 + 2];
                        stTGA.p_ucBitMap[i * 4 + 3] = 0;
                    }
                    FIL_fn_ulReadPictureFile(stTGA.p_ucBitMap + stTGA.stHeader.uwColorMapLength * 4, p_stGF->ucBytesPerPixel, p_stGF->ulWidth * p_stGF->ulHeight, &stFile);
                    HMU_fn_vFree((void **)&stTGA.p_ucColorMap, 1);
                }
                else
                {
                    Erm_fn_v_UpdateLastError(6, g_ucFILModuleId, 0, 9, (long)-1, g_stInternalGeneral.ucDisplayInformation, C_ucNeverStopForDebug, szPath);
                    Erm_fn_ClearLastError(0);
                    p_stGF->p_ucBitMap = NULL;
                    p_stGF->ucNumberOfLod = 0;
                    p_stGF->ucBytesPerPixel = 0;
                    p_stGF->ulWidth = 0;
                    p_stGF->ulHeight = 0;
                    p_stGF->ulFormat = 0;
                    stTGA.p_ucBitMap = NULL;
                }
            }
            else if (stTGA.stHeader.ucImageType == FIL_C_ucTGATrueColor)
            {
                stTGA.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stGF->ucBytesPerPixel * p_stGF->ulHeight * p_stGF->ulWidth, 1);
                FIL_fn_vSeekPictureFile(&stFile, stTGA.stHeader.ucImageIdLength + stTGA.stHeader.uwColorMapLength + sizeof(struct FIL_tdstTGAHeader_));
                FIL_fn_ulReadPictureFile(stTGA.p_ucBitMap, p_stGF->ucBytesPerPixel, p_stGF->ulWidth * p_stGF->ulHeight, &stFile);
            }
            else if (stTGA.stHeader.ucImageType == FIL_C_ucTGAGrey)
            {
                p_stGF->ucBytesPerPixel = 3;
                stTGA.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stGF->ulHeight * p_stGF->ulWidth * 3, 1);
                FIL_fn_vSeekPictureFile(&stFile, stTGA.stHeader.ucImageIdLength + stTGA.stHeader.uwColorMapLength + sizeof(struct FIL_tdstTGAHeader_));
                for (i = 0; i < p_stGF->ulWidth * p_stGF->ulHeight; i++)
                {
                    FIL_fn_ulReadPictureFile(&ucByte, 1, 1, &stFile);
                    memset(stTGA.p_ucBitMap + p_stGF->ucBytesPerPixel * i, ucByte, p_stGF->ucBytesPerPixel);
                }
            }
            else if (stTGA.stHeader.ucImageType == FIL_C_ucTGATrueColorRLE)
            {
                stTGA.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stGF->ucBytesPerPixel * p_stGF->ulHeight * p_stGF->ulWidth, 1);
                FIL_fn_vSeekPictureFile(&stFile, stTGA.stHeader.ucImageIdLength + stTGA.stHeader.uwColorMapLength + sizeof(struct FIL_tdstTGAHeader_));
                i = 0;
                while (i < p_stGF->ulWidth * p_stGF->ulHeight)
                {
                    FIL_fn_ulReadPictureFile(&ucByte, 1, 1, &stFile);
                    if (ucByte & FIL_C_ucTGARepeated)
                    {
                        ucByte = (ucByte & FIL_C_ucTGACountMask) + 1;
                        FIL_fn_ulReadPictureFile(a4_ucPixel, 1, p_stGF->ucBytesPerPixel, &stFile);
                        for (j = 0; j < ucByte; j++)
                        {
                            memcpy(stTGA.p_ucBitMap + p_stGF->ucBytesPerPixel * i, a4_ucPixel, p_stGF->ucBytesPerPixel);
                            i++;
                        }
                    }
                    else
                    {
                        ucByte = (ucByte & FIL_C_ucTGACountMask) + 1;
                        for (j = 0; j < ucByte; j++)
                        {
                            FIL_fn_ulReadPictureFile(a4_ucPixel, 1, p_stGF->ucBytesPerPixel, &stFile);
                            memcpy(stTGA.p_ucBitMap + p_stGF->ucBytesPerPixel * i, a4_ucPixel, p_stGF->ucBytesPerPixel);
                            i++;
                        }
                    }
                }
            }
            FIL_fn_vClosePictureFile(&stFile);
            p_stGF->p_ucBitMap = stTGA.p_ucBitMap;
        }
        else
            FIL_fn_vClosePictureFile(&stFile);        /* FIX(BUGS.md#55) */
    }
}

void FIL_fn_vSaveBMP(char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    FILE *pFile;
    long x, y;
    unsigned long ulSize;
    struct FIL_tdstBMP_ stBMP;

    ulSize = p_stGF->ucBytesPerPixel * p_stGF->ulWidth * p_stGF->ulHeight;

    stBMP.stHeader.stFileHeader.uwType = FIL_C_uwTypeBMP;
    stBMP.stHeader.stFileHeader.ulSize = ulSize + sizeof(struct FIL_tdstBMPHeader_);
    stBMP.stHeader.stFileHeader.ulReserved = 0;
    stBMP.stHeader.stFileHeader.ulOffBits = sizeof(struct FIL_tdstBMPHeader_);

    stBMP.stHeader.stInfoHeader.ulSize = sizeof(struct FIL_tdstBMPInfoHeader_);
    stBMP.stHeader.stInfoHeader.ulWidth = p_stGF->ulWidth;
    stBMP.stHeader.stInfoHeader.ulHeight = p_stGF->ulHeight;
    stBMP.stHeader.stInfoHeader.uwPlanes = 1;
    stBMP.stHeader.stInfoHeader.uwBitCount = (unsigned short)(p_stGF->ucBytesPerPixel * 8);
    stBMP.stHeader.stInfoHeader.ulCompression = 0;
    stBMP.stHeader.stInfoHeader.ulSizeImage = ulSize;
    stBMP.stHeader.stInfoHeader.ulXPelsPerMeter = 0;
    stBMP.stHeader.stInfoHeader.ulYPelsPerMeter = 0;
    stBMP.stHeader.stInfoHeader.ulClrUsed = 0;
    stBMP.stHeader.stInfoHeader.ulClrImportant = 0;
    stBMP.p_ucBitMap = p_stGF->p_ucBitMap;

    FIL_fn_bValidatePath("", p_szFileName);
    pFile = FIL_fn_p_stOpen(p_szFileName, "wb");
    if (pFile != NULL)
    {
        fwrite(&stBMP.stHeader.stFileHeader, sizeof(struct FIL_tdstBMPFileHeader_), 1, pFile);
        fwrite(&stBMP.stHeader.stInfoHeader, sizeof(struct FIL_tdstBMPInfoHeader_), 1, pFile);
        for (y = p_stGF->ulHeight - 1; y >= 0; y--)
            for (x = 0; x < (long)p_stGF->ulWidth; x++)
                fwrite(&stBMP.p_ucBitMap[(y * p_stGF->ulWidth + x) * p_stGF->ucBytesPerPixel], 1, p_stGF->ucBytesPerPixel, pFile);
        fclose(pFile);
    }
}

void FIL_fn_vLoadBMPWithoutInvertPicture(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    FIL_fn_vLoadBMP(p_szPath, p_szFileName, p_stGF);
    if (p_stGF->p_ucBitMap)
        FIL_fn_vInvertPicture(p_stGF);
}

void FIL_fn_vLoadBMP(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    struct FIL_tdstPictureFile_ stFile;
    struct FIL_tdstBMP_ stBMP;
    char szPath[260];
    unsigned long ulPaletteSize;

    if (p_szFileName != NULL)
    {
        if (p_szPath != NULL && *p_szPath != 0)
            sprintf(szPath, "%s\\%s", p_szPath, p_szFileName);
        else
            sprintf(szPath, "%s", p_szFileName);
        FIL_fn_vOpenPictureFile(&stFile, szPath, "rb", 0);
    }
    else
        FIL_fn_vOpenPictureFile(&stFile, p_szPath, "", 1);

    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucNumberOfLod = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->ulWidth = 0;
    p_stGF->ulHeight = 0;
    p_stGF->ulFormat = 0;

    if (stFile.p_cData != NULL)
    {
        FIL_fn_ulReadPictureFile(&stBMP.stHeader.stFileHeader, sizeof(struct FIL_tdstBMPFileHeader_), 1, &stFile);
        FIL_fn_ulReadPictureFile(&stBMP.stHeader.stInfoHeader, sizeof(struct FIL_tdstBMPInfoHeader_), 1, &stFile);
        if (stBMP.stHeader.stFileHeader.uwType == FIL_C_uwTypeBMP && stBMP.stHeader.stInfoHeader.uwPlanes == 1
            && (stBMP.stHeader.stInfoHeader.uwBitCount == 24 || stBMP.stHeader.stInfoHeader.uwBitCount == 8)
            && stBMP.stHeader.stInfoHeader.ulCompression == 0)
        {
            p_stGF->ucBytesPerPixel = (unsigned char)(stBMP.stHeader.stInfoHeader.uwBitCount / 8);
            p_stGF->ulWidth = stBMP.stHeader.stInfoHeader.ulWidth;
            p_stGF->ulHeight = stBMP.stHeader.stInfoHeader.ulHeight;
            if (stBMP.stHeader.stInfoHeader.uwBitCount == 8)
            {
                p_stGF->ulFormat = FIL_C_ulFormat8;
                ulPaletteSize = FIL_C_ulPaletteSize;
            }
            else
            {
                if (stBMP.stHeader.stInfoHeader.uwBitCount == 24)
                    p_stGF->ulFormat = FIL_C_ulFormat888;
                ulPaletteSize = 0;
            }
            stBMP.p_ucBitMap = HMU_fn_p_vMalloc(p_stGF->ucBytesPerPixel * p_stGF->ulHeight * p_stGF->ulWidth + ulPaletteSize, 1);
            p_stGF->p_ucBitMap = stBMP.p_ucBitMap;
            FIL_fn_ulReadPictureFile(stBMP.p_ucBitMap, 1, p_stGF->ucBytesPerPixel * p_stGF->ulWidth * p_stGF->ulHeight + ulPaletteSize, &stFile);
            FIL_fn_vClosePictureFile(&stFile);
        }
        else
            FIL_fn_vClosePictureFile(&stFile);
    }
}

void FIL_fn_vReadPNGData(png_structp hPng, png_bytep p_ucData, png_size_t ulLength)
{
    FIL_fn_ulReadPictureFile(p_ucData, 1, ulLength, (struct FIL_tdstPictureFile_ *)png_get_io_ptr(hPng));
}

void FIL_fn_vWritePNGData(png_structp hPng, png_bytep p_ucData, png_size_t ulLength)
{
    fwrite(p_ucData, 1, ulLength, (FILE *)png_get_io_ptr(hPng));
}

void FIL_fn_vSavePNG(char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    FILE *pFile;
    unsigned long i;
    struct FIL_tdstPNG_ stPNG;

    FIL_fn_bValidatePath("", p_szFileName);
    pFile = FIL_fn_p_stOpen(p_szFileName, "wb");
    if (pFile != NULL)
    {
        FIL_fn_vSwapRedAndBlue(p_stGF);
        stPNG.hPng = png_create_write_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
        png_set_write_fn(stPNG.hPng, pFile, FIL_fn_vWritePNGData, NULL);
        stPNG.hInfo = png_create_info_struct(stPNG.hPng);
        if (p_stGF->ucBytesPerPixel == 3)
            png_set_IHDR(stPNG.hPng, stPNG.hInfo, p_stGF->ulWidth, p_stGF->ulHeight, 8, PNG_COLOR_TYPE_RGB, PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_DEFAULT, PNG_FILTER_TYPE_DEFAULT);
        else if (p_stGF->ucBytesPerPixel == 4)
            png_set_IHDR(stPNG.hPng, stPNG.hInfo, p_stGF->ulWidth, p_stGF->ulHeight, 8, PNG_COLOR_TYPE_RGB_ALPHA, PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_DEFAULT, PNG_FILTER_TYPE_DEFAULT);
        png_write_info(stPNG.hPng, stPNG.hInfo);
        stPNG.p_ucBitMap = p_stGF->p_ucBitMap;
        stPNG.ulBytesPerLine = png_get_rowbytes(stPNG.hPng, stPNG.hInfo);
        stPNG.d_p_ucLine = (png_bytepp)HMU_fn_p_vMalloc(p_stGF->ulHeight * sizeof(png_bytep), 1);
        for (i = 0; i < p_stGF->ulHeight; i++)
            stPNG.d_p_ucLine[i] = stPNG.p_ucBitMap + i * stPNG.ulBytesPerLine;
        png_write_image(stPNG.hPng, stPNG.d_p_ucLine);
        png_write_end(stPNG.hPng, stPNG.hInfo);
        fclose(pFile);
        HMU_fn_vFree((void **)&stPNG.d_p_ucLine, 1);
        png_destroy_write_struct(&stPNG.hPng, &stPNG.hInfo);
        FIL_fn_vSwapRedAndBlue(p_stGF);
    }
}

void FIL_fn_vLoadPNG(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    struct FIL_tdstPictureFile_ stFile;
    struct FIL_tdstPNG_ stPNG;
    char szPath[260];
    unsigned long i;

    if (p_szFileName != NULL)
    {
        if (p_szPath != NULL && *p_szPath != 0)
            sprintf(szPath, "%s\\%s", p_szPath, p_szFileName);
        else
            sprintf(szPath, "%s", p_szFileName);
        FIL_fn_vOpenPictureFile(&stFile, szPath, "rb", 0);
    }
    else
        FIL_fn_vOpenPictureFile(&stFile, p_szPath, "", 1);

    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucNumberOfLod = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->ulWidth = 0;
    p_stGF->ulHeight = 0;
    p_stGF->ulFormat = 0;

    if (stFile.p_cData != NULL)
    {
        stPNG.hPng = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
        png_set_read_fn(stPNG.hPng, &stFile, FIL_fn_vReadPNGData);
        stPNG.hInfo = png_create_info_struct(stPNG.hPng);
        FIL_fn_ulReadPictureFile(stPNG.a8_ucSignature, 8, 1, &stFile);
        if (png_check_sig(stPNG.a8_ucSignature, 8))
        {
            png_set_sig_bytes(stPNG.hPng, 8);
            png_read_info(stPNG.hPng, stPNG.hInfo);
            png_get_IHDR(stPNG.hPng, stPNG.hInfo, &stPNG.ulWidth, &stPNG.ulHeight, &stPNG.iBitDepth, &stPNG.iColorType, NULL, NULL, NULL);
            if (stPNG.iBitDepth == 16)
                png_set_strip_16(stPNG.hPng);
            if (stPNG.iColorType == PNG_COLOR_TYPE_PALETTE || stPNG.iBitDepth < 8 || png_get_valid(stPNG.hPng, stPNG.hInfo, PNG_INFO_tRNS))
                png_set_expand(stPNG.hPng);
            if (png_get_gAMA(stPNG.hPng, stPNG.hInfo, &stPNG.dGamma))
                png_set_gamma(stPNG.hPng, 2.2, stPNG.dGamma);
            png_read_update_info(stPNG.hPng, stPNG.hInfo);
            png_get_IHDR(stPNG.hPng, stPNG.hInfo, &stPNG.ulWidth, &stPNG.ulHeight, &stPNG.iBitDepth, &stPNG.iColorType, NULL, NULL, NULL);
            stPNG.ulBytesPerLine = png_get_rowbytes(stPNG.hPng, stPNG.hInfo);
            stPNG.ulBytesPerPixel = png_get_channels(stPNG.hPng, stPNG.hInfo);
            stPNG.p_ucBitMap = (png_bytep)HMU_fn_p_vMalloc(stPNG.ulBytesPerLine * stPNG.ulHeight, 1);
            stPNG.d_p_ucLine = (png_bytepp)HMU_fn_p_vMalloc(stPNG.ulHeight * sizeof(png_bytep), 1);
            for (i = 0; i < stPNG.ulHeight; i++)
                stPNG.d_p_ucLine[i] = stPNG.p_ucBitMap + i * stPNG.ulBytesPerLine;
            png_read_image(stPNG.hPng, stPNG.d_p_ucLine);
            png_read_end(stPNG.hPng, NULL);
            HMU_fn_vFree((void **)&stPNG.d_p_ucLine, 1);
            p_stGF->p_ucBitMap = stPNG.p_ucBitMap;
            p_stGF->ucBytesPerPixel = (unsigned char)stPNG.ulBytesPerPixel;
            p_stGF->ulWidth = stPNG.ulWidth;
            p_stGF->ulHeight = stPNG.ulHeight;
            if (stPNG.ulBytesPerPixel == 3)
                p_stGF->ulFormat = FIL_C_ulFormat888;
            else if (stPNG.ulBytesPerPixel == 4)
                p_stGF->ulFormat = FIL_C_ulFormat8888;
            FIL_fn_vSwapRedAndBlue(p_stGF);
        }
        png_destroy_read_struct(&stPNG.hPng, &stPNG.hInfo, NULL);
        FIL_fn_vClosePictureFile(&stFile);
    }
}

void FIL_fn_vSaveJPG(char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    struct FIL_tdstPictureFile_ stFile;
    struct FIL_tdstJPG_ stJPG;
    JSAMPROW p_ucLine;
    unsigned long ulBytesPerLine;

    FIL_fn_bValidatePath("", p_szFileName);
    FIL_fn_vOpenPictureFile(&stFile, p_szFileName, "wb", 0);
    if (stFile.p_cData != NULL)
    {
        FIL_fn_vSwapRedAndBlue(p_stGF);
        stJPG.stCompress.err = jpeg_std_error(&stJPG.stError.stError);
        jpeg_create_compress(&stJPG.stCompress);
        jpeg_stdio_dest(&stJPG.stCompress, &stFile);
        stJPG.stCompress.image_width = p_stGF->ulWidth;
        stJPG.stCompress.image_height = p_stGF->ulHeight;
        stJPG.stCompress.input_components = 3;
        stJPG.stCompress.in_color_space = JCS_RGB;
        jpeg_set_defaults(&stJPG.stCompress);
        jpeg_start_compress(&stJPG.stCompress, 1);
        ulBytesPerLine = p_stGF->ulWidth * 3;
        while (stJPG.stCompress.next_scanline < stJPG.stCompress.image_height)
        {
            p_ucLine = &p_stGF->p_ucBitMap[stJPG.stCompress.next_scanline * ulBytesPerLine];
            jpeg_write_scanlines(&stJPG.stCompress, &p_ucLine, 1);
        }
        jpeg_finish_compress(&stJPG.stCompress);
        jpeg_destroy_compress(&stJPG.stCompress);
        FIL_fn_vClosePictureFile(&stFile);
        FIL_fn_vSwapRedAndBlue(p_stGF);
    }
}

void FIL_fn_vExitOnJPGError(j_common_ptr cinfo)
{
    longjmp(((struct FIL_tdstJPGError_ *)cinfo->err)->stJump, 1);
}

void FIL_fn_vLoadJPG(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    struct FIL_tdstPictureFile_ stFile;
    struct FIL_tdstJPG_ stJPG;
    JSAMPARRAY d_p_ucLine;
    unsigned long ulBytesPerLine;
    char szPath[260];

    if (p_szFileName != NULL)
    {
        if (p_szPath != NULL && *p_szPath != 0)
            sprintf(szPath, "%s\\%s", p_szPath, p_szFileName);
        else
            sprintf(szPath, "%s", p_szFileName);
        FIL_fn_vOpenPictureFile(&stFile, szPath, "rb", 0);
    }
    else
        FIL_fn_vOpenPictureFile(&stFile, p_szPath, "", 1);

    stJPG.p_ucBitMap = NULL;
    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucNumberOfLod = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->ulWidth = 0;
    p_stGF->ulHeight = 0;
    p_stGF->ulFormat = 0;

    if (stFile.p_cData != NULL)
    {
        stJPG.stDecompress.err = jpeg_std_error(&stJPG.stError.stError);
        stJPG.stError.stError.error_exit = FIL_fn_vExitOnJPGError;
        if (setjmp(stJPG.stError.stJump) == 0)
        {
            jpeg_create_decompress(&stJPG.stDecompress);
            jpeg_stdio_src(&stJPG.stDecompress, &stFile);
            if (jpeg_read_header(&stJPG.stDecompress, 1) != 0)
            {
                if (stJPG.stError.stError.num_warnings != 0)
                {
                    jpeg_destroy_decompress(&stJPG.stDecompress);
                    FIL_fn_vClosePictureFile(&stFile);
                    return;
                }
                jpeg_start_decompress(&stJPG.stDecompress);
                p_stGF->ucBytesPerPixel = (unsigned char)stJPG.stDecompress.output_components;
                p_stGF->ulWidth = stJPG.stDecompress.image_width;
                p_stGF->ulHeight = stJPG.stDecompress.image_height;
                p_stGF->ulFormat = FIL_C_ulFormat888;
                stJPG.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(stJPG.stDecompress.image_width * stJPG.stDecompress.image_height * stJPG.stDecompress.output_components, 1);
                ulBytesPerLine = stJPG.stDecompress.output_width * stJPG.stDecompress.output_components;
                d_p_ucLine = (*stJPG.stDecompress.mem->alloc_sarray)((j_common_ptr)&stJPG.stDecompress, JPOOL_IMAGE, ulBytesPerLine, 1);
                if (stJPG.p_ucBitMap != NULL && d_p_ucLine != NULL)
                {
                    while (stJPG.stDecompress.output_scanline < stJPG.stDecompress.output_height)
                    {
                        jpeg_read_scanlines(&stJPG.stDecompress, d_p_ucLine, 1);
                        memcpy(stJPG.p_ucBitMap + (stJPG.stDecompress.output_scanline - 1) * ulBytesPerLine, d_p_ucLine[0], ulBytesPerLine);
                    }
                }
            }
            jpeg_destroy_decompress(&stJPG.stDecompress);
        }
        FIL_fn_vClosePictureFile(&stFile);
        p_stGF->p_ucBitMap = stJPG.p_ucBitMap;
        if (stJPG.p_ucBitMap != NULL)
            FIL_fn_vSwapRedAndBlue(p_stGF);
    }
}

FIL_tdxHandleToConcatFile FIL_fn_hCreateConcatFileHandle(unsigned long ulNumberOfPath,unsigned long ulNumberOfFiles)
{
    FIL_tdxHandleToConcatFile hConcatFile;

    hConcatFile = (struct FIL_tdstConcatFile_*)HMU_fn_p_vMalloc(sizeof(*hConcatFile), 1);
    hConcatFile->ulNumberOfPath = ulNumberOfPath;
    hConcatFile->ulNumberOfFile = ulNumberOfFiles;
    if (ulNumberOfPath)
        hConcatFile->d_szPathList = (char **)HMU_fn_p_vMalloc(ulNumberOfPath * sizeof(char *), 1);
    else
        hConcatFile->d_szPathList = NULL;
    hConcatFile->d_stConcatFileElement = HMU_fn_p_vMalloc(ulNumberOfFiles * sizeof(*hConcatFile->d_stConcatFileElement), 1);
    return hConcatFile;
}

void __cdecl fn_vDestroyConcatFileHandle(FIL_tdxHandleToConcatFile hConcatFile)
{
    unsigned long i;

    if (hConcatFile->d_szPathList != NULL) {
        for (i = 0; i < hConcatFile->ulNumberOfPath; ++i) {
            HMU_fn_vFree((void **)&hConcatFile->d_szPathList[i], 1);
        }
        HMU_fn_vFree((void **)&hConcatFile->d_szPathList, 1);
    }

    if (hConcatFile->d_stConcatFileElement != NULL) {
        for (i = 0; i < hConcatFile->ulNumberOfFile; ++i) {
            HMU_fn_vFree((void **)&hConcatFile->d_stConcatFileElement[i].p_szFileName, 1);
        }
        HMU_fn_vFree((void **)&hConcatFile->d_stConcatFileElement, 1);
    }

    HMU_fn_vFree((void **)&hConcatFile, 1);
}

unsigned char __cdecl FIL_fn_bSetConcatPathElement(FIL_tdxHandleToConcatFile hConcatFile, unsigned long ulPathNumber, char *p_szPathName)
{
    ACP_tdxBool bResult;

    bResult = 0;
    if (ulPathNumber < hConcatFile->ulNumberOfPath)
    {
        hConcatFile->d_szPathList[ulPathNumber] = (char *)HMU_fn_p_vMalloc(strlen(p_szPathName) + 1, 1);
        strcpy(hConcatFile->d_szPathList[ulPathNumber], p_szPathName);
        bResult = 1;
    }
    return bResult;
}

unsigned char __cdecl FIL_fn_bSetConcatFileElement(FIL_tdxHandleToConcatFile hConcatFile, unsigned long ulFileNumber, char *p_szFileName)
{
    ACP_tdxBool bResult;

    bResult = 0;
    if (ulFileNumber < hConcatFile->ulNumberOfFile)
    {
        hConcatFile->d_stConcatFileElement[ulFileNumber].p_szFileName = (char *)HMU_fn_p_vMalloc(strlen(p_szFileName) + 1, 1);
        strcpy(hConcatFile->d_stConcatFileElement[ulFileNumber].p_szFileName, p_szFileName);
        bResult = 1;
    }
    return bResult;
}

void __cdecl FIL_fn_vBuildConcatCompleteFileName(char *szCompleteFilename,
                                                  FIL_tdxHandleToConcatFile hConcatFile,
                                                  unsigned long ulIndex)
{
    struct FIL_tdstConcatFile_ *pConcatFile = (struct FIL_tdstConcatFile_ *)hConcatFile;
    struct FIL_tdstConcatFileElement_ *pEntry = &pConcatFile->d_stConcatFileElement[ulIndex];

    if (pEntry->lPathNumber == -1L) {
        strcpy(szCompleteFilename, pEntry->p_szFileName);
    } else {
        sprintf(szCompleteFilename, "%s\\%s",
                pConcatFile->d_szPathList[pEntry->lPathNumber],
                pEntry->p_szFileName);
    }
}

long __cdecl fn_lCheckForFileinAVI(FILE *pFile, const char *szSectionName, const char *szExtension)
{
    long lResult;
    long lScanEnd;
    long lPos;
    unsigned char ucNameLength;
    char szRecordName[260];

    lResult = -1;
    if (fseek(pFile, 0, SEEK_SET) == 0 && fread(&FIL_g_stRiffHeader, 1, sizeof(FIL_g_stRiffHeader), pFile) == sizeof(FIL_g_stRiffHeader)
        && strncmp(FIL_g_stRiffHeader.stChunk.a4_cId, "RIFF", 4) == 0 && strncmp(FIL_g_stRiffHeader.a4_cType, "AVI ", 4) == 0)
    {
        lScanEnd = FIL_g_stRiffHeader.stChunk.lSize + 8;
        ucNameLength = 0;
        lPos = ftell(pFile);
        while (lPos != -1 && lPos < lScanEnd)
        {
            if (fread(&FIL_g_stRiffChunk, 1, sizeof(FIL_g_stRiffChunk), pFile) != sizeof(FIL_g_stRiffChunk))
                break;
            if (strncmp(FIL_g_stRiffChunk.a4_cId, szExtension, 4) == 0 && fread(&ucNameLength, 1, 1, pFile) == 1
                && fread(szRecordName, 1, ucNameLength, pFile) == ucNameLength
                && (strlen(szSectionName) == 0 || _stricmp(szRecordName, szSectionName) == 0))
            {
                lResult = ftell(pFile);
                break;
            }
            if (fseek(pFile, (FIL_g_stRiffChunk.lSize & 1) + FIL_g_stRiffChunk.lSize, SEEK_CUR) != 0)
                break;
            lPos = ftell(pFile);
        }
    }
    return lResult;
}

FILE * __cdecl fn_p_stExtendedFopenForCNTinAVI(char *szSectionAtPath, long *p_lOffset)
{
    char *pcAt;
    char *pcDot;
    FILE *pFile;
    long  lOffset;

    char szSection[260];
    char szFilePath[260];
    char szExtension[8];

    *p_lOffset = 0;

    pcAt = strrchr(szSectionAtPath, '@');
    if (pcAt != NULL) {

        strcpy(szFilePath, pcAt + 1);
        strcpy(szSection, szSectionAtPath);
        szSection[pcAt - szSectionAtPath] = '\0';

        pcDot = strrchr(szSection, '.');
        if (pcDot != NULL) {

            memset(szExtension, 0, 5);
            strncpy(szExtension, pcDot, 4);
            *pcDot = '\0';
        } else {

            memcpy(szExtension, ".CNT", 5);
        }
    } else {

        strcpy(szFilePath, szSectionAtPath);
        szSection[0] = '\0';
        memcpy(szExtension, ".CNT", 5);
    }

    _strupr(szSection);
    _strupr(szExtension);

    pFile = FIL_fn_p_stOpen(szFilePath, "rb");
    if (pFile != NULL) {
        lOffset = fn_lCheckForFileinAVI(pFile, szSection, szExtension);
        *p_lOffset = lOffset;
        if (lOffset == -1) {

            *p_lOffset = 0;
            rewind(pFile);
        }
    }
    return pFile;
}

struct FIL_tdstConcatFile_* __cdecl FIL_fn_vOpenConcatFile(char *p_szFilename)
{
    FILE               *pFile;
    long                lSectionBase;
    unsigned long       ulNumberOfPath;
    unsigned long       ulNumberOfFile;
    FIL_tdxHandleToConcatFile hConcatFile;
    unsigned char       ucComputedCheckSum;
    unsigned long       i, j;
    unsigned long       ulNameLen;
    char                szNameBuf[260];

    hConcatFile = NULL;
    lSectionBase = 0;
    pFile = fn_p_stExtendedFopenForCNTinAVI(p_szFilename, &lSectionBase);
    if (pFile != NULL)
    {
        fread(&ulNumberOfPath, 4, 1, pFile);
        fread(&ulNumberOfFile, 4, 1, pFile);
        hConcatFile = FIL_fn_hCreateConcatFileHandle(ulNumberOfPath, ulNumberOfFile);
        fread(&hConcatFile->bUseXorCode,   1, 1, pFile);
        fread(&hConcatFile->bUseCheckSum,  1, 1, pFile);
        hConcatFile->p_stFile = pFile;
        fread(&hConcatFile->ucPathXorCode, 1, 1, pFile);

        ucComputedCheckSum = 0;
        for (i = 0; i < hConcatFile->ulNumberOfPath; i++)
        {
            fread(&ulNameLen, 4, 1, pFile);
            fread(szNameBuf, 1, ulNameLen, pFile);
            szNameBuf[ulNameLen] = '\0';
            if (hConcatFile->bUseXorCode || hConcatFile->bUseCheckSum)
            {
                for (j = 0; j < ulNameLen; j++)
                {
                    if (hConcatFile->bUseXorCode)
                        szNameBuf[j] ^= hConcatFile->ucPathXorCode;
                    if (hConcatFile->bUseCheckSum)
                        ucComputedCheckSum += szNameBuf[j];
                }
            }
            FIL_fn_bSetConcatPathElement(hConcatFile, i, szNameBuf);
        }

        fread(&hConcatFile->ucPathCheckSum, 1, 1, pFile);

        if (hConcatFile->ucPathCheckSum != ucComputedCheckSum)
        {
            Erm_fn_ClearLastError(0);
            Erm_fn_v_UpdateLastError(6, g_ucFILModuleId, 0, 4,
                                    (long)-1, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, p_szFilename);
        }

        for (i = 0; i < hConcatFile->ulNumberOfFile; i++)
        {
            fread(&hConcatFile->d_stConcatFileElement[i].lPathNumber, 4, 1, pFile);
            fread(&ulNameLen, 4, 1, pFile);
            fread(szNameBuf, 1, ulNameLen, pFile);
            szNameBuf[ulNameLen] = '\0';
            if (hConcatFile->bUseXorCode)
            {
                for (j = 0; j < ulNameLen; j++)
                    szNameBuf[j] ^= hConcatFile->ucPathXorCode;
            }
            FIL_fn_bSetConcatFileElement(hConcatFile, i, szNameBuf);
            fread(&hConcatFile->d_stConcatFileElement[i].ulXorCode,    4, 1, pFile);
            fread(&hConcatFile->d_stConcatFileElement[i].ulCheckSum,   4, 1, pFile);
            fread(&hConcatFile->d_stConcatFileElement[i].lOffset,      4, 1, pFile);
            fread(&hConcatFile->d_stConcatFileElement[i].ulFileLength, 4, 1, pFile);
            hConcatFile->d_stConcatFileElement[i].lOffset += lSectionBase;
        }
    }
    return hConcatFile;
}

void __cdecl FIL_fn_vCloseConcatFile(FIL_tdxHandleToConcatFile *hConcatFile)
{
    if (*hConcatFile != NULL) {
        fclose(((struct FIL_tdstConcatFile_ *)*hConcatFile)->p_stFile);
        fn_vDestroyConcatFileHandle(*hConcatFile);
        *hConcatFile = NULL;
    }
}

FIL_tdxHandleToFileInConcatFile __cdecl FIL_fn_hOpenFileInConcatFile(
    FIL_tdxHandleToConcatFile hConcatFile,
    char *p_szPath,
    char *p_szFilename)
{
    ACP_tdxBool bFound;
    char *pcBasename;
    char *pcSlash;
    struct FIL_tdstFileInConcatFile_ *pHandle;
    unsigned long uLen;
    FILE *pFile;
    unsigned long ulIdx;
    char szCompleteName[260];

    pHandle = NULL;
    bFound  = 0;
    while ((pcSlash = strchr(p_szFilename, '/')) != NULL)
        *pcSlash = '\\';
    pcBasename = strrchr(p_szFilename, '\\');
    if (pcBasename == NULL)
        pcBasename = p_szFilename;
    else
        pcBasename++;
    if (hConcatFile != NULL)
    {
        for (ulIdx = 0; (ulIdx < hConcatFile->ulNumberOfFile) && !bFound; ulIdx++)
        {
            if (_stricmp(pcBasename, hConcatFile->d_stConcatFileElement[ulIdx].p_szFileName) == 0)
            {
                FIL_fn_vBuildConcatCompleteFileName(szCompleteName, hConcatFile, ulIdx);
                if (_stricmp(p_szFilename, szCompleteName) == 0)
                {
                    bFound  = 1;
                    pHandle = (struct FIL_tdstFileInConcatFile_ *)HMU_fn_p_vMalloc(sizeof(struct FIL_tdstFileInConcatFile_), 1);
                    pHandle->bUseConcatFile   = 1;
                    pHandle->bTestCheckSum      = 1;
                    pHandle->bCacheIsEmpty      = 1;
                    pHandle->p_stFile         = hConcatFile->p_stFile;
                    pHandle->ulFileLength     = hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength;
                    pHandle->ulFileBeginSeek     = hConcatFile->d_stConcatFileElement[ulIdx].lOffset;
                    pHandle->ulFileCurrentSeek     = hConcatFile->d_stConcatFileElement[ulIdx].lOffset;
                    pHandle->ulFileActualSeek = hConcatFile->d_stConcatFileElement[ulIdx].lOffset;
                    pHandle->ulFileEndSeek    = hConcatFile->d_stConcatFileElement[ulIdx].lOffset + hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength;
                    if (hConcatFile->bUseXorCode == 0 && hConcatFile->bUseCheckSum == 0)
                    {
                        pHandle->ulFileXorCode  = 0;
                        pHandle->ulFileCheckSum = 0;
                    }
                    else
                    {
                        pHandle->ulFileXorCode  = hConcatFile->d_stConcatFileElement[ulIdx].ulXorCode;
                        pHandle->ulFileCheckSum = hConcatFile->d_stConcatFileElement[ulIdx].ulCheckSum;
                    }
                    pHandle->ulCacheCheckSum = 0;
                    if (hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength > FIL_C_ulCacheSize)
                    {
                        pHandle->p_ucCache   = (unsigned char *)HMU_fn_p_vMalloc(FIL_C_ulCacheSize, 1);
                        pHandle->ulCacheSize = FIL_C_ulCacheSize;
                    }
                    else
                    {
                        pHandle->p_ucCache   = (unsigned char *)HMU_fn_p_vMalloc(hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength, 1);
                        pHandle->ulCacheSize = hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength;
                    }
                    pHandle->ulCacheSeek = pHandle->ulCacheSize;
                }
            }
        }
    }
    if (!bFound) {
        sprintf(szCompleteName, "%s\\%s", p_szPath, p_szFilename);
        uLen  = FIL_fn_ulGetFileSize(szCompleteName);
        pFile = FIL_fn_p_stOpen(szCompleteName, "rb");
        if (pFile != NULL) {
            pHandle = (struct FIL_tdstFileInConcatFile_ *)HMU_fn_p_vMalloc(sizeof(struct FIL_tdstFileInConcatFile_), 1);
            pHandle->bUseConcatFile   = 0;
            pHandle->bTestCheckSum      = 1;
            pHandle->bCacheIsEmpty      = 1;
            pHandle->p_stFile         = pFile;
            pHandle->ulFileBeginSeek     = 0;
            pHandle->ulFileCurrentSeek     = 0;
            pHandle->ulFileActualSeek = 0;
            pHandle->ulFileEndSeek    = uLen;
            pHandle->ulFileXorCode    = 0;
            pHandle->ulFileCheckSum   = 0;
            pHandle->ulCacheCheckSum  = 0;
            if (uLen > FIL_C_ulCacheSize)
            {
                pHandle->p_ucCache   = (unsigned char *)HMU_fn_p_vMalloc(FIL_C_ulCacheSize, 1);
                pHandle->ulCacheSize = FIL_C_ulCacheSize;
            }
            else
            {
                pHandle->p_ucCache   = (unsigned char *)HMU_fn_p_vMalloc(uLen, 1);
                pHandle->ulCacheSize = uLen;
            }
            pHandle->ulCacheSeek = pHandle->ulCacheSize;
        }
    }

    return pHandle;
}

unsigned long __cdecl FIL_vFillCacheFromFile(FIL_tdxHandleToFileInConcatFile hHandleToFile)
{
    unsigned long ulBytesRead;
    unsigned long ulIdx;
    unsigned long ulOffset = 0;

    if ((hHandleToFile->ulFileActualSeek - hHandleToFile->ulFileBeginSeek) & 3)
    {
        ulOffset = (hHandleToFile->ulFileActualSeek - hHandleToFile->ulFileBeginSeek) & 3;
        hHandleToFile->ulFileActualSeek -= ulOffset;
    }

    fseek(hHandleToFile->p_stFile, hHandleToFile->ulFileActualSeek, SEEK_SET);

    if (hHandleToFile->ulCacheSize + hHandleToFile->ulFileActualSeek > hHandleToFile->ulFileEndSeek)
        ulBytesRead = fread(hHandleToFile->p_ucCache, 1, hHandleToFile->ulFileEndSeek - hHandleToFile->ulFileActualSeek, hHandleToFile->p_stFile);
    else
        ulBytesRead = fread(hHandleToFile->p_ucCache, 1, hHandleToFile->ulCacheSize, hHandleToFile->p_stFile);
    hHandleToFile->ulFileActualSeek += ulBytesRead;
    hHandleToFile->ulCacheSeek = ulOffset;
    hHandleToFile->ulCacheSize = ulBytesRead;
    hHandleToFile->bCacheIsEmpty = 0;

    if (hHandleToFile->ulFileXorCode || hHandleToFile->ulFileCheckSum)
    {
        for (ulIdx = 0; ulIdx < (ulBytesRead >> 2); ulIdx++)
        {
            if (hHandleToFile->ulFileXorCode)
                ((unsigned long *)hHandleToFile->p_ucCache)[ulIdx] ^= hHandleToFile->ulFileXorCode;
            if (hHandleToFile->ulFileCheckSum)
                hHandleToFile->ulCacheCheckSum += ((unsigned long *)hHandleToFile->p_ucCache)[ulIdx];
        }
    }
    return ulBytesRead;
}

void __cdecl FIL_fn_vCloseFileInConcatFile(FIL_tdxHandleToFileInConcatFile *hHandleToFile)
{

    if ((*hHandleToFile)->bTestCheckSum &&
        ((*hHandleToFile)->ulFileEndSeek == (*hHandleToFile)->ulFileActualSeek) &&
        ((*hHandleToFile)->ulFileCheckSum != 0) &&
        ((*hHandleToFile)->ulCacheCheckSum != (*hHandleToFile)->ulFileCheckSum)) {
        Erm_fn_ClearLastError(0);
        Erm_fn_v_UpdateLastError(6, g_ucFILModuleId, 0, 5,
                                (long)-1, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
    }

    if ((*hHandleToFile)->bUseConcatFile == 0) {
        fclose((*hHandleToFile)->p_stFile);
    }

    if ((*hHandleToFile)->p_ucCache != NULL)
        HMU_fn_vFree((void **)&(*hHandleToFile)->p_ucCache, 1);
    HMU_fn_vFree((void **)hHandleToFile, 1);
    *hHandleToFile = NULL;
}

long __cdecl FIL_fn_lReadFileInConcatFile(void *p_vBuffer, long lSize, long lNumber,
                                          FIL_tdxHandleToFileInConcatFile hHandleToFile)
{
    unsigned long ulBytesAsked;
    unsigned long ulBytesNeeded;
    long          lItemsRead;
    unsigned char *pOut;

    lItemsRead = 0;
    if (hHandleToFile != NULL)
    {
        ulBytesAsked = lSize * lNumber;
        if ((long)ulBytesAsked > 0)
        {
            ulBytesNeeded = (ulBytesAsked <= hHandleToFile->ulFileEndSeek - hHandleToFile->ulFileActualSeek - hHandleToFile->ulCacheSeek + hHandleToFile->ulCacheSize)
                            ? ulBytesAsked
                            : hHandleToFile->ulFileEndSeek - hHandleToFile->ulFileActualSeek - hHandleToFile->ulCacheSeek + hHandleToFile->ulCacheSize;
            lItemsRead = (long)ulBytesNeeded / lSize;
            pOut = (unsigned char *)p_vBuffer;
            while (ulBytesNeeded)
            {
                if (!hHandleToFile->bCacheIsEmpty && ulBytesNeeded + hHandleToFile->ulCacheSeek <= hHandleToFile->ulCacheSize)
                {
                    memcpy(pOut, hHandleToFile->p_ucCache + hHandleToFile->ulCacheSeek, ulBytesNeeded);
                    hHandleToFile->ulCacheSeek += ulBytesNeeded;
                    hHandleToFile->ulFileCurrentSeek += ulBytesNeeded;
                    pOut += ulBytesNeeded;
                    ulBytesNeeded = 0;
                }
                else if (!hHandleToFile->bCacheIsEmpty && hHandleToFile->ulCacheSeek < hHandleToFile->ulCacheSize)
                {
                    memcpy(pOut, hHandleToFile->p_ucCache + hHandleToFile->ulCacheSeek, hHandleToFile->ulCacheSize - hHandleToFile->ulCacheSeek);
                    ulBytesNeeded -= hHandleToFile->ulCacheSize - hHandleToFile->ulCacheSeek;
                    pOut += hHandleToFile->ulCacheSize - hHandleToFile->ulCacheSeek;
                    hHandleToFile->ulCacheSeek = hHandleToFile->ulCacheSize;
                    hHandleToFile->ulFileCurrentSeek += ulBytesNeeded;
                }
                else
                    FIL_vFillCacheFromFile(hHandleToFile);
            }
        }
    }
    return lItemsRead;
}
