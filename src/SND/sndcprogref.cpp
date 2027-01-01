#include "SND/sndprogref.hpp"
#include "SND/sndthread.hpp"
#include "SND/sstring.hpp"
extern "C"
{
#include "ERM.h"
}

using namespace usnd;

#if defined(_WIN64) || defined(__LP64__)

void       **usnd::CProgRefTable::ms_a_d_pvAddress[E_NbChunks];
unsigned int *usnd::CProgRefTable::ms_d_uiHash;
unsigned int  usnd::CProgRefTable::ms_uiHashSize;
unsigned int  usnd::CProgRefTable::ms_uiNbRefs = 1;     /* 0 is NULL */

static CMutex gs_oMutex;

static unsigned int fn_uiHash(const void *pv_Address)
{
    return (unsigned int)(((unsigned long long)(size_t)pv_Address * 0x9E3779B97F4A7C15ull) >> 32);
}

/* the same address always gets the same number: programs compare them. Addresses are not forgotten, memory that is used again brings no new ones */
unsigned int usnd::CProgRefTable::fs_uiGetRef(const void *pv_Address)
{
    CMutexUser   o_User(gs_oMutex);
    unsigned int ui, uiRef;

    if (ms_uiNbRefs * 2 >= ms_uiHashSize)
    {
        usnd_free(ms_d_uiHash);
        ms_uiHashSize = ms_uiHashSize ? ms_uiHashSize * 2 : 1024;
        ms_d_uiHash = (unsigned int *)usnd_malloc(ms_uiHashSize * sizeof(*ms_d_uiHash));
        usnd_memset(ms_d_uiHash, 0, ms_uiHashSize * sizeof(*ms_d_uiHash));
        for (uiRef = 1; uiRef < ms_uiNbRefs; uiRef++)
        {
            for (ui = fn_uiHash(fs_pvGetAddress(uiRef)); ms_d_uiHash[ui & (ms_uiHashSize - 1)]; ui++)
                ;
            ms_d_uiHash[ui & (ms_uiHashSize - 1)] = uiRef;
        }
    }
    for (ui = fn_uiHash(pv_Address); (uiRef = ms_d_uiHash[ui & (ms_uiHashSize - 1)]) != 0; ui++)
    {
        if (fs_pvGetAddress(uiRef) == pv_Address)
            return uiRef;
    }
    if (ms_uiNbRefs == E_ChunkSize * E_NbChunks)
        Erm_fn_vShowError("error", "too many addresses in sound programs");
    if (!ms_a_d_pvAddress[ms_uiNbRefs / E_ChunkSize])
        ms_a_d_pvAddress[ms_uiNbRefs / E_ChunkSize] = (void **)usnd_malloc(E_ChunkSize * sizeof(void *));
    ms_a_d_pvAddress[ms_uiNbRefs / E_ChunkSize][ms_uiNbRefs % E_ChunkSize] = (void *)pv_Address;
    ms_d_uiHash[ui & (ms_uiHashSize - 1)] = ms_uiNbRefs;
    return ms_uiNbRefs++;
}

#endif
