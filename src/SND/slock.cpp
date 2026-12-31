#include "SND/sndflow.hpp"
#include "SND/sndthread.hpp"
#include "SND/slock.hpp"

using namespace usnd;

unsigned int usnd::CLockitMgr::f_uiGetCritSect(void)
{
    if (!m_uiCritSect)
        m_uiCritSect = usnd_uiCreateCritSect();
    return m_uiCritSect;
}

static CLockitMgr oLockitMgr;

usnd::_Lockit::_Lockit(void)
{
    usnd_vEnterCritSect(oLockitMgr.f_uiGetCritSect());
}

usnd::_Lockit::~_Lockit()
{
    usnd_vLeaveCritSect(oLockitMgr.f_uiGetCritSect());
}
