#include "SND/sndproginstrs.hpp"
#include "SND/sndcresobjstate.hpp"
#include "SND/sndcwavresdata.hpp"

using namespace usnd;

/* by ECMD, for the debugger */
static const char *gs_a_szStdHandlerNames[] =
{
    "OnPlay()<Std>", "OnStop()<Std>", "OnPause<Std>", "OnResume<Std>", "OnIsPlaying<Std>", 0,
    "OnSetVol<Std>", 0, 0, 0, 0, 0,
    "OnSetPitch<Std>", 0, 0, 0, 0, 0,
    "OnSetPan<Std>", 0, 0, 0,       /* FIX(BUGS.md#84) */
    "OnSet2DParams<Std>"
};

usnd::CTimers::CTimers(void) : m_uiNextId(1)
{
}

usnd::CTimers::~CTimers()
{
}

unsigned int usnd::CTimers::f_uiSetTimer(unsigned int uiDelay, CNotifTarget *po_Target)
{
    unsigned int uiId = m_uiNextId;
    spair<CTimerMap::iterator, bool> oResult;
    CTimerMap::iterator it;

    oResult = m_oTimers.insert(CTimerMap::V(uiId, CTimer()));
    (*oResult.first).second.f_bSet(uiDelay, uiDelay, po_Target, 0, true);
    it = m_oTimers.end();
    --it;
    m_uiNextId = (*it).first + 1;
    return uiId;
}

void usnd::CTimers::f_vKillAll(void)
{
    for (CTimerMap::iterator it = m_oTimers.begin(); it != m_oTimers.end(); it++)
        (*it).second.f_vKill();
}

void usnd::CTimers::f_vPauseAll(void)
{
    for (CTimerMap::iterator it = m_oTimers.begin(); it != m_oTimers.end(); it++)
        (*it).second.f_vPause();
}

void usnd::CTimers::f_vResumeAll(void)
{
    for (CTimerMap::iterator it = m_oTimers.begin(); it != m_oTimers.end(); it++)
        (*it).second.f_vResume();
}

bool usnd::CTimers::f_bIsOneSet(void)
{
    for (CTimerMap::iterator it = m_oTimers.begin(); it != m_oTimers.end(); it++)
        if ((*it).second.f_bIsSet())
            return true;
    return false;
}

void usnd::CTimers::f_vKillTimer(unsigned int uiId)
{
    m_oTimers.erase(uiId);
}

usnd::CProgramResObj::CProgramResObj(CProgramResData &ro_ResData)
    : CResObj(ro_ResData, CProgramResType::fs_roGetInst()), m_pfnGetFn(CProgInstrs::fs_poGetFn), m_bInitialised(false), m_iNbObjRefs(0), m_bPlayed(false), m_poContext(0)
{
    unsigned char *p_ucProgram = ((CProgramResData &)f_roGetResData()).f_pcGetDataPtr();

    if (m_oGlobals.f_bInit(ro_ResData.m_oHdr, p_ucProgram, this))
    {
        m_bInitialised = true;

        CPrgDbgCtrl &ro_Ctrl = CPrgDbgCtrl::fs_roGetInst();

        ro_Ctrl.f_roGetInterf().fv_vNewPrgObj(this);
    }
}

usnd::CProgramResObj::~CProgramResObj()
{
    if (m_bInitialised)
    {
        CProgramResData *po_Data = (CProgramResData *)&f_roGetResData();

        if (po_Data)
            f_bInterpretDestr(m_poContext, po_Data->m_oHdr);
    }
}

void usnd::CProgramResObj::f_vConstruct(CProgramContext *po_Context)
{
    m_poContext = po_Context;
    m_bInitialised = true;
    m_bPlayed = false;
    f_bInterpretConstr(m_poContext, ((CProgramResData &)f_roGetResData()).m_oHdr);
}

bool usnd::CProgramResObj::f_bCallHandler(const char *sz_Name, void *pv_Params)
{
    CProgHdlr *po_Handler = f_roGetGlobals().m_oHdlrMgr.fv_poGetHdlr(sz_Name);

    if (!po_Handler)
        return false;
    f_vInterpretHdlr(*po_Handler, pv_Params, sz_Name);
    return true;
}

bool usnd::CProgramResObj::f_bCallStdHandler(unsigned int uiCmd, void *pv_Params)
{
    CProgHdlr *po_Handler = f_roGetGlobals().m_oHdlrMgr.f_poGetCmdHdlr(uiCmd);

    if (!po_Handler)
        return false;
    f_vInterpretHdlr(*po_Handler, pv_Params, gs_a_szStdHandlerNames[uiCmd]);
    return true;
}

