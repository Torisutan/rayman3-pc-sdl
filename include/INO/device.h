#ifndef __INO_DEVICE_H__
#define __INO_DEVICE_H__

#include "MTH/MTH_Real.h"
#include "INO/inomain.h"

#define INO_C_wStringMaxLength 32

struct INO_tdstKeyboardCaps_ {
    unsigned char m_ucNbButtons;
    unsigned long m_ulCapsFlags;
    unsigned char m_ucForceFeedBack;
    unsigned short wIsAzerty;
};

struct INO_tdstKeyboardState_ {
    unsigned char m_ucStatus;
    unsigned char a_ucTabKey[2][256];
    short wCurrentTab;
    unsigned short wLastKey;
    unsigned short wLastASCII;
    unsigned short wStateHasChanged;
    char szCurrentString[INO_C_wStringMaxLength];
    short wCurrentStringLength;
};

struct INO_PC_tdstJoyState_ {
    unsigned char m_ucStatus;
    unsigned char aucPad1[3];
    unsigned long ulButtons;
    unsigned short uwDirection;
    unsigned char aucPadA[2];
    long a_lAxis[INO_C_wNbMaxAxis];
};

struct INO_PC_tdstMouseState_ {
    unsigned char m_ucStatus;
    unsigned long ulButtons;
    long lRawX;
    long lRawY;
    long lRawZ;
    float fPosX;    /* 0 to 1, over the window */
    float fPosY;
};

#define INO_C_wMaxKeyDown 8

struct INO_tdstKeyboardRecord_ {
    unsigned short wNbKeyDown;
    unsigned short a_wKeyDown[INO_C_wMaxKeyDown];
    unsigned int ulDate;
};

/* the axes of a joystick, as in a_lAxis and a_stAxis; the order of DIJOYSTATE */
enum INO_PC_tdeAxis_
{
    INO_PC_E_AxisX,
    INO_PC_E_AxisY,
    INO_PC_E_AxisZ,
    INO_PC_E_AxisR,
    INO_PC_E_AxisU,
    INO_PC_E_AxisV,
    INO_PC_E_AxisS0,
    INO_PC_E_AxisS1
};

struct INO_PC_tdstAxisDeviceCaps_ {
    unsigned char m_ucNbButtons;
    unsigned long m_ulCapsFlags;
    unsigned char m_ucForceFeedBack;
    unsigned char ucNbAxes;
    unsigned char ucNbPOVs;
    struct stAxisCaps a_stAxis[INO_C_wNbMaxAxis];
};

struct INO_PC_tdstJoyRecord_ {
    unsigned long ulButtons;
    unsigned short uwDirection;
    unsigned char aucPad6[2];
    unsigned long ulTimeCount;
};

struct INO_PC_tdstMouseRecord_ {
    unsigned long ulButtons;
    unsigned long ulTimeCount;
};

#define INO_PC_M_pKeyboardCaps(hDev)   ((struct INO_tdstKeyboardCaps_ *)(hDev)->m_p_stCaps)

#define INO_PC_M_pKeyboardState(hDev)  ((struct INO_tdstKeyboardState_ *)(hDev)->m_p_stState)

#define INO_PC_M_bKeyJustPressed(pKb, swKey) \
    ((pKb)->a_ucTabKey[(pKb)->wCurrentTab][swKey] \
     && !(pKb)->a_ucTabKey[1 - (pKb)->wCurrentTab][swKey])

#define INO_PC_M_bKeyJustReleased(pKb, swKey) \
    (!(pKb)->a_ucTabKey[(pKb)->wCurrentTab][swKey] \
     && (pKb)->a_ucTabKey[1 - (pKb)->wCurrentTab][swKey])

#define INO_PC_M_pJoyState(hDev)       ((struct INO_PC_tdstJoyState_ *)(hDev)->m_p_stState)

#define INO_PC_M_bJoystickButtonJustPressed(hDevice, ulFlag) \
    ((INO_PC_M_pJoyState(hDevice)->ulButtons & (ulFlag)) == (ulFlag) \
     && (INO_PC_ulGetHistoricRecordFirstDword((hDevice), 1) & (ulFlag)) != (ulFlag))

#define INO_PC_M_bJoystickButtonJustReleased(hDevice, ulFlag) \
    ((INO_PC_M_pJoyState(hDevice)->ulButtons & (ulFlag)) != (ulFlag) \
     && (INO_PC_ulGetHistoricRecordFirstDword((hDevice), 1) & (ulFlag)) == (ulFlag))

extern long IPT_g_lCameraHorizontalAxis;
extern long IPT_g_lCameraVerticalAxis;

#define INO_C_ulDeadZone 1000   /* of 10000: a tenth of the way of an axis */
#define INO_C_lMaxMouseMove 0xff

short INO_fn_wInit(void);
short INO_fn_wReleaseDevice(struct stDevice* hDevice);
short INO_fn_wGetDeviceNumber(struct stDevice *hDev);
MTH_tdxReal INO_PC_fn_xGetJoyAxisValue(struct stDevice* _pDevice, long _lAxis);

/* Specif/: the devices themselves */
ACP_tdxBool INO_fn_bInitDevices(void);
void INO_fn_vReleaseDevices(void);
short INO_fn_wGetNbDevices(unsigned short uwType);                  /* pads: those there were, too, their places are kept */
ACP_tdxBool INO_fn_bOpenDevice(struct stDevice *pDevice);           /* fills in the caps */
void INO_fn_vCloseDevice(struct stDevice *pDevice);
short INO_fn_wReadKeyboard(struct stDevice *pDevice);
short INO_fn_wReadMouse(struct stDevice *pDevice);
short INO_fn_wReadJoystick(struct stDevice *pDevice);
unsigned short INO_fn_uwGetAsciiOfKey(unsigned short uwKey);        /* on the user's keyboard, 0: none */
ACP_tdxBool INO_fn_bIsKeyDown(unsigned char ucKey);                 /* right now, whatever was read */
void INO_fn_vRumble(struct stDevice *pDevice, MTH_tdxReal xStrength);  /* 0 to 1, for a moment: to be repeated */
unsigned long INO_fn_ulGetTime(void);                                /* milliseconds */

#endif
