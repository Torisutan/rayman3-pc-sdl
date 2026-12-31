#include "SND/sndsampledata.hpp"

using namespace usnd;

usnd::CMpegFlowInput::CMpegFlowInput(CSrcFlow *po_Flow)
{
    m_poFlow = po_Flow;
}

unsigned int usnd::CMpegFlowInput::fv_uiRead(void *pv_Data, unsigned int uiSize)
{
    return m_poFlow->fv_uiRead(pv_Data, 1, uiSize) ? uiSize : 0;
}

usnd::CMpegBox::CMpegBox(CSrcFlow *po_Flow, const sSampleFormat &ro_Format, unsigned int uiNbSamples)
    : m_poDecoder(NULL), m_poReader(NULL), m_uiNbSamples(uiNbSamples), m_uiPos(0)
{
    m_poDecoder = new CMpegDecoder;
    m_poReader = new CMpegFlowInput(po_Flow);
    if (!m_poDecoder->f_bOpenStream(m_poReader, uiNbSamples))
    {
        delete m_poDecoder;
        m_poDecoder = NULL;
    }
}

usnd::CMpegBox::~CMpegBox()
{
    delete m_poReader;
    if (m_poDecoder)
    {
        m_poDecoder->f_vCloseStream();
        delete m_poDecoder;
    }
}

void usnd::CMpegBox::fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End)
{
    if (m_poDecoder)
    {
        if (m_uiPos == m_uiNbSamples)
            return;
        usnd_memset(ro_Data.m_pvData, 0, ro_Data.m_p_stFormat->m_uwNbBlockBytes * ro_Data.m_uiNbSamples);

        unsigned int uiNb = m_poDecoder->f_uiDecodeFrame(ro_Data.f_pvGetData(), ro_Data.f_roGetFormat().m_uiNbChannels);

        if (!uiNb)
        {
            ro_Data.m_uiNbSamples = 0;
            if (pi_End)
                *pi_End = E_PullEnd;
            m_uiPos = m_uiNbSamples;
            return;
        }
        if (uiNb == SND_C_uiNbMpegFrameSamples / 2)
        {
            void *pv_Data = ro_Data.f_pvGetSample(uiNb);

            uiNb += m_poDecoder->f_uiDecodeFrame(pv_Data, ro_Data.m_p_stFormat->m_uiNbChannels);
        }
        m_uiPos += uiNb;
        if (m_uiPos > m_uiNbSamples)
        {
            ro_Data.m_uiNbSamples = uiNb - (m_uiPos - m_uiNbSamples);        /* FIX(BUGS.md#92) */
            m_uiPos = m_uiNbSamples;
        }
        else
        {
            if (pi_End)
                *pi_End = E_PullMore;
            return;
        }
    }
    else
        ro_Data.m_uiNbSamples = 0;
    if (pi_End)
        *pi_End = E_PullEnd;
}

void usnd::CMpegBox::f_vRestart(CSrcFlow *po_Flow, unsigned int uiNbSamples)
{
    if (m_poDecoder)
    {
        m_uiPos = 0;
        m_uiNbSamples = uiNbSamples;
        m_poDecoder->f_vCloseStream();
        delete m_poReader;
        m_poReader = new CMpegFlowInput(po_Flow);
        if (!m_poDecoder->f_bOpenStream(m_poReader, m_uiNbSamples))
        {
            delete m_poDecoder;
            m_poDecoder = NULL;
        }
    }
}
