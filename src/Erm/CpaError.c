#include <stddef.h>
#include "ERM.h"
#include "MMG.h"
#include "PrivErm.h"

#define Erm_M_PrintInfoWindow(szTxt1, szTxt2)

struct tdstLastErrorInfo_ {
    unsigned short uwLastErr;
    unsigned char ucLastFailedModuleId;
    unsigned int ulChannelId;
};

struct tdstLastErrorInfo_ g_stErmTheLastErrorInfo[C_ucErmNbOfErrorChannel];
unsigned char g_ucErmModuleId = C_ucModuleNotInitialized;
unsigned char g_ucErmNbOfModule = 0;
void (*p_fn_ExitAppliCallBack)(void) = NULL;

void Erm_fn_vSetCallBackForExit(void (*_p_fn_ExitAppliCallBack)(void))
{
    p_fn_ExitAppliCallBack = _p_fn_ExitAppliCallBack;
}

unsigned char Erm_fn_ucInitErrMsg(void)
{
    unsigned char ucI;

    if (g_ucErmNbOfModule == 0)
    {
        for (ucI = 0; ucI < C_ucErmNbOfErrorChannel; ucI++)
        {
            g_stErmTheLastErrorInfo[ucI].uwLastErr   = C_uwErmNoErr;
            g_stErmTheLastErrorInfo[ucI].ulChannelId = C_ucErmDefaultChannel;
        }
    }

    return (g_ucErmNbOfModule++);
}

unsigned short Erm_fn_uwCheckError(unsigned char ucModuleId, unsigned long ulChannelId)
{
    unsigned char ucI;
    for (ucI = 0;
         (  ucI < C_ucErmNbOfErrorChannel) &&
            (g_stErmTheLastErrorInfo[ucI].uwLastErr != C_uwErmNoErr) &&
            (g_stErmTheLastErrorInfo[ucI].ulChannelId != ulChannelId);
         ucI++) {};

    if (ucI >= C_ucErmNbOfErrorChannel)
        return C_uwErmNoErr;
    else
    {
        if ((g_stErmTheLastErrorInfo[ucI].ulChannelId == ulChannelId) &&
            (g_stErmTheLastErrorInfo[ucI].uwLastErr != C_uwErmNoErr) &&
            (g_stErmTheLastErrorInfo[ucI].ucLastFailedModuleId != ucModuleId))
        {
            char szTxt[C_ucSizeOfErrTxt];

            Erm_M_CheckLenOfTxt(szTxt);
            Erm_fn_v_PrintErrMsg(szTxt, "");
            Erm_M_PrintInfoWindow(szTxt, "");
        }
        return g_stErmTheLastErrorInfo[ucI].uwLastErr;
    }
}

struct tdstLastErrorInfo_ *Erm_fn_p_stFindstMyLastErrorInfo(unsigned long ulChannelId)
{
    unsigned char ucI;
    for (ucI = 0;
         (  ucI < C_ucErmNbOfErrorChannel) &&
            (g_stErmTheLastErrorInfo[ucI].uwLastErr != C_uwErmNoErr) &&
            (g_stErmTheLastErrorInfo[ucI].ulChannelId != ulChannelId);
         ucI++) {};

    if (ucI >= C_ucErmNbOfErrorChannel)
    {
        return NULL;
    }
    else
    {
        return g_stErmTheLastErrorInfo + ucI;
    }
}

void Erm_fn_ClearLastError(unsigned int ulChannelId)
{
    struct tdstLastErrorInfo_ *p_stMyLastErrorInfo = Erm_M_p_stFindstMyLastErrorInfo(ulChannelId);
    unsigned char ucI;

    if (p_stMyLastErrorInfo == NULL || p_stMyLastErrorInfo->uwLastErr == C_uwErmNoErr)
    {
        Erm_fn_v_PrintErrMsg("Explicit request for clear of the last error.\n But there is no error !", "");
        return;
    }
    Erm_fn_v_PrintErrMsg("Explicit request for clear of the last error", "");
    /* the errors of the other channels move up */
    for (ucI = (unsigned char)(p_stMyLastErrorInfo - g_stErmTheLastErrorInfo); ucI + 1 < C_ucErmNbOfErrorChannel && g_stErmTheLastErrorInfo[ucI + 1].uwLastErr != C_uwErmNoErr; ucI++)
        g_stErmTheLastErrorInfo[ucI] = g_stErmTheLastErrorInfo[ucI + 1];
    g_stErmTheLastErrorInfo[ucI].uwLastErr = C_uwErmNoErr;
    g_stErmTheLastErrorInfo[ucI].ulChannelId = C_ucErmDefaultChannel;
}

void Erm_fn_v_UpdateLastError(unsigned short uwStartOfWarningsId, unsigned char ucModuleId,
                              unsigned int ulChannelId, unsigned short uwErrNum,
                              int lDebugData, unsigned char ucOpenInfoWindow,
                              unsigned char ucStopForDebug, char *szPersonalMsg)
{
    struct tdstLastErrorInfo_ *p_stMyLastErrorInfo;

    Erm_M_PrintSeparationBegin();
    p_stMyLastErrorInfo = Erm_M_p_stFindstMyLastErrorInfo(ulChannelId);
    if (p_stMyLastErrorInfo == NULL)
    {
        Erm_fn_v_PrintErrMsg("Error in the Erm:", "There is no more Channel error to raise the new error.\nPerhaps the constant C_ucErmNbOfErrorChannel is too low.");
        Erm_M_PrintInfoWindow("Error in the Erm:", "There is no more Channel error to raise the new error.\nPerhaps the constant C_ucErmNbOfErrorChannel is too low.");
        Erm_M_Error_Exit();
    }
    else
    {
        if (p_stMyLastErrorInfo->uwLastErr != C_uwErmNoErr)
        {
            Erm_fn_v_PrintErrMsg("Strange!\nThe last error was never treated", "");
            Erm_M_PrintInfoWindow("Strange!\tThe last error was never treated\n\nThe last error was:", Erm_M_szGetLastErrorString(*p_stMyLastErrorInfo));
        }
        Erm_M_AffectLastErrorInfo((*p_stMyLastErrorInfo), ModuleName, uwErrNum, ulChannelId, lDebugData, ucModuleId, p_cFileName, uwLineNumber);
        if (p_stMyLastErrorInfo->uwLastErr < uwStartOfWarningsId)
        {
            if (szPersonalMsg == NULL)
            {
                Erm_fn_v_PrintErrMsg("Fatale error: ", Erm_M_szGetLastErrorString(*p_stMyLastErrorInfo));
                Erm_M_PrintInfoWindow("Fatale error: ", Erm_M_szGetLastErrorString(*p_stMyLastErrorInfo));
            }
            else
            {
                Erm_fn_v_PrintErrMsgWithPersonalMsg("\nFatale error: ", Erm_M_szGetLastErrorString(*p_stMyLastErrorInfo), szPersonalMsg);
                Erm_M_PrintInfoWindowWithPersonalMsg("Fatale error: ", Erm_M_szGetLastErrorString(*p_stMyLastErrorInfo), szPersonalMsg);
            }
            Erm_M_Error_Exit();
        }
        else
        {
            if (szPersonalMsg == NULL)
            {
                Erm_fn_v_PrintErrMsg("Warning error: ", Erm_M_szGetLastErrorString(*p_stMyLastErrorInfo));
            }
            else
            {
                Erm_fn_v_PrintErrMsgWithPersonalMsg("Warning error: ", Erm_M_szGetLastErrorString(*p_stMyLastErrorInfo), szPersonalMsg);
            }
        }
    }
    Erm_M_PrintSeparationEnd();
}
