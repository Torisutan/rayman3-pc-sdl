#ifndef __IPT_IPT_MAIN_H__
#define __IPT_IPT_MAIN_H__

struct HINSTANCE__;
struct HWND__;

#include "IPT/IPT_KDef.h"
#include "MTH/MTH3d.h"
#include "acp_base.h"

struct IPT_tdstEntryElement_;
struct stDevice;

struct IPT_tdstPadReadingOutput_ {
    struct MTH3D_tdstVector_ stGlobalVector;
    short wHorizontalAxis;
    short wVerticalAxis;
    MTH_tdxReal xAnalogForce;
    MTH_tdxReal xTrueAnalogForce;
    MTH_tdxReal xRotationAngle;
    int lSector;
};

struct IPT_tdstDevice_ {
    unsigned char ucValideAndActiveDevice;
    unsigned char _unknown_00[3];
    struct stDevice* hDeviceHandle;
    unsigned char ucPadAndJoyCounter[76];
    signed char cJoystickXmin;
    signed char cJoystickXmax;
    signed char cJoystickYmin;
    signed char cJoystickYmax;
    signed char cJoystickXcenter;
    signed char cJoystickYcenter;
    struct IPT_tdstEntryElement_* hJoystickAxeX;
    struct IPT_tdstEntryElement_* hJoystickAxeY;
    struct IPT_tdstEntryElement_* hJoystickAxeZ;
    struct IPT_tdstEntryElement_* hJoystickAxeR;
    struct IPT_tdstEntryElement_* hKeyUp;
    struct IPT_tdstEntryElement_* hKeyDown;
    struct IPT_tdstEntryElement_* hKeyLeft;
    struct IPT_tdstEntryElement_* hKeyRight;
    struct IPT_tdstEntryElement_* hKeySpeedUp;
    ACP_tdxBool bCancelKeyboardInertia;
    unsigned char _unknown_01[3];
    int hJoystickButtons[16];
    int hKeyButtons[16];
    struct IPT_tdstPadReadingOutput_ stPadReadingOutput;
};

extern struct IPT_tdstScriptValue_ IPT_g_hScriptKeyValue[];
extern ACP_tdxBool IPT_g_bInputEnabled;
extern struct IPT_tdstScriptValue_ IPT_g_hScriptPadValue[86];
extern char* IPT_g_p_szValidKey;

