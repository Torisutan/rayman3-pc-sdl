#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "ERM.h"
#include "INO.h"
#include "INO/INO.h"
#include "INO/Keyboard.h"
#include "MMG.h"

#define INO_C_wMaxActiveKey 0x80

unsigned char g_ucINOModuleId = C_ucModuleNotInitialized;
int IPT_PC_g_bMouseEnabled = 0;

static short gs_bErmInited;
static short gs_bMmgInited;
static short gs_bInited;
static short gs_wDeviceCount = 0;
static struct stDevice *gs_a_hDevices[INO_C_wNbMaxDevice];
static unsigned short gs_uwActiveKeyCount;
static unsigned short gs_a_uwActiveKey[INO_C_wMaxActiveKey];

void INO_fn_vUpdateLastError(unsigned short uwErrorCode)
{
    Erm_M_UpdateLastError(INO, C_ucErmDefaultChannel, uwErrorCode, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
}

void * __cdecl INO_fn_p_vAlloc(unsigned long ulSize)
{
    void *p_vMem;

    Mmg_M_SetModeAlloc4Ch(INO, E_ucDynamic, 0);
    p_vMem = Mmg_fn_p_vAlloc4Ch(ulSize, 0);
    if (Erm_M_uwCheckError(Mmg, C_ucErmDefaultChannel))
    {
        Erm_M_ClearLastError(C_ucErmDefaultChannel);
        INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
        return NULL;
    }
    return p_vMem;
}

void __cdecl INO_fn_vFree(void *p_vMem)
{
    Mmg_M_SetModeAlloc4Ch(INO, E_ucDynamic, 0);
    Mmg_fn_vFree4Ch(p_vMem, 0);
    if (Erm_M_uwCheckError(Mmg, C_ucErmDefaultChannel))
    {
        Erm_M_ClearLastError(C_ucErmDefaultChannel);
    }
}

short __cdecl INO_PC_bIsInited(void)
{
    if (gs_bInited == 0)
    {
        INO_fn_vUpdateLastError(E_uwINO_NotInitialized);
        return 0;
    }

    return 1;
}

short INO_fn_wInit(void)
{
    int i;

    if (gs_bInited == 0)
    {
        if (!gs_bErmInited)
        {
            Erm_M_InitErrMsg(INO)
            gs_bErmInited = 1;
        }
        if (!gs_bMmgInited)
        {
            Mmg_fn_v_InitMmg(g_ucINOModuleId, 4, C_ulDefaultMaxNbDynamicMalloc);
            gs_bMmgInited = 1;
        }
        for (i = 0; i < INO_C_wNbMaxDevice; i++)
            gs_a_hDevices[i] = (struct stDevice*)0;
        if (!INO_fn_bInitDevices())
            return 0;
        gs_bInited = 1;
        srand((unsigned int)time(NULL));
    }
    return 1;
}

void __cdecl INO_fn_vRelease(void)
{
    int i;

    if (gs_bInited != 0) {
        for (i = 0; i < INO_C_wNbMaxDevice; i++) {
            if (gs_a_hDevices[i] != (struct stDevice*)0) {
                INO_fn_wReleaseDevice(gs_a_hDevices[i]);
            }
        }
        INO_fn_vReleaseDevices();
    }
    gs_bInited = 0;
}

/* NULL: of a free place */
short INO_fn_wGetDeviceNumber(struct stDevice *hDev)
{
    short i;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        if (gs_a_hDevices[i] == hDev)
            return i;
    return -1;
}

static short INO_fn_wAddActiveKey(short wKey)
{
    int uCount;
    short i;

    if (gs_uwActiveKeyCount <= (INO_C_wMaxActiveKey - 1)) {
        uCount = (int)gs_uwActiveKeyCount;
        for (i = 0; i < uCount; i++) {
            if ((unsigned int)gs_a_uwActiveKey[i] == (unsigned int)(int)wKey) {
                return 0;
            }
        }
        gs_uwActiveKeyCount = (unsigned short)(gs_uwActiveKeyCount + 1);
        gs_a_uwActiveKey[uCount] = (unsigned short)wKey;
    }
    return 0;
}

static void fn_vSetupKeyboard(struct stDevice *pDevice)
{
    unsigned int   uiIndex;
    short          wKey;
    unsigned short uwProbe;

    for (uiIndex = 0; uiIndex < INO_C_wMaxActiveKey; uiIndex++) {
        gs_a_uwActiveKey[uiIndex] = 0;
    }
    gs_uwActiveKeyCount = 0;

    for (wKey = 1; wKey < DIK_F12; wKey++) {
        INO_fn_wAddActiveKey(wKey);
    }
    INO_fn_wAddActiveKey(0x69);
    INO_fn_wAddActiveKey(DIK_NUMPADENTER);
    INO_fn_wAddActiveKey(DIK_RCONTROL);
    INO_fn_wAddActiveKey(DIK_DIVIDE);
    INO_fn_wAddActiveKey(DIK_SYSRQ);
    INO_fn_wAddActiveKey(DIK_RMENU);
    INO_fn_wAddActiveKey(DIK_HOME);
    INO_fn_wAddActiveKey(DIK_PAUSE);
    INO_fn_wAddActiveKey(DIK_UP);
    INO_fn_wAddActiveKey(DIK_PRIOR);
    INO_fn_wAddActiveKey(DIK_LEFT);
    INO_fn_wAddActiveKey(DIK_RIGHT);
    INO_fn_wAddActiveKey(DIK_END);
    INO_fn_wAddActiveKey(DIK_DOWN);
    INO_fn_wAddActiveKey(DIK_NEXT);
    INO_fn_wAddActiveKey(DIK_INSERT);
    INO_fn_wAddActiveKey(DIK_DELETE);
    INO_fn_wAddActiveKey(DIK_LWIN);
    INO_fn_wAddActiveKey(DIK_RWIN);
    INO_fn_wAddActiveKey(DIK_APPS);

    uwProbe = INO_fn_uwGetAsciiOfKey(DIK_Q);
    INO_PC_M_pKeyboardCaps(pDevice)->wIsAzerty = uwProbe == 'a' || uwProbe == 'A';
}

static void INO_PC_fn_vPushSampleRecord(struct stDevice *pDevice)
{
    short                   wState;
    struct INO_PC_tdstMouseRecord_ *p_stDest;
    struct INO_PC_tdstMouseState_  *pstMouse;

    wState = pDevice->m_wRecordNumber;
    pstMouse = (struct INO_PC_tdstMouseState_ *)pDevice->m_p_stState;
    p_stDest = (struct INO_PC_tdstMouseRecord_ *)pDevice->m_pvHistoric;
    if (wState == 0)
    {
        p_stDest[0].ulTimeCount = pDevice->m_ulLastTimeCount;
        p_stDest[0].ulButtons = pstMouse->ulButtons;
        pDevice->m_wRecordNumber = 1;
        return;
    }
    pDevice->m_wHistoricHead = (short)(pDevice->m_wHistoricHead + 1);
    if (pDevice->m_wHistoricHead == pDevice->m_wHistoricSize)
        pDevice->m_wHistoricHead = 0;
    if (wState != pDevice->m_wHistoricSize)
        pDevice->m_wRecordNumber = (short)(wState + 1);
    p_stDest[pDevice->m_wHistoricHead].ulTimeCount = pDevice->m_ulLastTimeCount;
    p_stDest[pDevice->m_wHistoricHead].ulButtons = pstMouse->ulButtons;
}

static short INO_PC_fn_wReadKeyboardFrame(struct stDevice *pDevice)
{
    struct INO_tdstKeyboardState_  *pState;
    struct INO_tdstKeyboardRecord_ *pRec;
    unsigned char          *pbCur;
    unsigned char          *pbOther;
    unsigned short          auPressed[INO_C_wMaxKeyDown];
    unsigned short          uwKey;
    unsigned short          uwIndex;
    short                   sChanged;
    short                   sPressed;
    short                   sCount;
    short                   sRecord;

    pState = INO_PC_M_pKeyboardState(pDevice);
    pRec = (struct INO_tdstKeyboardRecord_ *)pDevice->m_pvHistoric;
    pbCur = pState->a_ucTabKey[pState->wCurrentTab];
    pbOther = pState->a_ucTabKey[1 - pState->wCurrentTab];

    sChanged = 0;
    sPressed = 0;
    sCount = 0;
    for (uwIndex = 0; uwIndex < gs_uwActiveKeyCount; uwIndex++) {
        uwKey = gs_a_uwActiveKey[uwIndex];
        if (pbCur[uwKey] != pbOther[uwKey]) {
            sChanged = 1;
            if (pbCur[uwKey] != 0) {
                sPressed = 1;
                pState->wLastKey = uwKey;
            }
        }
        if (sCount < INO_C_wMaxKeyDown && pbCur[uwKey] != 0) {
            auPressed[sCount++] = uwKey;
        }
    }

    if (sPressed) {
        pState->wLastASCII = INO_fn_uwGetAsciiOfKey(pState->wLastKey);
        if (pState->wLastASCII != 0) {
            if (pState->wCurrentStringLength == INO_C_wStringMaxLength) {
                for (uwIndex = 0; uwIndex < INO_C_wStringMaxLength - 1; uwIndex++) {
                    pState->szCurrentString[uwIndex] = pState->szCurrentString[uwIndex + 1];
                }
                pState->szCurrentString[INO_C_wStringMaxLength - 1] = (char)pState->wLastASCII;
            } else {
                pState->szCurrentString[pState->wCurrentStringLength] = (char)pState->wLastASCII;
                pState->wCurrentStringLength++;
            }
        }
    } else {
        pState->wLastASCII = 0;
    }

    sRecord = pDevice->m_wRecordNumber;
    if (sRecord == 0) {
        pRec[0].ulDate = pDevice->m_ulLastTimeCount;
        pRec[0].wNbKeyDown = 0;
        pDevice->m_wRecordNumber = 1;
        sChanged = 0;
    } else if (sChanged) {
        pDevice->m_wHistoricHead++;
        if (pDevice->m_wHistoricHead == pDevice->m_wHistoricSize) {
            pDevice->m_wHistoricHead = 0;
        }
        if (sRecord != pDevice->m_wHistoricSize) {
            pDevice->m_wRecordNumber = sRecord + 1;
        }
        pRec[pDevice->m_wHistoricHead].ulDate = pDevice->m_ulLastTimeCount;
        pRec[pDevice->m_wHistoricHead].wNbKeyDown = 0;
        for (uwIndex = 0; uwIndex < sCount; uwIndex++) {
            pRec[pDevice->m_wHistoricHead].a_wKeyDown[uwIndex] = auPressed[uwIndex];
        }
        pRec[pDevice->m_wHistoricHead].wNbKeyDown = sCount;
    }
    pState->wStateHasChanged = sChanged;
    return 1;
}

static void INO_PC_fn_vUpdateAxisFlags(struct stDevice *pDevice)
{
    struct stAxisCaps    *pstAxis;
    struct INO_PC_tdstJoyState_ *pstJoy;

    pstJoy = (struct INO_PC_tdstJoyState_ *)pDevice->m_p_stState;

    pstAxis = ((struct INO_PC_tdstAxisDeviceCaps_ *)pDevice->m_p_stCaps)->a_stAxis;
    pstJoy->uwDirection = 0;
    if (pstJoy->a_lAxis[INO_PC_E_AxisX] < -pstAxis[INO_PC_E_AxisX].m_lThreshold)
    {
        pstJoy->uwDirection = C_ulJoyLeft;
    }
    else if (pstJoy->a_lAxis[INO_PC_E_AxisX] > pstAxis[INO_PC_E_AxisX].m_lThreshold)
    {
        pstJoy->uwDirection = C_ulJoyRight;
    }

    if (pstJoy->a_lAxis[INO_PC_E_AxisY] > pstAxis[INO_PC_E_AxisY].m_lThreshold)
    {
        pstJoy->uwDirection |= C_ulJoyDown;
    }
    else if (pstJoy->a_lAxis[INO_PC_E_AxisY] < -pstAxis[INO_PC_E_AxisY].m_lThreshold)
    {
        pstJoy->uwDirection |= C_ulJoyUp;
    }
    if (pstJoy->a_lAxis[INO_PC_E_AxisZ] < -pstAxis[INO_PC_E_AxisZ].m_lThreshold)
    {
        pstJoy->uwDirection |= C_ulJoyZDown;
        return;
    }
    if (pstJoy->a_lAxis[INO_PC_E_AxisZ] > pstAxis[INO_PC_E_AxisZ].m_lThreshold)
    {
        pstJoy->uwDirection |= C_ulJoyZUp;
    }
}

static void INO_PC_fn_vPushTripleRecord(struct stDevice *pDevice)
{
    short                 wState;
    struct INO_PC_tdstJoyRecord_ *p_stDest;
    struct INO_PC_tdstJoyState_  *pstJoy;

    wState = pDevice->m_wRecordNumber;
    pstJoy = (struct INO_PC_tdstJoyState_ *)pDevice->m_p_stState;
    p_stDest = (struct INO_PC_tdstJoyRecord_ *)pDevice->m_pvHistoric;
    if (wState == 0)
    {
        p_stDest[0].ulTimeCount = pDevice->m_ulLastTimeCount;
        p_stDest[0].ulButtons = pstJoy->ulButtons;
        p_stDest[0].uwDirection = pstJoy->uwDirection;
        pDevice->m_wRecordNumber = 1;
        return;
    }
    pDevice->m_wHistoricHead = (short)(pDevice->m_wHistoricHead + 1);
    if (pDevice->m_wHistoricHead == pDevice->m_wHistoricSize)
        pDevice->m_wHistoricHead = 0;
    if (wState != pDevice->m_wHistoricSize)
        pDevice->m_wRecordNumber = (short)(wState + 1);
    p_stDest[pDevice->m_wHistoricHead].ulTimeCount = pDevice->m_ulLastTimeCount;
    p_stDest[pDevice->m_wHistoricHead].ulButtons = pstJoy->ulButtons;
    p_stDest[pDevice->m_wHistoricHead].uwDirection = pstJoy->uwDirection;
}

static short INO_PC_ReadMouse(struct stDevice *pDevice)
{
    short sRead = INO_fn_wReadMouse(pDevice);

    if (sRead != 0)
        INO_PC_fn_vPushSampleRecord(pDevice);
    return sRead;
}

static short INO_PC_ReadKeyboard(struct stDevice *pDevice)
{
    short sRead;

    pDevice->m_ulLastTimeCount++;
    INO_PC_M_pKeyboardState(pDevice)->wCurrentTab = 1 - INO_PC_M_pKeyboardState(pDevice)->wCurrentTab;
    sRead = INO_fn_wReadKeyboard(pDevice);
    if (sRead != 0)
        INO_PC_fn_wReadKeyboardFrame(pDevice);
    return sRead;
}

static short INO_PC_ReadJoystick(struct stDevice *pDevice)
{
    short sRead = INO_fn_wReadJoystick(pDevice);

    if (sRead != 0)
    {
        INO_PC_fn_vUpdateAxisFlags(pDevice);
        INO_PC_fn_vPushTripleRecord(pDevice);
    }
    return sRead;
}

struct stDevice* __cdecl INO_fn_hCreateDevice(unsigned short uwType, short wHistoricSize)
{
    struct stDevice *pDevice;
    unsigned int    uCapsSize, uStateSize;
    int             iHistStride;

    if (INO_PC_bIsInited())
    {
        if (gs_wDeviceCount == INO_C_wNbMaxDevice)
        {
            INO_fn_vUpdateLastError(E_uwINO_TooManyDevice);
            return (struct stDevice*)0;
        }
        pDevice = (struct stDevice *)INO_fn_p_vAlloc(sizeof(struct stDevice));
        if (pDevice == (struct stDevice *)0)
        {
            INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
            return (struct stDevice*)0;
        }
        pDevice->m_uwType = uwType;
        switch (uwType)
        {
        case INO_C_uwMouse:
            uCapsSize = sizeof(struct INO_PC_tdstAxisDeviceCaps_); uStateSize = sizeof(struct INO_PC_tdstMouseState_); iHistStride = sizeof(struct INO_PC_tdstMouseRecord_);
            break;
        case INO_C_uwKeyboard:
            uCapsSize = sizeof(struct INO_tdstKeyboardCaps_); uStateSize = sizeof(struct INO_tdstKeyboardState_); iHistStride = sizeof(struct INO_tdstKeyboardRecord_);
            break;
        case INO_C_uwJoystick:
            uCapsSize = sizeof(struct INO_PC_tdstAxisDeviceCaps_); uStateSize = sizeof(struct INO_PC_tdstJoyState_); iHistStride = sizeof(struct INO_PC_tdstJoyRecord_);
            break;
        default:
            return (struct stDevice*)0;
        }

        pDevice->m_p_stCaps = (struct stDevCaps *)INO_fn_p_vAlloc(uCapsSize);
        if (pDevice->m_p_stCaps == (struct stDevCaps *)0)
        {
            INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
            INO_fn_vFree(pDevice);
            return (struct stDevice*)0;
        }
        memset(pDevice->m_p_stCaps, 0, uCapsSize);

        pDevice->m_p_stState = (struct stDevState *)INO_fn_p_vAlloc(uStateSize);
        if (pDevice->m_p_stState == (struct stDevState *)0)
        {
            INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
            INO_fn_vFree(pDevice->m_p_stCaps);
            INO_fn_vFree(pDevice);
            return (struct stDevice*)0;
        }
        memset(pDevice->m_p_stState, 0, uStateSize);

        pDevice->m_pvHistoric = INO_fn_p_vAlloc(iHistStride * wHistoricSize);
        if (pDevice->m_pvHistoric == (void *)0)
        {
            INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
            INO_fn_vFree(pDevice->m_p_stState);
            INO_fn_vFree(pDevice->m_p_stCaps);
            INO_fn_vFree(pDevice);
            return (struct stDevice*)0;
        }
        pDevice->m_wHistoricSize = wHistoricSize;
        pDevice->m_wHistoricHead = 0;
        pDevice->m_wRecordNumber = 0;
        memset(pDevice->m_pvHistoric, 0, iHistStride * wHistoricSize);
        pDevice->m_ulLastTimeCount = 0;

        switch (uwType)
        {
        case INO_C_uwMouse:
            pDevice->m_pfnRead = INO_PC_ReadMouse;
            break;
        case INO_C_uwKeyboard:
            pDevice->m_pfnRead = INO_PC_ReadKeyboard;
            break;
        case INO_C_uwJoystick:
            pDevice->m_pfnRead = INO_PC_ReadJoystick;
            break;
        }
        if (INO_fn_bOpenDevice(pDevice))
        {
            pDevice->m_p_stState->m_ucStatus |= INO_C_ucConnected;
            if (uwType == INO_C_uwKeyboard)
                fn_vSetupKeyboard(pDevice);
            gs_a_hDevices[INO_fn_wGetDeviceNumber(NULL)] = pDevice;
            gs_wDeviceCount++;
            INO_fn_wActivateDevice(pDevice);
            return pDevice;
        }
        INO_fn_vFree(pDevice->m_pvHistoric);
        INO_fn_vFree(pDevice->m_p_stState);
        INO_fn_vFree(pDevice->m_p_stCaps);
        INO_fn_vFree(pDevice);
    }
    return (struct stDevice*)0;
}

short __cdecl INO_fn_wReleaseDevice(struct stDevice* hDevice)
{
    int i;

    if (!INO_PC_bIsInited())
        return 0;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
    {
        if (gs_a_hDevices[i] == hDevice)
        {
            gs_a_hDevices[i] = (struct stDevice*)0;
            break;
        }
    }

    if (i == INO_C_wNbMaxDevice)
    {
        INO_fn_vUpdateLastError(E_uwINO_WarningInvalidDevice);
        return 0;
    }
    INO_fn_vCloseDevice(hDevice);
    gs_a_hDevices[i] = (struct stDevice*)0;
    INO_fn_vFree(hDevice->m_p_stState);
    INO_fn_vFree(hDevice->m_p_stCaps);
    INO_fn_vFree(hDevice->m_pvHistoric);
    INO_fn_vFree(hDevice);
    gs_wDeviceCount--;
    return 1;
}

short __cdecl INO_fn_wIsHandleValid(struct stDevice* hDev)
{
    int i;

    if (INO_PC_bIsInited() && hDev != (struct stDevice*)0) {
        for (i = 0; i < INO_C_wNbMaxDevice; i++) {
            if (gs_a_hDevices[i] == hDev) {
                return 1;
            }
        }
    }
    return 0;
}

short __cdecl INO_fn_wInvalidateHandle(struct stDevice* *hDev)
{
    if (!INO_PC_bIsInited())
        return 0;
    *hDev = (struct stDevice*)0;
    return 1;
}

short __cdecl INO_fn_wReadAllDevices(unsigned short uwType)
{
    short sResult;
    int   i;

    sResult = 1;
    if (!INO_PC_bIsInited())
        return 0;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
    {
        if (gs_a_hDevices[i] != (struct stDevice*)0 && gs_a_hDevices[i]->m_uwType == uwType &&
            (gs_a_hDevices[i]->m_p_stState->m_ucStatus & INO_C_ucActivated) != 0)
        {
            if ((gs_a_hDevices[i]->m_p_stState->m_ucStatus & INO_C_ucConnected) != 0)
                sResult &= INO_M_wReadDevice(gs_a_hDevices[i]);
            if (Erm_M_uwCheckError(INO, C_ucErmDefaultChannel)) Erm_M_ClearLastError(C_ucErmDefaultChannel);
        }
    }
    return sResult;
}

short __cdecl INO_fn_wActivateDevice(struct stDevice* hDev)
{
    if (INO_PC_bIsInited() && INO_fn_wIsHandleValid(hDev)) {
        hDev->m_p_stState->m_ucStatus |= INO_C_ucActivated;
        return 1;
    }
    return 0;
}

short __cdecl INO_fn_wDeactivateDevice(struct stDevice* hDev)
{
    if (INO_PC_bIsInited() && INO_fn_wIsHandleValid(hDev)) {
        hDev->m_p_stState->m_ucStatus &= (unsigned char)~INO_C_ucActivated;
        return 1;
    }
    return 0;
}

unsigned short __cdecl INO_PC_uwGetHistoricRecordSecondWord(struct stDevice *pDevice, short wHistoryNum)
{
    return ((struct INO_PC_tdstJoyRecord_ *)pDevice->m_pvHistoric)
        [((pDevice->m_wHistoricHead - wHistoryNum) + pDevice->m_wHistoricSize) % pDevice->m_wHistoricSize].uwDirection;
}

unsigned long __cdecl INO_PC_ulGetHistoricRecordFirstDword(struct stDevice *pDevice, short wHistoryNum)
{
    return ((struct INO_PC_tdstJoyRecord_ *)pDevice->m_pvHistoric)
        [((pDevice->m_wHistoricHead - wHistoryNum) + pDevice->m_wHistoricSize) % pDevice->m_wHistoricSize].ulButtons;
}

MTH_tdxReal INO_PC_fn_xGetJoyAxisValue(struct stDevice *_pDevice, long _lAxis)
{
    MTH_tdxReal xRange;

    xRange = (float)((struct INO_PC_tdstAxisDeviceCaps_ *)_pDevice->m_p_stCaps)->a_stAxis[_lAxis].m_lRange;
    if (xRange > 0.0f)
        return (float)INO_PC_M_pJoyState(_pDevice)->a_lAxis[_lAxis] / xRange;
    return 0.0f;
}
