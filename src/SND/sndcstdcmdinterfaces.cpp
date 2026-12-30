#include "SND/slist.hpp"
#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CStdCmdInterfaces::CStdCmdInterfaces(void)
{
    {
        CCmdInterface o_Interface = "Playable";

        o_Interface.f_vAddCommand(E_CmdPlay, "void Play()", false);
        o_Interface.f_vAddCommand(E_CmdStop, "void Stop()", false);
        o_Interface.f_vAddCommand(E_CmdPause, "void Pause()", false);
        o_Interface.f_vAddCommand(E_CmdResume, "void Resume()", false);
        o_Interface.f_vAddCommand(E_CmdIsPlaying, "void vIsPlaying(out bool rbIsPlaying)", false);
        FUN_00421920(o_Interface);
    }
    {
        CCmdInterface o_Interface = "EventTarget";

        o_Interface.f_vAddCommand(E_CmdSendEvent, "void SendEvent(string)", false);
        FUN_00421920(o_Interface);
    }
    {
        CCmdInterface o_Interface = "Res2D";

        o_Interface.f_vAddCommand(E_CmdSetVolume, "void SetVolume(float)", false);
        o_Interface.f_vAddCommand(E_CmdGetVolume, "float GetVolume()", false);
        o_Interface.f_vAddCommand(E_CmdGetVolumeModifier, "int GetVolumeModifier()", false);
        o_Interface.f_vAddCommand(E_CmdReleaseVolumeModifier, "void ReleaseVolumeModifier(int)", false);
        o_Interface.f_vAddCommand(E_CmdSetVolumeEx, "void SetVolumeEx(int,float)", false);
        o_Interface.f_vAddCommand(E_CmdGetVolumeEx, "float GetVolumeEx(int)", false);
        o_Interface.f_vAddCommand(E_CmdSetPitch, "void SetPitch(float)", false);
        o_Interface.f_vAddCommand(E_CmdGetPitch, "float GetPitch()", false);
        o_Interface.f_vAddCommand(E_CmdGetPitchModifier, "int GetPitchModifier()", false);
        o_Interface.f_vAddCommand(E_CmdReleasePitchModifier, "void ReleasePitchModifier(int)", false);
        o_Interface.f_vAddCommand(E_CmdSetPitchEx, "void SetPitchEx(int,float)", false);
        o_Interface.f_vAddCommand(E_CmdGetPitchEx, "float GetPitchEx(int)", false);
        o_Interface.f_vAddCommand(E_CmdSetPan, "void SetPan(float)", false);
        o_Interface.f_vAddCommand(E_CmdGetPan, "float fGetPan()", false);
        o_Interface.f_vAddCommand(E_CmdSet2DParams, "void vSet2DParams(float,float,float,float)", false);
        o_Interface.f_vAddCommand(E_CmdCommitDeferredSettings, "void vCommitDeferredSettings()", false);
        FUN_00421920(o_Interface);
    }
    {
        CCmdInterface o_Interface = "Res3D";

        o_Interface.f_vAddCommand(E_CmdSetPosition, "void SetPosition(float,float,float)", false);
        o_Interface.f_vAddCommand(E_CmdGetPosition, "void GetPosition(out float, out float, out float)", false);
        o_Interface.f_vAddCommand(E_CmdSetSpeed, "void SetSpeed(float,float,float)", false);
        o_Interface.f_vAddCommand(E_CmdGetSpeed, "void GetSpeed(out float, out float, out float)", false);
        o_Interface.f_vAddCommand(E_CmdSetOrientation, "void SetOrientation(float,float,float,float,float,float)", false);
        o_Interface.f_vAddCommand(E_CmdGetOrientation, "void GetOrientation(out float,out float,out float,out float,out float,out float)", false);
        FUN_00421920(o_Interface);
    }
}

usnd::CStdCmdInterfaces::~CStdCmdInterfaces()
{
}

CStdCmdInterfaces &usnd::CStdCmdInterfaces::fs_roGetInst(void)
{
    static CStdCmdInterfaces s_oInst;

    return s_oInst;
}

CCmdInterface *usnd::CStdCmdInterfaces::f_poGetInterface(const char *sz_Name)
{
    CStdInterfaceMap::iterator it = m_oInterfaces.find(sz_Name);

    return it == m_oInterfaces.end() ? 0 : &(*it).second;
}

void usnd::CStdCmdInterfaces::FUN_00421920(const CCmdInterface &ro_Interface)
{
    m_oInterfaces.insert(CStdInterfaceMap::V(ro_Interface.m_czInterfaceName, ro_Interface));
}
