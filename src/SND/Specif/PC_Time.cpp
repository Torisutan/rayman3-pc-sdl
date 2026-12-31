#include <windows.h>
#include "SND/Specif/PC_Time.hpp"
#if defined(_MSC_VER) && _MSC_VER >= 1300
#include <intrin.h>
#endif

unsigned __int64 SND_fn_ui64GetCycles(void)
{
#if defined(_MSC_VER) && _MSC_VER < 1300
    unsigned int a2_uiCycles[2];

    __asm rdtsc
    __asm mov a2_uiCycles[0], eax
    __asm mov a2_uiCycles[4], edx
    return *(unsigned __int64 *)a2_uiCycles;
#elif defined(_MSC_VER)
    return __rdtsc();
#else
    return __builtin_ia32_rdtsc();
#endif
}

unsigned __int64 SND_fn_ui64GetSystemTime(void)
{
    FILETIME st_Time;

    GetSystemTimeAsFileTime(&st_Time);
    return ((unsigned __int64)st_Time.dwHighDateTime << 32) | st_Time.dwLowDateTime;
}