void IPT_fn_vInitCommandLines(void);
ACP_tdxBool IPT_fn_bAButtonPadJustPressed(void);
ACP_tdxBool IPT_fn_bAKeyJustPressed(void);
extern signed char INO_fn_cCreateAndLaunchConstantFFBEffect(unsigned long ulCurrentTime, struct stDevice* hDev, MTH_tdxReal xFadeInStartValue, MTH_tdxReal xFadeInTime, MTH_tdxReal xConstantValue, MTH_tdxReal xConstantTime, MTH_tdxReal xFadeOutStopValue, MTH_tdxReal xFadeOutTime);
extern signed char INO_fn_cPreCreateConstantFFBEffect(struct stDevice*, float, float, float, float, float, float);
extern signed char INO_fn_cStopFFBEffectWithFade(unsigned long ulCurrentTime, struct stDevice* hDev, signed char cEffectNumber, MTH_tdxReal xFadeOutStopValue, MTH_tdxReal xFadeOutTime);
extern void INO_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices(void);
extern void INO_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(struct stDevice*);
extern void INO_fn_vDeletePreCreatedConstantFFBEffect(struct stDevice*, signed char);
extern void INO_fn_vForceFeedBackRunTime(unsigned long ulCurrentTime, struct stDevice* hDev);
extern void INO_fn_vStartPreCreatedFFBEffect(unsigned long ulCurrentTime, struct stDevice* hDev, signed char cEffectNumber);
extern void INO_fn_vStopAllFFBEffectForAllDevice(unsigned long ulCurrentTime);
extern void INO_fn_vStopAllFFBEffectForDevice(unsigned long ulCurrentTime, struct stDevice* hDev);
extern void INO_fn_vStopFFBEffect(unsigned long ulCurrentTime, struct stDevice* hDev, signed char cEffectNumber);
extern void INO_fn_vStopPreCreatedFFBEffect(unsigned long ulCurrentTime, struct stDevice* hDev, signed char cEffectNumber);
ACP_tdxBool IPT_fn_bChangeIPTValue(struct IPT_tdstEntryElement_* _hElement, unsigned char ucWhichTest);
ACP_tdxBool IPT_fn_bIsEnabled(void);
ACP_tdxBool IPT_fn_bModifyIPTAction(struct IPT_tdstEntryElement_* _hElementToChange, struct IPT_tdstEntryElement_* _hReplacingElement);
signed char IPT_fn_cCreateAndLaunchConstantFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, MTH_tdxReal xFadeInStartValue, MTH_tdxReal xFadeInTime, MTH_tdxReal xConstantValue, MTH_tdxReal xConstantTime, MTH_tdxReal xFadeOutStopValue, MTH_tdxReal xFadeOutTime);
signed char IPT_fn_cPreCreateConstantFFBEffect(unsigned char ucPadNumber, MTH_tdxReal xFadeInStartValue, MTH_tdxReal xFadeInTime, MTH_tdxReal xConstantValue, MTH_tdxReal xConstantTime, MTH_tdxReal xFadeOutStopValue, MTH_tdxReal xFadeOutTime);
signed char IPT_fn_cStopFFBEffectWithFade(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber, MTH_tdxReal xFadeOutStopValue, MTH_tdxReal xFadeOutTime);
struct IPT_tdstEntryElement_* IPT_fn_hSearchElementInOptionWithKeyWord(short _swEntryType, short swPadNumber, short _swKeyValue);
char* IPT_fn_szGetStringOf(struct IPT_tdstEntryElement_* _hElement);
unsigned char IPT_fn_ucScanForAnASCIIKey(void);
unsigned long IPT_fn_ulGetUniqueValueForHandle(struct IPT_tdstEntryElement_* _hElement);
void IPT_fn_vActivateAllEntryElements(void);
void IPT_fn_vActivateEntryElement(struct IPT_tdstEntryElement_* _hEntryElement);
void IPT_fn_vActiveJoystickControl(void);
void IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices(void);
void IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(unsigned char ucPadNumber);
void IPT_fn_vDeletePreCreatedConstantFFBEffect(unsigned char ucPadNumber, signed char cEffectNumber);
void IPT_fn_vDesactivateEntryElement(struct IPT_tdstEntryElement_* _hEntryElement);
void IPT_fn_vDesactiveJoystickAndPadControl(void);
void IPT_fn_vDesinitInput(void);
void IPT_fn_vForceFeedBackRunTime(unsigned int ulCurrentTime);
void IPT_fn_vInitInput(short _sHistoricSize, struct HINSTANCE__ *hInstance, struct HWND__ *hWindow, long lParam);
void IPT_fn_vPauseAllConstantFFBEffectForAllDevices(unsigned int ulCurrentTime);
void IPT_fn_vResetIPTValueToDefault(struct IPT_tdstEntryElement_* _hElement);
void IPT_fn_vResetInputEntry(void);
void IPT_fn_vResumeAllConstantFFBEffectForAllDevices(unsigned int ulCurrentTime);
void IPT_fn_vSetUniqueValueForHandle(struct IPT_tdstEntryElement_* _hElement, unsigned long _ulValue);
void IPT_fn_vStartPreCreatedFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber);
void IPT_fn_vStopAllConstantFFBEffectForAllDevices(unsigned int ulCurrentTime);
void IPT_fn_vStopAllConstantFFBEffectForDevice(unsigned int ulCurrentTime, unsigned char ucPadNumber);
void IPT_fn_vStopFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber);
void IPT_fn_vStopPreCreatedFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber);
void IPT_fn_vFirstInitInput(void);

ACP_tdxBool IPT_fn_bIsJoystickControlAvailable(void);
struct IPT_tdstEntryElement_ *__cdecl IPT_fn_hGetEntryActionHandleForOptions(char *szName);
short IPT_fn_wGetKeyOrPadAction(struct IPT_tdstEntryElement_* _hElement);
void IPT_fn_vSetKeyOrPadAction(struct IPT_tdstEntryElement_* _hElement, short _swValue);

char IPT_fn_cGetValidAsciiKey(char *p_szValideKey);
void __cdecl IPT_fn_vDesactivateAllEntryElements(void);

#endif
