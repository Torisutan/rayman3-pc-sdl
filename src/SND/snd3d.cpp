#include "SND/sndcrandomresdata.hpp"
#include "SND/sndclink.hpp"
#include "SND/sndcJingle.hpp"
#include "SND/sndclink.hpp"
#include "SND/sndcswitchresdata.hpp"
#include "SND/sndmarker.h"
#include "SND/sndpostponedplay.hpp"
#include "SND/sndthread.hpp"

extern "C" long g_lSoundObjectTypeMusic;
#include "SND/sndsystem.hpp"
extern "C" long __stdcall SND_fn_s32SendRequestSound(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, long s32_TypeId, SND_tduRefEvt u_RefEvt, long s32_Prio, SND_td_pfn_vSoundCallback pfn_Proc);

static SND_tduRefEvt g_oLastTheme;
static SND_tduRefEvt g_oLastSavedTheme;
static void *gs_pvCritSect;
char g_szMarker[2] = "*";
static int  g_bInStereo = 1;
static int  gs_bNearestMicro = 1;
static char gs_czTargetLabel[] = "SNDHARMONX";

extern "C" void __stdcall SND_fn_vStoreCurrentTheme(SND_tduRefEvt u_RefEvt)
{
    CEventResData *po_EventResData = (CEventResData *)u_RefEvt.pstPtr;

    if (po_EventResData != (CEventResData *)-1 && po_EventResData != NULL && po_EventResData->m_eEventType == EPLAYEVENT)
    {
        CResData *po_ResData = po_EventResData->m_oTargetRes;

        if (&po_ResData->fv_roGetResType() == &CRandomResType::fs_roGetInst() && ((CRandomResData *)po_ResData)->m_uiNbElements > 1)
            po_ResData = ((CRandomResData *)po_ResData)->m_poElements[0].m_oResData;
        if (&po_ResData->fv_roGetResType() == &CProgramResType::fs_roGetInst())
        {
            CProgramHdr &ro_ProgHdr = ((CProgramResData *)po_ResData)->m_oHdr;

            if (ro_ProgHdr.f_uiGetHandlerId("OnIsTheme") != ro_ProgHdr.f_uiGetNbHandlers())
                g_oLastTheme = u_RefEvt;
        }
    }
}

extern "C" void __stdcall SND_fn_vSaveLastTheme(void)
{
    g_oLastSavedTheme.Id = 0;
    if (g_oLastTheme.pstPtr != NULL)
    {
        CEventResData *pstTheme = (CEventResData *)g_oLastTheme.pstPtr;
        CLinkTypeActor *po_TypeActor = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(g_lSoundObjectTypeMusic);

        if (po_TypeActor != NULL)
        {
            CLinkActor *po_LinkActor = po_TypeActor->mfn_poGetActorFromIdInTypeActorInstance(-1);

            if (po_LinkActor != NULL)
            {
                CExtraEventActor *po_EventActor = po_LinkActor->mfn_poGetExtraEventActorInstance(-1, NULL);

                if (po_EventActor != NULL)
                {
                    unsigned char b_Playing = 0;
                    CResData *po_ResData = pstTheme->m_oTargetRes;
                    CExtraEventActor::CResObjParams *pParams = po_EventActor->m_oResObjParams.m_poNext;

                    while (pParams != NULL && pParams->m_poResData != po_ResData)
                        pParams = pParams->m_poNext;
                    if (pParams != NULL)
                    {
                        b_Playing = po_EventActor->mpoActorObj->m_oProgramContext.fv_uiGetRunningObjsWithUserData(pParams, -1, NULL, 0) != 0;
                        if (!b_Playing)
                            b_Playing = PostponedPlay::fs_bIsSoundPlaying(po_ResData, po_EventActor);
                    }
                    if (b_Playing)
                        g_oLastSavedTheme = g_oLastTheme;
                    else
                        g_oLastTheme.Id = 0;
                }
            }
        }
    }
}