/* is one of the sounds in the variables of the program playing, or a timer running? */
void usnd::CProgramResObj::f_vAreObjectsPlaying(CBoolRefParam &ro_Playing)
{
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();

    ro_Playing.f_vSetValue(false);
    for (unsigned int ui = 0; ui < ro_Data.m_oHdr.m_uiObjectVarNb; ui++)
    {
        CResObj *po_Obj = *(SND_M_ProgRef(CResObj) *)&f_roGetGlobals().m_p_ucGlobals[ro_Data.m_p_uwObjectVars[ui]];

        if (po_Obj)
        {
            po_Obj->fv_vExecCmd(E_CmdIsPlaying, &ro_Playing);
            if (ro_Playing.f_bGetValue())
                return;
        }
    }
    if (m_oTimers.f_bIsOneSet())
        ro_Playing.f_vSetValue(true);
}

void usnd::CProgramResObj::fv_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();

    switch (uiCmd)
    {
    case E_CmdPause:
        m_oTimers.f_vPauseAll();
        f_bCallStdHandler(E_CmdPause, pv_Param);
        break;
    case E_CmdResume:
        m_oTimers.f_vResumeAll();
        f_bCallStdHandler(E_CmdResume, pv_Param);
        break;
    case E_CmdIsPlaying:
        {
            CBoolRefParam &ro_Playing = *(CBoolRefParam *)pv_Param;

            if (!m_bInitialised)
            {
                ro_Playing.f_vSetValue(false);
                break;
            }
            switch (ro_Data.m_uiFlags & CProgramResData::E_PlayingMask)
            {
            case CProgramResData::E_PlayingByHandler:
                if (!f_bCallStdHandler(E_CmdIsPlaying, pv_Param))
                    ro_Playing.f_vSetValue(true);
                break;
            case CProgramResData::E_PlayingAlways:
                ro_Playing.f_vSetValue(true);
                break;
            case CProgramResData::E_PlayingByObjects:
                f_vAreObjectsPlaying(ro_Playing);
                break;
            case CProgramResData::E_PlayingUntilPlayed:
                ro_Playing.f_vSetValue(!m_bPlayed);
                break;
            case CProgramResData::E_PlayingNever:
                ro_Playing.f_vSetValue(false);
                break;
            }
        }
        break;
    case E_CmdSendEvent:
        {
            CMutexUser o_User(m_oMutex);
            tdstHandlerCall *p_stCall = (tdstHandlerCall *)pv_Param;

            f_bCallHandler(p_stCall->m_poName->c_str(), p_stCall->m_pvParams);
        }
        break;
    case E_CmdPlay:
        f_bCallStdHandler(E_CmdPlay, pv_Param);
        m_bPlayed = true;
        break;
    case E_CmdStop:
    case E_CmdSetVolume:
    case E_CmdSetPitch:
        f_bCallStdHandler(uiCmd, pv_Param);
        break;
    case E_CmdSetProgramContext:
        {
            CMutexUser o_User(m_oMutex);

            f_vConstruct((CProgramContext *)pv_Param);
            f_bInterpretMain(m_poContext, ro_Data.m_oHdr);
        }
        break;
    case E_CmdSet2DParams:
        if (!f_bCallStdHandler(E_CmdSet2DParams, pv_Param))
        {
            C2DParams *po_Params = (C2DParams *)pv_Param;

            f_bCallStdHandler(E_CmdSetVolume, &po_Params->m_fVol);
            f_bCallStdHandler(E_CmdSetPitch, &po_Params->m_fPitch);
            f_bCallStdHandler(E_CmdSetPan, &po_Params->m_fPan);
        }
        break;
    case E_CmdHasHandler:
        {
            tdstParentCmd *p_stCmd = (tdstParentCmd *)pv_Param;

            ((CBoolRefParam *)p_stCmd->m_pvParam)->f_vSetValue(f_roGetGlobals().m_oHdlrMgr.f_poGetCmdHdlr(*p_stCmd->m_p_uiCmd) != 0);
        }
        break;
    case E_CmdAddRef:
        {
            CMutexUser o_User(m_oMutex);

            m_poContext->fv_vAddRunningObjRef(*this);
        }
        break;
    case E_CmdRelease:
        {
            CMutexUser o_User(m_oMutex);

            m_poContext->fv_vReleaseRunningObjRef(*this);
        }
        break;
    case E_CmdCallHandler:
    case E_CmdCallHandlerOfOther:
        f_bCallHandler(((tdstNamedHandlerCall *)pv_Param)->m_szName, ((tdstNamedHandlerCall *)pv_Param)->m_pvParams);
        break;
    case E_CmdDestruct:
        {
            CMutexUser o_User(m_oMutex);

            m_oTimers.f_vKillAll();
            f_bInterpretDestr(m_poContext, ro_Data.m_oHdr);
        }
        break;
    case E_CmdSetTimer:
        {
            CMutexUser o_User(m_oMutex);
            tdstStartTimer *p_stStart = (tdstStartTimer *)pv_Param;

            if (p_stStart->m_poTarget)
                *p_stStart->m_p_uiId = m_oTimers.f_uiSetTimer(p_stStart->m_uiDelay, p_stStart->m_poTarget);
            else
                *p_stStart->m_p_uiId = CTimers::E_NoTimer;
        }
        break;
    case E_CmdKillTimer:
        {
            CMutexUser o_User(m_oMutex);

            m_oTimers.f_vKillTimer(*(unsigned int *)pv_Param);
        }
        break;
    }
}

