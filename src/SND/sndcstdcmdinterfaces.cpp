#include "SND/slist.hpp"
#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CStdCmdInterfaces::CStdCmdInterfaces(void)
{
    {
        CCmdInterface o_Interface = "Playable";

        o_Interface.f_vAddCommand(E_CmdPlay, "void Play()");
        o_Interface.f_vAddCommand(E_CmdStop, "void Stop()");
        o_Interface.f_vAddCommand(E_CmdPause, "void Pause()");
        o_Interface.f_vAddCommand(E_CmdResume, "void Resume()");
        o_Interface.f_vAddCommand(E_CmdIsPlaying, "void vIsPlaying(out bool rbIsPlaying)");
        f_vAddInterface(o_Interface);
    }
    {
        CCmdInterface o_Interface = "EventTarget";

        o_Interface.f_vAddCommand(E_CmdSendEvent, "void SendEvent(string)");
        f_vAddInterface(o_Interface);
    }
    {
        CCmdInterface o_Interface = "Res2D";

        o_Interface.f_vAddCommand(E_CmdSetVolume, "void SetVolume(float)");
        o_Interface.f_vAddCommand(E_CmdGetVolume, "float GetVolume()");
        o_Interface.f_vAddCommand(E_CmdGetVolumeModifier, "int GetVolumeModifier()");
        o_Interface.f_vAddCommand(E_CmdReleaseVolumeModifier, "void ReleaseVolumeModifier(int)");
        o_Interface.f_vAddCommand(E_CmdSetVolumeEx, "void SetVolumeEx(int,float)");
        o_Interface.f_vAddCommand(E_CmdGetVolumeEx, "float GetVolumeEx(int)");
        o_Interface.f_vAddCommand(E_CmdSetPitch, "void SetPitch(float)");
        o_Interface.f_vAddCommand(E_CmdGetPitch, "float GetPitch()");
        o_Interface.f_vAddCommand(E_CmdGetPitchModifier, "int GetPitchModifier()");
        o_Interface.f_vAddCommand(E_CmdReleasePitchModifier, "void ReleasePitchModifier(int)");
        o_Interface.f_vAddCommand(E_CmdSetPitchEx, "void SetPitchEx(int,float)");
        o_Interface.f_vAddCommand(E_CmdGetPitchEx, "float GetPitchEx(int)");
        o_Interface.f_vAddCommand(E_CmdSetPan, "void SetPan(float)");
        o_Interface.f_vAddCommand(E_CmdGetPan, "float fGetPan()");
        o_Interface.f_vAddCommand(E_CmdSet2DParams, "void vSet2DParams(float,float,float,float)");
        o_Interface.f_vAddCommand(E_CmdCommitDeferredSettings, "void vCommitDeferredSettings()");
        f_vAddInterface(o_Interface);
    }
    {
        CCmdInterface o_Interface = "Res3D";

        o_Interface.f_vAddCommand(E_CmdSetPosition, "void SetPosition(float,float,float)");
        o_Interface.f_vAddCommand(E_CmdGetPosition, "void GetPosition(out float, out float, out float)");
        o_Interface.f_vAddCommand(E_CmdSetSpeed, "void SetSpeed(float,float,float)");
        o_Interface.f_vAddCommand(E_CmdGetSpeed, "void GetSpeed(out float, out float, out float)");
        o_Interface.f_vAddCommand(E_CmdSetOrientation, "void SetOrientation(float,float,float,float,float,float)");
        o_Interface.f_vAddCommand(E_CmdGetOrientation, "void GetOrientation(out float,out float,out float,out float,out float,out float)");
        f_vAddInterface(o_Interface);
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

void usnd::CStdCmdInterfaces::f_vAddInterface(const CCmdInterface &ro_Interface)
{
    m_oInterfaces.insert(CStdInterfaceMap::V(ro_Interface.m_czInterfaceName, ro_Interface));
}
