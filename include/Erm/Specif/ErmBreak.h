#ifndef __ERM_SPECIF_ERMBREAK_H__
#define __ERM_SPECIF_ERMBREAK_H__

/* stops in the debugger */
#ifdef _MSC_VER
#define Erm_M_vBreak() __debugbreak()
#else
#define Erm_M_vBreak() __builtin_trap()
#endif

#endif
