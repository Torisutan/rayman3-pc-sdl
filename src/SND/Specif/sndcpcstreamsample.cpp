#include "SND/sndcwavresdata.hpp"

using namespace usnd;

usnd::CPCStreamSample::CPCStreamSample(const sSampleFormat &ro_Format, unsigned int uiMilliSeconds)
    : m_oFormat(ro_Format), m_uiSourceOutput(C_uiNoOutput), m_uiNbSamples(ro_Format.m_uiFrequency * uiMilliSeconds / 1000), m_poSound(NULL), m_poSamples(NULL)
{
}

usnd::CPCStreamSample::~CPCStreamSample()
{
    if (m_poSound)
        fv_vCloseChannel((SND_tdxSampleChannel)m_poSound);
}

unsigned int usnd::CPCStreamSample::f_uiFillBuffer(void *pv_Data)
{
    int iEnd = E_PullMore;
    unsigned char *p_ucData = m_poSamples->f_p_ucGetData();
    CWaveBlock st_Data(p_ucData, m_oFormat, m_uiNbSamples);

    m_poSource->fv_vPull(st_Data, m_uiSourceOutput, &iEnd);

    unsigned int uiBlock = m_oFormat.m_uwNbBlockBytes;
    unsigned int uiNbSamples = st_Data.m_uiNbSamples;

    if (uiNbSamples != m_uiNbSamples)
    {
        usnd_memset(p_ucData + uiNbSamples * uiBlock, 0, (m_uiNbSamples - uiNbSamples) * uiBlock);
        if (iEnd != 1)
            uiNbSamples = m_uiNbSamples;
    }
    if (iEnd == E_PullEnd && !uiNbSamples)
        return 0;
    return m_uiNbSamples * uiBlock;
}

void usnd::CPCStreamSample::fv_vConnectIn(CPulledBox *po_Source, unsigned int uiOutput, unsigned int uiInput)
{
    m_poSource = po_Source;
    m_uiSourceOutput = uiOutput;
}

SND_tdxSampleChannel usnd::CPCStreamSample::fv_uiOpenChannel(void)
{
    m_poSamples = new CPCSamples(m_uiNbSamples, m_oFormat, true);
    m_poSound = new CPCStreamSound(m_poSamples);
    return (SND_tdxSampleChannel)m_poSound;
}

void usnd::CPCStreamSample::fv_vCloseChannel(SND_tdxSampleChannel uiChannel)
{
    fv_vStop(uiChannel);
    m_poSound->m_bDeleteWhenStopped = true;
    m_poSamples->f_vRemoveUser();
    m_poSound = NULL;
}

bool usnd::CPCStreamSample::fv_bPlay(SND_tdxSampleChannel uiChannel)
{
    return m_poSound->f_bStart(this);
}

bool usnd::CPCStreamSample::fv_bSetEopCB(SND_tdxSampleChannel uiChannel, void (*pfn_vProc)(void *), void *pv_User)
{
    CPCStreamSound *po_Sound = m_poSound;

    po_Sound->m_poProc = new CEopCallback(pfn_vProc, pv_User);
    return true;
}

void usnd::CPCStreamSample::fv_vStop(SND_tdxSampleChannel uiChannel)
{
    CPCStreamSound *po_Sound = m_poSound;

    po_Sound->f_vSetStream(NULL);
    po_Sound->f_vStop();
}

void usnd::CPCStreamSample::fv_vPause(SND_tdxSampleChannel uiChannel)
{
    m_poSound->m_bSilent = true;
}

void usnd::CPCStreamSample::fv_vResume(SND_tdxSampleChannel uiChannel)
{
    m_poSound->m_bSilent = false;
}

bool usnd::CPCStreamSample::fv_bIsPlaying(SND_tdxSampleChannel uiChannel)
{
    return m_poSound->m_poStream && (m_poSound->m_iState & (CPCStreamSound::ms_iStateStopped | CPCStreamSound::ms_iStateToStop)) == 0;
}

void usnd::CPCStreamSample::fv_vSetVol(float f_Volume, SND_tdxSampleChannel uiChannel)
{
    CPCStreamSound *po_Sound = m_poSound;

    if (f_Volume < 0.0f)
        po_Sound->m_fVolume = 0.0f;
    else if (f_Volume > 1.0f)
        po_Sound->m_fVolume = 1.0f;
    else
        po_Sound->m_fVolume = f_Volume;
}

float usnd::CPCStreamSample::fv_fGetVol(SND_tdxSampleChannel uiChannel)
{
    return m_poSound->m_fVolume;
}

void usnd::CPCStreamSample::fv_vSetPitch(float f_Pitch, SND_tdxSampleChannel uiChannel)
{
    m_poSound->m_fPitch = f_Pitch;
}

float usnd::CPCStreamSample::fv_fGetPitch(SND_tdxSampleChannel uiChannel)
{
    return m_poSound->m_fPitch;
}

void usnd::CPCStreamSample::fv_vSetPan(float f_Pan, SND_tdxSampleChannel uiChannel)
{
    m_poSound->m_fPan = f_Pan;
}

float usnd::CPCStreamSample::fv_fGetPan(SND_tdxSampleChannel uiChannel)
{
    return m_poSound->m_fPan;
}
