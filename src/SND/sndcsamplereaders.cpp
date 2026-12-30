#include "SND/sndsampledata.hpp"

using namespace usnd;

static unsigned int gs_uiNbMpegFrameSamples = 1152;
static float        gs_fMpegCompression = 16.0f;

static inline unsigned int fs_uiRead(CSrcFlow *po_Flow, void *pv_Data, unsigned short uwNbBlockBytes, unsigned int uiNbBlocks)
{
    return po_Flow->fv_uiRead(pv_Data, uwNbBlockBytes, uiNbBlocks);
}

usnd::CMpegSource::CMpegSource(const sSampleFormat &ro_Format, CSrcFlow *po_Flow, unsigned int uiNbSamples, unsigned int uiPos, unsigned int uiSkip)
    : m_uiNbSamples(uiNbSamples), m_uiSkip(uiSkip), m_uiPos(0), m_poFlow(po_Flow), m_oFormat(ro_Format), m_poDecoder(NULL)
{
    fv_uiSetPos(uiPos);
}

usnd::CMpegSource::~CMpegSource()
{
    if (m_poDecoder)
        delete m_poDecoder;
    if (m_poFlow)
        delete m_poFlow;
}

void usnd::CMpegSource::fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    if (m_poDecoder)
        m_poDecoder->fv_vPull(ro_Data, uiUnknown, pi_End);
    else
    {
        ro_Data.m_uiNbSamples = 0;
        if (pi_End)
            *pi_End = 1;
    }
}

unsigned int usnd::CMpegSource::fv_uiSetPos(unsigned int uiPos)
{
    CSrcFlow *po_Flow = m_poFlow;

    if (po_Flow)
    {
        unsigned int uiNbFrames = (uiPos + m_uiSkip) / gs_uiNbMpegFrameSamples;
        unsigned int uiOffset = (unsigned int)(__int64)(uiNbFrames / (m_oFormat.m_uwNbBlockBytes * m_oFormat.m_uiFrequency / gs_fMpegCompression));
        unsigned int uiSkip = m_uiSkip - uiNbFrames * gs_uiNbMpegFrameSamples + uiPos;
        unsigned int uiResult = po_Flow->fv_uiSetPos(uiOffset, CFlow::E_Begin);

        if (m_poDecoder)
            delete m_poDecoder;
        m_poDecoder = new CUnknownMpeg4(m_poFlow, m_oFormat, m_uiNbSamples - uiPos, uiSkip);
        if (uiResult != 0xFFFFFFFF)
        {
            m_uiPos = uiPos;
            return uiPos;
        }
    }
    m_uiPos = m_uiNbSamples;
    return m_uiPos;
}

usnd::CAdpcmSource::CAdpcmSource(const sSampleFormat &ro_Format, CSrcFlow *po_Flow, unsigned int uiNbSamples, unsigned int uiNotUsed, int iDataSize)
    : m_poDecoder(NULL), m_uiNbSamples(uiNbSamples), m_uiPos(0), m_oFormat(ro_Format), m_poReader(NULL), m_poFlow(po_Flow)
{
    m_poReader = new CAdpcmReader(m_poFlow, iDataSize);
    m_poDecoder = new CAdpcmDecoder(m_poReader);
    m_poDecoder->f_vResetDecoder();

    sAdpcmFormat st_Format;

    st_Format.m_uiFrequency = m_oFormat.m_uiFrequency;
    st_Format.m_uwNbChannels = (unsigned short)m_oFormat.m_uiNbChannels;
    st_Format.m_uwNbBits = m_oFormat.m_ucNbBits;
    if (!m_poDecoder->f_bSetFormat(&st_Format))
    {
        delete m_poDecoder;
        m_poDecoder = NULL;
        delete m_poReader;
        m_poReader = NULL;
    }
}

usnd::CAdpcmSource::~CAdpcmSource()
{
    if (m_poDecoder)
    {
        delete m_poDecoder;
        delete m_poReader;
    }
    if (m_poFlow)
        delete m_poFlow;
}

