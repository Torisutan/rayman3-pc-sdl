#include "SND/sndcwavresdata.hpp"

using namespace usnd;

usnd::CPCStaticSample::CPCStaticSample(unsigned int uiNbSamples, const sSampleFormat &ro_Format, bool bLoop)
    : m_uiSourceOutput(C_uiNoOutput), m_poSource(NULL), m_poSamples(NULL), m_poSounds(NULL)
{
    m_poSamples = new CPCSamples(uiNbSamples, ro_Format, bLoop);
}

usnd::CPCStaticSample::~CPCStaticSample()
{
    f_vStopAllSounds();
    m_poSamples->f_vRemoveUser();
}

bool usnd::CPCStaticSample::f_bIsValidChannel(SND_tdxSampleChannel uiChannel)
{
    CPCStaticSound *poSound = m_poSounds;

    while (poSound && poSound != (CPCStaticSound *)uiChannel)
        poSound = poSound->m_poNext;
    return poSound != NULL ? true : false;
}

void usnd::CPCStaticSample::fv_vConnectIn(CPulledBox *po_Source, unsigned int uiOutput, unsigned int uiInput)
{
    m_poSource = po_Source;
    m_uiSourceOutput = uiOutput;
}

bool usnd::CPCStaticSample::fv_bLoadSamples(void)
{
    void *pvData = m_poSamples->f_p_ucGetData();

    if (!pvData)
        return false;

    const sSampleFormat stFormat = m_poSamples->f_oGetFormat();         /* FIX(BUGS.md#19) */
    CWaveBlock stData(pvData, stFormat, m_poSamples->f_uiGetNbSamples());
    int iEnd = E_PullMore;

    m_poSource->fv_vPull(stData, m_uiSourceOutput, &iEnd);
    if (stData.f_uiGet())
        return true;
    return false;
}

SND_tdxSampleChannel usnd::CPCStaticSample::fv_uiOpenChannel(void)
{
    CPCStaticSound *poSound = new CPCStaticSound(m_poSamples);

    poSound->m_poNext = m_poSounds;
    if (poSound->m_poNext)
        m_poSounds->m_poPrev = poSound;
    m_poSounds = poSound;
    return (SND_tdxSampleChannel)poSound;
}

void usnd::CPCStaticSample::fv_vCloseChannel(SND_tdxSampleChannel uiChannel)
{
    CPCStaticSound *poSound = (CPCStaticSound *)uiChannel;
    CPCStaticSound *poPrev = poSound->m_poPrev;
    CPCStaticSound *poNext = poSound->m_poNext;

    if (!poPrev)
        m_poSounds = poNext;
    else
        poPrev->m_poNext = poNext;
    if (poNext)
        poNext->m_poPrev = poPrev;
    poSound->f_vStop();
    poSound->m_bDeleteWhenStopped = true;
}

bool usnd::CPCStaticSample::fv_bPlay(SND_tdxSampleChannel uiChannel)
{
    CPCStaticSound *poSound = (CPCStaticSound *)uiChannel;

    return poSound->f_bStart();
}

bool usnd::CPCStaticSample::fv_bSetEopCB(SND_tdxSampleChannel uiChannel, void (*pfn_vProc)(void *), void *pv_User)
{
    CPCStaticSound *poSound = (CPCStaticSound *)uiChannel;

    poSound->m_poProc = new CEopCallback(pfn_vProc, pv_User);
    return true;
}

void usnd::CPCStaticSample::fv_vStop(SND_tdxSampleChannel uiChannel)
{
    CPCStaticSound *poSound = (CPCStaticSound *)uiChannel;

    poSound->f_vStop();
}

void usnd::CPCStaticSample::fv_vPause(SND_tdxSampleChannel uiChannel)
{
    CPCStaticSound *poSound = (CPCStaticSound *)uiChannel;

    if (poSound->f_bChangeState(CPCStaticSound::ms_iStatePlaying, CPCStaticSound::ms_iStateToPause))
        return;
    poSound->f_bChangeState(CPCStaticSound::ms_iStateToStart, CPCStaticSound::ms_iStatePaused);
}

void usnd::CPCStaticSample::fv_vResume(SND_tdxSampleChannel uiChannel)
{
    CPCStaticSound *poSound = (CPCStaticSound *)uiChannel;

    if (poSound->f_bChangeState(CPCStaticSound::ms_iStatePaused, CPCStaticSound::ms_iStateToStart))
        return;
    poSound->f_bChangeState(CPCStaticSound::ms_iStateToPause, CPCStaticSound::ms_iStatePlaying);
}

bool usnd::CPCStaticSample::fv_bIsPlaying(SND_tdxSampleChannel uiChannel)
{
    CPCStaticSound *poSound = (CPCStaticSound *)uiChannel;

    return (poSound->m_iState & (CPCStaticSound::ms_iStateStopped | CPCStaticSound::ms_iStateToStop)) == 0 ? true : false;
}

void usnd::CPCStaticSample::fv_vSetVol(float f_Volume, SND_tdxSampleChannel uiChannel)
{
    CPCStaticSound *poSound = (CPCStaticSound *)uiChannel;

    if (f_Volume < 0.0f)
        poSound->m_fVolume = 0.0f;
    else if (f_Volume > 1.0f)
        poSound->m_fVolume = 1.0f;
    else
        poSound->m_fVolume = f_Volume;
}

float usnd::CPCStaticSample::fv_fGetVol(SND_tdxSampleChannel uiChannel)
{
    CPCStaticSound *poSound = (CPCStaticSound *)uiChannel;

    return poSound->f_fGetVolume();
}

void usnd::CPCStaticSample::fv_vSetPitch(float f_Pitch, SND_tdxSampleChannel uiChannel)
{
    CPCStaticSound *poSound = (CPCStaticSound *)uiChannel;

    poSound->m_fPitch = f_Pitch;
}

float usnd::CPCStaticSample::fv_fGetPitch(SND_tdxSampleChannel uiChannel)
{
    CPCStaticSound *poSound = (CPCStaticSound *)uiChannel;

    return poSound->f_fGetPitch();
}

void usnd::CPCStaticSample::fv_vSetPan(float f_Pan, SND_tdxSampleChannel uiChannel)
{
    CPCStaticSound *poSound = (CPCStaticSound *)uiChannel;

    poSound->m_fPan = f_Pan;
}

float usnd::CPCStaticSample::fv_fGetPan(SND_tdxSampleChannel uiChannel)
{
    CPCStaticSound *poSound = (CPCStaticSound *)uiChannel;

    return poSound->f_fGetPan();
}

void usnd::CPCStaticSample::f_vSetLooping(bool bLoop)
{
    m_poSamples->f_vSetLoop(bLoop);
}
