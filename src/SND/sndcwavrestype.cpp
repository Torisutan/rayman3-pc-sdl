#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CWavResType::CWavResType(void) : CResType("CPCWavResData", "Wave")
{
    CCmdInterface *po_Interface;

    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Playable");
    m_oInterface.f_vInsertInterface(*po_Interface);
    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Res2D");
    m_oInterface.f_vInsertInterface(*po_Interface);
    m_oInterface.f_vAddCommand(E_CmdDoTransition, "void DoTransition(Wave)", false);
    m_oInterface.f_vAddCommand(E_CmdSetEndNotif, "void SetEndNotif(tdpfnVoidHandler)", false);
    m_oInterface.f_vAddCommand(E_CmdSetSyncEndNotif, "void SetSyncEndNotif(tdpfnVoidHandler)", false);
    m_oInterface.f_vAddCommand(E_CmdGotoMarker, "void GotoMarker(string)", false);
    m_oInterface.f_vAddCommand(E_CmdGotoStart, "void GotoStart()", false);
    m_oInterface.f_vAddCommand(E_CmdSetNextNamedTransMarker, "void SetNextNamedTransMarker(string, tdpfnStringHandler)", false);
    m_oInterface.f_vAddCommand(E_CmdSetNextTransMarker, "void SetNextTransMarker(tdpfnStringHandler)", false);
    m_oInterface.f_vAddCommand(E_CmdSetNamedTransMarkers, "void SetNamedTransMarkers(string, tdpfnStringHandler)", false);
    m_oInterface.f_vAddCommand(E_CmdSetAllTransMarkers, "void SetAllTransMarkers(tdpfnStringHandler)", false);
    m_oInterface.f_vAddCommand(E_CmdSetNextNamedSyncMarker, "void SetNextNamedSyncMarker(string, tdpfnStringHandler)", false);
    m_oInterface.f_vAddCommand(E_CmdSetNextSyncMarker, "void SetNextSyncMarker(tdpfnStringHandler)", false);
    m_oInterface.f_vAddCommand(E_CmdSetNamedSyncMarkers, "void SetNamedSyncMarkers(string, tdpfnStringHandler)", false);
    m_oInterface.f_vAddCommand(E_CmdSetAllSyncMarkers, "void SetAllSyncMarkers(tdpfnStringHandler)", false);
    m_b2D = true;
    m_b3D = false;
    m_bPlayable = true;
}

CWavResType &usnd::CWavResType::fs_roGetInst(void)
{
    static CWavResType o_Inst;

    return o_Inst;
}
