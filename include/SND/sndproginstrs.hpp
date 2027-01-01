#ifndef SND_SNDPROGINSTRS_HPP
#define SND_SNDPROGINSTRS_HPP

#include "SND/sndprogref.hpp"
#include "SND/slist.hpp"
#include "SND/sndvar.hpp"
#include "SND/sndcobjectvartypes.hpp"
#include "SND/sndcprogramcontext.hpp"
#include "SND/sndcprogramresobj.hpp"
#include "SND/sndcresobjstate.hpp"
#include "SND/sndthread.hpp"

namespace usnd
{
class CResObj;

// what follows an instruction; the Const kinds are only read
enum tdeOperand
{
    eOperandInt = 1,
    eOperandFloat = 2,
    eOperandChar = 3,
    eOperandBool = 4,
    eOperandEnum = 5,
    eOperandString = 6,
    eOperandProgGlobal = 7,
    eOperandProgGlobalConst = 8,
    eOperandGlobalVar = 9,
    eOperandGlobalVarConst = 10,
    eOperandOwnerVar = 11,
    eOperandOwnerVarConst = 12,
    eOperandLocal = 13,
    eOperandLocalConst = 14,
    eOperandOutParam = 15,
    eOperandParam = 16,
    eOperandHdlr = 17,
    eOperandOutParamConst = 18,
    eOperandResId = 19
};

// what an output parameter points to
enum tdeOutParam
{
    eOutParamPointer = 1,
    eOutParamVar = 2
};

class CProgExecContextAllocator
{
public:
    CProgExecContextAllocator(void);
    ~CProgExecContextAllocator();
    static CProgExecContextAllocator &fs_roGetInst(void);
    void *f_pvMalloc(unsigned int uiSize);
    void f_vFree(void *pv);
    CCritSect      m_oCritSect;
    unsigned int   m_uiSize;
    unsigned char *m_p_ucMemory;
    unsigned char *m_p_ucFree;
    unsigned int   m_uiNbUsed;
};

extern unsigned int gs_uiMaxNbUsed;
extern unsigned int gs_uiMaxUsed;
extern unsigned int gs_uiMaxSize;

struct tdstOutParam
{
    unsigned char m_eType;
    SND_M_ProgRef(void) m_pvValue;
};

template <class T> inline T fn_oReadValue(const unsigned char *p_ucBase, unsigned int uiOffset)
{
    return *(const T *)&p_ucBase[uiOffset];
}

template <class T> inline void fn_vWriteValue(unsigned char *p_ucBase, unsigned int uiOffset, T oValue)
{
    *(T *)&p_ucBase[uiOffset] = oValue;
}

template <class T> inline void fn_vWriteAddress(unsigned char *p_ucBase, unsigned int uiOffset, T *p_oValue)
{
    *(SND_M_ProgRef(T) *)&p_ucBase[uiOffset] = p_oValue;
}

class CProgExecContext
{
public:
    ~CProgExecContext() { f_vRelease(); }
    bool f_bInit(CProgramHdr &ro_Hdr, unsigned char *p_ucProgram, CProgGlobals &ro_Globals, unsigned char *p_ucParams);
    bool f_bSetForHdlr(CHandler &ro_Handler);
    bool f_bSetForMain(CProgramHdr &ro_Hdr);
    bool f_bSetForConstr(CProgramHdr &ro_Hdr);
    bool f_bSetForDestr(CProgramHdr &ro_Hdr);
    void f_vRelease(void);
    void f_vSetProgramContext(CProgramContext &ro_Context)
    {
        m_poContext = &ro_Context;
        m_poOwnerVarAcc = ro_Context.m_poOwnerVarAcc;
        m_poGlobVarAcc = ro_Context.m_poGlobVarAcc;
    }
    void f_vShareProgram(CProgExecContext &ro_Context);
    bool f_bSetForFn(CProgExecContext &ro_Context, unsigned int uiFn);
    CProgExecContext(CResObj &ro_ResObj, const tdpfn_poGetFn &ro_pfnGetFn, CVarAccess *poGlobVarAcc = NULL, CVarAccess *poOwnerVarAcc = NULL)
        : m_ro_pfnGetFn(ro_pfnGetFn), m_poHdlrMgr(0), m_uiStackPos(0), m_uiCodePos(0), m_uiCallerBasePos(0), m_p_ucStack(0), m_czStrings(0),
          m_p_ucGlobals(0), m_p_ucCode(0), m_p_ucProgram(0), m_uiCodeSize(0), m_uiStackSize(0), m_poContext(0), m_poResObj(&ro_ResObj),
          m_p_ucParams(0), m_uiBasePos(0), m_poCaller(0), m_poGlobVarAcc(poGlobVarAcc), m_poOwnerVarAcc(poOwnerVarAcc)
    {
    }

