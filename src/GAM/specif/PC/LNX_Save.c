#include <stddef.h>
#include <sys/statvfs.h>
#include "GAM/GamSave2.h"

int SAV2_fn_bIsEnoughSpaceOnDisk(char* p_szPath, unsigned long ulSize)
{
    struct statvfs stDisk;

    return p_szPath != NULL && statvfs(p_szPath, &stDisk) == 0 && (unsigned long long)stDisk.f_bavail * stDisk.f_frsize >= ulSize;
}
