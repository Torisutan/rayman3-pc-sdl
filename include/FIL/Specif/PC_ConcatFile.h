#ifndef __FIL_SPECIF_PC_CONCATFILE_H__
#define __FIL_SPECIF_PC_CONCATFILE_H__

#include <stdio.h>

struct FIL_tdstConcatFile_;
struct FIL_tdstGF_;

struct FIL_tdstConcatFileElement_
{
    char *p_szFileName;
    long lPathNumber;
    long lOffset;
    unsigned long ulFileLength;
    unsigned long ulXorCode;
    unsigned long ulCheckSum;
};

struct FIL_tdstConcatFile_
{
    FILE *p_stFile;

    unsigned long ulNumberOfPath;
    unsigned long ulNumberOfFile;
    unsigned char bUseXorCode;
    unsigned char bUseCheckSum;

    unsigned char ucPathXorCode;
    unsigned char ucPathCheckSum;
    char **d_szPathList;

    struct FIL_tdstConcatFileElement_ *d_stConcatFileElement;
};

void FUN_0055c070(struct FIL_tdstConcatFile_ *hConcatFile, char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055b900(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055bd70(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vLoadGFFromConcatFileWithoutInvertPicture(struct FIL_tdstConcatFile_ *hConcatFile, char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055c280(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055c850(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055c960(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055cb70(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055ccc0(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055cfd0(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055d140(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
struct FIL_tdstConcatFile_* FIL_fn_vOpenConcatFile(char *p_szFilename);
void FIL_fn_vCloseConcatFile(struct FIL_tdstConcatFile_* *hConcatFile);

#endif