unsigned char fn_bLockSound(unsigned char bIgnoreIfCantAccess)
{
    unsigned char bRet = 1;

    if (!gs_pvCritSect)
        gs_pvCritSect = usnd_pvCreateCritSect();
    if (bIgnoreIfCantAccess)
        bRet = usnd_uiTryToEnterCritSect(gs_pvCritSect) == 1;
    else
        usnd_vEnterCritSect(gs_pvCritSect);
    return bRet;
}

void fn_vUnlockSound(void)
{
    usnd_vLeaveCritSect(gs_pvCritSect);
}

extern "C" long __stdcall SND_fn_bGetLastTheme(SND_tduRefEvt *p_RefEvt)
{
    long bRet = 0;

    if (g_oLastSavedTheme.Id && p_RefEvt)
    {
        *p_RefEvt = g_oLastSavedTheme;
        SND_fn_vClearLastTheme();
        bRet = 1;
    }
    return bRet;
}

extern "C" void __stdcall SND_fn_vClearLastTheme(void)
{
    g_oLastTheme.Id = 0;
    g_oLastSavedTheme.Id = 0;
}

static long gs_s32CurrentSoundHandle = -2;

extern "C" long SND_fn_hGetCurrentSoundHandle(void)
{
    return gs_s32CurrentSoundHandle;
}

extern "C" long __stdcall SND_fn_s32AddSemaphoreSound(long s32_SemaphoreId, long s32_SemaphoreSize)
{
    int s32_Answer;

    s32_Answer = -3;
    if (CSoundSemaphoreCont::mfn_roGetInstance().mfn_poAddSoundSemaphore(s32_SemaphoreId, s32_SemaphoreSize))
        s32_Answer = s32_SemaphoreId;
    return s32_Answer;
}

extern "C" long __stdcall SND_fn_bRemoveSemaphoreSound(long s32_SemaphoreId)
{
    int b_Answer;

    b_Answer = 0;
    if (CSoundSemaphoreCont::mfn_roGetInstance().mfn_bRemoveSoundSemaphore(s32_SemaphoreId))
        b_Answer = 1;
    return b_Answer;
}

extern "C" long __stdcall SND_fn_s32SendRequestSemaphoreSound(long s32_SemaphoreId, SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, long s32_TypeId, SND_tduRefEvt u_RefEvt, long s32_Prio, SND_td_pfn_vSoundCallback pfn_Proc)
{
    int s32_Answer = -2;

    if (fn_bLockSound(1))
    {
        CSoundSemaphore *po_Channel;

        s32_Answer = -2;
        po_Channel = CSoundSemaphoreCont::mfn_roGetInstance().mfn_poFindSoundSemaphore(s32_SemaphoreId);
        if (!po_Channel || po_Channel->size() != po_Channel->mu32ChannelSize)
        {
            s32_Answer = SND_fn_s32SendRequestSound(s32_ObjectId, s32_ChannelId, s32_TypeId, u_RefEvt, s32_Prio, pfn_Proc);
            if (po_Channel && s32_Answer != -2)
                po_Channel->mfn_bAddSoundRequest(s32_ObjectId, s32_TypeId, s32_Answer);
        }
        fn_vUnlockSound();
    }
    return s32_Answer;
}

extern "C" long __stdcall SND_fn_s32SendRequestJingle(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, long s32_TypeId, SND_tduRefEvt u_RefEvt, long s32_Prio, SND_td_pfn_vSoundCallback pfn_Proc, long s32_VolumeLine)
{
    int s32_Answer = -2;

    if (fn_bLockSound(1))
    {
        s32_Answer = SND_fn_s32SendRequestSound(s32_ObjectId, s32_ChannelId, s32_TypeId, u_RefEvt, s32_Prio, pfn_Proc);
        if (s32_Answer != -2)
            Jingle::fs_vAddJingle(s32_ObjectId, s32_TypeId, s32_Answer, s32_VolumeLine);
        fn_vUnlockSound();
    }
    return s32_Answer;
}

