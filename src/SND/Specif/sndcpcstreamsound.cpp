#include "SND/sndcwavresdata.hpp"

using namespace usnd;

CObjPool<CPCStreamSound> usnd::CPCStreamSound::ms_oPool;

void usnd::CPCStreamSound::f_vReadStream(void)
{
    usnd_vEnterCritSect(m_pvCritSect);

    unsigned char *p_ucData = m_poSamples->f_p_ucGetData();
    unsigned int uiSize = m_poSamples->f_uiGetSize();

    if (m_poStream)
    {
        if (!m_bSilent)
            m_iNbBytes += m_poStream->f_uiFillBuffer(p_ucData);
        else
        {
            usnd_memset(p_ucData, 0, uiSize);
            m_iNbBytes += uiSize;
        }
    }
    else
        usnd_memset(p_ucData, 0, uiSize);
    usnd_vLeaveCritSect(m_pvCritSect);
}

/* a buffer of two halves: while one plays the other is filled */
bool usnd::CPCStreamSound::fv_bStartBuffer(void)
{
    m_p_stBuffer = m_poSamples->f_p_stGetBuffer();
    if (m_p_stBuffer)
        fn_vSetPos(m_p_stBuffer, 0);
    else
        m_p_stBuffer = fn_p_stCreateBuffer(&m_poSamples->m_stFormat, 2 * m_poSamples->f_uiGetSize());
    if (!m_p_stBuffer || !fv_bUpdate(true))
        return false;
    fn_vPlay(m_p_stBuffer, true);
    return true;
}

bool usnd::CPCStreamSound::fv_bUpdate(bool bFirst)
{
    if (!fn_bIsPlaying(m_p_stBuffer) && !bFirst)
        return false;
    fn_vSetPan(m_p_stBuffer, m_fPan);
    if ((!m_poStream || m_bSilent) && m_fFade >= 0.0f)
    {
        m_fFade -= 0.2f;
        if (m_fFade < 0.0f)
            m_fFade = 0.0f;
    }
    CPCSound::fv_bUpdate(bFirst);
    if (bFirst)
        f_vFillWithSilence();
    else
    {
        if (!fn_bIsHalfPlayed(m_p_stBuffer))
            return true;
        m_iNbBytes -= m_poSamples->f_uiGetSize();
        f_vFillNextHalf();
    }
    return m_iNbBytes > -2 * (int)m_poSamples->f_uiGetSize();
}

void usnd::CPCStreamSound::f_vFillNextHalf(void)
{
    f_vReadStream();
    f_vWriteHalf(m_poSamples->f_p_ucGetData(), m_poSamples->f_uiGetSize());
}

void usnd::CPCStreamSound::f_vFillWithSilence(void)
{
    unsigned char *p_ucData = m_poSamples->f_p_ucGetData();
    unsigned int uiSize = m_poSamples->f_uiGetSize();

    usnd_memset(p_ucData, 0, uiSize);
    f_vWriteHalf(p_ucData, uiSize);
    f_vWriteHalf(p_ucData, uiSize);
    m_iNbBytes = 2 * uiSize;
}

void usnd::CPCStreamSound::f_vWriteHalf(void *pv_Data, unsigned int uiSize)
{
    m_bSecondHalf = !m_bSecondHalf;
    fn_vFillBuffer(m_p_stBuffer, m_bSecondHalf ? uiSize : 0, pv_Data, uiSize);
}