void usnd::CProgramResObj::f_vInterpretHdlr(CHandler &ro_Handler, void *pv_Params, const char *sz_Name)
{
    CProgExecContext oContext(*this, m_pfnGetFn);
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();

    if (ro_Handler.m_poResObj == this && oContext.f_bInit(ro_Data.m_oHdr, ro_Data.f_pcGetDataPtr(), m_oGlobals, (unsigned char *)pv_Params))
    {
        oContext.f_vSetProgramContext(*m_poContext);
        if (oContext.f_bSetForHdlr(ro_Handler))
        {
            CPrgDbgCtrl &ro_Ctrl = CPrgDbgCtrl::fs_roGetInst();

            ro_Ctrl.f_roGetInterf().fv_vHdlrCall(oContext, sz_Name);
            f_bInterpret(oContext);
        }
    }
}

bool usnd::CProgramResObj::f_bInterpretMain(CProgramContext *po_Context, CProgramHdr &ro_Hdr)
{
    bool bOk = true;
    CProgExecContext oContext(*this, m_pfnGetFn);
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();

    if (!oContext.f_bInit(ro_Data.m_oHdr, ro_Data.f_pcGetDataPtr(), m_oGlobals, 0))
        return false;
    oContext.f_vSetProgramContext(*po_Context);
    if (oContext.f_bSetForMain(ro_Hdr))
    {
        if (!f_bInterpret(oContext))
            bOk = false;
    }
    return bOk;
}

bool usnd::CProgramResObj::f_bInterpretConstr(CProgramContext *po_Context, CProgramHdr &ro_Hdr)
{
    CProgExecContext oContext(*this, m_pfnGetFn);
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();

    if (!oContext.f_bInit(ro_Data.m_oHdr, ro_Data.f_pcGetDataPtr(), m_oGlobals, 0))
        return false;
    oContext.f_vSetProgramContext(*po_Context);
    if (!oContext.f_bSetForConstr(ro_Hdr))
        return false;
    *(SND_M_ProgRef(CProgramResObj) *)oContext.m_p_ucGlobals = this;
    m_bInitialised = f_bInterpret(oContext);
    return m_bInitialised;
}

bool usnd::CProgramResObj::f_bInterpretDestr(CProgramContext *po_Context, CProgramHdr &ro_Hdr)
{
    bool bOk;
    CProgExecContext oContext(*this, m_pfnGetFn);
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();

    if (!oContext.f_bInit(ro_Data.m_oHdr, ro_Data.f_pcGetDataPtr(), m_oGlobals, 0))
        return false;
    oContext.f_vSetProgramContext(*po_Context);
    *(SND_M_ProgRef(CProgramResObj) *)oContext.m_p_ucGlobals = 0;
    if (!oContext.f_bSetForDestr(ro_Hdr))
        return false;
    bOk = f_bInterpret(oContext);
    m_bInitialised = false;
    return bOk;
}

bool usnd::CProgramResObj::f_bInterpret(CProgExecContext &ro_Context)
{
    while (ro_Context.m_uiCodePos < ro_Context.m_uiCodeSize)
    {
        unsigned short uwInstr = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

        ro_Context.m_ro_pfnGetFn(uwInstr)(ro_Context);
    }
    return true;
}

CProgGlobals &usnd::CProgramResObj::f_roGetGlobals(void)
{
    return m_oGlobals;
}