extern "C" void __stdcall SND_fn_vSetJingleReduction(long s32_Percent)
{
    if (s32_Percent > 100)
        s32_Percent = 100;
    else if (s32_Percent < 0)
        s32_Percent = 0;
    Jingle::ms_fVolReduction = s32_Percent * (1.0f / 100.0f);
}

extern "C" long __stdcall SND_fn_s32SendRequestSound(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, long s32_TypeId, SND_tduRefEvt u_RefEvt, long s32_Prio, SND_td_pfn_vSoundCallback pfn_Proc)
{
    int s32_Answer = -2;

    if (fn_bLockSound(1))
    {
        CEventResData *ro_EventResData = (CEventResData *)u_RefEvt.pstPtr;

        if (ro_EventResData != (CEventResData *)-1 && ro_EventResData != NULL)
        {
            if (s32_TypeId == g_lSoundObjectTypeMusic)
                SND_fn_vStoreCurrentTheme(u_RefEvt);
            switch (ro_EventResData->m_eEventType)
            {
            case EPLAYEVENT:
            case EPITCHEVENT:
            case EVOLUMEEVENT:
            case EEXTRAEVENT:
            case ESTOPANDGO:
            {
                CSoundSemaphore *po_Channel = NULL;

                if (ro_EventResData->m_fCoeffB != 0.0f)
                {
                    int s32_SemId = (int)ro_EventResData->m_fCoeffB;

                    if (CSoundSemaphoreCont::mfn_roGetInstance().mfn_poAddSoundSemaphore(s32_SemId, 1))
                        po_Channel = CSoundSemaphoreCont::mfn_roGetInstance().mfn_poFindSoundSemaphore(s32_SemId);
                }
                if (!po_Channel || po_Channel->size() != po_Channel->mu32ChannelSize)
                {
                    static int s32_Handle = 2;
                    CLinkTypeActor *po_TypeActor = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(s32_TypeId);
                    CLinkActor *po_LinkActor = po_TypeActor->mfn_poAddActorInTypeActorInstance(s32_ObjectId, s32_ChannelId);
                    CExtraEventActor *po_EventActor = po_LinkActor->mfn_poAddExtraEventActorInstance(s32_ChannelId, ro_EventResData);

                    if (po_EventActor != NULL)
                    {
                        if (PostponedPlay::fs_bPlay(*ro_EventResData, s32_Handle, (void (__stdcall *)(int))pfn_Proc, po_EventActor))
                        {
                            s32_Answer = s32_Handle++;
                            if (po_Channel)
                                po_Channel->mfn_bAddSoundRequest(s32_ObjectId, s32_TypeId, s32_Answer);
                        }
                    }
                }
                break;
            }
            case ESTOPEVENT:
            {
                CResData *po_ResData = ro_EventResData->m_oTargetRes;
                CLinkTypeActor *po_TypeActor = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(s32_TypeId);
                CLinkActor *po_LinkActor = po_TypeActor->mfn_poGetActorFromIdInTypeActorInstance(s32_ObjectId);

                if (po_LinkActor != NULL)
                {
                    CExtraEventActor *po_EventActor = po_LinkActor->mfn_poGetExtraEventActorInstance(s32_ChannelId, NULL);

                    if (po_EventActor != NULL)
                    {
                        if (po_EventActor->mfn_bExecute(1, po_ResData->m_oId))
                            s32_Answer = 1;
                    }
                }
                break;
            }
            case ESTOPALLEVENT:
                SND_fn_vKillAllObjectTypeSound(-2);
                s32_Answer = 1;
                break;
            }
        }
        gs_s32CurrentSoundHandle = s32_Answer;
        fn_vUnlockSound();
    }
    return s32_Answer;
}

