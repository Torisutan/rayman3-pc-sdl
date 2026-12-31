#include "SND/sndsampledata.hpp"

using namespace usnd;

usnd::CBufferBox::CBufferBox(const sSampleFormat &ro_Format, unsigned int uiNbSamples, unsigned int uiNbBlocks)
    : m_uiSourceOutput(C_uiNoOutput), m_uiNbSamples(uiNbSamples), m_uiNbBlocks(uiNbBlocks), m_p_ucBuffer(NULL), m_p_ucEnd(NULL), m_p_ucRead(NULL),
      m_p_ucWrite(NULL), m_uiNbBytes(0), m_bEnd(false), m_oFormat(ro_Format), m_poSource(NULL)
{
    unsigned int uiSize = m_oFormat.m_uwNbBlockBytes * uiNbSamples * uiNbBlocks;

    m_p_ucBuffer = (unsigned char *)usnd_malloc(uiSize);
    m_p_ucEnd = m_p_ucBuffer + uiSize;
    m_p_ucRead = m_p_ucBuffer;
    m_p_ucWrite = m_p_ucBuffer;
}

usnd::CBufferBox::~CBufferBox()
{
    usnd_free(m_p_ucBuffer);
}

void usnd::CBufferBox::f_vReadFromBuffer(CWaveBlock &ro_Data, unsigned int uiSize)
{
    unsigned int uiRest = m_p_ucEnd - m_p_ucRead;

    if (uiRest > uiSize)
    {
        usnd_memcpy(ro_Data.m_pvData, m_p_ucRead, uiSize);
        m_p_ucRead += uiSize;
        m_uiNbBytes -= uiSize;
    }
    else
    {
        usnd_memcpy(ro_Data.m_pvData, m_p_ucRead, uiRest);
        usnd_memcpy((unsigned char *)ro_Data.m_pvData + uiRest, m_p_ucBuffer, uiSize - uiRest);
        m_p_ucRead = m_p_ucBuffer + (uiSize - uiRest);
        m_uiNbBytes -= uiSize;
    }
}

bool usnd::CBufferBox::f_bFillBlock(void)
{
    int iEnd = E_PullMore;
    CWaveBlock st_Data;

    st_Data.m_pvData = m_p_ucWrite;
    st_Data.m_uiNbSamples = m_uiNbSamples;
    st_Data.m_p_stFormat = &m_oFormat;
    m_poSource->fv_vPull(st_Data, m_uiSourceOutput, &iEnd);
    m_uiNbBytes += st_Data.m_p_stFormat->m_uwNbBlockBytes * st_Data.m_uiNbSamples;
    m_p_ucWrite += st_Data.m_p_stFormat->m_uwNbBlockBytes * st_Data.m_uiNbSamples;
    if (m_p_ucWrite == m_p_ucEnd)
        m_p_ucWrite = m_p_ucBuffer;
    return iEnd == E_PullEnd;
}

void usnd::CBufferBox::fv_vConnectIn(CPulledBox *po_Source, unsigned int uiOutput, unsigned int uiInput)
{
    m_poSource = po_Source;
    m_uiSourceOutput = uiOutput;
}

void usnd::CBufferBox::fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End)
{
    unsigned int uiSize = ro_Data.m_p_stFormat->m_uwNbBlockBytes * ro_Data.m_uiNbSamples;

    while (!m_bEnd && m_uiNbBytes < (m_uiNbBlocks - 1) * m_oFormat.m_uwNbBlockBytes * m_uiNbSamples)
        m_bEnd = f_bFillBlock();
    if (m_uiNbBytes >= uiSize)
    {
        f_vReadFromBuffer(ro_Data, uiSize);
        if (pi_End)
            *pi_End = E_PullMore;
    }
    else
    {
        ro_Data.m_uiNbSamples = m_uiNbBytes / m_oFormat.m_uwNbBlockBytes;
        f_vReadFromBuffer(ro_Data, m_uiNbBytes);
        if (pi_End)
            *pi_End = m_bEnd ? E_PullEnd : E_PullMore;
    }
}
