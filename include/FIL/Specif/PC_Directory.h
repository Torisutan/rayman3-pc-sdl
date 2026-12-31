#ifndef __FIL_SPECIF_PC_DIRECTORY_H__
#define __FIL_SPECIF_PC_DIRECTORY_H__
#include "HDL.h"
#include "acp_base.h"

struct FIL_tdstPictureFile_;

void FIL_fn_vOpenPictureFile(struct FIL_tdstPictureFile_ *p_stFile, char *p_szName, char *p_szMode, ACP_tdxBool bInMemory);
void FIL_fn_vClosePictureFile(struct FIL_tdstPictureFile_ *p_stFile);
unsigned long FIL_fn_ulReadPictureFile(void *p_vBuffer, unsigned long ulSize, unsigned long ulNumber, struct FIL_tdstPictureFile_ *p_stFile);

void FIL_fn_vSeekPictureFile(struct FIL_tdstPictureFile_ *p_stFile, long lOffset);

struct FIL_tdstFileNameList_;
void __cdecl FIL_fn_vSearchInFile(FIL_tdxHandleToFileNameList hFileNameList, char *szPattern, unsigned long ulAttrib);

#endif
