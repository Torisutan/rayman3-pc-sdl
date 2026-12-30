#include "SND/sndsampledata.hpp"

using namespace usnd;

static const unsigned int gs_uiMaxNbSubbands = 32;

/* a sample in the range of 16 bits */
static short fs_wClip(float fSample)
{
    if (fSample > 32767.0f)
        return 32767;
    if (fSample < -32767.0f)
        return -32767;
    return (short)fSample;
}

static void fs_vConvertSamples(short *p_wDest, const float *p_fSource, unsigned int uiNb)
{
    for (unsigned int i = 0; i < uiNb; i++)
        p_wDest[i] = fs_wClip(p_fSource[i] * 32767.0f);
}

static void fs_vMixToMono(short *p_wDest, const float *p_fSource, unsigned int uiNb)
{
    /* FIX(BUGS.md#90) */
    for (unsigned int i = 0; i < uiNb; i++)
        p_wDest[i] = fs_wClip(p_fSource[2 * i] * 16384.0f + p_fSource[2 * i + 1] * 16384.0f);
}

static void fs_vSpreadToStereo(short *p_wDest, const float *p_fSource, unsigned int uiNb)
{
    for (unsigned int i = 0; i < uiNb; i++)
        p_wDest[2 * i] = p_wDest[2 * i + 1] = fs_wClip(p_fSource[i] * 32767.0f);
}

/* layers 1 and 2 */
static Subband *fs_poNewSubband(const Header *po_Header, unsigned int uiSubband)
{
    bool bLayer1 = po_Header->layer() == 1;

    if (po_Header->mode() == single_channel)
        return bLayer1 ? (Subband *)new SubbandLayer1(uiSubband) : new SubbandLayer2(uiSubband);
    if (po_Header->mode() == joint_stereo && uiSubband >= po_Header->intensity_stereo_bound())
        return bLayer1 ? (Subband *)new SubbandLayer1IntensityStereo(uiSubband) : new SubbandLayer2IntensityStereo(uiSubband);
    return bLayer1 ? (Subband *)new SubbandLayer1Stereo(uiSubband) : new SubbandLayer2Stereo(uiSubband);
}

usnd::CMpegDecoder::CMpegDecoder(void)
    : m_poCrc(NULL), m_poFilter1(NULL), m_poFilter2(NULL), m_poBuffer(NULL), m_poLayer3(NULL), m_uiLayer(0), m_poStream(NULL), m_poHeader(NULL), m_iChannels(both), m_bEnd(false)
{
}

bool usnd::CMpegDecoder::f_bOpenStream(CMpegInput *po_Input, unsigned int uiNbSamples)
{
    MPEG_Args st_Args;

    m_bEnd = false;
    m_poStream = new Ibitstream(po_Input, uiNbSamples);
    m_poHeader = new Header;
    if (!m_poHeader->read_header(m_poStream, &m_poCrc))
    {
        f_vCloseStream();       /* FIX(BUGS.md#91) */
        return false;
    }
    m_poCrc = NULL;
    m_iChannels = m_poHeader->mode() == single_channel ? left : both;
    m_poFilter1 = new SynthesisFilter(0);
    if (m_iChannels == both)
        m_poFilter2 = new SynthesisFilter(1);
    st_Args.MPEGheader = m_poHeader;
    st_Args.which_c = m_iChannels;
    m_poBuffer = create_obuffer(&st_Args);
    f_vSetLayer(m_poHeader->layer());
    return true;
}

void usnd::CMpegDecoder::f_vSetLayer(unsigned int uiLayer)
{
    if (uiLayer == m_uiLayer)
        return;
    delete m_poLayer3;
    m_poLayer3 = NULL;
    if (uiLayer == 3)
        m_poLayer3 = new LayerIII_Decoder(m_poStream, m_poHeader, m_poFilter1, m_poFilter2, m_poBuffer, m_iChannels);
    m_uiLayer = uiLayer;
}

