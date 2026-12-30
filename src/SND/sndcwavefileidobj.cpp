#include "SND/sndcwavresdata.hpp"
#include "SND/sndcflowcontext.hpp"
#include "SND/sndpath.hpp"

#include <string.h>

using namespace usnd;

CClassInfo usnd::CWaveFileIdObj::ms_oClassInfo("CWaveFileIdObj", sizeof(CWaveFileIdObj), 3, &CRefIdObj::ms_oClassInfo, fs_poCreateObj, 0);

const CClassInfo &usnd::CWaveFileIdObj::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

CRTTIClass *usnd::CWaveFileIdObj::fs_poCreateObj(void)
{
    return new CWaveFileIdObj;
}

usnd::CWaveFileIdObj::CWaveFileIdObj(void) : m_fUnknown10(0.0f), m_uiFilePos(0), m_uiUnknown18(0), m_poEdiWaveFile(NULL)
{
    m_ucFileFlags = E_ExternalFile;
}

const CClassInfo &usnd::CWaveFileIdObj::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

usnd::CWaveFileIdObj::~CWaveFileIdObj()
{
    delete m_poEdiWaveFile;
    m_poEdiWaveFile = NULL;
}

CEdiWaveFile *usnd::CWaveFileIdObj::f_poGetEdiWaveFile(void)
{
    return m_poEdiWaveFile;
}

void usnd::CWaveFileIdObj::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CRefIdObj::fv_vReadFromFlow(ro_Flow);
    ReadFromFlow(ro_Flow, m_uiUnknown28);
    ReadFromFlow(ro_Flow, m_fUnknown10);
    if (m_fUnknown10 > 0.0f)
        m_fUnknown10 = 0.0f;
    if (m_uiUnknown28 < 3)
    {
        bool bValue;

        ReadFromFlow(ro_Flow, bValue);
        f_vSetFlag(E_ExternalFile, bValue);
        ReadFromFlow(ro_Flow, bValue);
        f_vSetFlag(E_Streamed, bValue);
    }
    else
        ro_Flow.fv_uiRead(&m_ucFileFlags, 1, 1);

    CFlowContext *po_Context = CFlowContext::fs_poGetFlowContext(ro_Flow);

    if (f_bGetFlag(E_ExternalFile))
    {
        char cz_Path[256];

        ReadFromFlow(ro_Flow, m_oRelativeName);
        if (m_uiUnknown28 < 2)
            ReadFromFlow(ro_Flow, m_uiFilePos);
        usnd_uiComputeAbsolutePath(po_Context->m_oName.c_str(), m_oRelativeName.c_str(), cz_Path, 0xFF);
        m_oFileName = cz_Path;
        m_uiFilePos = 0;
        if (po_Context->f_bInEditor())
            m_poEdiWaveFile->fv_bRead(m_oFileName, false);
        else
        {
            const char *cz_Name = po_Context->m_oName.c_str();
            char        cz_Extension[4];

            if (f_bGetFlag(E_Streamed))
            {
                strcpy(cz_Extension, cz_Name + strlen(cz_Name) - 3);
                _strupr(cz_Extension);
                if (strcmp("HXB", cz_Extension) == 0)
                {
                    m_poEdiWaveFile->fv_bRead(m_oFileName, f_bGetFlag(E_DataInMemory));
                    return;
                }

                unsigned int     uiUnknown = po_Context->m_uiUnknown14;
                unsigned int     uiPos = ro_Flow.fv_uiGetPos();
                unsigned int     uiSize = ro_Flow.fv_uiSetPos(0, CFlow::E_End) - uiPos;

                ro_Flow.fv_uiSetPos(uiPos, CFlow::E_Begin);

                CConfinedSrcFlow o_Flow(ro_Flow, uiSize);
                CFlowContext     o_Context(po_Context->f_bInEditor(), po_Context->m_oName.c_str(), o_Flow, uiUnknown);

                if (m_poEdiWaveFile->fv_bReadFromFlow(o_Flow, false) && f_bGetFlag(E_DataInMemory) && f_bGetFlag(E_ExternalFile))
                {
                    CStdFileSrcFlow o_File;

                    if (o_File.f_bOpen(m_oFileName.c_str()))
                    {
                        m_poEdiWaveFile->fv_bReadData(o_File);
                        o_File.f_vClose();
                    }
                }
            }
            else
            {
                strcpy(cz_Extension, cz_Name + strlen(cz_Name) - 3);
                _strupr(cz_Extension);
                if (strcmp("HXB", cz_Extension) == 0)
                {
                    m_poEdiWaveFile->fv_bRead(m_oFileName, true);
                    return;
                }

                CStdFileSrcFlow  o_File;
                unsigned int     uiUnknown = po_Context->m_uiUnknown14;
                unsigned int     uiPos = ro_Flow.fv_uiGetPos();
                unsigned int     uiSize = ro_Flow.fv_uiSetPos(0, CFlow::E_End) - uiPos;

                ro_Flow.fv_uiSetPos(uiPos, CFlow::E_Begin);

                CConfinedSrcFlow o_Flow(ro_Flow, uiSize);
                CFlowContext     o_Context(false, po_Context->m_oName.c_str(), o_Flow, uiUnknown);

                m_poEdiWaveFile->fv_bReadFromFlow(o_Flow, false);
                o_File.f_bOpen(m_oFileName.c_str());
                m_poEdiWaveFile->fv_bReadData(o_File);
                o_File.f_vClose();
            }
        }
    }
    else
    {
        unsigned int uiUnknown = po_Context->m_uiUnknown14;
        unsigned int uiPos = ro_Flow.fv_uiGetPos();
        unsigned int uiSize = ro_Flow.fv_uiSetPos(0, CFlow::E_End) - uiPos;

        ro_Flow.fv_uiSetPos(uiPos, CFlow::E_Begin);
        m_oFileName = po_Context->m_oName.c_str();
        m_uiFilePos = uiPos + uiUnknown;

        CConfinedSrcFlow o_Flow(ro_Flow, uiSize);
        CFlowContext     o_Context(po_Context->f_bInEditor(), m_oFileName.c_str(), o_Flow, m_uiFilePos);

        if (po_Context->f_bInEditor())
            m_poEdiWaveFile->fv_bReadFromFlow(o_Flow, false);
        else if (f_bGetFlag(E_Streamed))
            m_poEdiWaveFile->fv_bReadFromFlow(o_Flow, f_bGetFlag(E_DataInMemory));
        else
            m_poEdiWaveFile->fv_bReadFromFlow(o_Flow, true);
    }
}

