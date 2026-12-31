/* initest.c : FIL/FIL_Ini.c against the profile functions of Windows, on settings files made by chance: values and numbers read, and the
 * file after writing (where a new key stands between blank lines does not count).
 *
 *   cl /nologo /W3 /O2 /D_CRT_SECURE_NO_WARNINGS /Iinclude tests\initest.c src\FIL\FIL_Ini.c /Fe:build\initest.exe /Fo:build\ && build\initest.exe
 */
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "FIL/FIL_Ini.h"

static unsigned int gs_uiSeed = 1;

static int fn_iRandom(int iNb)
{
    gs_uiSeed = gs_uiSeed * 214013 + 2531011;
    return (int)((gs_uiSeed >> 16) & 0x7FFF) % iNb;
}

static const char *gs_a_szName[] = { "Rayman3", "rayman3", "Rayman Arena", "TnL", "tnl", "Video_BPP", "GLI_Mode", "Language" };
static const char *gs_a_szValue[] = { "", "1", "-1", "0032", "+7", "12abc", "abc", " 5", "0x10", "99999999999", "\"quoted\"", "'one'", "\"", "\" in \"", "a = b", "1 - 640 x 480 x 16", "Fran\xE7" "ais", "x ; y", "4294967295", "-", "a\tb", "12 34" };
static const char *gs_a_szBlank[] = { "", "", "", " ", "  ", "\t" };
#define M_szAny(a) a[fn_iRandom(sizeof(a) / sizeof(a[0]))]

static int fn_iMakeFile(char *szText)
{
    char *p = szText;
    int   i, iNb = fn_iRandom(14);

    *p = 0;
    for (i = 0; i < iNb; i++)
    {
        switch (fn_iRandom(8))
        {
        case 0:
        case 1:
            p += sprintf(p, "[%s%s%s]", M_szAny(gs_a_szBlank), M_szAny(gs_a_szName), M_szAny(gs_a_szBlank));
            break;
        case 2:
            p += sprintf(p, "%s", fn_iRandom(2) ? "" : fn_iRandom(2) ? "; TnL=3" : "nothing");
            break;
        default:
            p += sprintf(p, "%s%s%s=%s%s", M_szAny(gs_a_szName), M_szAny(gs_a_szBlank), "", M_szAny(gs_a_szBlank), M_szAny(gs_a_szValue));
            break;
        }
        if (i < iNb - 1 || fn_iRandom(3))
            p += sprintf(p, "%s", fn_iRandom(5) ? "\r\n" : "\n");
    }
    return (int)(p - szText);
}

static void fn_vSave(const char *szName, const char *p_cText, int iSize)
{
    FILE *fp = fopen(szName, "wb");

    fwrite(p_cText, 1, iSize, fp);
    fclose(fp);
}

/* without blank lines */
static int fn_iLoad(const char *szName, char *p_cText, int iMax)
{
    FILE *fp = fopen(szName, "rb");
    int   iSize = 0;

    if (fp)
    {
        int c, cBefore = '\n';

        while (iSize < iMax && (c = fgetc(fp)) != EOF)
        {
            if (cBefore == '\n' && (c == '\r' || c == '\n'))
                continue;
            p_cText[iSize++] = (char)c;
            cBefore = c;
        }
        fclose(fp);
    }
    return iSize;
}

int main(int argc, char **argv)
{
    static char szText[8192], a_cOurs[16384], a_cWindows[16384];
    char  szA[MAX_PATH], szB[MAX_PATH], szOurs[256], szWindows[256];
    int   iTest, iBad = 0, iNbTests = argc > 1 ? atoi(argv[1]) : 3000;
    DWORD dwStart = GetTickCount();

    GetFullPathName("build\\initest_a.ini", sizeof(szA), szA, NULL);
    GetFullPathName("build\\initest_b.ini", sizeof(szB), szB, NULL);
    for (iTest = 0; iTest < iNbTests; iTest++)
    {
        const char *szSection = M_szAny(gs_a_szName), *szKey = M_szAny(gs_a_szName), *szValue = M_szAny(gs_a_szValue), *szDefault = M_szAny(gs_a_szValue);
        int   iSize = fn_iMakeFile(szText), iOurs, iWindows;
        DWORD dwSize = fn_iRandom(3) ? 255 : 1 + fn_iRandom(12);
        unsigned long ulOurs, ulWindows;
        const char *szWhat = NULL;

        fn_vSave(szA, szText, iSize);
        fn_vSave(szB, szText, iSize);
        ulOurs = FIL_fn_ulGetProfileString(szSection, szKey, szDefault, szOurs, dwSize, szA);
        ulWindows = GetPrivateProfileStringA(szSection, szKey, szDefault, szWindows, dwSize, szB);
        if (ulOurs != ulWindows || strcmp(szOurs, szWindows))
            szWhat = "string";
        iOurs = FIL_fn_lGetProfileInt(szSection, szKey, -3, szA);
        iWindows = GetPrivateProfileIntA(szSection, szKey, -3, szB);
        if (!szWhat && iOurs != iWindows)
        {
            szWhat = "number";
            sprintf(szOurs, "%d", iOurs);
            sprintf(szWindows, "%d", iWindows);
        }
        if (!szWhat)
        {
            FIL_fn_bWriteProfileString(szSection, szKey, szValue, szA);
            WritePrivateProfileStringA(szSection, szKey, szValue, szB);
            iOurs = fn_iLoad(szA, a_cOurs, sizeof(a_cOurs));
            iWindows = fn_iLoad(szB, a_cWindows, sizeof(a_cWindows));
            if (iOurs != iWindows || memcmp(a_cOurs, a_cWindows, iOurs))
            {
                szWhat = "file";
                sprintf(szOurs, "%d bytes", iOurs);
                sprintf(szWindows, "%d bytes, value [%s]", iWindows, szValue);
                if (iBad < 12)
                    printf("--- before\n%.*s\n--- ours\n%.*s\n--- Windows\n%.*s\n---\n", iSize, szText, iOurs, a_cOurs, iWindows, a_cWindows);
            }
        }
        if (szWhat && ++iBad <= 12)
            printf("%d: %s of [%s] %s: ours [%s], Windows [%s]\n", iTest, szWhat, szSection, szKey, szOurs, szWindows);
    }
    remove(szA);
    remove(szB);
    printf("%d of %d differ, %lu ms\n", iBad, iNbTests, GetTickCount() - dwStart);
    return iBad != 0;
}
