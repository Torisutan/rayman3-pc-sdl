#include "SND/sndclink.hpp"

#include "SND/sndpostponedplay.hpp"

#include "SND/sndcclassinfo.hpp"
#include "SND/sndsystem.hpp"
#include "SND/Specif/PC_SndInit.h"
#include "SND/Specif/PC_IniFile.hpp"


usnd::streebase::sTreeLink usnd::streebase::_NilElmt = { NULL, NULL, NULL, usnd::streebase::_Black };

#include "SND/snddatadirectory.hpp"
#include "SND/sndcwavresdata.hpp"

#define C_iSoundIsInit 3
#define C_iSoundIsNotInit -1

int g_pauseCnt;
bool g_bSoundIsInit;

extern "C" int SND_fn_iInitSound(SND_tdstInitStruct *pInitStruct)
{
    usnd::CResInitMgr::fs_roGetInst().f_bInit();
    if (!g_bSoundIsInit)
    {
        sUsndParams st_Params(pInitStruct->hMainWindow);

        st_Params.m_iFormat = usnd::sSampleFormat::ms_iFormatPcm;
        st_Params.m_uiNbChannels = 2;
        st_Params.m_uiFrequency = 44100;
        st_Params.m_ucNbBits = 16;
        st_Params.m_uwNbBlockBytes = 4;
        st_Params.m_uiBufferTime = 150;
        st_Params.m_uiReadAheadTime = 600;
        usnd_vInitSystem(&st_Params);

        RollOffParam st_RollOff = { 8 << 16, 64 << 16, 0 };

        SND_fn_vReadIniRollOff(&st_RollOff);

        CLinkTypeActorCont &ro_Cont = CLinkTypeActorCont::mfn_roGetInstance();

        ro_Cont.mfn_vSetDefaultRolloff(&st_RollOff);
        CLinkTypeActorCont::mfn_roGetInstance().mfn_bInitActorResData();
        g_bSoundIsInit = true;
    }
    return C_iSoundIsInit;
}

extern "C" long SND_fn_iTestInitSound(void)
{
    return g_bSoundIsInit ? C_iSoundIsInit : C_iSoundIsNotInit;
}

extern "C" long SND_fn_iDesInitSound(void)
{
    usnd_vDesInitSystem();
    return C_iSoundIsInit;
}

extern "C" void __stdcall SND_fn_vGetDefaultRollOff(RollOffParam *rolloff)
{
    CLinkTypeActorCont::mfn_roGetInstance();
    rolloff->rDistSatur = CLinkTypeActorCont::moACPRolloff.rDistSatur;
    rolloff->rDistBackGround = CLinkTypeActorCont::moACPRolloff.rDistBackGround;
    rolloff->ucBackgroundVol = CLinkTypeActorCont::moACPRolloff.ucBackgroundVol;
}

extern "C" void __stdcall SND_fn_vSetDefaultRollOff(RollOffParam *rolloff)
{
    CLinkTypeActorCont::mfn_roGetInstance().mfn_vSetDefaultRolloff(rolloff);
}

extern "C" long SND_fn_lAddObjectTypeSound2(tdstAllRetObjectSound *pst_IActor, long s32_VolId)
{
    return CLinkTypeActorCont::mfn_roGetInstance().mfn_s32AddActorType(s32_VolId, pst_IActor);
}

void SND_fn_vScanActor(void)
{
    CLinkTypeActorCont &ro_TypeActorCont = CLinkTypeActorCont::mfn_roGetInstance();
    CLinkTypeActorCont::iterator it_Type;

    for (it_Type = ro_TypeActorCont.begin(); it_Type != ro_TypeActorCont.end(); it_Type++)
    {
        for (CLinkActor *poActor = (*it_Type).second->m_oActors.m_poNext; poActor; poActor = poActor->m_poNext)
        {
            for (CExtraEventActor *poEEActor = poActor->m_oExtraActors.m_poNext; poEEActor; poEEActor = poEEActor->m_poNext)
                poEEActor->mpoActorObj->fv_vExecCmd(E_CmdKill, NULL);
        }
    }
}

extern "C" void SND_fn_vKillObjectSound2(long s32_ObjectId, long s32_TypeId)
{
    CLinkTypeActor *poType;

    poType = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(s32_TypeId);
    if (poType)
        poType->mfn_bExecuteActorInTypeActorInstance(E_CmdStop, s32_ObjectId);
}

extern "C" void SND_fn_vKillAllObjectTypeSound(long s32_TypeId)
{
    CLinkTypeActorCont::mfn_roGetInstance().mfn_bExecuteActorType(E_CmdPause, s32_TypeId);
    CLinkTypeActorCont::mfn_roGetInstance().mfn_bExecuteActorType(E_CmdStop, s32_TypeId);
}

extern "C" void SND_fn_vPauseAllObjectTypeSound(long s32_TypeId)
{
    CLinkTypeActorCont::mfn_roGetInstance().mfn_bExecuteActorType(E_CmdPause, s32_TypeId);
}

extern "C" void SND_fn_vResumeAllObjectTypeSound(long s32_TypeId)
{
    CLinkTypeActorCont::mfn_roGetInstance().mfn_bExecuteActorType(E_CmdResume, s32_TypeId);
}

extern "C" void SND_fn_vPauseSound(void)
{
    if (g_pauseCnt == 0)
    {
        SND_fn_vPauseAllObjectTypeSound(C_s32AllActors);
        if (SND_fn_iTestInitSound() == C_iSoundIsInit)
            usnd_vUpdateSystem();
    }
    g_pauseCnt++;
}

extern "C" void SND_fn_vResumeSound(void)
{
    g_pauseCnt--;
    if (g_pauseCnt <= 0)
    {
        g_pauseCnt = 0;
        SND_fn_vResumeAllObjectTypeSound(C_s32AllActors);
        if (SND_fn_iTestInitSound() == C_iSoundIsInit)
            usnd_vUpdateSystem();
    }
}

extern "C" void __stdcall SND_fn_vKillAllObjectSound(void)
{
    PostponedPlay::fs_vEmpty();
    SND_fn_vSynchroSound();
    SND_fn_vPauseSound();
    SND_fn_vKillAllObjectTypeSound(C_s32AllActors);
    for (CExtraEventActor::ss32CurrentRefreshChannel = 0; CExtraEventActor::ss32CurrentRefreshChannel < 5; CExtraEventActor::ss32CurrentRefreshChannel++)
    {
        SND_fn_vSynchroSound();
        SND_fn_vSynchroSound();
    }
    CSoundSemaphoreCont::mfn_roGetInstance().mfn_vDelete();
    SND_fn_vScanActor();
    SND_fn_vClearLastTheme();
    g_pauseCnt = 0;
}
