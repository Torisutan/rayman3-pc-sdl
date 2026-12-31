/* pathtest.cpp : usnd_uiComputeAbsolutePath (SND/sndpath.cpp) against the functions of Windows the original uses.
 * One difference is wanted: where ".." leaves a relative path empty, Windows goes on from the root of the drive ("\\x.wav").
 *
 *   cl /nologo /O2 /EHsc /Iinclude tests\pathtest.cpp src\SND\sndpath.cpp shlwapi.lib /Fe:build\pathtest.exe /Fo:build\ && build\pathtest.exe
 */
#include <windows.h>
#include <shlwapi.h>
#include <stdio.h>
#include <string.h>
#include "SND/sndpath.hpp"

static int fn_iOriginal(const char *czFrom, const char *czRelative, char *czResult)
{
    char cz_Path[MAX_PATH], cz_Copy[MAX_PATH];

    strcpy(cz_Path, czFrom);
    if (!PathRemoveFileSpecA(cz_Path))
        return 0;
    PathAddBackslashA(cz_Path);
    if (!PathAppendA(cz_Path, czRelative))
        return 0;
    strcpy(cz_Copy, cz_Path);
    if (!PathCanonicalizeA(cz_Path, cz_Copy))
        return 0;
    strcpy(czResult, cz_Path);
    return 1;
}

int main(void)
{
    static const char *a_czFrom[] = { "C:\\Games\\Rayman3\\Gamedatabin\\Sound\\bank.hxc", "C:\\bank.bnh", "Gamedatabin\\Sound\\bank.bnh", "Sound\\bank.bnh", "bank.bnh", "C:\\a b\\c.d\\e" };
    static const char *a_czRelative[] = { "x.wav", "..\\x.wav", ".\\x.wav", "..\\..\\wav\\x.wav", "..\\..\\..\\..\\..\\..\\x.wav", "wav\\..\\x.wav", "wav\\.\\y\\x.wav", "\\x.wav",
                                          "D:\\sound\\x.wav", "D:\\sound\\..\\x.wav", "wav\\y\\..\\..\\x.wav", "..x.wav", "x..wav", "wav\\...\\x.wav" };
    int i, j, iBad = 0, iNb = 0;

    for (i = 0; i < sizeof(a_czFrom) / sizeof(a_czFrom[0]); i++)
        for (j = 0; j < sizeof(a_czRelative) / sizeof(a_czRelative[0]); j++)
        {
            char cz_Ours[520] = "", cz_Windows[MAX_PATH] = "";
            int  iOurs = usnd::usnd_uiComputeAbsolutePath(a_czFrom[i], a_czRelative[j], cz_Ours, 255);
            int  iWindows = fn_iOriginal(a_czFrom[i], a_czRelative[j], cz_Windows);

            iNb++;
            if (iOurs != iWindows || strcmp(cz_Ours, cz_Windows + (a_czFrom[i][1] != ':' && cz_Windows[0] == '\\')))
            {
                iBad++;
                printf("%s + %s: ours %d [%s], Windows %d [%s]\n", a_czFrom[i], a_czRelative[j], iOurs, cz_Ours, iWindows, cz_Windows);
            }
        }
    printf("%d of %d differ\n", iBad, iNb);
    return iBad != 0;
}
