#include <stddef.h>
#include <sys/statvfs.h>
#include "GAM/GamSave2.h"
#include "FIL/Specif/path.h"

int SAV2_fn_bIsEnoughSpaceOnDisk(char* p_szPath, unsigned long ulSize)
{
    char szSystem[FIL_C_lMaxSystemPath];
    struct statvfs stDisk;

    return p_szPath != NULL && statvfs(FIL_fn_szGetSystemPath(p_szPath, szSystem), &stDisk) == 0 && (unsigned long long)stDisk.f_bavail * stDisk.f_frsize >= ulSize;
}
