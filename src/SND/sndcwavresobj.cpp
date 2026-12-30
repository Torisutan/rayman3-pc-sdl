#include <math.h>
#include "SND/sndcwavresdata.hpp"
#include "SND/sndclink.hpp"
#include "SND/sndcresobjstate.hpp"

using namespace usnd;

#define C_dVolumeUnit 0.15          /* the volumes of the sounds are exponents of e in this unit */

usnd::CWavResObj::CWavResObj(CWavResData &ro_ResData)
    : CResObj(ro_ResData, CWavResType::fs_roGetInst()), m_uiChannel(0), m_poSample(NULL), m_uwNbVolumes(1), m_uwNbPitches(1), m_uwUsedSources(0)
{
    f_vSetVolumeSourceUsed(E_SourceDirect, true);
    f_vSetPitchSourceUsed(E_SourceDirect, true);
    for (unsigned int i = 0; i < E_NbSources; i++)
    {
        m_a3_fVolume[i] = 0.0f;
        m_a3_fPitch[i] = 1.0f;
    }
    m_o2DParams.m_fPitch = 1.0f;
    m_o2DParams.m_fSpace = 1.0f;
    m_o2DParams.m_fPan = 0.5f;
    m_o2DParams.m_fVol = 0.0f;
}

usnd::CWavResObj::~CWavResObj()
{
    if (m_uiChannel)
    {
        m_poSample->fv_vCloseChannel(m_uiChannel);
        m_uiChannel = 0;
    }
}

void usnd::CWavResObj::fv_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    CWavResData &ro_ResData = (CWavResData &)f_roGetResData();

    switch (uiCmd)
    {
    case E_CmdPlay:
        fv_vPlay();
        break;
    case E_CmdStop:
        if ((ro_ResData.m_ucWavFlags & CWavResData::E_CanBeStopped) && m_uiChannel)
        {
            m_poSample->fv_vStop(m_uiChannel);
            m_poSample->fv_vCloseChannel(m_uiChannel);
            m_uiChannel = 0;
        }
        break;
    case E_CmdPause:
        if (m_uiChannel)
        {
            if (!(ro_ResData.m_ucWavFlags & CWavResData::E_CanBeStopped))
                m_poSample->fv_vStop(m_uiChannel);
            else
                m_poSample->fv_vPause(m_uiChannel);
        }
        break;
    case E_CmdResume:
        if (m_uiChannel)
            m_poSample->fv_vResume(m_uiChannel);
        break;
    case E_CmdIsPlaying:
        ((CBoolRefParam *)pv_Param)->f_vSetValue(fv_bIsPlaying());
        break;
    case E_CmdSetVolume:
        f_vSetVolumeOfSource(E_SourceDirect, *(float *)pv_Param);
        break;
    case E_CmdGetVolume:
        *(float *)pv_Param = f_fGetVolumeOfSource(E_SourceDirect);
        break;
    case E_CmdGetVolumeModifier:
        *(unsigned int *)pv_Param = f_uiGetVolumeModifier();
        break;
    case E_CmdReleaseVolumeModifier:
        f_vReleaseVolumeModifier(*(unsigned int *)pv_Param);
        break;
    case E_CmdSetVolumeEx:
        f_vSetVolumeOfSource(((tdstValueCmd *)pv_Param)->m_iSource, ((tdstValueCmd *)pv_Param)->m_fValue);
        break;
    case E_CmdSetPitch:
        f_vSetPitchOfSource(E_SourceDirect, *(float *)pv_Param);
        break;
    case E_CmdGetPitch:
        *(float *)pv_Param = f_fGetPitchOfSource(E_SourceDirect);
        break;
    case E_CmdGetPitchModifier:
        *(unsigned int *)pv_Param = f_uiGetPitchModifier();
        break;
    case E_CmdReleasePitchModifier:
        f_vReleasePitchModifier(*(unsigned int *)pv_Param);
        break;
    case E_CmdSetPitchEx:
        f_vSetPitchOfSource(((tdstValueCmd *)pv_Param)->m_iSource, ((tdstValueCmd *)pv_Param)->m_fValue);
        break;
    case E_CmdSetPan:
    {
        float fValue = *(float *)pv_Param;

        m_o2DParams.m_fPan = fValue;
        if (m_uiChannel && (ro_ResData.m_ucWavFlags & CWavResData::E_Use2DPan))
            m_poSample->fv_vSetPan(fValue, m_uiChannel);
        break;
    }
    case E_CmdGetPan:
        *(float *)pv_Param = m_o2DParams.m_fPan;
        break;
    case E_CmdSetSpace:
    {
        float fValue = *(float *)pv_Param;

        m_o2DParams.m_fSpace = fValue;
        if (m_uiChannel)
            m_poSample->fv_vSetSpace(fValue, m_uiChannel);
        break;
    }
    case E_CmdGetSpace:
        *(float *)pv_Param = m_o2DParams.m_fSpace;
        break;
    case E_CmdSet2DParams:
        f_vSet2DParams(*(C2DParams *)pv_Param);
        break;
    case E_CmdUses3DParams:
        ((CBoolRefParam *)pv_Param)->f_vSetValue(false);
        break;
    case E_CmdUses2DParams:
        ((CBoolRefParam *)pv_Param)->f_vSetValue(((ro_ResData.m_ucWavFlags & CWavResData::E_Use2DVolume) || (ro_ResData.m_ucWavFlags & CWavResData::E_Use2DPan)));
        break;
    }
}

