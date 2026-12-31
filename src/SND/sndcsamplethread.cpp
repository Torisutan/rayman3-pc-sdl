#include "SND/sndsampledata.hpp"
#include "SND/sndthread.hpp"
#include "SND/Specif/PC_Thread.hpp"

using namespace usnd;

#define C_uiReadAheadPeriod 16      /* milliseconds */

unsigned int  usnd::CReadAheadThreadBuffer::ms_uiCritSect = usnd_uiCreateCritSect();
CReadAheadThreadBuffer *usnd::CReadAheadThreadBuffer::ms_poNew = NULL;
CReadAheadThreadBuffer *usnd::CReadAheadThreadBuffer::ms_poFirst = NULL;
bool          usnd::CReadAheadThreadBuffer::ms_bThread = false;

static unsigned long __stdcall fn_ulReadAheadThread(void *pv_Param);

usnd::CReadAheadThreadBuffer::CReadAheadThreadBuffer(const sSampleFormat &ro_Format, unsigned int uiNbSamples, CBaseSource *po_Source)
    : m_uiCritSect(usnd_uiCreateCritSect()), m_p_ucBuffer((unsigned char *)usnd_malloc(ro_Format.m_uwNbBlockBytes * uiNbSamples)),
      m_p_ucEnd(m_p_ucBuffer + ro_Format.m_uwNbBlockBytes * uiNbSamples), m_p_ucRead(m_p_ucBuffer), m_p_ucWrite(m_p_ucBuffer), m_uiNbBytes(0),
      m_bEnd(false), m_bToDelete(false), m_uiPos(C_uiNoNewPos), m_poSource(po_Source), m_oFormat(ro_Format), m_poNext(NULL)
{
    if (!ms_bThread)
    {
        SND_fn_vStartThread(fn_ulReadAheadThread, NULL);
        ms_bThread = true;
    }
    usnd_vEnterCritSect(ms_uiCritSect);
    if (ms_poNew)
        m_poNext = ms_poNew;
    ms_poNew = this;
    usnd_vLeaveCritSect(ms_uiCritSect);
}

usnd::CReadAheadThreadBuffer::~CReadAheadThreadBuffer()
{
    if (m_poSource)
        delete m_poSource;
    usnd_free(m_p_ucBuffer);
    usnd_vDeleteCritSect(m_uiCritSect);
}

void usnd::CReadAheadThreadBuffer::f_vAskToDelete(void)
{
    m_bToDelete = true;
}

void usnd::CReadAheadThreadBuffer::fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End)
{
    usnd_vEnterCritSect(m_uiCritSect);          /* FIX(BUGS.md#96): held while the bytes are taken */

    unsigned int uiPart = m_uiNbBytes;
    unsigned int uiSize = ro_Data.m_p_stFormat->m_uwNbBlockBytes * ro_Data.m_uiNbSamples;

    if (uiSize < uiPart)
        uiPart = uiSize;
    f_vTakeBytes((unsigned char *)ro_Data.m_pvData, uiPart);
    ro_Data.m_uiNbSamples = uiPart / m_oFormat.m_uwNbBlockBytes;
    m_uiNbBytes -= uiPart;
    if (pi_End)
    {
        if (m_bEnd && !m_uiNbBytes)
            *pi_End = E_PullEnd;
        else if (!m_uiNbBytes)
            *pi_End = E_PullLate;
        else
            *pi_End = E_PullMore;
    }
    usnd_vLeaveCritSect(m_uiCritSect);
}

unsigned int usnd::CReadAheadThreadBuffer::fv_uiSetPos(unsigned int uiPos)
{
    /* FIX(BUGS.md#96): the lock of the buffer, not that of the list; the thread sets m_p_ucWrite, it may be filling */
    usnd_vEnterCritSect(m_uiCritSect);
    m_p_ucRead = m_p_ucBuffer;
    m_uiPos = uiPos;
    m_uiNbBytes = 0;
    m_bEnd = false;
    usnd_vLeaveCritSect(m_uiCritSect);
    return uiPos;
}

const sSampleFormat &usnd::CReadAheadThreadBuffer::f_roGetBufferFormat(void)
{
    return m_oFormat;
}

