#include "SND/sndflow.hpp"

using namespace usnd;

usnd::CStdFileSrcFlow::CStdFileSrcFlow(void) : m_pFile(NULL)
{
}

usnd::CStdFileSrcFlow::~CStdFileSrcFlow()
{
    f_vClose();
}

bool usnd::CStdFileSrcFlow::f_bOpen(const char *czName)
{
    m_pFile = SND_fn_pOpenFile(czName, "rb");
    return m_pFile ? true : false;
}

unsigned int usnd::CStdFileSrcFlow::fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount)
{
    if (m_pFile && pv_Data)
        return SND_fn_uiReadFile(pv_Data, uiSize, uiCount, m_pFile);
    return 0;
}

void usnd::CStdFileSrcFlow::f_vClose(void)
{
    if (m_pFile)
    {
        SND_fn_iCloseFile(m_pFile);
        m_pFile = NULL;
    }
}

unsigned int usnd::CStdFileSrcFlow::fv_uiSetPos(int iOffset, ESEEKMODE e_Mode)
{
    if (!m_pFile)
        return 0;
    switch (e_Mode)
    {
    case E_Begin:
        return SND_fn_iSeekFile(m_pFile, iOffset, SEEK_SET);
    case E_End:
        return SND_fn_iSeekFile(m_pFile, iOffset, SEEK_END);
    case E_Current:
        return SND_fn_iSeekFile(m_pFile, iOffset, SEEK_CUR);
    }
    return 0;
}

unsigned int usnd::CStdFileSrcFlow::fv_uiGetPos(void)
{
    int iPos;

    if (!m_pFile)
        return 0;
    iPos = SND_fn_iGetFilePos(m_pFile);
    return iPos >= 0 ? iPos : 0;
}

bool usnd::CStdFileSrcFlow::fv_bIsEnd(void)
{
    if (m_pFile)
        return SND_fn_iIsEndOfFile(m_pFile) ? true : false;
    return false;
}
