#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CWavResType::CWavResType(void) : CResType("CPCWavResData", "Wave")
{
    CCmdInterface *po_Interface;

    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Playable");
    m_oInterface.f_vInsertInterface(*po_Interface);
    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Res2D");
    m_oInterface.f_vInsertInterface(*po_Interface);
    m_oInterface.f_vAddCommand(E_CmdDoTransition, "void DoTransition(Wave)");
    m_oInterface.f_vAddCommand(E_CmdSetEndNotif, "void SetEndNotif(tdpfnVoidHandler)");
    m_oInterface.f_vAddCommand(E_CmdSetSyncEndNotif, "void SetSyncEndNotif(tdpfnVoidHandler)");
    m_oInterface.f_vAddCommand(E_CmdGotoMarker, "void GotoMarker(string)");
    m_oInterface.f_vAddCommand(E_CmdGotoStart, "void GotoStart()");
    m_oInterface.f_vAddCommand(E_CmdSetNextNamedTransMarker, "void SetNextNamedTransMarker(string, tdpfnStringHandler)");
    m_oInterface.f_vAddCommand(E_CmdSetNextTransMarker, "void SetNextTransMarker(tdpfnStringHandler)");
    m_oInterface.f_vAddCommand(E_CmdSetNamedTransMarkers, "void SetNamedTransMarkers(string, tdpfnStringHandler)");
    m_oInterface.f_vAddCommand(E_CmdSetAllTransMarkers, "void SetAllTransMarkers(tdpfnStringHandler)");
    m_oInterface.f_vAddCommand(E_CmdSetNextNamedSyncMarker, "void SetNextNamedSyncMarker(string, tdpfnStringHandler)");
    m_oInterface.f_vAddCommand(E_CmdSetNextSyncMarker, "void SetNextSyncMarker(tdpfnStringHandler)");
    m_oInterface.f_vAddCommand(E_CmdSetNamedSyncMarkers, "void SetNamedSyncMarkers(string, tdpfnStringHandler)");
    m_oInterface.f_vAddCommand(E_CmdSetAllSyncMarkers, "void SetAllSyncMarkers(tdpfnStringHandler)");
    m_b2D = true;
    m_b3D = false;
    m_bPlayable = true;
}

CWavResType &usnd::CWavResType::fs_roGetInst(void)
{
    static CWavResType o_Inst;

    return o_Inst;
}