void usnd::CWaveFileIdObj::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CRefIdObj::fv_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, fs_roGetPrivateClassInfo().m_uiVersion);
    WriteToFlow(ro_Flow, m_fUnknown10);
    WriteToFlow(ro_Flow, (char)m_ucFileFlags);
    if (m_ucFileFlags & E_ExternalFile)
    {
        char cz_Path[256];
        CFlowContext *po_Context = CFlowContext::fs_poGetFlowContext(ro_Flow);

        if (!usnd_uiComputeRelativePath(po_Context->m_oName.c_str(), m_oFileName.c_str(), cz_Path, 0xFF))
            m_oRelativeName.assign(cz_Path, strlen(cz_Path));

        unsigned int uiSize = m_oRelativeName.size();

        WriteToFlow(ro_Flow, uiSize);
        if (uiSize)
            ro_Flow.fv_uiWrite(m_oRelativeName.c_str(), uiSize, 1);
    }
    else
    {
        unsigned int uiUnknown = CFlowContext::fs_poGetFlowContext(ro_Flow)->m_uiUnknown14;

        m_oFileName = CFlowContext::fs_poGetFlowContext(ro_Flow)->m_oName.c_str();

        unsigned int uiPos = ro_Flow.fv_uiGetPos();

        m_uiFilePos = uiPos + uiUnknown;
        m_poEdiWaveFile->fv_vWriteToFlow(ro_Flow);
        m_uiUnknown18 = ro_Flow.fv_uiGetPos() - uiPos;
    }
}