    int f_iGetOperand(void) { return *(int *)&m_p_ucCode[m_uiCodePos + 2]; }
    unsigned char *f_p_ucGetParams(void) { if (m_uiBasePos < m_uiStackSize) return &m_p_ucStack[m_uiBasePos]; return 0; }
    const tdpfn_poGetFn &m_ro_pfnGetFn;
    CHdlrMgr            *m_poHdlrMgr;
    tdstHandlerHdr      *m_p_stFnHdrs;
    unsigned int         m_uiStackPos;
    unsigned int         m_uiCodePos;
    unsigned int         m_uiCallerBasePos;
    unsigned char       *m_p_ucStack;
    char                *m_czStrings;
    unsigned char       *m_p_ucGlobals;
    unsigned char       *m_p_ucCode;
    unsigned char       *m_p_ucProgram;
    unsigned int         m_uiCodeSize;
    unsigned int         m_uiStackSize;
    CProgramContext     *m_poContext;
    CResObj             *m_poResObj;
    unsigned char       *m_p_ucParams;
    unsigned int         m_uiBasePos;
    CProgExecContext    *m_poCaller;
    CVarAccess          *m_poGlobVarAcc;
    CVarAccess          *m_poOwnerVarAcc;
};

class CLeftValuePtr
{
public:
    CLeftValuePtr(CProgExecContext &ro_Context) : m_bIsVar(false), m_roContext(ro_Context) {}
    bool              m_bIsVar;
    CProgExecContext &m_roContext;
};

class CIntPtr : public CLeftValuePtr
{
public:
    CIntPtr(CProgExecContext &ro_Context) : CLeftValuePtr(ro_Context), m_p_iValue(NULL) {}
    bool f_bWriteAccess(void);
    bool f_bReadWriteAccess(int &ri_Value);
    void f_vWrite(int iValue);
    TTypedVar<int> *m_poVar;
    int            *m_p_iValue;
};

class CFloatPtr : public CLeftValuePtr
{
public:
    CFloatPtr(CProgExecContext &ro_Context) : CLeftValuePtr(ro_Context), m_p_fValue(NULL) {}
    bool f_bWriteAccess(void);
    bool f_bReadWriteAccess(float &rf_Value);
    void f_vWrite(float fValue);
    TTypedVar<float> *m_poVar;
    float            *m_p_fValue;
};

class CCharPtr : public CLeftValuePtr
{
public:
    CCharPtr(CProgExecContext &ro_Context) : CLeftValuePtr(ro_Context), m_p_ucValue(NULL) {}
    bool f_bWriteAccess(void);
    bool f_bReadWriteAccess(unsigned char &ruc_Value);
    void f_vWrite(unsigned char ucValue);
    TTypedVar<char> *m_poVar;
    unsigned char   *m_p_ucValue;
};

class CBoolPtr : public CLeftValuePtr
{
public:
    CBoolPtr(CProgExecContext &ro_Context) : CLeftValuePtr(ro_Context), m_p_bValue(NULL) {}
    bool f_bWriteAccess(void);
    void f_vWrite(bool bValue);
    TTypedVar<bool> *m_poVar;
    bool            *m_p_bValue;
};

class CEnumPtr : public CLeftValuePtr
{
public:
    CEnumPtr(CProgExecContext &ro_Context) : CLeftValuePtr(ro_Context), m_p_uwValue(NULL) {}
    bool f_bWriteAccess(void);
    void f_vWrite(unsigned short uwValue);
    unsigned short *m_p_uwValue;
};

class CObjPtr : public CLeftValuePtr
{
public:
    CObjPtr(CProgExecContext &ro_Context) : CLeftValuePtr(ro_Context), m_ppoValue(NULL) {}
    bool f_bWriteAccess(void);
    void f_vWrite(CResObj *poValue);
    CVar     *m_poVar;
    SND_M_ProgRef(CResObj) *m_ppoValue;
    bool      m_bIsObjVar;
};

class CStringPtr : public CLeftValuePtr
{
public:
    CStringPtr(CProgExecContext &ro_Context) : CLeftValuePtr(ro_Context), m_ppoValue(NULL) {}
    bool f_bWriteAccess(void);
    bool f_bReadWriteAccess(const char *&rcz_Value);
    void f_vWrite(const char *cz_Value);
    void f_vWriteVar(const char *cz_Value) { m_poVar->f_vSetValue(cz_Value); }
    TTypedVar<sstring> *m_poVar;
    SND_M_ProgRef(sstring) *m_ppoValue;
};

class CResIdPtr : public CLeftValuePtr
{
public:
    CResIdPtr(CProgExecContext &ro_Context) : CLeftValuePtr(ro_Context), m_poValue(NULL) {}
    bool f_bWriteAccess(void);
    void f_vWrite(const CUUID &ro_Value);
    CResIdVar *m_poVar;
    CUUID     *m_poValue;
};

typedef void (*tdpfn_vLibFn)(CProgExecContext &ro_Context, unsigned char *p_ucParams);

// numbers of the library functions in the compiled scripts
enum tdeLibFunction
{
    eLib_vRandom = 1,
    eLib_vfRandom = 2,
    eLib_vOutputDebugString = 3,
    eLib_vCreateRes = 4,
    eLib_vfAbs = 5,
    eLib_viAbs = 6,
    eLib_vfMod = 7,
    eLib_viMod = 8,
    eLib_vfInt2Float = 9,
    eLib_vfPitchFromHalfTone = 10,
    eLib_viSetTimer = 11,
    eLib_vKillTimer = 12,
    eLib_vfFloor = 13,
    eLib_viFloor = 14,
    eLib_vfCos = 15,
    eLib_vfSin = 16,
    eLib_vfLog10 = 17,
    eLib_vfLog = 18,
    eLib_vfExp = 19,
    eLib_vroGetThis = 20,
    eLib_vfPow = 21,
    eLib_viGetTime = 22,
    eLib_vatoi = 23,
    eLib_vsLeft = 24,
    eLib_vsRight = 25,
    eLib_vsMid = 26
};

class CProgExecLib
{
public:
    static tdpfn_vLibFn fs_poGetFn(unsigned int uiFn);
    static void fs_vRandom(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vfRandom(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vOutputDebugString(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vCreateRes(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vfAbs(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_viAbs(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vfMod(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_viMod(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vfInt2Float(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vfPitchFromHalfTone(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_viSetTimer(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vKillTimer(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vfFloor(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_viFloor(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vfCos(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vfSin(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vfLog10(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vfLog(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vfExp(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vroGetThis(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vfPow(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_viGetTime(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vatoi(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vsLeft(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vsRight(CProgExecContext &ro_Context, unsigned char *p_ucParams);
    static void fs_vsMid(CProgExecContext &ro_Context, unsigned char *p_ucParams);
};

class CBaseProgInstrs
{
public:
    static void fs_vReadInt(CProgExecContext &ro_Context, int &ri_Value);
    static void fs_vReadFloat(CProgExecContext &ro_Context, float &rf_Value);
    static void fs_vReadChar(CProgExecContext &ro_Context, unsigned char &ruc_Value);
    static void fs_vReadBool(CProgExecContext &ro_Context, bool &rb_Value);
    static void fs_vReadEnum(CProgExecContext &ro_Context, unsigned short &ruw_Value);
    static void fs_vReadObj(CProgExecContext &ro_Context, CResObj *&rpo_Value);
    static void fs_vReadString(CProgExecContext &ro_Context, const char *&rcz_Value);
    static void fs_vWriteString(CProgExecContext &ro_Context, unsigned char *&rp_ucBase, unsigned int &rui_Offset);
    static void fs_vWarning(CProgExecContext &ro_Context, const char *cz_Message);
    static void fs_vError(CProgExecContext &ro_Context, const char *cz_Message);
    static void fs_vErrorFn(CProgExecContext &ro_Context);
    static void fs_vReadResId(CProgExecContext &ro_Context, CUUID &ro_Value);
    static void fs_vReadStringRef(CProgExecContext &ro_Context, sstring *&rpo_Value);
};

class CProgInstrs2 : public CBaseProgInstrs
{
public:
    static void fs_vAndChar(CProgExecContext &ro_Context);
    static void fs_vAndInt(CProgExecContext &ro_Context);
    static void fs_vLogOr(CProgExecContext &ro_Context);
    static void fs_vLogAnd(CProgExecContext &ro_Context);
    static void fs_vLogXor(CProgExecContext &ro_Context);
    static void fs_vOrChar(CProgExecContext &ro_Context);
    static void fs_vOrInt(CProgExecContext &ro_Context);
    static void fs_vXorInt(CProgExecContext &ro_Context);
    static void fs_vXorChar(CProgExecContext &ro_Context);
    static void fs_vPushBool(CProgExecContext &ro_Context);
    static void fs_vPushChar(CProgExecContext &ro_Context);
    static void fs_vPushEnum(CProgExecContext &ro_Context);
    static void fs_vPushFloat(CProgExecContext &ro_Context);
    static void fs_vPushObj(CProgExecContext &ro_Context);
    static void fs_vPushHdlr(CProgExecContext &ro_Context);
    static void fs_vPushInt(CProgExecContext &ro_Context);
    static void fs_vPushRef(CProgExecContext &ro_Context);
    static void fs_vPushResId(CProgExecContext &ro_Context);
    static void fs_vPushResIdImm(CProgExecContext &ro_Context);
    static void fs_vPushString(CProgExecContext &ro_Context);
};

class CProgInstrs : public CBaseProgInstrs
{
public:
    static const tdpfn_vProgInstr m_saFnLUT[151];
    static tdpfn_vProgInstr fs_poGetFn(unsigned short uwInstr);
    static void fs_vAddChar(CProgExecContext &ro_Context);
    static void fs_vAddFloat(CProgExecContext &ro_Context);
    static void fs_vAddInt(CProgExecContext &ro_Context);
    static void fs_vAddSPImm(CProgExecContext &ro_Context);
    static void fs_vAssignBoolImm(CProgExecContext &ro_Context);
    static void fs_vAssignFloatImm(CProgExecContext &ro_Context);
    static void fs_vAssignIntImm(CProgExecContext &ro_Context);
    static void fs_vAssignResId(CProgExecContext &ro_Context);
    static void fs_vAssignResIdImm(CProgExecContext &ro_Context);
    static void fs_vSubSPImm(CProgExecContext &ro_Context);
    static void fs_vStoreBPImm(CProgExecContext &ro_Context);
    static void fs_vAddSP(CProgExecContext &ro_Context);
    static void fs_vAddString(CProgExecContext &ro_Context);
    static void fs_vAllHandlerCall(CProgExecContext &ro_Context);
    static void fs_vAssignBool(CProgExecContext &ro_Context);
    static void fs_vAssignChar(CProgExecContext &ro_Context);
    static void fs_vAssignEnum(CProgExecContext &ro_Context);
    static void fs_vAssignFloat(CProgExecContext &ro_Context);
    static void fs_vAssignHdlrPtr(CProgExecContext &ro_Context);
    static void fs_vAssignInt(CProgExecContext &ro_Context);
    static void fs_vAssignNullObj(CProgExecContext &ro_Context);
    static void fs_vAssignObj(CProgExecContext &ro_Context);
    static void fs_vAssignString(CProgExecContext &ro_Context);
    static void fs_vBool2String(CProgExecContext &ro_Context);
    static void fs_vChar2Float(CProgExecContext &ro_Context);
    static void fs_vChar2Int(CProgExecContext &ro_Context);
    static void fs_vChar2String(CProgExecContext &ro_Context);
    static void fs_vConstrString(CProgExecContext &ro_Context);
    static void fs_vDecChar(CProgExecContext &ro_Context);
    static void fs_vDecFloat(CProgExecContext &ro_Context);
    static void fs_vDecInt(CProgExecContext &ro_Context);
    static void fs_vDestrString(CProgExecContext &ro_Context);
    static void fs_vDivChar(CProgExecContext &ro_Context);
    static void fs_vDivFloat(CProgExecContext &ro_Context);
    static void fs_vDivInt(CProgExecContext &ro_Context);
    static void fs_vEqBool(CProgExecContext &ro_Context);
    static void fs_vEqChar(CProgExecContext &ro_Context);
    static void fs_vEqEnum(CProgExecContext &ro_Context);
    static void fs_vEqFloat(CProgExecContext &ro_Context);
    static void fs_vEqInt(CProgExecContext &ro_Context);
    static void fs_vEqNULLObj(CProgExecContext &ro_Context);
    static void fs_vEqString(CProgExecContext &ro_Context);
    static void fs_vFloat2String(CProgExecContext &ro_Context);
    static void fs_vGeChar(CProgExecContext &ro_Context);
    static void fs_vGeEnum(CProgExecContext &ro_Context);
    static void fs_vGeFloat(CProgExecContext &ro_Context);
    static void fs_vGeInt(CProgExecContext &ro_Context);
    static void fs_vGeString(CProgExecContext &ro_Context);
    static void fs_vGtChar(CProgExecContext &ro_Context);
    static void fs_vGtEnum(CProgExecContext &ro_Context);
    static void fs_vGtFloat(CProgExecContext &ro_Context);
    static void fs_vGtInt(CProgExecContext &ro_Context);
    static void fs_vGtString(CProgExecContext &ro_Context);
    static void fs_vHandlerCall(CProgExecContext &ro_Context);
    static void fs_vIncChar(CProgExecContext &ro_Context);
    static void fs_vIncFloat(CProgExecContext &ro_Context);
    static void fs_vIncInt(CProgExecContext &ro_Context);
    static void fs_vIncString(CProgExecContext &ro_Context);
    static void fs_vInt2Float(CProgExecContext &ro_Context);
    static void fs_vInt2String(CProgExecContext &ro_Context);
    static void fs_vJmp(CProgExecContext &ro_Context);
    static void fs_vJmpFalse(CProgExecContext &ro_Context);
    static void fs_vJmpTrue(CProgExecContext &ro_Context);
    static void fs_vLeChar(CProgExecContext &ro_Context);
    static void fs_vLeEnum(CProgExecContext &ro_Context);
    static void fs_vLeFloat(CProgExecContext &ro_Context);
    static void fs_vLeInt(CProgExecContext &ro_Context);
    static void fs_vLeString(CProgExecContext &ro_Context);
    static void fs_vLibFnCall(CProgExecContext &ro_Context);
    static void fs_vLibProcCall(CProgExecContext &ro_Context);
    static void fs_vLogNotBool(CProgExecContext &ro_Context);
    static void fs_vLogNotChar(CProgExecContext &ro_Context);
    static void fs_vLogNotFloat(CProgExecContext &ro_Context);
    static void fs_vLogNotInt(CProgExecContext &ro_Context);
    static void fs_vLtChar(CProgExecContext &ro_Context);
    static void fs_vLtEnum(CProgExecContext &ro_Context);
    static void fs_vLtFloat(CProgExecContext &ro_Context);
    static void fs_vLtInt(CProgExecContext &ro_Context);
    static void fs_vLtString(CProgExecContext &ro_Context);
    static void fs_vMethodCall(CProgExecContext &ro_Context);
    static void fs_vMulChar(CProgExecContext &ro_Context);
    static void fs_vMulFloat(CProgExecContext &ro_Context);
    static void fs_vMulInt(CProgExecContext &ro_Context);
    static void fs_vNeBool(CProgExecContext &ro_Context);
    static void fs_vNeChar(CProgExecContext &ro_Context);
    static void fs_vNeEnum(CProgExecContext &ro_Context);
    static void fs_vNeFloat(CProgExecContext &ro_Context);
    static void fs_vNeInt(CProgExecContext &ro_Context);
    static void fs_vNeNULLObj(CProgExecContext &ro_Context);
    static void fs_vNeString(CProgExecContext &ro_Context);
    static void fs_vNegChar(CProgExecContext &ro_Context);
    static void fs_vNegFloat(CProgExecContext &ro_Context);
    static void fs_vNegInt(CProgExecContext &ro_Context);
    static void fs_vNotChar(CProgExecContext &ro_Context);
    static void fs_vNotInt(CProgExecContext &ro_Context);
    static void fs_vProcCall(CProgExecContext &ro_Context);
    static void fs_vProgHandlerCall(CProgExecContext &ro_Context);
    static void fs_vRetHdlr(CProgExecContext &ro_Context);
    static void fs_vStoreBP(CProgExecContext &ro_Context);
    static void fs_vSubChar(CProgExecContext &ro_Context);
    static void fs_vSubFloat(CProgExecContext &ro_Context);
    static void fs_vSubInt(CProgExecContext &ro_Context);
    static void fs_vSubSP(CProgExecContext &ro_Context);
};
}

#endif
