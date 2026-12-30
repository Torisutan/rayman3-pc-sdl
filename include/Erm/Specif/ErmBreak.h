#ifndef __ERM_SPECIF_ERMBREAK_H__
#define __ERM_SPECIF_ERMBREAK_H__

/* stops in the debugger */
#if defined(_MSC_VER) && _MSC_VER < 1300
#define Erm_M_vBreak() { __asm int 3 }
#elif defined(_MSC_VER)
#define Erm_M_vBreak() __debugbreak()
#else
#define Erm_M_vBreak() __builtin_trap()
#endif

#endif
