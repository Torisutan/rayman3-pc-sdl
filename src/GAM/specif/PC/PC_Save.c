#include <windows.h>
#include "GAM/GamSave2.h"

int SAV2_fn_bIsEnoughSpaceOnDisk(char* p_szPath, unsigned long ulSize)
{
    ULARGE_INTEGER stFree;

    return p_szPath != NULL && GetDiskFreeSpaceExA(p_szPath, &stFree, NULL, NULL) && stFree.QuadPart >= ulSize;
}
