#ifndef __IPT_IPT_MAIN_H__
#define __IPT_IPT_MAIN_H__


#include "HDL.h"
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
    IPT_tdxHandleToEntryElement hJoystickAxeX;
    IPT_tdxHandleToEntryElement hJoystickAxeY;
    IPT_tdxHandleToEntryElement hJoystickAxeZ;
    IPT_tdxHandleToEntryElement hJoystickAxeR;
    IPT_tdxHandleToEntryElement hKeyUp;
    IPT_tdxHandleToEntryElement hKeyDown;
    IPT_tdxHandleToEntryElement hKeyLeft;
    IPT_tdxHandleToEntryElement hKeyRight;
    IPT_tdxHandleToEntryElement hKeySpeedUp;
    ACP_tdxBool bCancelKeyboardInertia;
    unsigned char _unknown_01[3];
    struct IPT_tdstEntryElement_ *hJoystickButtons[16];
    struct IPT_tdstEntryElement_ *hKeyButtons[16];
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
ACP_tdxBool IPT_fn_bChangeIPTValue(IPT_tdxHandleToEntryElement _hElement, unsigned char ucWhichTest);
ACP_tdxBool IPT_fn_bIsEnabled(void);
ACP_tdxBool IPT_fn_bModifyIPTAction(IPT_tdxHandleToEntryElement _hElementToChange, IPT_tdxHandleToEntryElement _hReplacingElement);
signed char IPT_fn_cCreateAndLaunchConstantFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, MTH_tdxReal xFadeInStartValue, MTH_tdxReal xFadeInTime, MTH_tdxReal xConstantValue, MTH_tdxReal xConstantTime, MTH_tdxReal xFadeOutStopValue, MTH_tdxReal xFadeOutTime);
signed char IPT_fn_cPreCreateConstantFFBEffect(unsigned char ucPadNumber, MTH_tdxReal xFadeInStartValue, MTH_tdxReal xFadeInTime, MTH_tdxReal xConstantValue, MTH_tdxReal xConstantTime, MTH_tdxReal xFadeOutStopValue, MTH_tdxReal xFadeOutTime);
signed char IPT_fn_cStopFFBEffectWithFade(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber, MTH_tdxReal xFadeOutStopValue, MTH_tdxReal xFadeOutTime);
IPT_tdxHandleToEntryElement IPT_fn_hSearchElementInOptionWithKeyWord(short _swEntryType, short swPadNumber, short _swKeyValue);
char* IPT_fn_szGetStringOf(IPT_tdxHandleToEntryElement _hElement);
unsigned char IPT_fn_ucScanForAnASCIIKey(void);
unsigned long IPT_fn_ulGetUniqueValueForHandle(IPT_tdxHandleToEntryElement _hElement);
void IPT_fn_vActivateAllEntryElements(void);
void IPT_fn_vActivateEntryElement(IPT_tdxHandleToEntryElement _hEntryElement);
void IPT_fn_vActiveJoystickControl(void);
void IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices(void);
void IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(unsigned char ucPadNumber);
void IPT_fn_vDeletePreCreatedConstantFFBEffect(unsigned char ucPadNumber, signed char cEffectNumber);
void IPT_fn_vDesactivateEntryElement(IPT_tdxHandleToEntryElement _hEntryElement);
void IPT_fn_vDesactiveJoystickAndPadControl(void);
void IPT_fn_vDesinitInput(void);
void IPT_fn_vForceFeedBackRunTime(unsigned int ulCurrentTime);
void IPT_fn_vInitDevices(void);
void IPT_fn_vInitNewPads(ACP_tdxBool bKeepMapping);
void IPT_fn_vPauseAllConstantFFBEffectForAllDevices(unsigned int ulCurrentTime);
void IPT_fn_vResetIPTValueToDefault(IPT_tdxHandleToEntryElement _hElement);
void IPT_fn_vResetInputEntry(void);
void IPT_fn_vResumeAllConstantFFBEffectForAllDevices(unsigned int ulCurrentTime);
void IPT_fn_vSetUniqueValueForHandle(IPT_tdxHandleToEntryElement _hElement, unsigned long _ulValue);
void IPT_fn_vStartPreCreatedFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber);
void IPT_fn_vStopAllConstantFFBEffectForAllDevices(unsigned int ulCurrentTime);
void IPT_fn_vStopAllConstantFFBEffectForDevice(unsigned int ulCurrentTime, unsigned char ucPadNumber);
void IPT_fn_vStopFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber);
void IPT_fn_vStopPreCreatedFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber);
void IPT_fn_vFirstInitInput(void);

ACP_tdxBool IPT_fn_bIsJoystickControlAvailable(void);
IPT_tdxHandleToEntryElement __cdecl IPT_fn_hGetEntryActionHandleForOptions(char *szName);
short IPT_fn_wGetKeyOrPadAction(IPT_tdxHandleToEntryElement _hElement);
void IPT_fn_vSetKeyOrPadAction(IPT_tdxHandleToEntryElement _hElement, short _swValue);
void IPT_fn_vSetPadActionInEntry(IPT_tdxHandleToEntryElement _hElement, short _swPadAction);

char IPT_fn_cGetValidAsciiKey(char *p_szValideKey);
void __cdecl IPT_fn_vDesactivateAllEntryElements(void);

#endif
