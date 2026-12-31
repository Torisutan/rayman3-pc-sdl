#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GAM.h"
#include "ERM.h"
#include "MNC.h"
#include "MNC/Specif/PC_CD.h"
#include "LDR/Specif/u_string.h"
#include "GAM/specif/PC/LoadGame.h"
#include "GAM/specif/PC/PC_OneTrame.h"

/* rand() goes into it twice for no other reason than to hide what it is */
static long gs_lSizeOfCDCheckFile = 62100495;
long g_lCDCheckSize = 0;
static FILE *gs_pCDCheckFile = NULL;
static char gs_szCDCheckFile[256];

/* _szName with _szExtension, from the hard disk or else from the CD; asks for the CD until it is there */
FILE *MNC_fn_pOpenFile(char *_szName, char *_szExtension)
{
    char szFileName[256];
    char szFileNameOnCD[516];
    FILE *pFile;

    fn_vEnterOneTrameCriticalSection();
    sprintf(szFileName, "%s%s", _szName, _szExtension);
    pFile = fopen(szFileName, "rb");
    if (pFile == NULL)
    {
        sprintf(szFileNameOnCD, "%s\\%s", g_szCDRomPath, szFileName);
        while ((pFile = fopen(szFileNameOnCD, "rb")) == NULL)
        {
            /* FIX(BUGS.md#83) */
            if (Erm_fn_iMessageBox("Please insert the CD", "Please insert the CD", MB_TOPMOST | MB_ICONEXCLAMATION | MB_RETRYCANCEL) == IDCANCEL)
                exit(-1);
        }
    }
    fn_vLeaveOneTrameCriticalSection();
    return pFile;
}

/* the names are written with every second letter one too high and the others one too low */
static void fn_vDecodeFileName(char *szName)
{
    long i;

    for (i = 0; szName[i] != 0; i++)
        szName[i] += (i & 1) ? 1 : -1;
}

/* The check of the original CDs: a file of the CD in the drive, chosen by chance, has to have at least the size it has there
 * (asked for by eFunc_PS2_MagicBox, FuncRay2.c). FALSE: neither CD is in the drive. */
int MNC_fn_bChooseCDCheckFile(void)
{
    long iRand;
    char *szVolumeName;

    szVolumeName = GAM_fn_szGetCDVolumeName();
    if (!stricmp(szVolumeName, "R3_CD2"))
    {
        iRand = rand() * 4 / RAND_MAX;
        switch (iRand)
        {
        case 0:
            strcpy(gs_szCDCheckFile, "whedpr]hossn/ajj");
            g_lCDCheckSize = 41473000 - C_lCDCheckOffset;
            break;
        case 1:
            strcpy(gs_szCDCheckFile, "whedpr]lfmv01-chl");
            g_lCDCheckSize = 32813501 - C_lCDCheckOffset;
            break;
        case 2:
            strcpy(gs_szCDCheckFile, "whedpr]rx`no60/ajj");
            g_lCDCheckSize = 33552702 - C_lCDCheckOffset;
            break;
        default:
            strcpy(gs_szCDCheckFile, "h`nde`u`cho[xnske[tnvme[e`u`/gts");
            g_lCDCheckSize = 509567428 - C_lCDCheckOffset;
            break;
        }
    }
    else if (!stricmp(szVolumeName, "R3_CD3"))
    {
        iRand = rand() * 6 / RAND_MAX;
        switch (iRand)
        {
        case 0:
            strcpy(gs_szCDCheckFile, "whedpr]ebbu13-chl");
            g_lCDCheckSize = 34074400 - C_lCDCheckOffset;
            break;
        case 1:
            strcpy(gs_szCDCheckFile, "whedpr]jo`7//ajj");
            g_lCDCheckSize = 37037601 - C_lCDCheckOffset;
            break;
        case 2:
            strcpy(gs_szCDCheckFile, "whedpr]lfmv11-chl");
            g_lCDCheckSize = 44109802 - C_lCDCheckOffset;
            break;
        case 3:
            strcpy(gs_szCDCheckFile, "whedpr]lfmv21-chl");
            g_lCDCheckSize = 76014903 - C_lCDCheckOffset;
            break;
        case 4:
            strcpy(gs_szCDCheckFile, "whedpr]lptos5w/ajj");
            g_lCDCheckSize = 7334204 - C_lCDCheckOffset;
            break;
        default:
            strcpy(gs_szCDCheckFile, "whedpr]nvssn/ajj");
            g_lCDCheckSize = 47760805 - C_lCDCheckOffset;
            break;
        }
    }
    else
        return 0;
    return 1;
}

void MNC_fn_vOpenCDCheckFile(void)
{
    char szName[256];

    fn_vDecodeFileName(gs_szCDCheckFile);
    gs_lSizeOfCDCheckFile = rand();
    gs_pCDCheckFile = fopen(gs_szCDCheckFile, "rb");
    if (gs_pCDCheckFile == NULL)
    {
        strcpy(szName, gs_szCDCheckFile);
        sprintf(gs_szCDCheckFile, "%s\\%s", g_szCDRomPath, szName);
        gs_pCDCheckFile = fopen(gs_szCDCheckFile, "rb");
        memset(szName, 0, 255);
    }
    memset(gs_szCDCheckFile, 0, 255);
}

long MNC_fn_lGetSizeOfCDCheckFile(void)
{
    if (gs_pCDCheckFile != NULL)
    {
        gs_lSizeOfCDCheckFile = rand();
        fseek(gs_pCDCheckFile, 0, SEEK_END);
        gs_lSizeOfCDCheckFile = ftell(gs_pCDCheckFile);
        fclose(gs_pCDCheckFile);
        gs_pCDCheckFile = NULL;
    }
    return gs_lSizeOfCDCheckFile;
}