void usnd::CWavResObj::fv_vPlay(void)
{
    if (m_uiChannel)
        m_poSample->fv_bPlay(m_uiChannel);
}

bool usnd::CWavResObj::fv_bIsPlaying(void)
{
    if (!m_uiChannel)
        return false;
    return m_poSample->fv_bIsPlaying(m_uiChannel);
}

void usnd::CWavResObj::fv_vSetVol(float f_Volume)
{
    CWavResData &ro_ResData = (CWavResData &)f_roGetResData();

    m_o2DParams.m_fVol = f_Volume;
    if (m_uiChannel)
    {
        CWaveFileIdObj *po_File = ro_ResData.m_oWaveFile;

        m_poSample->fv_vSetVol((float)exp((po_File->m_fVolume + ro_ResData.m_fVolume + f_Volume) * C_dVolumeUnit), m_uiChannel);
    }
}

void usnd::CWavResObj::f_vSet2DParams(const C2DParams &ro_Params)
{
    m_o2DParams = ro_Params;
    if (((CWavResData &)f_roGetResData()).m_ucWavFlags & CWavResData::E_Use2DVolume)
        f_vSetVolumeOfSource(E_Source3D, ro_Params.m_fVol);
    else
        f_vUpdateVolume();
    f_vSetPitchOfSource(E_Source3D, ro_Params.m_fPitch);
    if (m_uiChannel && (((CWavResData &)f_roGetResData()).m_ucWavFlags & CWavResData::E_Use2DPan))
    {
        m_poSample->fv_vSetPan(ro_Params.m_fPan, m_uiChannel);
        m_poSample->fv_vSetSpace(ro_Params.m_fSpace, m_uiChannel);
    }
}

void usnd::CWavResObj::f_vSetVolumeOfSource(unsigned int uiSource, float f_Volume)
{
    m_a3_fVolume[uiSource] = f_Volume;
    f_vUpdateVolume();
}

float usnd::CWavResObj::f_fGetVolumeOfSource(unsigned int uiSource)
{
    return m_a3_fVolume[uiSource];
}

void usnd::CWavResObj::f_vSetPitchOfSource(unsigned int uiSource, float f_Pitch)
{
    if ((((CWavResData &)f_roGetResData()).m_ucWavFlags & CWavResData::E_Use2DPitch) || uiSource != E_Source3D)
    {
        m_a3_fPitch[uiSource] = f_Pitch;
        f_vUpdatePitch();
    }
}

float usnd::CWavResObj::f_fGetPitchOfSource(unsigned int uiSource)
{
    return m_a3_fPitch[uiSource];
}

