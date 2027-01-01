#ifndef SND_SNDPROGREF_HPP
#define SND_SNDPROGREF_HPP

#include <stddef.h>

/* An address in the memory of a sound program: its stack, its variables and the parameters of its calls. The compiled programs give it four bytes, and the
 * offsets stand in the code of the banks. With wider pointers a number stands there, which a table turns into the address; 0 is NULL. */
#if defined(_WIN64) || defined(__LP64__)

#define SND_M_ProgRef(T) usnd::CProgRef<T >

namespace usnd
{
class CProgRefTable
{
public:
    static unsigned int fs_uiGetRef(const void *pv_Address);
    static void *fs_pvGetAddress(unsigned int ui_Ref)
    {
        return ms_a_d_pvAddress[ui_Ref / E_ChunkSize][ui_Ref % E_ChunkSize];
    }

private:
    enum
    {
        E_ChunkSize = 4096,
        E_NbChunks = 4096
    };
    static void **ms_a_d_pvAddress[E_NbChunks];     /* a chunk never moves: an address is read without the mutex */
    static unsigned int *ms_d_uiHash;               /* references by their address, 0: free */
    static unsigned int ms_uiHashSize, ms_uiNbRefs;
};

/* the default constructor does nothing: it stands in unions and in memory nobody constructs */
template <class T> class CProgRef
{
public:
    CProgRef() = default;
    CProgRef(T *p_oValue) { *this = p_oValue; }
    CProgRef<T> &operator=(T *p_oValue) { m_uiRef = p_oValue ? CProgRefTable::fs_uiGetRef((const void *)p_oValue) : 0; return *this; }
    operator T *() const { return m_uiRef ? (T *)CProgRefTable::fs_pvGetAddress(m_uiRef) : NULL; }
    template <class U> explicit operator U *() const { return (U *)(T *)*this; }
    T *operator->() const { return *this; }

private:
    unsigned int m_uiRef;
};
}

#else

#define SND_M_ProgRef(T) T *

#endif

#endif
