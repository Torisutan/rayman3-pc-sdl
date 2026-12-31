#include <windows.h>
#include "SND/Specif/PC_Time.hpp"
#ifdef _MSC_VER
#include <intrin.h>
#else
#define __rdtsc() __builtin_ia32_rdtsc()
#endif

unsigned __int64 SND_fn_ui64GetCycles(void)
{
    return __rdtsc();
}

unsigned __int64 SND_fn_ui64GetSystemTime(void)
{
    FILETIME st_Time;

    GetSystemTimeAsFileTime(&st_Time);
    return ((unsigned __int64)st_Time.dwHighDateTime << 32) | st_Time.dwLowDateTime;
}
