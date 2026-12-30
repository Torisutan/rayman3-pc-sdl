#ifndef __MNC_SPECIF_PC_CD_H__
#define __MNC_SPECIF_PC_CD_H__

#include <stdio.h>

FILE *MNC_fn_pOpenFile(char *_szName, char *_szExtension);

#define C_lCDCheckOffset 15166600       /* hides the sizes in g_lCDCheckSize */
extern long g_lCDCheckSize;

int MNC_fn_bChooseCDCheckFile(void);
void MNC_fn_vOpenCDCheckFile(void);
long MNC_fn_lGetSizeOfCDCheckFile(void);

#endif
