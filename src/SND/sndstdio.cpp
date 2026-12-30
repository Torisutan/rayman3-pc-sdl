#include <stdio.h>
#include <string.h>
#include "SND/sndtype.h"

extern "C"
{
extern int  g_bOneTrameThreadIsIdle;
extern char g_szCDRomPath[];
extern char GAM_g_szGameDirectory[];
unsigned char fn_bIsTransitionRunning(void);
void fn_vEnterOneTrameCriticalSection(void);
void fn_vLeaveOneTrameCriticalSection(void);

FILE *FUN_00424aa0(const char *czName, const char *czMode)
{
    char  a260_cName[260];
    char  a256_cName[256];
    char *szName = a260_cName;
    FILE *p_File;

    if (!g_bOneTrameThreadIsIdle && fn_bIsTransitionRunning())
        fn_vEnterOneTrameCriticalSection();
    p_File = fopen(czName, czMode);
    if (!p_File)
    {
        strcpy(a260_cName, czName);
        _strlwr(a260_cName);
        if (GAM_g_szGameDirectory[0] && strstr(a260_cName, GAM_g_szGameDirectory) == a260_cName)
            szName = a260_cName + strlen(GAM_g_szGameDirectory) + 1;
        p_File = fopen(szName, czMode);
        if (!p_File && g_szCDRomPath[0])
        {
            strcpy(a256_cName, szName);
            sprintf(szName, "%s\\%s", g_szCDRomPath, a256_cName);
            p_File = fopen(szName, czMode);
            strcpy(szName, a256_cName);
        }
    }
    if (!g_bOneTrameThreadIsIdle && fn_bIsTransitionRunning())
        fn_vLeaveOneTrameCriticalSection();
    return p_File;
}

int FUN_00424bd0(FILE *p_File)
{
    return fclose(p_File);
}

int FUN_00424be0(FILE *p_File, const fpos_t *p_stPos)
{
    fpos_t stPos = *p_stPos; /* some C libraries want it writable */

    return fsetpos(p_File, &stPos);
}

int FUN_00424bf0(FILE *p_File, long lOffset, int iFrom)
{
    fseek(p_File, lOffset, iFrom);
    return ftell(p_File);
}

int FUN_00424c10(FILE *p_File)
{
    return ftell(p_File);
}

unsigned int FUN_00424c20(void *pv_Data, unsigned int uiSize, unsigned int uiCount, FILE *p_File)
{
    return fread(pv_Data, uiSize, uiCount, p_File);
}

int FUN_00424c30(FILE *p_File)
{
    return feof(p_File);
}

SndBool SND_CALL SND_fn_bLoadDataInMemAndSwap(void *adr, unsigned long ulNbBytes, char *czFileName, unsigned long ulOffset, SndBool bSwap)
{
    return 0;
}

SndBool SND_CALL SND_fn_bLoadDataInMem(void *adr, unsigned long ulNbBytes, char *czFileName, unsigned long ulOffset)
{
    return 0;
}

SndBool SND_CALL SND_fn_bLoadBinaryBank(int _iBankNum)
{
    return 0;
}

SndBool SND_CALL SND_fn_bGetOneDataDirectory(int id, char *czDir, int iMaxChar)
{
    return 0;
}
}
