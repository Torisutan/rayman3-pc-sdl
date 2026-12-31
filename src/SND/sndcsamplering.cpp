#include "SND/sndsampledata.hpp"
#include "SND/sndthread.hpp"

using namespace usnd;

unsigned int  usnd::CReadAheadBuffer::ms_uiCritSect;
CReadAheadBuffer *usnd::CReadAheadBuffer::ms_poNew = NULL;
CReadAheadBuffer *usnd::CReadAheadBuffer::ms_poFirst = NULL;

usnd::CReadAheadBuffer::CReadAheadBuffer(const sSampleFormat &ro_Format, unsigned int uiNbSamples)
    : m_uiSourceOutput(C_uiNoOutput), m_p_ucBuffer((unsigned char *)usnd_malloc(ro_Format.m_uwNbBlockBytes * uiNbSamples)),
      m_p_ucEnd(m_p_ucBuffer + ro_Format.m_uwNbBlockBytes * uiNbSamples), m_p_ucRead(m_p_ucBuffer), m_p_ucWrite(m_p_ucBuffer), m_uiNbBytes(0),
      m_bEnd(false), m_bToDelete(false), m_uiCritSect(usnd_uiCreateCritSect()), m_oFormat(ro_Format), m_poSource(NULL), m_poNext(NULL)
{
}

usnd::CReadAheadBuffer::~CReadAheadBuffer()
{
    usnd_free(m_p_ucBuffer);
    usnd_vDeleteCritSect(m_uiCritSect);
}

void usnd::CReadAheadBuffer::fs_vReadAheadAll(void)
{
    usnd_vEnterCritSect(ms_uiCritSect);
    if (ms_poNew)
    {
        CReadAheadBuffer *po_Last = ms_poNew;

        while (po_Last->m_poNext)
            po_Last = po_Last->m_poNext;
        po_Last->m_poNext = ms_poFirst;
        ms_poFirst = ms_poNew;
        ms_poNew = NULL;
    }
    usnd_vLeaveCritSect(ms_uiCritSect);

    CReadAheadBuffer **ppo_Buffer = &ms_poFirst;

    while (*ppo_Buffer)
    {
        CReadAheadBuffer *po_Buffer = *ppo_Buffer;

        if (po_Buffer->f_bReadAhead())
            ppo_Buffer = &po_Buffer->m_poNext;
        else
        {
            *ppo_Buffer = po_Buffer->m_poNext;
            delete po_Buffer;
        }
    }
}

void usnd::CReadAheadBuffer::f_vDeleteLater(void)
{
    usnd_vEnterCritSect(m_uiCritSect);
    m_bToDelete = true;
    usnd_vLeaveCritSect(m_uiCritSect);
}

void usnd::CReadAheadBuffer::fv_vConnectIn(CPulledBox *po_Source, unsigned int uiOutput, unsigned int uiInput)
{
    m_poSource = po_Source;
    m_uiSourceOutput = uiOutput;
}

void usnd::CReadAheadBuffer::fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End)
{
    usnd_vEnterCritSect(m_uiCritSect);

    unsigned int uiPart = m_uiNbBytes;
    unsigned int uiSize = ro_Data.m_p_stFormat->m_uwNbBlockBytes * ro_Data.m_uiNbSamples;

    if (uiSize < uiPart)
        uiPart = uiSize;
    if (uiPart)
        f_vCopyOut((unsigned char *)ro_Data.m_pvData, uiPart);
    ro_Data.m_uiNbSamples = uiPart / m_oFormat.m_uwNbBlockBytes;
    m_uiNbBytes -= uiPart;
    if (pi_End)
        *pi_End = m_bEnd && !m_uiNbBytes ? E_PullEnd : E_PullMore;
    usnd_vLeaveCritSect(m_uiCritSect);
}

void usnd::CReadAheadBuffer::f_vStartReadAhead(void)
{
    usnd_vEnterCritSect(ms_uiCritSect);
    if (ms_poNew)
        m_poNext = ms_poNew;
    ms_poNew = this;
    usnd_vLeaveCritSect(ms_uiCritSect);
}

unsigned int usnd::CReadAheadBuffer::f_uiGetNbBufferedSamples(void)
{
    unsigned int uiNbSamples;

    usnd_vEnterCritSect(m_uiCritSect);
    uiNbSamples = m_uiNbBytes / m_oFormat.m_uwNbBlockBytes;
    usnd_vLeaveCritSect(m_uiCritSect);
    return uiNbSamples;
}

bool usnd::CReadAheadBuffer::f_bReadAhead(void)
{
    if (m_bToDelete)
        return false;

    unsigned int uiNbBytes = m_uiNbBytes;

    if (!m_bEnd && uiNbBytes < (unsigned int)(m_p_ucEnd - m_p_ucBuffer))
        f_vFill(m_p_ucEnd - m_p_ucBuffer - uiNbBytes);
    return true;
}

void usnd::CReadAheadBuffer::f_vCopyOut(unsigned char *p_ucDest, unsigned int uiSize)
{
    unsigned int uiRest = m_p_ucEnd - m_p_ucRead;

    while (uiRest <= uiSize)
    {
        usnd_memcpy(p_ucDest, m_p_ucRead, uiRest);
        uiSize -= uiRest;
        p_ucDest += uiRest;
        m_p_ucRead = m_p_ucBuffer;
        uiRest = m_p_ucEnd - m_p_ucBuffer;
    }
    usnd_memcpy(p_ucDest, m_p_ucRead, uiSize);
    m_p_ucRead += uiSize;
}

void usnd::CReadAheadBuffer::f_vFill(unsigned int uiSize)
{
    int iEnd = E_PullMore;
    unsigned int uiPart = uiSize;
    unsigned int uiRest = m_p_ucEnd - m_p_ucWrite;

    if (uiSize > uiRest)
        uiPart = uiRest;

    CWaveBlock st_Data(m_p_ucWrite, m_oFormat, uiPart / m_oFormat.m_uwNbBlockBytes);

    m_poSource->fv_vPull(st_Data, m_uiSourceOutput, &iEnd);

    unsigned int uiDone = st_Data.m_p_stFormat->m_uwNbBlockBytes * st_Data.m_uiNbSamples;

    m_p_ucWrite += uiDone;
    usnd_vEnterCritSect(m_uiCritSect);
    m_bEnd = iEnd == E_PullEnd;
    m_uiNbBytes += uiDone;
    usnd_vLeaveCritSect(m_uiCritSect);
    if (!m_bEnd && uiRest <= uiSize && uiPart == uiDone && m_p_ucWrite == m_p_ucEnd)
    {
        m_p_ucWrite = m_p_ucBuffer;
        f_vFill(uiSize - uiDone);
    }
}

void usnd::CReadAheadBuffer::fs_vInitReadAhead(void)
{
    ms_uiCritSect = usnd_uiCreateCritSect();
}

void usnd::CReadAheadBuffer::fs_vDesInitReadAhead(void)
{
    if (ms_uiCritSect)
        usnd_vDeleteCritSect(ms_uiCritSect);
}
