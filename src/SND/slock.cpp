#include "SND/sndflow.hpp"
#include "SND/sndthread.hpp"
#include "SND/slock.hpp"

using namespace usnd;

void *usnd::CLockitMgr::f_pvGetCritSect(void)
{
    if (!m_pvCritSect)
        m_pvCritSect = usnd_pvCreateCritSect();
    return m_pvCritSect;
}

static CLockitMgr oLockitMgr;

usnd::_Lockit::_Lockit(void)
{
    usnd_vEnterCritSect(oLockitMgr.f_pvGetCritSect());
}

usnd::_Lockit::~_Lockit()
{
    usnd_vLeaveCritSect(oLockitMgr.f_pvGetCritSect());
}
