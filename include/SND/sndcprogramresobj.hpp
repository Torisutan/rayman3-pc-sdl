#ifndef SND_SNDCPROGRAMRESOBJ_HPP
#define SND_SNDCPROGRAMRESOBJ_HPP

#include "SND/sndprogref.hpp"
#include "SND/sndcboolrefparam.hpp"
#include "SND/sndcprogramhdr.hpp"
#include "SND/sndcprogramcontext.hpp"
#include "SND/sndrestype.hpp"
#include "SND/sndthread.hpp"

namespace usnd
{
class CProgExecContext;

typedef void (*tdpfn_vProgInstr)(CProgExecContext &ro_Context);
typedef tdpfn_vProgInstr (*tdpfn_poGetFn)(unsigned short uwInstr);

struct tdstHandlerHdr
{
    unsigned int m_uiCodePos;
    unsigned int m_uiCodeSize;
    unsigned int m_uiStackSize;
};

struct tdstNamedHandlerHdr
{
    unsigned int m_uiCodePos;
    unsigned int m_uiCodeSize;
    unsigned int m_uiStackSize;
    unsigned int m_uiNamePos;
};

class CNotifTarget
{
public:
    virtual void fv_vRelease(void) {}
    virtual void fv_vAddRef(void) {}
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param) = 0;
};

class CProgramResObj;

class CHandler : public CNotifTarget
{
public:
    CHandler(CProgramResObj *po_ResObj, tdstNamedHandlerHdr &ro_Hdr) : m_poResObj(po_ResObj), m_p_stHdr(&ro_Hdr) {}
    virtual ~CHandler() {}
    SND_M_UsndNewDelete
    CProgramResObj *m_poResObj;
    tdstNamedHandlerHdr *m_p_stHdr;
};

class CProgHdlr : public CHandler
{
public:
    CProgHdlr(tdstNamedHandlerHdr &ro_Hdr, CProgramResObj *po_ResObj, const char *sz_Name) : CHandler(po_ResObj, ro_Hdr), m_szName(sz_Name) {}
    virtual void fv_vRelease(void);
    virtual void fv_vAddRef(void);
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param);
    const char     *m_szName;
};

class CHdlrMgr
{
public:
    CHdlrMgr(void) : m_d_oHdlrs(0), m_poHdr(0) {}
    ~CHdlrMgr();
    virtual CProgHdlr *fv_poGetHdlr(const char *sz_Name);
    bool f_bInit(CProgramHdr &ro_Hdr, unsigned char *p_ucProgram, CProgramResObj *po_ResObj);

    CProgHdlr *f_poGetCmdHdlr(unsigned int uiCmd)
    {
        int iHandler = m_poHdr->m_aiStdHandlerIds[uiCmd];

        if (iHandler == -1)
            return 0;
        return &m_d_oHdlrs[iHandler];
    }
    CProgHdlr   *m_d_oHdlrs;
    CProgramHdr *m_poHdr;
};

class CProgGlobals
{
public:
    CProgGlobals(void) : m_p_ucGlobals(0) {}
    ~CProgGlobals()
    {
        if (m_p_ucGlobals)
        {
            usnd_free(m_p_ucGlobals);
            m_p_ucGlobals = 0;
        }
    }
    bool f_bInit(CProgramHdr &ro_Hdr, unsigned char *p_ucProgram, CProgramResObj *po_ResObj);
    CHdlrMgr &f_roGetHdlrMgr(void);
    unsigned char  *m_p_ucGlobals;
    tdstHandlerHdr *m_p_stFnHdrs;
    CHdlrMgr        m_oHdlrMgr;
};

class CTimer
{
public:
    SND_M_UsndNewDelete
    CTimer(void) : m_pvParam(0), m_p_stTimer(0), m_bRepeat(true), m_uiDelay(0), m_uiStartTime(0), m_poTarget(0) {}
    ~CTimer() { f_vKill(); }
    bool f_bIsSet(void) const { return m_poTarget != 0; }
    bool f_bSet(unsigned int uiDelay, unsigned int uiResolution, CNotifTarget *po_Target, void *pv_Param, bool bRepeat);
    void f_vKill(void);
    void f_vPause(void);
    void f_vResume(void);
    static void fs_vLowLevelCallBack(tdstTimer *p_stTimer, void *pv_Param);
    void         *m_pvParam;
    tdstTimer    *m_p_stTimer;
    bool          m_bRepeat;
    unsigned int  m_uiDelay;
    unsigned int  m_uiStartTime;
    CNotifTarget *m_poTarget;
};

