#ifndef __FIL_SPECIF_PC_CONCATFILE_H__
#define __FIL_SPECIF_PC_CONCATFILE_H__

#include "HDL.h"
#include "acp_base.h"
#include <stdio.h>

struct FIL_tdstConcatFile_;
struct FIL_tdstGF_;

struct FIL_tdstConcatFileElement_
{
    char *p_szFileName;
    int lPathNumber;
    int lOffset;
    unsigned int ulFileLength;
    unsigned int ulXorCode;
    unsigned int ulCheckSum;
};

struct FIL_tdstConcatFile_
{
    FILE *p_stFile;

    unsigned int ulNumberOfPath;
    unsigned int ulNumberOfFile;
    ACP_tdxBool bUseXorCode;
    ACP_tdxBool bUseCheckSum;

    unsigned char ucPathXorCode;
    unsigned char ucPathCheckSum;
    char **d_szPathList;

    struct FIL_tdstConcatFileElement_ *d_stConcatFileElement;
};

struct FIL_tdstFileInConcatFile_
{
    ACP_tdxBool bUseConcatFile;
    ACP_tdxBool bTestCheckSum;
    ACP_tdxBool bCacheIsEmpty;
    FILE *p_stFile;

    unsigned int ulFileLength;
    unsigned int ulFileBeginSeek;
    unsigned int ulFileCurrentSeek;
    unsigned int ulFileActualSeek;
    unsigned int ulFileEndSeek;
    unsigned int ulFileXorCode;
    unsigned int ulFileCheckSum;

    unsigned int ulCacheSeek;
    unsigned int ulCacheSize;
    unsigned int ulCacheCheckSum;
    unsigned char *p_ucCache;
};

#define FIL_C_ulCacheSize 0x40000

/* an AVI file with a .CNT inside */
struct FIL_tdstRiffChunk_
{
    char a4_cId[4];
    int lSize;
};

struct FIL_tdstRiffHeader_
{
    struct FIL_tdstRiffChunk_ stChunk;
    char a4_cType[4];
};

void FIL_fn_vLoadGFFromConcatFile(FIL_tdxHandleToConcatFile hConcatFile, char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vSaveGF(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vLoadGFWithoutInvertPicture(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vLoadGFFromConcatFileWithoutInvertPicture(FIL_tdxHandleToConcatFile hConcatFile, char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vLoadTGAWithoutInvertPicture(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vSaveBMP(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vLoadBMPWithoutInvertPicture(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vSavePNG(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vLoadPNG(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vSaveJPG(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vLoadJPG(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
struct FIL_tdstConcatFile_* FIL_fn_vOpenConcatFile(char *p_szFilename);
void FIL_fn_vCloseConcatFile(FIL_tdxHandleToConcatFile *hConcatFile);

#endif
