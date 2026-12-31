#include "SND/sndcwavresdata.hpp"

using namespace usnd;

CClassInfo usnd::CPCWaveFileIdObj::ms_oClassInfo("CPCWaveFileIdObj", sizeof(CPCWaveFileIdObj), 3, &CWaveFileIdObj::ms_oClassInfo, fs_poCreateObj, 0);

const CClassInfo &usnd::CPCWaveFileIdObj::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

CRTTIClass *usnd::CPCWaveFileIdObj::fs_poCreateObj(void)
{
    return new CPCWaveFileIdObj;
}

usnd::CPCWaveFileIdObj::CPCWaveFileIdObj(void) : m_poSample(NULL)
{
    m_poEdiWaveFile = new CPCEdiWaveFile;
}

const CClassInfo &usnd::CPCWaveFileIdObj::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

usnd::CPCWaveFileIdObj::~CPCWaveFileIdObj()
{
    if (m_poSample)
    {
        delete m_poSample;
        m_poSample = NULL;
    }
}

void usnd::CPCWaveFileIdObj::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CWaveFileIdObj::fv_vReadFromFlow(ro_Flow);
    if (!(m_ucFileFlags & E_Streamed) && !CFlowContext::fs_poGetFlowContext(ro_Flow)->f_bInEditor())
        f_vCreateSample();
}

void usnd::CPCWaveFileIdObj::f_vCreateSample(void)
{
    if (!m_poSample)
    {
        CEdiWaveFile *po_File = f_poGetEdiWaveFile();
        const WAVEFORMATEX *p_stFormat = po_File->m_p_stFormat;
        CSrcFlow *po_Flow = new CMemSrcFlow(po_File->m_pvData, po_File->m_uiSize);
        CBaseSource *po_Source = NULL;
        CPCStaticSample *po_Sample = NULL;

        if (p_stFormat->wFormatTag == sSampleFormat::ms_iFormatPcm)
        {
            sSampleFormat st_Format(sSampleFormat::ms_iFormatPcm, (unsigned char)p_stFormat->nChannels, p_stFormat->nSamplesPerSec, (unsigned char)p_stFormat->wBitsPerSample, p_stFormat->nBlockAlign);
            unsigned int uiNbSamples = po_File->m_uiSize / st_Format.m_uwNbBlockBytes;

            po_Source = new CPcmSource(st_Format, po_Flow, uiNbSamples, 0);
            po_Sample = new CPCStaticSample(uiNbSamples, st_Format, false);
        }
        else if (p_stFormat->wFormatTag == sSampleFormat::ms_iFormatAdpcm)
        {
            sSampleFormat st_Format(sSampleFormat::ms_iFormatPcm, (unsigned char)p_stFormat->nChannels, p_stFormat->nSamplesPerSec, (unsigned char)p_stFormat->wBitsPerSample, p_stFormat->nBlockAlign);
            unsigned int uiNbSamples = po_File->m_p_stMpegInfo->m_uiNbSamples;
            unsigned int uiSize = po_File->m_p_stMpegInfo->m_uiOffset;

            po_Source = new CAdpcmSource(st_Format, po_Flow, uiNbSamples, uiSize, -1);
            po_Sample = new CPCStaticSample(uiNbSamples, st_Format, false);
        }
        else if (p_stFormat->wFormatTag == sSampleFormat::ms_iFormatMpeg)
        {
            sSampleFormat st_Format(sSampleFormat::ms_iFormatPcm, (unsigned char)p_stFormat->nChannels, p_stFormat->nSamplesPerSec, (unsigned char)p_stFormat->wBitsPerSample, p_stFormat->nBlockAlign);
            unsigned int uiNbSamples = po_File->m_p_stMpegInfo->m_uiNbSamples;

            po_Source = new CMpegSource(st_Format, po_Flow, uiNbSamples, 0, po_File->m_p_stMpegInfo->m_uiOffset);
            po_Sample = new CPCStaticSample(uiNbSamples, st_Format, false);
        }
        po_Sample->fv_vConnectIn(po_Source, 0, 0);
        po_Sample->fv_bLoadSamples();
        m_poSample = po_Sample;
        po_File->fv_vUnloadWaveData();
        if (po_Source)
            delete po_Source;
    }
}

C2DRenderer *usnd::CPCWaveFileIdObj::f_poGetSample(void)
{
    if (m_ucFileFlags & E_Streamed)
        return NULL;
    if (!m_poSample)
        f_vCreateSample();
    return m_poSample;
}

void usnd::CPCWaveFileIdObj::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CWaveFileIdObj::fv_vWriteToFlow(ro_Flow);
}
