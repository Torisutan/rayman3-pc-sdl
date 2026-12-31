#include "SND/smap.hpp"
#include "SND/sndsampledata.hpp"

using namespace usnd;

#define C_iNoFirstSample  1000000000
#define C_uiNoSamplePos   0xFFFE0000
#define C_iNbBytesNearEnd 5000

usnd::CAdpcmDecoder::CAdpcmDecoder(CAdpcmReader *po_Reader)
{
    m_poReader = po_Reader;
    m_bNotUsed = false;
    m_uiNbSampleBytes = 0;
    m_bHeaderRead = false;
    m_bStateRead = false;
    m_pvDecoded = NULL;
    m_pvCodes = NULL;
    m_p_ucPart = NULL;
    m_stBlock.m_pvData = NULL;
    m_pvSamples = NULL;
    m_uiBlock = 0;
    m_uiCodesSize = 0;
    m_uiDecodedSize = 0;
    m_stBlock.m_uiSize = 0;
    m_uiNbPartBytes = 0;
    m_uiPos = 0;
    m_bPosSet = false;
    m_iNbSkip = 0;
    m_uiStateBlock = 0;
    m_iResultAtEnd = E_Ok;
    m_p_stParams = (sAdpcmParams *)usnd_malloc(sizeof(sAdpcmParams));
    m_p_stStates = NULL;
}

usnd::CAdpcmDecoder::~CAdpcmDecoder()
{
    if (m_stBlock.m_pvData)
        usnd_free(m_stBlock.m_pvData);
    if (m_pvSamples)
        usnd_free(m_pvSamples);
    if (m_pvDecoded)
        usnd_free(m_pvDecoded);
    if (m_pvCodes)
        usnd_free(m_pvCodes);
    if (m_p_ucPart)
        usnd_free(m_p_ucPart);
    if (m_p_stParams)
        usnd_free(m_p_stParams);
    if (m_p_stStates)
        usnd_free(m_p_stStates);
}

bool usnd::CAdpcmDecoder::f_bSetFormat(sAdpcmFormat *p_stFormat)
{
    bool bReturn = true;

    if (p_stFormat->m_uwNbBits == 16)
        m_uiNbSampleBytes = p_stFormat->m_uwNbChannels * 2;
    else
        bReturn = false;
    m_p_stStates = (sAdpcmState *)usnd_malloc(p_stFormat->m_uwNbChannels * sizeof(sAdpcmState));
    m_stFormat.m_uiFrequency = p_stFormat->m_uiFrequency;
    m_stFormat.m_uwNbChannels = p_stFormat->m_uwNbChannels;
    m_stFormat.m_uwNbBits = p_stFormat->m_uwNbBits;
    return bReturn;
}

void usnd::CAdpcmDecoder::f_vResetDecoder(void)
{
    m_iState = E_Ok;
    m_bNotUsed = false;
    m_uiNbSampleBytes = 0;
    m_bHeaderRead = false;
    m_bStateRead = false;
    m_uiBlock = 0;
    m_uiNbPartBytes = 0;
    m_uiPos = 0;
    m_bPosSet = false;
    m_iNbSkip = 0;
    m_uiStateBlock = 0;
    m_iResultAtEnd = E_Ok;
}

bool usnd::CAdpcmDecoder::f_bStartDecoding(void)
{
    m_p_stParams->m_uiNbBits = 4;
    m_p_stParams->m_uiNbChannels = 1;
    m_p_stParams->m_uiVersion = 1;
    m_bHeaderRead = true;

    unsigned int uiSize = m_p_stParams->m_uiNbBlockValues * 8 / m_p_stParams->m_uiNbBits;

    if (m_stBlock.m_uiSize != uiSize)
    {
        m_stBlock.m_uiSize = uiSize;
        if (m_stBlock.m_pvData == NULL)
            m_stBlock.m_pvData = usnd_malloc(uiSize);
        else
            m_stBlock.m_pvData = usnd_realloc(m_stBlock.m_pvData, uiSize);
        if (m_stBlock.m_pvData == NULL)
            return false;
        m_uiNbSamples = 0;
        if (m_pvSamples == NULL)
            m_pvSamples = usnd_malloc(m_stBlock.m_uiSize * 8 / m_p_stParams->m_uiNbBits * m_uiNbSampleBytes + 8);
        else
            m_pvSamples = usnd_realloc(m_pvSamples, m_stBlock.m_uiSize * 8 / m_p_stParams->m_uiNbBits * m_uiNbSampleBytes + 8);
        if (m_pvSamples == NULL)
            return false;
    }
    for (int i = 0; i < m_stFormat.m_uwNbChannels; i++)
    {
        int j;

        for (j = 0; j < 4; j++)
        {
            m_p_stStates[i].m_a4_wReconstructed[j] = 0;
            m_p_stStates[i].m_a4_wZeroCoef[j] = 0;
        }
        for (j = 0; j < 5; j++)
            m_p_stStates[i].m_a5_wDifference[j] = 0;
        m_p_stStates[i].m_iStep = 5;
        m_p_stStates[i].m_wPoleCoef1 = 0;
        m_p_stStates[i].m_wPoleCoef2 = 0;
        m_p_stStates[i].m_iLastZeros = 0;
        m_p_stStates[i].m_iLastZeros2 = 0;
    }
    return true;
}