void usnd::CAdpcmSource::fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    unsigned int uiNbDone = 0;

    if (m_poDecoder)
    {
        unsigned int uiRest = m_uiNbSamples - m_uiPos;
        unsigned char *p_ucData = (unsigned char *)ro_Data.m_pvData;
        unsigned int uiNbSamples = ro_Data.m_uiNbSamples;
        bool bEnd = false;

        if (uiNbSamples >= uiRest)
            uiNbSamples = uiRest;
        while (!bEnd && uiNbDone < uiNbSamples)
        {
            sAdpcmSamples st_Dest;
            unsigned int uiNb;

            st_Dest.m_pvData = p_ucData + m_oFormat.m_uwNbBlockBytes * uiNbDone;
            st_Dest.m_uiNb = uiNbDone + 1536 < uiNbSamples ? 1536 : uiNbSamples - uiNbDone;

            int iResult = m_poDecoder->f_iDecodeSamples(&st_Dest, &uiNb, 0);

            m_uiPos += uiNb;
            bEnd = iResult == CAdpcmDecoder::E_End || m_uiPos == m_uiNbSamples;
            if (pi_End)
                *pi_End = bEnd ? 1 : 0;
            uiNbDone += uiNb;
        }
        ro_Data.m_uiNbSamples = uiNbDone;
    }
    else
    {
        ro_Data.m_uiNbSamples = 0;
        if (pi_End)
            *pi_End = 1;
    }
}

unsigned int usnd::CAdpcmSource::fv_uiSetPos(unsigned int uiPos)
{
    m_poDecoder->f_vSetSamplePos(uiPos);
    m_uiPos = m_poDecoder->f_uiGetSamplePos();
    return m_uiPos;
}

usnd::CPcmSource::CPcmSource(const sSampleFormat &ro_Format, CSrcFlow *po_Flow, unsigned int uiNbSamples, unsigned int uiPos)
    : m_uiNbSamples(uiNbSamples), m_uiPos(0), m_oFormat(ro_Format), m_poFlow(po_Flow)
{
    fv_uiSetPos(uiPos);
}

usnd::CPcmSource::~CPcmSource()
{
    if (m_poFlow)
        delete m_poFlow;
}

void usnd::CPcmSource::fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    unsigned int uiNb = 0;
    unsigned int uiRest = m_uiNbSamples - m_uiPos;

    if (uiRest)
    {
        uiNb = uiRest < ro_Data.m_uiNbSamples ? uiRest : ro_Data.m_uiNbSamples;
        uiNb = fs_uiRead(m_poFlow, ro_Data.m_pvData, ro_Data.m_p_stFormat->m_uwNbBlockBytes, uiNb);
        m_uiPos = m_poFlow->fv_bIsEnd() ? m_uiNbSamples : m_uiPos + uiNb;
    }
    if (pi_End)
        *pi_End = m_uiPos == m_uiNbSamples ? 1 : 0;
    ro_Data.m_uiNbSamples = uiNb;
}

unsigned int usnd::CPcmSource::fv_uiSetPos(unsigned int uiPos)
{
    if (m_poFlow && m_poFlow->fv_uiSetPos(m_oFormat.m_uwNbBlockBytes * uiPos, CFlow::E_Begin) != 0xFFFFFFFF)
    {
        m_uiPos = uiPos;
        return uiPos;
    }
    m_uiPos = m_uiNbSamples;
    return m_uiPos;
}

usnd::CAdpcmReader::CAdpcmReader(CSrcFlow *po_Flow, unsigned int uiSize) : m_poFlow(po_Flow), m_uiStart(0), m_uiSize(uiSize), m_uiPos(0)
{
    m_uiStart = m_poFlow->fv_uiGetPos();
}

unsigned int usnd::CAdpcmReader::f_uiReadData(void *pv_Data, unsigned int uiSize)
{
    if (m_uiPos >= m_uiSize)
        return 0;

    unsigned int uiPart = m_uiSize - m_uiPos;

    if (uiPart >= uiSize)
        uiPart = uiSize;

    unsigned int uiNbRead = m_poFlow->fv_uiRead(pv_Data, 1, uiPart);

    /* FIX(BUGS.md#51) */
    usnd_memset((unsigned char *)pv_Data + uiNbRead, 0, uiSize - uiNbRead);
    m_uiPos += uiNbRead;
    return uiNbRead;
}

unsigned int usnd::CAdpcmReader::f_uiGetDataSize(void)
{
    return m_uiSize;
}

unsigned int usnd::CAdpcmReader::f_uiGetDataPos(void)
{
    return m_uiPos;
}

unsigned int usnd::CAdpcmReader::f_uiSetDataPos(unsigned int uiPos)
{
    m_poFlow->fv_uiSetPos(m_uiStart + uiPos, CFlow::E_Begin);
    m_uiPos = uiPos;
    return uiPos;
}