unsigned int usnd::CWavResObj::f_uiGetVolumeModifier(void)
{
    for (unsigned int i = 0; i < E_NbSources; i++)
    {
        if (!f_bIsVolumeSourceUsed(i))
        {
            f_vSetVolumeSourceUsed(i, true);
            m_a3_fVolume[i] = 0.0f;
            if (m_uwNbVolumes <= i)
                m_uwNbVolumes = i + 1;
            return i;
        }
    }
    return E_NoSource;
}

void usnd::CWavResObj::f_vReleaseVolumeModifier(unsigned int uiSource)
{
    f_vSetVolumeSourceUsed(uiSource, false);
    if (uiSource == m_uwNbVolumes - 1u)
        m_uwNbVolumes--;
    if (m_a3_fVolume[uiSource] != 0.0f)
    {
        m_a3_fVolume[uiSource] = 0.0f;
        f_vUpdateVolume();
    }
}

unsigned int usnd::CWavResObj::f_uiGetPitchModifier(void)
{
    for (unsigned int i = 0; i < E_NbSources; i++)
    {
        if (!f_bIsPitchSourceUsed(i))
        {
            f_vSetPitchSourceUsed(i, true);
            m_a3_fPitch[i] = 1.0f;
            if (m_uwNbPitches <= i)
                m_uwNbPitches = i + 1;
            return i;
        }
    }
    return E_NoSource;
}

void usnd::CWavResObj::f_vReleasePitchModifier(unsigned int uiSource)
{
    f_vSetPitchSourceUsed(uiSource, false);
    if (uiSource == m_uwNbPitches - 1u)
        m_uwNbPitches--;
    if (m_a3_fPitch[uiSource] != 1.0f)
    {
        m_a3_fPitch[uiSource] = 1.0f;
        f_vUpdatePitch();
    }
}

void usnd::CWavResObj::f_vUpdateVolume(void)
{
    m_o2DParams.m_fVol = m_a3_fVolume[0];
    for (unsigned int i = 1; i < m_uwNbVolumes; i++)
    {
        if (f_bIsVolumeSourceUsed(i))
            m_o2DParams.m_fVol += m_a3_fVolume[i];
    }
    fv_vSetVol(m_o2DParams.m_fVol);
}

void usnd::CWavResObj::f_vUpdatePitch(void)
{
    m_o2DParams.m_fPitch = m_a3_fPitch[0];
    for (unsigned int i = 1; i < m_uwNbPitches; i++)
    {
        if (f_bIsPitchSourceUsed(i))
            m_o2DParams.m_fPitch *= m_a3_fPitch[i];
    }
    if (m_uiChannel)
        m_poSample->fv_vSetPitch(m_o2DParams.m_fPitch, m_uiChannel);
}

/* m_uwUsedSources: a bit for each source, those of the volume in the low byte and those of the pitch in the high one */
#define M_uwVolumeBit(uiSource) (1 << (uiSource))
#define M_uwPitchBit(uiSource)  (0x100 << (uiSource))

void usnd::CWavResObj::f_vSetVolumeSourceUsed(unsigned int uiSource, bool bUsed)
{
    m_uwUsedSources = (m_uwUsedSources & ~M_uwVolumeBit(uiSource)) | (bUsed ? M_uwVolumeBit(uiSource) : 0);
}

bool usnd::CWavResObj::f_bIsVolumeSourceUsed(unsigned int uiSource)
{
    return (m_uwUsedSources & M_uwVolumeBit(uiSource)) != 0;
}

void usnd::CWavResObj::f_vSetPitchSourceUsed(unsigned int uiSource, bool bUsed)
{
    m_uwUsedSources = (m_uwUsedSources & ~M_uwPitchBit(uiSource)) | (bUsed ? M_uwPitchBit(uiSource) : 0);
}

bool usnd::CWavResObj::f_bIsPitchSourceUsed(unsigned int uiSource)
{
    return (m_uwUsedSources & M_uwPitchBit(uiSource)) != 0;
}