void usnd::CAdpcmDecoder::f_vSetSamplePos(unsigned int uiPos)
{
    f_uiSetBytePos(0);
    m_bPosSet = true;
    m_iNbSkip = uiPos;
    m_bHeaderRead = false;
    m_uiNbSamples = 0;
    m_uiPos = uiPos;
    m_iResultAtEnd = E_Ok;
}

unsigned int usnd::CAdpcmDecoder::f_uiGetSamplePos(void)
{
    if (m_iState == E_Finished || m_uiPos > m_stHeader.m_uiNbSamples * m_uiNbSampleBytes)
        return C_uiNoSamplePos;
    return m_uiPos;
}

unsigned int usnd::CAdpcmDecoder::f_uiSetBytePos(unsigned int uiPos)
{
    return m_poReader->f_uiSetDataPos(uiPos);
}

int usnd::CAdpcmDecoder::f_iReadBlock(sAdpcmBlock *p_stDest, unsigned int *p_uiNbRead, void *pv_NotUsed)
{
    unsigned int uiNbRead = m_poReader->f_uiReadData(p_stDest->m_pvData, p_stDest->m_uiSize);

    *p_uiNbRead = uiNbRead;
    if (uiNbRead != p_stDest->m_uiSize)
        return E_End;

    int iRest = m_poReader->f_uiGetDataSize() - m_poReader->f_uiGetDataPos();

    if (iRest <= C_iNbBytesNearEnd)
        return iRest != 0 ? E_NearEnd : E_End;
    return E_Ok;
}

