#if !defined(__IPT_ERR_H_)
#define __IPT_ERR_H_


#if _MSC_VER >= 1000
#pragma once
#endif


#include "Erm/CpaError.h"

#define C_szIPTVersion "IPT V5.0.1"
#define C_szIPTFullName "Input devices manager"
#define C_szIPTDate "Mai 5 1997"
#undef CPA_EXPORT
#define CPA_EXPORT




#define M_IPTFatalError(ErrorNum) \
{ \
 if (ErrorNum>E_uwIPTFatalErr&&ErrorNum<E_uwIPTStartOfWarning) \
 { \
  Erm_M_ClearLastError(C_ucErmDefaultChannel);\
  Erm_M_UpdateLastError(IPT,C_ucErmDefaultChannel,ErrorNum,C_lErmNoDebugData,C_ucErmOpenInfoWindow,C_ucAllowStopForDebug, NULL);\
 } \
 else \
 { \
  Erm_M_ClearLastError(C_ucErmDefaultChannel);\
  Erm_M_UpdateLastError(IPT,C_ucErmDefaultChannel,E_uwIPTFatalErrorNotAFatalError,C_lErmNoDebugData,C_ucErmOpenInfoWindow,C_ucAllowStopForDebug, NULL);\
 } \
}

#define M_IPTInformationError(ErrorNum) \
{ \
 if (ErrorNum>E_uwIPTStartOfInformationWarning&&ErrorNum<E_uwIPTErrNumber) \
 { \
  Erm_M_UpdateLastError(IPT,C_ucErmDefaultChannel,ErrorNum,C_lErmNoDebugData,C_ucErmNoOpenInfoWindow,C_ucNeverStopForDebug, NULL);\
  Erm_M_ClearLastError(C_ucErmDefaultChannel);\
 } \
 else \
 { \
  M_IPTFatalError(E_uwIPTInformationErrorIsNotAInformationError); \
 } \
}

#define M_IPTWarningError(ErrorNum) \
{ \
 if (ErrorNum>E_uwIPTStartOfWarning&&ErrorNum<E_uwIPTStartOfInformationWarning) \
 { \
  Erm_M_UpdateLastError(IPT,C_ucErmDefaultChannel,ErrorNum,C_lErmNoDebugData,C_ucErmOpenInfoWindow,C_ucAllowStopForDebug, NULL);\
 } \
 else \
 { \
  M_IPTFatalError(E_uwIPTWarningErrorIsNotAWarningError); \
 } \
}

#define __FATAL_ERR_INPUT__
#define __INFORMATION_ERR_INPUT__
#define __WARNING_ERR_INPUT__

enum e_uwIPTErrNumber
{
 E_uwIPTFatalErr,
 #if defined(__FATAL_ERR_INPUT__)

 E_uwIPTFatalErrorNotAFatalError,
 E_uwIPTInformationErrorIsNotAInformationError,
 E_uwIPTWarningErrorIsNotAWarningError,

 E_uwIPTMemoryPlace,

 E_uwIPT_NewKeyActionAlreadyExist,
 E_uwIPT_UnknownKeyValue,
 E_uwIPT_AlreadyActivateAsAJoystick,
 E_uwIPT_AlreadyActivateAsAPad,
 E_uwIPT_TooMuchKeyDefine,
 E_uwIPT_NoMemory,
 E_uwIPT_ReadScriptInReleaseMode,

 E_uwIPT_UnknownActionAnalysis,
 E_uwIPT_BinaryFileError,
 #endif

 E_uwIPTStartOfWarning,

 #if defined(__WARNING_ERR_INPUT__)
 #endif

 E_uwIPTStartOfInformationWarning,

 #if defined(__INFORMATION_ERR_INPUT__)
 E_uwIPT_UnknownActionValue,
 #endif

	E_uwIPTErrNumber
};




#undef EXTERN
#undef extern
#undef LOCAL
#if !defined(D_IPT_Input_VariableDefine)
#define EXTERN extern
#define LOCAL
#else
#define EXTERN
#define LOCAL
#endif

EXTERN unsigned char g_ucIPTModuleId
#if defined(D_IPT_Input_VariableDefine)
= C_ucModuleNotInitialized
#endif
;

#undef EXTERN
#undef extern

#endif
