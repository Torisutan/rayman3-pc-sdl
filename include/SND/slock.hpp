#ifndef SND_SLOCK_HPP
#define SND_SLOCK_HPP

extern "C" void usnd_vDeleteCritSect(void *pvCritSect);

namespace usnd
{
class CLockitMgr
{
public:
    CLockitMgr(void) : m_pvCritSect(0) {}
    ~CLockitMgr()
    {
        if (m_pvCritSect)
            usnd_vDeleteCritSect(m_pvCritSect);
    }
    void *f_pvGetCritSect(void);
    void *m_pvCritSect;
};

class _Lockit
{
public:
    _Lockit(void);
    ~_Lockit();
};
}

#endif
