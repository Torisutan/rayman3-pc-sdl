#include "SND/sndfilecache.hpp"

using namespace usnd;

usnd::CPartFileSrcFlow::CPartFileSrcFlow(const char *czName, unsigned int uiBegin, unsigned int uiSize)
    : m_poFile(fn_poOpenCachedFile(czName, "rb")), m_uiBegin(uiBegin), m_uiSize(uiSize), m_uiPos(0)
{
    if (m_poFile)
        m_poFile->f_uiSeek(uiBegin, SEEK_SET);
}

usnd::CPartFileSrcFlow::~CPartFileSrcFlow()
{
    if (m_poFile)
        fn_iCloseCachedFile(m_poFile);
}

unsigned int usnd::CPartFileSrcFlow::fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount)
{
    if (uiSize * uiCount + m_uiPos > m_uiSize)
        uiCount = (m_uiSize - m_uiPos) / uiSize;   /* FIX(BUGS.md#64) */

    unsigned int uiNbRead = m_poFile->f_uiRead(pv_Data, uiSize, uiCount);

    m_uiPos += uiNbRead * uiSize;
    return uiNbRead;
}

unsigned int usnd::CPartFileSrcFlow::fv_uiSetPos(int iOffset, ESEEKMODE e_Mode)
{
    switch (e_Mode)
    {
    case E_Begin:
        if (iOffset >= (int)m_uiSize || iOffset < 0)
            return m_uiPos;
        m_uiPos = m_poFile->f_uiSeek(m_uiBegin + iOffset, SEEK_SET) - m_uiBegin;
        break;
    case E_Current:
        if (m_uiPos + iOffset >= m_uiSize)
            return m_uiPos;
        m_uiPos = m_poFile->f_uiSeek(iOffset, SEEK_CUR) - m_uiBegin;
        break;
    case E_End:
        if (iOffset > 0)
            return m_uiPos;
        m_uiPos = m_poFile->f_uiSeek(m_uiSize + m_uiBegin + iOffset, SEEK_SET) - m_uiBegin;
        break;
    }
    return m_uiPos;
}

unsigned int usnd::CPartFileSrcFlow::fv_uiGetPos(void)
{
    return m_uiPos;
}

bool usnd::CPartFileSrcFlow::fv_bIsEnd(void)
{
    return m_uiPos >= m_uiSize;
}
