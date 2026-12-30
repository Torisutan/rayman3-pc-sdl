#include "SND/sndsampledata.hpp"

using namespace usnd;

const int usnd::sSampleFormat::ms_iFormatPcm = 1;
const int usnd::sSampleFormat::ms_iFormatAdpcm = 2;
const int usnd::sSampleFormat::ms_iFormatMpeg = 0x55;

usnd::CMpegChain::CMpegChain(CSrcFlow *po_Flow, const sSampleFormat &ro_Format, unsigned int uiNbSamples, unsigned int uiSkip)
    : m_uiNbSamples(uiNbSamples), m_uiSkip(uiSkip), m_uiStart(po_Flow->fv_uiGetPos()), m_oBuffer(ro_Format, SND_C_uiNbMpegFrameSamples, 2), m_oSkip(uiSkip), m_oBlocks(SND_C_uiNbMpegFrameSamples), m_oMpeg(po_Flow, ro_Format, uiNbSamples + uiSkip), m_poFlow(po_Flow)
{
    m_oBlocks.f_vConnect(&m_oSkip);
    m_oSkip.f_vConnect(&m_oBuffer);
    m_oBuffer.f_vConnect(&m_oMpeg);
}

void usnd::CBlockBox::fv_vConnectIn(CPulledBox *po_Source, unsigned int uiOutput, unsigned int uiInput)
{
    m_poSource = po_Source;
    m_uiSourceOutput = uiOutput;
}

void usnd::CBlockBox::fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End)
{
    unsigned int uiNbSamples = ro_Data.m_uiNbSamples;
    unsigned char *p_ucData = (unsigned char *)ro_Data.m_pvData;

    while (uiNbSamples > m_uiNbSamples)
    {
        CWaveBlock st_Data;

        st_Data.m_pvData = p_ucData;
        st_Data.m_uiNbSamples = m_uiNbSamples;
        st_Data.m_p_stFormat = ro_Data.m_p_stFormat;
        m_poSource->fv_vPull(st_Data, m_uiSourceOutput, pi_End);
        if (st_Data.m_uiNbSamples != m_uiNbSamples)
        {
            ro_Data.m_uiNbSamples += st_Data.m_uiNbSamples - uiNbSamples;
            return;
        }
        uiNbSamples -= m_uiNbSamples;
        p_ucData += m_uiNbSamples * ro_Data.m_p_stFormat->m_uwNbBlockBytes;
    }

    CWaveBlock st_Data;

    st_Data.m_pvData = p_ucData;
    st_Data.m_uiNbSamples = uiNbSamples;
    st_Data.m_p_stFormat = ro_Data.m_p_stFormat;
    m_poSource->fv_vPull(st_Data, m_uiSourceOutput, pi_End);
    if (st_Data.m_uiNbSamples != uiNbSamples)
        ro_Data.m_uiNbSamples += st_Data.m_uiNbSamples - uiNbSamples;
}

void usnd::CSkipBox::fv_vConnectIn(CPulledBox *po_Source, unsigned int uiOutput, unsigned int uiInput)
{
    m_poSource = po_Source;
    m_uiSourceOutput = uiOutput;
}

unsigned int usnd::CMpegChain::fv_uiSetPos(unsigned int uiPos)
{
    unsigned int uiNewPos = m_poFlow->fv_uiSetPos(m_uiStart + uiPos, CFlow::E_Begin) - m_uiStart;

    m_oBuffer.f_vUnknownReset();
    m_oSkip.f_vUnknownReset(m_uiSkip);
    m_oMpeg.f_vRestart(m_poFlow, m_uiNbSamples + m_uiSkip);
    return uiNewPos;
}

usnd::CMpegChain::~CMpegChain()
{
}

void usnd::CMpegChain::fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End)
{
    m_oBlocks.fv_vPull(ro_Data, uiOutput, pi_End);
}
