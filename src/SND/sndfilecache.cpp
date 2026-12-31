#include "SND/sndfilecache.hpp"
#include "SND/sndthread.hpp"

using namespace usnd;

unsigned int          g_uiFileCacheCritSect = usnd_uiCreateCritSect();
CCachedFile        *g_poFirstCachedFile = NULL;
unsigned int          g_uiNbCachedFiles = 0;
unsigned int          g_uiNbMaxCachedFiles = 6;

usnd::CCachedFile::CCachedFile(const char *czName, const char *czMode, FILE *p_File)
    : m_poNext(NULL), m_strName(czName), m_strMode(czMode), m_pFile(p_File), m_bStarted(true)
{
}

usnd::CCachedFile::~CCachedFile()
{
    SND_fn_iCloseFile(m_pFile);
}

CCachedFile *usnd::fn_poOpenCachedFile(const char *czName, const char *czMode)
{
    usnd_vEnterCritSect(g_uiFileCacheCritSect);

    CCachedFile *po_File = g_poFirstCachedFile;

    if (po_File)
    {
        if (po_File->f_bIsFile(czName, czMode))
            g_poFirstCachedFile = po_File->m_poNext;
        else
        {
            CCachedFile *po_Prev = po_File;

            po_File = po_File->m_poNext;
            while (po_File && !po_File->f_bIsFile(czName, czMode))
            {
                po_Prev = po_File;
                po_File = po_File->m_poNext;
            }
            if (po_File)
                po_Prev->m_poNext = po_File->m_poNext;
        }
    }
    if (po_File)
    {
        g_uiNbCachedFiles--;
        po_File->m_poNext = NULL;
    }
    else
    {
        FILE *p_File = SND_fn_pOpenFile(czName, czMode);

        po_File = p_File ? new CCachedFile(czName, czMode, p_File) : NULL;
    }
    usnd_vLeaveCritSect(g_uiFileCacheCritSect);
    return po_File;
}

int usnd::fn_iCloseCachedFile(CCachedFile *po_File)
{
    usnd_vEnterCritSect(g_uiFileCacheCritSect);
    if (!g_uiNbMaxCachedFiles)
    {
        if (po_File)
            delete po_File;
    }
    else
    {
        po_File->m_bStarted = false;
        if (g_uiNbCachedFiles == g_uiNbMaxCachedFiles)
        {
            CCachedFile *po_Last = g_poFirstCachedFile;

            if (!po_Last->m_poNext)
            {
                delete po_Last;
                g_poFirstCachedFile = NULL;
            }
            else
            {
                while (po_Last->m_poNext->m_poNext)
                    po_Last = po_Last->m_poNext;
                delete po_Last->m_poNext;
                po_Last->m_poNext = NULL;
            }
        }
        else
            g_uiNbCachedFiles++;
        po_File->m_poNext = g_poFirstCachedFile;
        g_poFirstCachedFile = po_File;
    }
    usnd_vLeaveCritSect(g_uiFileCacheCritSect);
    return 0;
}

bool usnd::CCachedFile::f_bIsFile(const char *czName, const char *czMode)
{
    if (m_strMode == czMode && m_strName == czName)
        return true;
    return false;
}