void usnd::CMpegDecoder::f_vDecodeSubbands(void)
{
    Subband *ap_oSubbands[gs_uiMaxNbSubbands];
    unsigned int uiNbSubbands = m_poHeader->number_of_subbands();
    bool bReadReady = false;
    bool bWriteReady = false;
    unsigned int i;

    for (i = 0; i < uiNbSubbands; i++)
        ap_oSubbands[i] = fs_poNewSubband(m_poHeader, i);
    for (i = 0; i < uiNbSubbands; i++)
        ap_oSubbands[i]->read_allocation(m_poStream, m_poHeader, m_poCrc);
    if (m_uiLayer == 2)
    {
        for (i = 0; i < uiNbSubbands; i++)
            ((SubbandLayer2 *)ap_oSubbands[i])->read_scalefactor_selection(m_poStream, m_poCrc);
    }
    if (!m_poCrc || m_poHeader->checksum_ok())
    {
        for (i = 0; i < uiNbSubbands; i++)
            ap_oSubbands[i]->read_scalefactor(m_poStream, m_poHeader);
        do
        {
            for (i = 0; i < uiNbSubbands; i++)
                bReadReady = ap_oSubbands[i]->read_sampledata(m_poStream);
            do
            {
                for (i = 0; i < uiNbSubbands; i++)
                    bWriteReady = ap_oSubbands[i]->put_next_sample(m_iChannels, m_poFilter1, m_poFilter2);
                m_poFilter1->calculate_pcm_samples(m_poBuffer);
                if (m_iChannels == both && m_poHeader->mode() != single_channel)
                    m_poFilter2->calculate_pcm_samples(m_poBuffer);
            } while (!bWriteReady);
        } while (!bReadReady);
        m_poBuffer->write_buffer(1);
    }
    for (i = 0; i < uiNbSubbands; i++)
        delete ap_oSubbands[i];
}

/* returns the number of samples, 0 at the end of the stream */
unsigned int usnd::CMpegDecoder::f_uiDecodeFrame(void *pv_Data, unsigned int uiNbChannels)
{
    unsigned int uiSize;
    unsigned int uiNbStreamChannels;
    unsigned int uiNbSamples;
    const float *p_fSamples;

    if (m_bEnd)
        return 0;
    f_vSetLayer(m_poHeader->layer());
    if (m_uiLayer == 3)
        m_poLayer3->decode();
    else
        f_vDecodeSubbands();
    if (!m_poHeader->read_header(m_poStream, &m_poCrc))
        m_bEnd = true;
    p_fSamples = m_poBuffer->f_p_fTakeSamples(&uiSize);
    uiNbStreamChannels = m_poHeader->mode() == single_channel ? 1 : 2;
    uiNbSamples = uiSize / (uiNbStreamChannels * sizeof(float));
    if (uiNbChannels == uiNbStreamChannels)
        fs_vConvertSamples((short *)pv_Data, p_fSamples, uiNbSamples * uiNbChannels);
    else if (uiNbChannels == 1)
        fs_vMixToMono((short *)pv_Data, p_fSamples, uiNbSamples);
    else if (uiNbChannels == 2)
        fs_vSpreadToStereo((short *)pv_Data, p_fSamples, uiNbSamples);      /* FIX(BUGS.md#89) */
    return uiNbSamples;
}

void usnd::CMpegDecoder::f_vCloseStream(void)
{
    /* FIX(BUGS.md#91) */
    delete m_poBuffer;
    m_poBuffer = NULL;
    delete m_poFilter1;
    m_poFilter1 = NULL;
    delete m_poFilter2;
    m_poFilter2 = NULL;
    delete m_poLayer3;
    m_poLayer3 = NULL;
    m_uiLayer = 0;
    delete m_poStream;
    m_poStream = NULL;
    delete m_poHeader;
    m_poHeader = NULL;
}