extern "C" long __stdcall SND_fn_bReaffectChannelSound(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, long s32_TypeId, SND_tdxObjectId s32_NewChannelId)
{
    int b_Answer = 0;
    CLinkTypeActor *po_Type = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(s32_TypeId);

    if (po_Type)
    {
        CLinkActor *po_LinkActor = po_Type->mfn_poGetActorFromIdInTypeActorInstance(s32_ObjectId);

        if (po_LinkActor)
        {
            CExtraEventActor *po_EventActor = po_LinkActor->mfn_poGetExtraEventActorInstance(s32_ChannelId, NULL);

            if (po_EventActor)
            {
                po_EventActor->ms32ACPChannelId = s32_NewChannelId;
                b_Answer = 1;
            }
        }
    }
    return b_Answer;
}

extern "C" long __stdcall SND_fn_s32GetSoundHandleState(SND_tdxObjectId s32_ObjectId, long s32_TypeId, long s32_HandleId)
{
    int s32_Answer;
    CExtraEventActor *po_EventActor;
    CLinkActor *po_LinkActor;
    CLinkTypeActor *po_TypeActor;

    if (s32_HandleId == -2)
        return -1;
    po_TypeActor = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(s32_TypeId);
    if (po_TypeActor == NULL)
        return SND_C_lHandleNotFound;
    po_LinkActor = po_TypeActor->mfn_poGetActorFromIdInTypeActorInstance(s32_ObjectId);
    if (po_LinkActor == NULL)
        return SND_C_lHandleNotFound;
    s32_Answer = SND_C_lHandleFinished;
    for (po_EventActor = po_LinkActor->m_oExtraActors.m_poNext; po_EventActor != NULL && s32_Answer == SND_C_lHandleFinished; po_EventActor = po_EventActor->m_poNext)
    {
        if (po_EventActor->meExtraCoeff == 0)
        {
            if (po_EventActor->fn_bIsSoundPlaying(s32_HandleId))
                s32_Answer = SND_C_lHandlePlaying;
        }
    }
    return s32_Answer;
}

extern "C" long __stdcall SND_fn_bIsSoundPlaying(SND_tduRefEvt u_RefEvt)
{
    CEventResData *ro_EventResData = (CEventResData *)u_RefEvt.pstPtr;

    if (ro_EventResData != (CEventResData *)-1 && ro_EventResData != NULL)
    {
        CResData *po_ResData = ro_EventResData->m_oTargetRes;

        if (po_ResData)
        {
            CLinkTypeActorCont &ro_TypeActorCont = CLinkTypeActorCont::mfn_roGetInstance();
            CLinkTypeActorCont::iterator it_Type;

            for (it_Type = ro_TypeActorCont.begin(); it_Type != ro_TypeActorCont.end(); it_Type++)
            {
                for (CLinkActor *poActor = (*it_Type).second->m_oActors.m_poNext; poActor; poActor = poActor->m_poNext)
                {
                    for (CExtraEventActor *poEEActor = poActor->m_oExtraActors.m_poNext; poEEActor; poEEActor = poEEActor->m_poNext)
                    {
                        if (poEEActor->fn_bIsSoundPlaying(po_ResData))
                            return 1;
                    }
                }
            }
        }
    }
    return 0;
}

static unsigned int fn_uiGetResObjsOfHandle(long s32_HandleId, CResObj **dpo_Objs, unsigned int uiMax)
{
    CLinkTypeActorCont &ro_TypeActorCont = CLinkTypeActorCont::mfn_roGetInstance();
    CLinkTypeActorCont::iterator it_Type;

    for (it_Type = ro_TypeActorCont.begin(); it_Type != ro_TypeActorCont.end(); it_Type++)
    {
        for (CLinkActor *poActor = (*it_Type).second->m_oActors.m_poNext; poActor; poActor = poActor->m_poNext)
        {
            for (CExtraEventActor *poEEActor = poActor->m_oExtraActors.m_poNext; poEEActor; poEEActor = poEEActor->m_poNext)
            {
                unsigned int uiNb = poEEActor->mfn_uiGetResObjsOfHandle(s32_HandleId, dpo_Objs, uiMax);

                if (uiNb > 0)
                    return uiNb;
            }
        }
    }
    return 0;
}

