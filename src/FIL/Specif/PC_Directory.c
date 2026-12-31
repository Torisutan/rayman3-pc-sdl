#include <string.h>
#include "HDL.h"
#include "acp_base.h"
#include <stdio.h>
#include "FIL.h"
#include "HMU.h"
#include "LST.h"
#include "FIL/Specif/PC_Pict.h"
#include "FIL/Specif/PC_Directory.h"
#include "FIL/Specif/path.h"

void FIL_fn_vOpenPictureFile(struct FIL_tdstPictureFile_ *p_stFile, char *p_szName, char *p_szMode, ACP_tdxBool bInMemory)
{
    if (!bInMemory)
    {
        p_stFile->bInMemory = 0;
        p_stFile->p_cData = (char *)FIL_fn_p_stOpen(p_szName, p_szMode);
        p_stFile->p_cStart = NULL;
    }
    else
    {
        p_stFile->bInMemory = 1;
        p_stFile->p_cData = p_szName;
        p_stFile->p_cStart = p_szName;
    }
}

void FIL_fn_vClosePictureFile(struct FIL_tdstPictureFile_ *p_stFile)
{
    if (!p_stFile->bInMemory)
        fclose((FILE *)p_stFile->p_cData);
}

unsigned long FIL_fn_ulReadPictureFile(void *p_vBuffer, unsigned long ulSize, unsigned long ulNumber, struct FIL_tdstPictureFile_ *p_stFile)
{
    if (!p_stFile->bInMemory)
        return fread(p_vBuffer, ulSize, ulNumber, (FILE *)p_stFile->p_cData);
    memcpy(p_vBuffer, p_stFile->p_cData, ulSize * ulNumber);
    p_stFile->p_cData += ulSize * ulNumber;
    return ulSize * ulNumber;
}

unsigned long FIL_fn_ulWritePictureFile(void *p_vBuffer, unsigned long ulSize, unsigned long ulNumber, struct FIL_tdstPictureFile_ *p_stFile)
{
    if (!p_stFile->bInMemory)
        return fwrite(p_vBuffer, ulSize, ulNumber, (FILE *)p_stFile->p_cData);
    memcpy(p_stFile->p_cData, p_vBuffer, ulSize * ulNumber);
    p_stFile->p_cData += ulSize * ulNumber;
    return ulSize * ulNumber;
}

void FIL_fn_vSeekPictureFile(struct FIL_tdstPictureFile_ *p_stFile, long lOffset)
{
    if (!p_stFile->bInMemory)
        fseek((FILE *)p_stFile->p_cData, lOffset, SEEK_SET);
    else
        p_stFile->p_cData = p_stFile->p_cStart + lOffset;
}