static unsigned long __stdcall fn_ulReadAheadThread(void *pv_Param)
{
    for (;;)
    {
        usnd_vEnterCritSect(CReadAheadThreadBuffer::ms_uiCritSect);
        if (CReadAheadThreadBuffer::ms_poNew)
        {
            CReadAheadThreadBuffer *po_Last = CReadAheadThreadBuffer::ms_poNew;

            while (po_Last->m_poNext)
                po_Last = po_Last->m_poNext;
            po_Last->m_poNext = CReadAheadThreadBuffer::ms_poFirst;
            CReadAheadThreadBuffer::ms_poFirst = CReadAheadThreadBuffer::ms_poNew;
            CReadAheadThreadBuffer::ms_poNew = NULL;
        }
        usnd_vLeaveCritSect(CReadAheadThreadBuffer::ms_uiCritSect);

        CReadAheadThreadBuffer *po_Prev = NULL;
        CReadAheadThreadBuffer *po_Buffer = CReadAheadThreadBuffer::ms_poFirst;

        while (po_Buffer)
        {
            if (po_Buffer->f_bUpdateBuffer())
            {
                po_Prev = po_Buffer;
                po_Buffer = po_Buffer->m_poNext;
            }
            else
            {
                if (po_Prev)
                    po_Prev->m_poNext = po_Buffer->m_poNext;
                else
                    CReadAheadThreadBuffer::ms_poFirst = po_Buffer->m_poNext;
                delete po_Buffer;
                if (po_Prev)
                    po_Buffer = po_Prev->m_poNext;
                else
                    po_Buffer = CReadAheadThreadBuffer::ms_poFirst;
            }
        }
        SND_fn_vSleep(C_uiReadAheadPeriod);
    }
}

bool usnd::CReadAheadThreadBuffer::f_bUpdateBuffer(void)
{
    if (m_bToDelete)
        return false;

    unsigned int uiNbBytes = m_uiNbBytes;

    if (!m_bEnd && uiNbBytes < (unsigned int)(m_p_ucEnd - m_p_ucBuffer))
        f_vFillBytes(m_p_ucEnd - m_p_ucBuffer - uiNbBytes);
    return true;
}

void usnd::CReadAheadThreadBuffer::f_vTakeBytes(unsigned char *p_ucDest, unsigned int uiSize)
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

void usnd::CReadAheadThreadBuffer::f_vFillBytes(unsigned int uiSize)
{
    if (!uiSize)
        return;

    usnd_vEnterCritSect(m_uiCritSect);

    unsigned int uiNewPos = m_uiPos;

    m_uiPos = C_uiNoNewPos;
    usnd_vLeaveCritSect(m_uiCritSect);
    if (uiNewPos != C_uiNoNewPos)
    {
        m_p_ucWrite = m_p_ucBuffer;
        m_poSource->fv_uiSetPos(uiNewPos);
    }

    int iEnd = E_PullMore;
    unsigned int uiPart = uiSize;
    unsigned int uiRest = m_p_ucEnd - m_p_ucWrite;

    if (uiSize > uiRest)
        uiPart = uiRest;

    CWaveBlock st_Data(m_p_ucWrite, m_oFormat, uiPart / m_oFormat.m_uwNbBlockBytes);

    m_poSource->fv_vPull(st_Data, 0, &iEnd);

    unsigned int uiDone = st_Data.m_p_stFormat->m_uwNbBlockBytes * st_Data.m_uiNbSamples;

    usnd_vEnterCritSect(m_uiCritSect);

    bool bOld = m_uiPos != C_uiNoNewPos;          /* a new position came meanwhile: these samples are not wanted */

    if (!bOld)
    {
        m_p_ucWrite += uiDone;
        m_bEnd = iEnd == E_PullEnd;
        m_uiNbBytes += uiDone;
    }
    usnd_vLeaveCritSect(m_uiCritSect);
    if (!bOld && iEnd != E_PullEnd && uiRest <= uiSize)
    {
        m_p_ucWrite = m_p_ucBuffer;
        f_vFillBytes(uiSize - uiDone);
    }
}
