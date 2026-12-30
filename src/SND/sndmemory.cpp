#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "SND/smap.hpp"

extern "C" void *HMU_fn_pvSndMalloc(unsigned long ulSize);
extern "C" void HMU_fn_vSndFree(void **p_pvPtr);
extern "C" void *HMU_fn_pvSndRealloc(void *pvPtr, unsigned int uiSize);

void fn_vShowSoundError(const char *czMessage, const char *czFile, int iLine)
{
    char cz_Title[512];

    sprintf(cz_Title, "Error detected in file %s at line %d\r\n", czFile, iLine);
    MessageBox(NULL, cz_Title, czMessage, MB_OKCANCEL);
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
