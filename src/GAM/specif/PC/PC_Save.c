#include <windows.h>
#include "GAM/GamSave2.h"

BOOL SAV2_fn_bIsEnoughSpaceOnDisk(char* p_szPath, unsigned long ulSize)
{
    BOOL bOk = FALSE;

    if (p_szPath != NULL)
    {
        if (GetProcAddress(GetModuleHandle("kernel32.dll"), "GetDiskFreeSpaceExA"))
        {
            ULARGE_INTEGER stFree;
            ULARGE_INTEGER stTotalFree;
            ULARGE_INTEGER stTotal;

            if (GetDiskFreeSpaceEx(p_szPath, &stFree, &stTotal, &stTotalFree) && stFree.QuadPart >= ulSize)
                bOk = TRUE;
        }
        else
        {
            char szRoot[4] = "x:\\";
            DWORD ulSectors;
            DWORD ulBytes;
            DWORD ulFree;
            DWORD ulTotal;

            szRoot[0] = *p_szPath;
            if (GetDiskFreeSpace(szRoot, &ulSectors, &ulBytes, &ulFree, &ulTotal) && ulSectors * ulBytes * ulFree >= ulSize)
                bOk = TRUE;
        }
    }
    return bOk;
}