struct CTimerMap : public smap<unsigned int, CTimer, less<unsigned int> >
{
};

class CTimers
{
public:
    enum { E_NoTimer = 0xFFFF };
    CTimers(void);
    ~CTimers();
    void f_vKillTimer(unsigned int uiId);
    unsigned int f_uiSetTimer(unsigned int uiDelay, CNotifTarget *po_Target);
    void f_vKillAll(void);
    void f_vPauseAll(void);
    void f_vResumeAll(void);
    bool f_bIsOneSet(void);
    unsigned int m_uiNextId;
    CTimerMap    m_oTimers;
};

struct tdstStartTimer
{
    unsigned int  m_uiIdType;
    SND_M_ProgRef(unsigned int) m_p_uiId;
    unsigned int  m_uiDelay;
    SND_M_ProgRef(CNotifTarget) m_poTarget;
};

class CProgramResObj : public CResObj
{
public:
    CProgramResObj(CProgramResData &ro_ResData);
    virtual ~CProgramResObj();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    void f_vConstruct(CProgramContext *po_Context);
    bool f_bCallHandler(const char *sz_Name, void *pv_Params);
    bool f_bCallStdHandler(unsigned int uiCmd, void *pv_Params);
    void f_vAreObjectsPlaying(CBoolRefParam &ro_Playing);
    void f_vInterpretHdlr(CHandler &ro_Handler, void *pv_Params, const char *sz_Name);
    bool f_bInterpretMain(CProgramContext *po_Context, CProgramHdr &ro_Hdr);
    bool f_bInterpretConstr(CProgramContext *po_Context, CProgramHdr &ro_Hdr);
    bool f_bInterpretDestr(CProgramContext *po_Context, CProgramHdr &ro_Hdr);
    bool f_bInterpret(CProgExecContext &ro_Context);
    CProgGlobals &f_roGetGlobals(void);
    CTimers          m_oTimers;
    CMutex    m_oMutex;
    CProgGlobals     m_oGlobals;
    tdpfn_poGetFn    m_pfnGetFn;
    bool             m_bInitialised;
    int              m_iNbObjRefs;
    bool             m_bPlayed;
    CProgramContext *m_poContext;
};

class CPrgDbgInterf
{
public:
    CPrgDbgInterf(void) {}
    virtual ~CPrgDbgInterf();
    virtual void fv_vHdlrCall(CProgExecContext &ro_Context, const char *sz_Name) = 0;
    virtual void fv_vNewPrgObj(CResObj *po_ResObj) = 0;
    virtual void fv_vSetPrgDbgMode(unsigned int uiMode) = 0;
    virtual void fv_vOutput(CProgExecContext &ro_Context, const char *sz_Text) = 0;
    SND_M_UsndNewDelete
};

class CDefPrgDbgInterf : public CPrgDbgInterf
{
public:
    CDefPrgDbgInterf(void);
    virtual ~CDefPrgDbgInterf();
    virtual void fv_vHdlrCall(CProgExecContext &ro_Context, const char *sz_Name);
    virtual void fv_vNewPrgObj(CResObj *po_ResObj);
    virtual void fv_vSetPrgDbgMode(unsigned int uiMode);
    virtual void fv_vOutput(CProgExecContext &ro_Context, const char *sz_Text);
    static CDefPrgDbgInterf &fs_roGetInst(void);
};

class CPrgDbgCtrl
{
public:
    static CPrgDbgCtrl &fs_roGetInst(void);
    CPrgDbgInterf &f_roGetInterf(void);
    CPrgDbgCtrl(void);
    CPrgDbgInterf *m_poInterf;
};
}

#endif