int usnd::CAdpcmDecoder::f_iDecodeSamples(sAdpcmSamples *p_stDest, unsigned int *p_uiNbDone, int iNotUsed)
{
    unsigned int uiNb = p_stDest->m_uiNb;
    unsigned int uiNbRead = 0;
    int a6_iFirst[6] = { C_iNoFirstSample, C_iNoFirstSample, C_iNoFirstSample, C_iNoFirstSample, C_iNoFirstSample, C_iNoFirstSample };
    int iResult = E_Error;
    int iLast = E_Error;
    int i;

    if (m_iState == E_Finished)
    {
        *p_uiNbDone = 0;
        return E_Finished;
    }
    if (m_iState == E_Paused)
    {
        *p_uiNbDone = 0;
        return E_Paused;
    }

    if (!m_bHeaderRead)
    {
        sAdpcmBlock st_Header;

        st_Header.m_pvData = &m_stHeader;
        st_Header.m_uiSize = sizeof(m_stHeader);
        iResult = f_iReadBlock(&st_Header, &uiNbRead, this);
        iLast = iResult;
        if (iResult != E_Ok && iResult != E_NearEnd)
        {
            *p_uiNbDone = 0;
            return iResult;
        }
        if (m_stHeader.m_uiVersion != E_Version)
        {
            m_iState = E_Finished;
            *p_uiNbDone = 0;
            return E_Finished;
        }
        m_p_stParams->m_uiNbBlockValues = m_stHeader.m_uiNbBlockValues;
        if (!f_bStartDecoding())
        {
            m_iState = E_Finished;
            *p_uiNbDone = 0;
            return E_Finished;
        }
        m_p_stParams->m_uiNbChannels = m_stHeader.m_uiNbChannels;
        m_p_stParams->m_uiNbBits = m_stHeader.m_uiNbBits;
        m_p_stParams->m_uiType = m_stHeader.m_uiType;
        m_p_stParams->m_uiVersion = m_stHeader.m_uiVersion;
        m_p_stParams->m_uiStereoMode = m_stHeader.m_uiStereoMode;
        m_p_stParams->m_uiNbStateBlocks = m_stHeader.m_uiNbStateBlocks;
        m_uiStateBlock = m_p_stParams->m_uiNbStateBlocks;
        if (m_p_stParams->m_uiNbChannels != 1 && m_p_stParams->m_uiNbChannels != 2 && m_p_stParams->m_uiNbChannels != 4 && m_p_stParams->m_uiNbChannels != 6)
        {
            *p_uiNbDone = 0;
            return E_Error;
        }
        if (m_p_stParams->m_uiNbChannels > 2 && (m_p_stParams->m_uiType != E_4Bits || m_p_stParams->m_uiStereoMode != E_LeftRight))
        {
            *p_uiNbDone = 0;
            return E_Error;
        }
        m_bStateRead = false;
    }

    if (m_bPosSet)
    {
        unsigned int uiPos;
        int iBlock = m_iNbSkip * m_p_stParams->m_uiNbChannels / m_p_stParams->m_uiNbBlockValues;

        if (iBlock % 2)
            iBlock--;
        uiPos = (m_p_stParams->m_uiNbBits * m_p_stParams->m_uiNbBlockValues / 8 + 1) * iBlock + iBlock / m_p_stParams->m_uiNbStateBlocks * m_p_stParams->m_uiNbChannels * sizeof(sAdpcmState) + sizeof(m_stHeader);
        m_uiBlock = iBlock;
        if (m_uiBlock >= m_stHeader.m_uiNbBlocks)
            m_uiBlock = m_stHeader.m_uiNbBlocks - 2;
        if (iBlock - iBlock / m_p_stParams->m_uiNbStateBlocks * m_p_stParams->m_uiNbStateBlocks)
            uiPos -= m_p_stParams->m_uiNbBits * m_p_stParams->m_uiNbBlockValues / 8 + 1;
        m_iNbSkip -= m_p_stParams->m_uiNbBlockValues * iBlock / m_p_stParams->m_uiNbChannels;
        f_uiSetBytePos(uiPos);
        m_uiNbSamples = 0;
        m_bPosSet = false;
    }

    if (uiNb > m_uiNbSamples)
    {
        if (m_uiNbSamples)
        {
            usnd_memcpy(p_stDest->m_pvData, m_pvSamples, m_uiNbSamples * m_uiNbSampleBytes);
            if (m_iResultAtEnd == E_End)
            {
                *p_uiNbDone = m_uiNbSamples;
                m_iState = E_Finished;
            }
            m_uiPos += m_uiNbSamples;
            uiNb -= m_uiNbSamples;
            m_uiNbSamples = 0;
        }
        while (uiNb && m_iState != E_Finished)
        {
            if (m_uiStateBlock == m_p_stParams->m_uiNbStateBlocks)
            {
                m_stBlock.m_uiSize = m_p_stParams->m_uiNbChannels * sizeof(sAdpcmState);
                iResult = f_iReadBlock(&m_stBlock, &uiNbRead, this);
                if (iLast == E_NearEnd && iResult != E_End)
                    iResult = E_NearEnd;
                iLast = iResult;
                if (iResult != E_Ok && iResult != E_NearEnd)
                {
                    usnd_memcpy(m_p_ucPart + m_uiNbPartBytes, m_stBlock.m_pvData, uiNbRead);
                    m_uiNbPartBytes += uiNbRead;
                    *p_uiNbDone = 0;
                    return iResult;
                }
                if (m_uiNbPartBytes)
                {
                    usnd_memcpy(m_p_ucPart + m_uiNbPartBytes, m_stBlock.m_pvData, m_stBlock.m_uiSize);
                    m_uiNbPartBytes += m_stBlock.m_uiSize;
                    usnd_memcpy(m_stBlock.m_pvData, m_p_ucPart, m_uiNbPartBytes);
                    m_stBlock.m_uiSize = m_uiNbPartBytes;
                    m_uiNbPartBytes = 0;
                }
                if (!m_bStateRead)
                {
                    switch (m_p_stParams->m_uiType)
                    {
                    case E_4Bits:
                        usnd_memcpy(m_p_stStates, m_stBlock.m_pvData, m_p_stParams->m_uiNbChannels * sizeof(sAdpcmState));
                        break;
                    case E_6Bits:
                        usnd_memcpy(m_p_stStates, m_stBlock.m_pvData, m_p_stParams->m_uiNbChannels * sizeof(sAdpcmState));
                        break;
                    }
                    for (i = 0; i < (int)m_p_stParams->m_uiNbChannels; i++)
                        a6_iFirst[i] = m_p_stStates[i].m_iLastZeros;
                }
                m_bStateRead = true;
                m_uiStateBlock = 0;
            }
            m_uiStateBlock++;
            m_uiBlock++;
            if (m_uiBlock < m_stHeader.m_uiNbBlocks)
            {
                m_stBlock.m_uiSize = m_p_stParams->m_uiNbBlockValues * m_p_stParams->m_uiNbBits / 8 + 1;
                iResult = f_iReadBlock(&m_stBlock, &uiNbRead, this);
                if (iLast == E_NearEnd && iResult != E_End)
                    iResult = E_NearEnd;
                iLast = iResult;
                if (iResult != E_Ok && iResult != E_NearEnd)
                {
                    m_uiBlock--;
                    m_uiStateBlock--;
                    *p_uiNbDone = 0;
                    return iResult;
                }
                m_uiNbSamples = m_p_stParams->m_uiNbBlockValues / m_p_stParams->m_uiNbChannels;
                m_p_stParams->m_uiNbValues = m_p_stParams->m_uiNbBlockValues;
            }
            else if (m_uiBlock == m_stHeader.m_uiNbBlocks)
            {
                m_stBlock.m_uiSize = m_stHeader.m_uiNbLastValues * m_p_stParams->m_uiNbBits / 8 + 1;
                iResult = f_iReadBlock(&m_stBlock, &uiNbRead, this);
                if (iLast == E_NearEnd && iResult != E_End)
                    iResult = E_NearEnd;
                iLast = iResult;
                if (iResult == E_NoData)
                {
                    m_uiBlock--;
                    m_uiStateBlock--;
                    *p_uiNbDone = 0;
                    return E_NoData;
                }
                if (iResult == E_Finished)
                {
                    *p_uiNbDone = p_stDest->m_uiNb - uiNb;
                    m_iState = E_Finished;
                    return E_Finished;
                }
                m_uiNbSamples = m_stHeader.m_uiNbLastValues / m_p_stParams->m_uiNbChannels;
                m_p_stParams->m_uiNbValues = m_stHeader.m_uiNbLastValues;
            }
            else
            {
                m_iState = E_Finished;
                *p_uiNbDone = 0;
                return E_Error;
            }
            if (!f_bDecodeBlock(uiNbRead))
            {
                m_iState = E_Finished;
                *p_uiNbDone = 0;
                return E_Error;
            }
            if (a6_iFirst[0] != C_iNoFirstSample)
            {
                for (i = 0; i < (int)m_p_stParams->m_uiNbChannels; i++)
                    ((short *)m_pvSamples)[i] = (short)a6_iFirst[i];
            }

            int iNbReady = m_uiNbSamples - m_iNbSkip;

            if (iNbReady < 0)
            {
                m_iNbSkip -= m_uiNbSamples;
                m_uiNbSamples = 0;
            }
            else
            {
                /* FIX(BUGS.md#52) */
                if ((unsigned int)iNbReady < uiNb)
                {
                    usnd_memcpy((char *)p_stDest->m_pvData + (p_stDest->m_uiNb - uiNb) * m_uiNbSampleBytes, (char *)m_pvSamples + m_iNbSkip * m_uiNbSampleBytes, iNbReady * m_uiNbSampleBytes);
                    m_uiPos += m_uiNbSamples - m_iNbSkip;
                    uiNb -= m_uiNbSamples - m_iNbSkip;
                    m_iNbSkip = 0;
                    m_uiNbSamples = 0;
                }
                else
                {
                    usnd_memcpy((char *)p_stDest->m_pvData + (p_stDest->m_uiNb - uiNb) * m_uiNbSampleBytes, (char *)m_pvSamples + m_iNbSkip * m_uiNbSampleBytes, uiNb * m_uiNbSampleBytes);
                    m_uiPos += m_iNbSkip + uiNb;
                    usnd_memmove(m_pvSamples, (char *)m_pvSamples + (m_iNbSkip + uiNb) * m_uiNbSampleBytes, (m_uiNbSamples - m_iNbSkip - uiNb) * m_uiNbSampleBytes);
                    m_uiNbSamples -= m_iNbSkip + uiNb;
                    uiNb = 0;
                    m_iNbSkip = 0;
                }
                if (iResult == E_End)
                {
                    if (m_uiNbSamples > 0)
                    {
                        m_uiBlock--;
                        iResult = E_Ok;
                        m_iResultAtEnd = E_End;
                        m_uiStateBlock = 0;
                    }
                    else
                        m_iState = E_Finished;
                }
            }
        }
    }
    else
    {
        usnd_memcpy((char *)p_stDest->m_pvData + (p_stDest->m_uiNb - uiNb) * m_uiNbSampleBytes, m_pvSamples, uiNb * m_uiNbSampleBytes);
        m_uiPos += uiNb;
        *p_uiNbDone = p_stDest->m_uiNb;
        /* FIX(BUGS.md#20) */
        usnd_memmove(m_pvSamples, (char *)m_pvSamples + uiNb * m_uiNbSampleBytes, (m_uiNbSamples - uiNb) * m_uiNbSampleBytes);
        m_uiNbSamples -= uiNb;
        uiNb = 0;
        if (m_uiNbSamples == 0 && m_iResultAtEnd == E_End)
            iResult = E_End;
        else
            iResult = E_Ok;
    }

    *p_uiNbDone = p_stDest->m_uiNb - uiNb;
    if (m_iState == E_Finished || *p_uiNbDone == 0)
    {
        m_iState = E_Finished;
        return E_End;
    }
    if (iResult == E_End)
        m_iState = E_Finished;
    return iResult;
}
