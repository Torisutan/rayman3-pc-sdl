#ifndef __ERM_CPAERROR_H__
#define __ERM_CPAERROR_H__

void Erm_fn_ClearLastError(unsigned int ulChannelId);
unsigned char Erm_fn_ucInitErrMsg(void);
void Erm_fn_vSetCallBackForExit(void (*_p_fn_ExitAppliCallBack)(void));
void Erm_fn_v_UpdateLastError(unsigned short uwStartOfWarningsId, unsigned char ucModuleId, unsigned int ulChannelId, unsigned short uwErrNum, int lDebugInfo, unsigned char ucOpenInfoWindow, unsigned char ucStopForDebug, char* szPersonalMsg);
void Erm_fn_v_PrintErrMsg(char* p_cTxt1, char* p_cTxt2);
void Erm_fn_v_PrintErrMsgWithPersonalMsg(char* param0, char* p_cTxt2, char* p_cTxt3);
int Erm_fn_iMessageBox(char* _szText, char* _szTitle, unsigned int _uiStyle);
void Erm_fn_vShowError(char *_szTitle, char *_szText);

/* Specif */
int Erm_fn_iShowBox(char *_szText, char *_szTitle, unsigned int _uiStyle);

/* style of a message box: its buttons and its picture */
#define Erm_C_uiMessageOk          0x00
#define Erm_C_uiMessageRetryCancel 0x05
#define Erm_C_uiMessageButtons     0x0F
#define Erm_C_uiMessageStop        0x10
#define Erm_C_uiMessageExclamation 0x30
#define Erm_C_uiMessagePicture     0xF0
/* the answer */
#define Erm_C_iMessageOk           1
#define Erm_C_iMessageCancel       2
#define Erm_C_iMessageRetry        4

enum e_uwErmErrNumber_
{
    E_uwErmFatalErr,
    E_uwErmTooManyModulesErr,
    E_uwErmStringErrTooLittle,
    E_uwErmStartOfWarning,
    E_uwErm_M_InitErrMsgCallAgain,
    E_uwErmErrNumber
};
extern void (*p_fn_ExitAppliCallBack)(void);
#define C_lErmNoDebugData           (0xFFFFFFFF)
#define C_ucAllowStopForDebug       (0xFF)
#define C_ucErmDefaultChannel       (0)
#define C_ucErmNbOfErrorChannel     (3)
#define C_ucErmNoOpenInfoWindow     (0)
#define C_ucErmOpenInfoWindow       (0xFF)
#define C_ucModuleNotInitialized    (0xff)
#define C_ucNbOfMaxModule           (255)
#define C_ucNeverStopForDebug       (0)
#define C_ucSizeOfErrTxt            (512)
#define C_uwErmNoErr                (0)
#define Erm_M_AffectLastErrorInfo(stMyLastErrorInfo, ModuleName, uwErrNum, ulMyChannelId, lMyDebugData, ucModuleId, p_cFileName, uwLineNumber) \
{ \
    stMyLastErrorInfo.uwLastErr = (uwErrNum); \
    stMyLastErrorInfo.ucLastFailedModuleId = (ucModuleId); \
    Erm_M_DebugAffect(stMyLastErrorInfo.lDebugData, (long)lMyDebugData); \
    Erm_M_AffectUlChannelId(stMyLastErrorInfo.ulChannelId, ulMyChannelId); \
}
#define Erm_M_AffectUlChannelId(A, B) ((A) = (B))
#define Erm_M_CheckLenOfTxt(szTxt)
#define Erm_M_ClearLastError(ulMyChannelId) \
    Erm_fn_ClearLastError(ulMyChannelId)
#define Erm_M_DebugAffect(A, B)
#define Erm_M_GetModuleInformation(szModuleFullName, ucModuleId) \
    *((char *)(szModuleFullName)) = '\0'
#define Erm_M_InitErrMsg(ModuleAbreviation) \
{ \
    if (g_uc##ModuleAbreviation##ModuleId == C_ucModuleNotInitialized) \
        g_uc##ModuleAbreviation##ModuleId = Erm_fn_ucInitErrMsg(); \
}
#define Erm_M_PrintInfoWindowWithPersonalMsg(szTxt1, szTxt2, szTxt3)
#define Erm_M_PrintSeparationBegin()
#define Erm_M_PrintSeparationEnd()
#define Erm_M_UpdateLastError(ModuleName, ulChannelId, uwErrNum, lDebugData, \
                              ucOpenInfoWindow, ucStopForDebug, szPersonalMsg) \
    Erm_fn_v_UpdateLastError((unsigned short)E_uw##ModuleName##StartOfWarning, \
                            (unsigned char)g_uc##ModuleName##ModuleId, \
                            (ulChannelId), (uwErrNum), (lDebugData), \
                            (ucOpenInfoWindow), (ucStopForDebug), (szPersonalMsg))
#define Erm_M_p_stFindstMyLastErrorInfo(ulChannelId) Erm_fn_p_stFindstMyLastErrorInfo(ulChannelId)
#define Erm_M_szGetLastErrorString(A) ""
#define Erm_M_uwCheckError(ModuleName, ulChannelId) Erm_fn_uwCheckError(g_uc## ModuleName ##ModuleId, ulChannelId)

unsigned short Erm_fn_uwCheckError(unsigned char ucModuleId, unsigned long ulChannelId);

extern char Erm_g_szQuitText[64];
extern char Erm_g_szQuitButton[64];

struct tdstLastErrorInfo_ {
    unsigned short uwLastErr;
    unsigned char ucLastFailedModuleId;
    unsigned int ulChannelId;
};

#endif
