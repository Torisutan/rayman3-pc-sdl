#include "SND/sndcwavresdata.hpp"

using namespace usnd;

CObjPool<CPCStreamSound> usnd::CPCStreamSound::ms_oPool;

void usnd::CPCStreamSound::f_vReadStream(void)
{
    EnterCriticalSection(&m_stCritSect);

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
    LeaveCriticalSection(&m_stCritSect);
}

bool usnd::CPCStreamSound::fv_bStartBuffer(void)
{
    unsigned int uiSize = m_poSamples->f_uiGetSize();
    DSBPOSITIONNOTIFY a2_stNotify[2];

    a2_stNotify[0].dwOffset = uiSize - 1;
    a2_stNotify[0].hEventNotify = m_hEvent;
    a2_stNotify[1].dwOffset = 2 * uiSize - 1;
    a2_stNotify[1].hEventNotify = m_hEvent;
    m_p_stBuffer = m_poSamples->f_p_stGetBuffer(fv_uiGetFlags());
    if (m_p_stBuffer && !fn_bSetPos(m_p_stBuffer, 0))
        return false;
    if (!m_p_stBuffer)
    {
        WAVEFORMATEX *p_stFormat = &m_poSamples->m_stFormat;

        m_p_stBuffer = fn_p_stCreateBuffer(p_stFormat, fv_uiGetFlags(), 2 * uiSize);
    }
    if (m_p_stBuffer && fs_bSetNotify(m_p_stBuffer, a2_stNotify, 2) && fv_bUpdate(true) && fn_bPlay(m_p_stBuffer, true))
        return true;
    return false;
}

bool usnd::CPCStreamSound::fv_bUpdate(bool bFirst)
{
    if (!fn_bIsPlaying(m_p_stBuffer) && !bFirst)
        return false;
    if (!fn_bSetPan(m_p_stBuffer, m_fPan))
        return false;
    if ((!m_poStream || m_bSilent) && m_fFade >= 0.0f)
    {
        m_fFade -= 0.2f;
        if (m_fFade < 0.0f)
            m_fFade = 0.0f;
    }
    if (CPCSound::fv_bUpdate(bFirst))
    {
        bool bOk;

        if (WaitForSingleObject(m_hEvent, 0) != WAIT_OBJECT_0 && !bFirst)
            return true;
        if (!bFirst)
        {
            m_iNbBytes -= m_poSamples->f_uiGetSize();
            bOk = f_bFillNextHalf();
        }
        else
            bOk = f_bFillWithSilence();
        if (bOk)
            return m_iNbBytes > -2 * (int)m_poSamples->f_uiGetSize();
    }
    return false;
}

bool usnd::CPCStreamSound::f_bFillNextHalf(void)
{
    f_vReadStream();
    return f_bWriteHalf(m_poSamples->f_p_ucGetData(), m_poSamples->f_uiGetSize());
}

bool usnd::CPCStreamSound::f_bFillWithSilence(void)
{
    unsigned char *p_ucData = m_poSamples->f_p_ucGetData();
    unsigned int uiSize = m_poSamples->f_uiGetSize();

    usnd_memset(p_ucData, 0, uiSize);
    m_iNbBytes = uiSize;

    bool bOk = f_bWriteHalf(p_ucData, uiSize);

    if (bOk)
    {
        m_iNbBytes += uiSize;
        bOk = f_bWriteHalf(p_ucData, uiSize);
    }
    return bOk;
}

bool usnd::CPCStreamSound::f_bWriteHalf(void *pv_Data, unsigned int uiSize)
{
    m_bSecondHalf = !m_bSecondHalf;
    return fn_bFillBuffer(m_p_stBuffer, m_bSecondHalf ? uiSize : 0, pv_Data, uiSize);
}
