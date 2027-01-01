/* picttest.c : photos as PNG and JPEG, written by src/FIL/Specif/sdl_PictLib.c and read again (tools/picttest.py) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "FIL.h"
#include "HMU.h"
#include "FIL/Specif/PC_Pict.h"
#include "FIL/Specif/PC_ConcatFile.h"

void *HMU_fn_p_vMalloc(unsigned int u32Size, ACP_tdxBool bTempMalloc) { return malloc(u32Size); }
void HMU_fn_vFree(void **d_p_vBlock, ACP_tdxBool bTempMalloc) { free(*d_p_vBlock); }
FILE *FIL_fn_p_stOpen(const char *szPath, const char *szMode) { return fopen(szPath, szMode); }
unsigned char FIL_fn_bValidatePath(char *_p_szStartPath, char *_p_szFileName) { return 1; }
void FIL_fn_vSwapRedAndBlue(struct FIL_tdstGF_ *p_stGF)     /* as in PC_File.c */
{
    unsigned long i;

    for (i = 0; p_stGF->ucBytesPerPixel == 3 && i < p_stGF->ulWidth * p_stGF->ulHeight; i++)
    {
        unsigned char ucTemp = p_stGF->p_ucBitMap[i * 3];

        p_stGF->p_ucBitMap[i * 3] = p_stGF->p_ucBitMap[i * 3 + 2];
        p_stGF->p_ucBitMap[i * 3 + 2] = ucTemp;
    }
}

static int gs_iBad;
static void fn_vCheck(const char *szWhat, long lIs, long lMin, long lMax)
{
    if (lIs < lMin || lIs > lMax)
    {
        printf("%s: %ld instead of %ld to %ld\n", szWhat, lIs, lMin, lMax);
        gs_iBad++;
    }
}

static unsigned int fn_uiHash(const unsigned char *p, unsigned long ulSize)
{
    unsigned int uiHash = 2166136261u;

    while (ulSize--)
        uiHash = (uiHash ^ *p++) * 16777619u;
    return uiHash;
}

/* highest difference of two pictures, -1: not the same kind */
static long fn_lCompare(const struct FIL_tdstGF_ *p, const struct FIL_tdstGF_ *q)
{
    unsigned long i;
    long lWorst = 0;

    if (q->p_ucBitMap == NULL || p->ulWidth != q->ulWidth || p->ulHeight != q->ulHeight || p->ucBytesPerPixel != q->ucBytesPerPixel || p->ulFormat != q->ulFormat)
        return -1;
    for (i = 0; i < p->ulWidth * p->ulHeight * p->ucBytesPerPixel; i++)
        if (abs(p->p_ucBitMap[i] - q->p_ucBitMap[i]) > lWorst)
            lWorst = abs(p->p_ucBitMap[i] - q->p_ucBitMap[i]);
    return lWorst;
}

int main(void)
{
    static const unsigned long a3_ulWidth[3] = { 512, 639, 17 };
    struct FIL_tdstGF_ stGF, stRead;
    unsigned char *p_ucCopy;
    unsigned long i, x, y, ulSize;
    int iBytes;
    FILE *pFile;

    for (i = 0; i < 3; i++)
        for (iBytes = 3; iBytes <= 4; iBytes++)
        {
            memset(&stGF, 0, sizeof(stGF));
            stGF.ulWidth = a3_ulWidth[i];
            stGF.ulHeight = 120 + i;
            stGF.ucBytesPerPixel = (unsigned char)iBytes;
            stGF.ulFormat = iBytes == 3 ? FIL_C_ulFormat888 : FIL_C_ulFormat8888;
            ulSize = stGF.ulWidth * stGF.ulHeight * iBytes;
            stGF.p_ucBitMap = malloc(ulSize);
            p_ucCopy = malloc(ulSize);
            for (y = 0; y < stGF.ulHeight; y++)         /* blue from left to right, green from top to bottom, red both */
                for (x = 0; x < stGF.ulWidth; x++)
                {
                    unsigned char *p = stGF.p_ucBitMap + (y * stGF.ulWidth + x) * iBytes;

                    p[0] = (unsigned char)(x * 255 / stGF.ulWidth);
                    p[1] = (unsigned char)(y * 255 / stGF.ulHeight);
                    p[2] = (unsigned char)((x + y) * 200 / (stGF.ulWidth + stGF.ulHeight));
                    if (iBytes == 4)
                        p[3] = (unsigned char)(x ^ y);
                }
            memcpy(p_ucCopy, stGF.p_ucBitMap, ulSize);
            FIL_fn_vSavePNG("picttest.png", &stGF);
            FIL_fn_vLoadPNG(NULL, "picttest.png", &stRead);
            fn_vCheck("PNG", fn_lCompare(&stGF, &stRead), 0, 0);
            free(stRead.p_ucBitMap);
            if (iBytes == 3)
            {
                FIL_fn_vSaveJPG("picttest.jpg", &stGF);
                FIL_fn_vLoadJPG("", "picttest.jpg", &stRead);
                fn_vCheck("JPEG", fn_lCompare(&stGF, &stRead), 1, 40);
                if (getenv("PICTTEST_HASH") && stRead.p_ucBitMap && (pFile = fopen("picttest.jpg", "rb")) != NULL)
                {
                    unsigned char *p_ucFile = malloc(1 << 20);
                    unsigned long ulFile = (unsigned long)fread(p_ucFile, 1, 1 << 20, pFile);

                    fclose(pFile);
                    printf("%lu wide: file %lu bytes %08x, read again %08x\n", stGF.ulWidth, ulFile, fn_uiHash(p_ucFile, ulFile), fn_uiHash(stRead.p_ucBitMap, ulSize));
                    free(p_ucFile);
                }
                free(stRead.p_ucBitMap);
            }
            fn_vCheck("the picture itself is as before", memcmp(p_ucCopy, stGF.p_ucBitMap, ulSize), 0, 0);
            free(p_ucCopy);
            free(stGF.p_ucBitMap);
        }
    FIL_fn_vLoadJPG(NULL, "picttest.png", &stRead);
    fn_vCheck("a PNG is no JPEG", stRead.p_ucBitMap != NULL, 0, 0);
    FIL_fn_vLoadPNG(NULL, "picttest.jpg", &stRead);
    fn_vCheck("a JPEG is no PNG", stRead.p_ucBitMap != NULL, 0, 0);
    FIL_fn_vLoadPNG(NULL, "picttest.none", &stRead);
    fn_vCheck("no file", stRead.p_ucBitMap != NULL, 0, 0);
    remove("picttest.png");
    remove("picttest.jpg");
    printf("picttest: %d wrong\n", gs_iBad);
    return gs_iBad != 0;
}
