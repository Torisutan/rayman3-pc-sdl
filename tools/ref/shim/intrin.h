/* The intrinsics the sources use, for the original's compiler, which has none. In front of every file (/FI in link.py). */
#ifndef __SHIM_INTRIN_H__
#define __SHIM_INTRIN_H__

#define __debugbreak() { __asm int 3 }

#pragma warning(disable:4035)
static __inline unsigned __int64 __rdtsc(void)
{
    __asm rdtsc
}
#pragma warning(default:4035)

#endif
