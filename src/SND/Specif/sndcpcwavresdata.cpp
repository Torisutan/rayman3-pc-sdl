#include "SND/sndcwavresdata.hpp"

using namespace usnd;

CClassInfo usnd::CPCWavResData::ms_oClassInfo("CPCWavResData", sizeof(CPCWavResData), 3, &CWavResData::ms_oClassInfo, fs_poCreateObj, 0);

const CClassInfo &usnd::CPCWavResData::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

CRTTIClass *usnd::CPCWavResData::fs_poCreateObj(void)
{
    return new CPCWavResData;
}

usnd::CPCWavResData::CPCWavResData(void) : m_iNbStaticObjs(0)
{
}

const CClassInfo &usnd::CPCWavResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

usnd::CPCWavResData::~CPCWavResData()
{
    if (!(m_oWaveFile.f_roGetId() == CUUID::ms_NULL))
    {
        delete (CWaveFileIdObj *)m_oWaveFile;
        m_oWaveFile = NULL;
    }
}

CResObj *usnd::CPCWavResData::fv_poCreateResObj(void)
{
    CResObj *po_Obj;
    CWaveFileIdObj *po_File = m_oWaveFile;

    if (!po_File)
        po_Obj = new CPCSilentWavResObj(*this);
    else if (!(po_File->m_ucFileFlags & CWaveFileIdObj::E_Streamed))
    {
        m_iNbStaticObjs++;
        po_Obj = new CPCStaticWavResObj(*this);
    }
    else
        po_Obj = new CPCStreamWavResObj(*this);
    if (ms_poResObjCreationNotifTarget)
        ms_poResObjCreationNotifTarget->fv_vResObjCreated(*this, po_Obj);
    return po_Obj;
}

void usnd::CPCWavResData::f_vResObjDeleted(CResObj *po_Obj)
{
    m_iNbStaticObjs--;
}

void usnd::CPCWavResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CWavResData::fv_vReadFromFlow(ro_Flow);
    if (!CFlowContext::fs_poGetFlowContext(ro_Flow)->f_bInEditor())
        m_oWaveFile.f_vSetId(m_oWaveFileId);
}

void usnd::CPCWavResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CWavResData::fv_vWriteToFlow(ro_Flow);
}
