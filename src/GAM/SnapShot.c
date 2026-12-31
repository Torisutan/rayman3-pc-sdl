#include <io.h>
#include <stdio.h>
#include <string.h>
#include "DPT.h"
#include "GAM.h"
#include "TMP.h"
#include "HMU.h"
#include "FIL/Specif/PC_Pict.h"
#include "FIL/Specif/PC_ConcatFile.h"
#include "FIL/Specif/PC_File.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_Surface.h"
#include "GAM/specif/PC/LoadGame.h"

#define C_MaxSnapShot 100

long g_lCurrentSnapShot = -1;
long g_lLastSnapShot = -1;
unsigned long g_ulNextSnapShot;


void fn_vSaveSnapShot(void)
{
    char szFormat[4];
    struct FIL_tdstGF_ stGF;
    char szFileName[260];
    ACP_tdxBool bFree;

    stGF.ulWidth = g_stEngineStructure.a_stViewportAttr[4].dwWidth;
    stGF.ulHeight = g_stEngineStructure.a_stViewportAttr[4].dwHeight;
    stGF.ucNumberOfLod = 0;
    stGF.ucBytesPerPixel = 3;
    stGF.ulFormat = FIL_C_ulFormat888;
    stGF.p_ucBitMap = HMU_fn_p_vMalloc(stGF.ulWidth * stGF.ulHeight * 3, 1);
    GLD_bGetFrontBuffer(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[4], stGF.ulWidth, stGF.ulHeight, stGF.p_ucBitMap);

    bFree = 0;
    while (!bFree && g_ulNextSnapShot < 10000)
    {
        bFree = 1;
        sprintf(szFileName, "%s\\Snap%04lu.bmp", DPT_fn_szGetSnapShotFolder(), g_ulNextSnapShot);
        if (FIL_fn_bIsFileExist(szFileName))
            bFree = 0;
        sprintf(szFileName, "%s\\Snap%04lu.jpg", DPT_fn_szGetSnapShotFolder(), g_ulNextSnapShot);
        if (FIL_fn_bIsFileExist(szFileName))
            bFree = 0;
        sprintf(szFileName, "%s\\Snap%04lu.png", DPT_fn_szGetSnapShotFolder(), g_ulNextSnapShot);
        if (FIL_fn_bIsFileExist(szFileName))
            bFree = 0;
        sprintf(szFileName, "%s\\Snap%04lu.gf", DPT_fn_szGetSnapShotFolder(), g_ulNextSnapShot);
        if (FIL_fn_bIsFileExist(szFileName))
            bFree = 0;
        g_ulNextSnapShot++;
    }
    g_ulNextSnapShot--;

    strcpy(szFormat, "Bmp");
    GAM_fn_vReadUbiIniString("Rayman3", "SnapShotFormat", sizeof(szFormat), szFormat);
    sprintf(szFileName, "%s\\Snap%04lu.%s", DPT_fn_szGetSnapShotFolder(), g_ulNextSnapShot, szFormat);
    if (!_stricmp(szFormat, "Bmp"))
        FIL_fn_vSaveBMP(szFileName, &stGF);
    else if (!_stricmp(szFormat, "Jpg"))
        FIL_fn_vSaveJPG(szFileName, &stGF);
    else if (!_stricmp(szFormat, "Png"))
        FIL_fn_vSavePNG(szFileName, &stGF);
    else if (!_stricmp(szFormat, "Gf"))
        FIL_fn_vSaveGF(szFileName, &stGF);
    TMP_M_Free(stGF.p_ucBitMap);
}

int fn_bGetFreeSnapShotName(char *p_szLevelName, char *p_szSnapShotName)
{
    char szFileName[260];
    unsigned long i;

    for (i = 0; i < C_MaxSnapShot; i++)
    {
        sprintf(szFileName, "%s\\%s%02lu.bmp", DPT_fn_szGetSnapShotFolder(), p_szLevelName, i);
        if (!FIL_fn_bIsFileExist(szFileName))
        {
            sprintf(p_szSnapShotName, "%s%02lu", p_szLevelName, i);
            return 1;
        }
    }
    return 0;
}

long fn_lListSnapShots(void)
{
    char szFilter[260];
    struct _finddata_t stFindData;
    struct tdstFileEntry_ *p_stEntry;
    long hFind;
    long i;

    i = -1;
    g_bAlbumMustBeReloaded = 1;
    g_lLastSnapShot = -1;
    sprintf(szFilter, "%s\\*.%s", DPT_fn_szGetSnapShotFolder(), GLI_g_szSnapShotFormat);        /* FIX(BUGS.md#23) */
    hFind = _findfirst(szFilter, &stFindData);
    if (hFind != -1)
    {
        i = 0;
        p_stEntry = g_aFileEntryArray;
        while (1)
        {
            strncpy(p_stEntry->DateTime, stFindData.name, 25);
            g_lLastSnapShot++;
            if (_findnext(hFind, &stFindData))
                break;
            i++;
            if (i == C_MaxSnapShot)        /* FIX(BUGS.md#45) */
            {
                i = 0;
                p_stEntry = g_aFileEntryArray;
            }
            else
                p_stEntry++;
        }
        g_lLastSnapShot = (g_lLastSnapShot >= C_MaxSnapShot) ? C_MaxSnapShot - 1 : i;
    }
    if (g_lCurrentSnapShot == -1)
        g_lCurrentSnapShot = i;
    return i;
}

long fn_lGetPreviousSnapShot(char *p_szFileName, int bSame)
{
    if (g_lCurrentSnapShot != -1)
    {
        if (!bSame)
        {
            g_lCurrentSnapShot--;
            if (g_lCurrentSnapShot == -1)
                g_lCurrentSnapShot = g_lLastSnapShot;
        }
        sprintf(p_szFileName, "%s\\%s", DPT_fn_szGetSnapShotFolder(), g_aFileEntryArray[g_lCurrentSnapShot].DateTime);
        return g_lCurrentSnapShot;
    }
    return -1;
}

long fn_lGetNextSnapShot(char *p_szFileName, int bSame)
{
    long lCurrent;

    if (g_lCurrentSnapShot != -1)
    {
        if (!bSame)
        {
            g_lCurrentSnapShot++;
            if (g_lCurrentSnapShot > g_lLastSnapShot)
                g_lCurrentSnapShot = 0;
        }
        lCurrent = g_lCurrentSnapShot;
        sprintf(p_szFileName, "%s\\%s", DPT_fn_szGetSnapShotFolder(), g_aFileEntryArray[g_lCurrentSnapShot].DateTime);
        return lCurrent;
    }
    return -1;
}
