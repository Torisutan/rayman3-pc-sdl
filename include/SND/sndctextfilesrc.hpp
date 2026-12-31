#ifndef SND_SNDCTEXTFILESRC_HPP
#define SND_SNDCTEXTFILESRC_HPP

#include <stdio.h>
#include "FIL/Specif/path.h"
#include "SND/sstring.hpp"

#define M_MIN(a, b) ((a) < (b) ? (a) : (b))

class CTextFile
{
public:
    enum { E_INVALID_SIZE = 0xFFFFFFFF };

    CTextFile(const char *pch_FilePath) : mostringName(pch_FilePath), m_pFile(NULL), m_dwSize((unsigned int)E_INVALID_SIZE)
    {
        if (mostringName.length())
            m_pFile = FIL_fn_p_stOpen(mostringName.c_str(), "rb");
        if (m_pFile)
        {
            fseek(m_pFile, 0, SEEK_END);
            m_dwSize = (unsigned int)ftell(m_pFile);
            fseek(m_pFile, 0, SEEK_SET);
        }
    }
    ~CTextFile()
    {
        if (m_pFile)
            fclose(m_pFile);
    }
    unsigned int mfn_dwGetSize(void) { return m_dwSize; }
    usnd::sstring mostringName;
    FILE         *m_pFile;
    unsigned int  m_dwSize;
    int           eState;
};

class CTextFileSrc : public CTextFile
{
public:
    enum { E_BUFFER_SIZE = 1024 };

    CTextFileSrc(const char *pch_FilePath);
    bool mfn_bRead(void *p_Buffer);
    char *mfn_pchParseChar(void) const;
    void mfn_vAdvance(char *pch_StringNext, unsigned int dw_Size)
    {
        if (mpchCurrent < mpchBuffer2 && pch_StringNext >= mpchBuffer2)
            mfn_bRead(mpchBuffer1);

        if (pch_StringNext == mpchBufferEnd)
        {
            mfn_bRead(mpchBuffer2);
            pch_StringNext = mpchBuffer1;
        }

        mpchCurrent = pch_StringNext;
        mdwPosition += dw_Size;
    }
    bool mfn_bIsEndOfLine(void) const { return *mpchCurrent == '\n' || *mpchCurrent == '\r'; }
    bool mfn_bRead(usnd::sstring &ro_Sentence);
    int          eCTextFileSrc;
    char        *mpchBuffer1;
    char        *mpchBuffer2;
    char        *mpchBufferEnd;
    char         mchBuffer[2 * E_BUFFER_SIZE];
    char        *mpchCurrent;
    unsigned int mdwPosition;
};

#endif
