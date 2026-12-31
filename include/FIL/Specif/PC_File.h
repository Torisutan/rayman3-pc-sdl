#ifndef __FIL_SPECIF_PC_FILE_H__
#define __FIL_SPECIF_PC_FILE_H__
#include "HDL.h"
#include "acp_base.h"

struct FIL_tdstFileNameListElement_;
struct FIL_tdstFileNameList_;
struct FIL_tdstGF_;

/* ulAttrib of FIL_fn_hSearchFile */
#define FIL_C_ulAttribDirectory 0x10
#define FIL_C_ulAttribArchive   0x20

void FIL_fn_vDestroyOnElementInFileNameList(FIL_tdxHandleToFileNameListElement hFileNameListElement);
FIL_tdxHandleToFileNameList FIL_fn_hSearchFile(char *_szFileName, unsigned long ulAttrib);
ACP_tdxBool FIL_fn_bIsFileExist(char *_szFileName);
unsigned long FIL_fn_ulGetNumberOfPixels(struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vFreePicture(struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vInvertPicture(struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vSwapRedAndBlue(struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vHalvePicture(struct FIL_tdstGF_ *p_stDest, struct FIL_tdstGF_ *p_stSource, unsigned long ulFormat);

unsigned char __cdecl FIL_fn_bValidatePath(char *_p_szStartPath, char *_p_szFileName);
unsigned long __cdecl FIL_fn_ulGetFileSize(char *szFileName);
void FIL_fn_vDestroySearchedFile(FIL_tdxHandleToFileNameList _hFileNameList);

#endif
