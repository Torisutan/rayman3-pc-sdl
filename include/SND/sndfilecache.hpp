#ifndef SND_SNDFILECACHE_HPP
#define SND_SNDFILECACHE_HPP

#include "SND/sndflow.hpp"
#include "SND/sstring.hpp"

#include "SND/Specif/PC_Files.hpp"

namespace usnd
{
class CCachedFile
{
public:
    SND_M_UsndNewDelete
    CCachedFile(const char *czName, const char *czMode, FILE *p_File);
    ~CCachedFile();
    bool f_bIsFile(const char *czName, const char *czMode);

    void f_vStart(int iFrom)
    {
        if (!m_bStarted)
        {
            if (iFrom != SEEK_CUR)
            {
                fpos_t stPos = 0;

                SND_fn_iSetFilePos(m_pFile, &stPos);
            }
            m_bStarted = true;
        }
    }
    unsigned int f_uiSeek(long lOffset, int iFrom)
    {
        f_vStart(iFrom);
        return SND_fn_iSeekFile(m_pFile, lOffset, iFrom);
    }
    unsigned int f_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount)
    {
        f_vStart(SEEK_SET);
        return SND_fn_uiReadFile(pv_Data, uiSize, uiCount, m_pFile);
    }
    CCachedFile *m_poNext;
    sstring        m_strName;
    sstring        m_strMode;
    FILE          *m_pFile;
    bool           m_bStarted;
};

CCachedFile *fn_poOpenCachedFile(const char *czName, const char *czMode);
int fn_iCloseCachedFile(CCachedFile *po_File);

class CPartFileSrcFlow : public CSrcFlow
{
public:
    SND_M_UsndNewDelete
    CPartFileSrcFlow(const char *czName, unsigned int uiBegin, unsigned int uiSize);
    virtual ~CPartFileSrcFlow();
    virtual unsigned int fv_uiGetPos(void);
    virtual unsigned int fv_uiSetPos(int iOffset, ESEEKMODE e_Mode);
    virtual bool fv_bIsEnd(void);
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount);
    CCachedFile *m_poFile;
    unsigned int   m_uiBegin;
    unsigned int   m_uiSize;
    unsigned int   m_uiPos;
};
}

#endif
