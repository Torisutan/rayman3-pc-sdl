#include <string.h>
#include "SND/smap.hpp"

extern "C"
{
#include "HMU/Scr/HMU_Mem.h"
}

extern "C" void *usnd_memcpy(void *pv_Dest, const void *pv_Src, unsigned int uiSize)
{
    return memcpy(pv_Dest, pv_Src, uiSize);
}

extern "C" void *usnd_memset(void *pv_Dest, int iValue, unsigned int uiSize)
{
    return memset(pv_Dest, iValue & 0xFF, uiSize);
}

extern "C" int usnd_memcmp(const void *pv_A, const void *pv_B, unsigned int uiSize)
{
    return memcmp(pv_A, pv_B, uiSize);
}

extern "C" void *usnd_memmove(void *pv_Dest, const void *pv_Src, unsigned int uiSize)
{
    return memmove(pv_Dest, pv_Src, uiSize);
}

extern "C" void *usnd_malloc(unsigned int uiSize)
{
    return HMU_fn_pvSndMalloc(uiSize);
}

extern "C" void usnd_free(void *pvPtr)
{
    HMU_fn_vSndFree(&pvPtr);
}

extern "C" void *usnd_realloc(void *pvPtr, unsigned int uiSize)
{
    return HMU_fn_pvSndRealloc(pvPtr, uiSize);
}
