#ifndef __FIL_SPECIF_PC_DIRECTORY_H__
#define __FIL_SPECIF_PC_DIRECTORY_H__

struct FIL_tdstPictureFile_;

void FUN_0055e1c0(struct FIL_tdstPictureFile_ *p_stFile, char *p_szName, char *p_szMode, unsigned char bInMemory);
void FUN_0055e200(struct FIL_tdstPictureFile_ *p_stFile);
unsigned long FIL_fn_ulReadPictureFile(void *p_vBuffer, unsigned long ulSize, unsigned long ulNumber, struct FIL_tdstPictureFile_ *p_stFile);

void FUN_0055e2c0(struct FIL_tdstPictureFile_ *p_stFile, long lOffset);

struct FIL_tdstFileNameList_;
void __cdecl FIL_fn_vSearchInFile(struct FIL_tdstFileNameList_* hFileNameList, char *szPattern, unsigned long ulAttrib);

#endif
