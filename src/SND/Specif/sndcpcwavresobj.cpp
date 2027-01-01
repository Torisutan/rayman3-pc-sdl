#include <math.h>
#include "SND/sndcwavresdata.hpp"

using namespace usnd;

usnd::CPCStaticWavResObj::CPCStaticWavResObj(CPCWavResData &ro_ResData) : CPCWavResObj(ro_ResData)
{
    m_uiChannel = m_poSample->fv_uiOpenChannel();
    fv_vSetVol(m_o2DParams.m_fVol);
    m_poSample->fv_vSetPitch(ro_ResData.m_fPitch, m_uiChannel);
}

usnd::CPCStaticWavResObj::~CPCStaticWavResObj()
{
    CPCWavResData &ro_ResData = (CPCWavResData &)f_roGetResData();

    if (m_uiChannel)
    {
        m_poSample->fv_vCloseChannel(m_uiChannel);
        m_uiChannel = 0;
    }
    ro_ResData.f_vResObjDeleted(this);
}

void usnd::CPCStaticWavResObj::fv_vNotify(void *pv_Sender, void *pv_Param)
{
    m_poEndNotifTarget->fv_vNotify(this, 0);
}

void usnd::CPCStaticWavResObj::fv_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    switch (uiCmd)
    {
    case E_CmdSetEndNotif:
        m_poEndNotifTarget = *(SND_M_ProgRef(CNotifTarget) *)pv_Param;
        m_poSample->fv_bSetEopCB(m_uiChannel, CConvertNotifToCB::fs_pfnGetCallback(), CConvertNotifToCB::fs_pvGetParam(this));
        break;
    default:
        CWavResObj::fv_vExecCmd(uiCmd, pv_Param);
        break;
    }
}

usnd::CPCSilentWavResObj::CPCSilentWavResObj(CPCWavResData &ro_ResData) : CPCWavResObj(ro_ResData)
{
}

usnd::CPCSilentWavResObj::~CPCSilentWavResObj()
{
}

usnd::CPCWavResObj::CPCWavResObj(CPCWavResData &ro_ResData) : CWavResObj(ro_ResData)
{
    CPCWaveFileIdObj *po_File = (CPCWaveFileIdObj *)(CWaveFileIdObj *)ro_ResData.m_oWaveFile;

    if (po_File)            /* FIX(BUGS.md#95) */
        m_poSample = po_File->f_poGetSample();
    if (m_poSample && (ro_ResData.m_ucWavFlags & CWavResData::E_Loop))
        ((CPCStaticSample *)m_poSample)->f_vSetLooping(true);
}

usnd::CPCWavResObj::~CPCWavResObj()
{
}

CConvertNotifToCB::tdfnProc usnd::CConvertNotifToCB::fs_pfnGetCallback(void)
{
    return fs_vCallback;
}

void usnd::CConvertNotifToCB::fs_vCallback(void *pv_This)
{
    ((CNotifTarget *)pv_This)->fv_vNotify(NULL, 0);
}