extern "C" void SND_fn_vStopSoundFromHandle(long s32_HandleId)
{
    static CResObj *spo_Objs[100];
    unsigned int uiNb = fn_uiGetResObjsOfHandle(s32_HandleId, spo_Objs, 100);
    unsigned int ui;

    for (ui = 0; ui < uiNb; ui++)
        spo_Objs[ui]->fv_vExecCmd(E_CmdStop, NULL);
}

extern "C" void SND_fn_vPauseSoundFromHandle(long s32_HandleId)
{
    static CResObj *spo_Objs[100];
    unsigned int uiNb = fn_uiGetResObjsOfHandle(s32_HandleId, spo_Objs, 100);
    unsigned int ui;

    for (ui = 0; ui < uiNb; ui++)
        spo_Objs[ui]->fv_vExecCmd(E_CmdPause, NULL);
}

extern "C" void SND_fn_vResumeSoundFromHandle(long s32_HandleId)
{
    static CResObj *spo_Objs[100];
    unsigned int uiNb = fn_uiGetResObjsOfHandle(s32_HandleId, spo_Objs, 100);
    unsigned int ui;

    for (ui = 0; ui < uiNb; ui++)
        spo_Objs[ui]->fv_vExecCmd(E_CmdResume, NULL);
}

extern "C" long SND_fn_s32GetLastMarker(void)
{
    return g_szMarker[0];
}

extern "C" void SND_fn_vResetLastMarker(void)
{
    g_szMarker[0] = '*';
}

extern "C" void SND_fn_vSynchroSound(void)
{
    if (fn_bLockSound(1) == 1)
    {
        PostponedPlay::fs_vSynchro();
        CLinkCallbackResObjCont::mfn_roGetInstance().mfn_bSynchroCallbackInstance();
        CLinkMicroCont::mfn_roGetInstance().mfn_bSynchroMicroInstance();
        CExtraEventActor::ss32CurrentRefreshChannel++;
        if (CExtraEventActor::ss32CurrentRefreshChannel >= 5)
            CExtraEventActor::ss32CurrentRefreshChannel = 0;
        CLinkTypeActorCont::mfn_roGetInstance().mfn_vSynchroActorInstance();
        CSoundSemaphoreCont::mfn_roGetInstance().mfn_bSynchroSoundSemaphore();
        Jingle::fs_vSynchronise();
        usnd_vUpdateSystem();
        fn_vUnlockSound();
    }
}

extern "C" SndReal SND_fn_rGetPosSound(void)
{
    return -1;
}

extern "C" void SND_fn_vSetPan(int b_pan)
{
    CMicroManager::fs_roGetInst().fs_vSetPanOn(b_pan == 1);
}

extern "C" long SND_fn_bGetStereoSound(void)
{
    return g_bInStereo;
}

extern "C" long SND_fn_bIsTypePlayingSound(long s32_TypeId)
{
    CLinkTypeActor *po_TypeActor = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(s32_TypeId);

    return po_TypeActor->mfn_bSoundPlaying() ? 1 : 0;
}

extern "C" void __stdcall SND_fn_vSetNearestMicro(long bNearest)
{
    gs_bNearestMicro = bNearest;
}

extern "C" long __stdcall SND_fn_bGetNearestMicro(void)
{
    return gs_bNearestMicro;
}

extern "C" void SND_fn_vGetTargetLabelSound(char *czLabel, int iSize)
{
    strncpy(czLabel, gs_czTargetLabel, iSize);
}

extern "C" void __stdcall SND_fn_vDisplayError(long lError, const char *czMessage)
{
    fn_vShowSoundError(czMessage, "..\\..\\..\\src\\snd3d.cpp", 1085);
}
