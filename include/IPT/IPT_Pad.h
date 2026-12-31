#ifndef __IPT_IPT_PAD_H__
#define __IPT_IPT_PAD_H__
#include "HDL.h"
#include "acp_base.h"
#include "MTH/MTH_Real.h"

struct IPT_tdstEntryElement_;
struct MTH3D_tdstVector_;

ACP_tdxBool IPT_fn_bGetKeyboardCancelInertiaForPadNumber(unsigned char ucPadNumber);
ACP_tdxBool IPT_fn_bIsInvalidatedPadButton(unsigned char ucPadNumber, unsigned char ucButtonNumber);
ACP_tdxBool IPT_fn_bIsJustInvalidatedPadButton(unsigned char ucPadNumber, unsigned char ucButtonNumber);
ACP_tdxBool IPT_fn_bIsJustValidatedPadButton(unsigned char ucPadNumber, unsigned char ucButtonNumber);
ACP_tdxBool IPT_fn_bIsValidatedPadButton(unsigned char ucPadNumber, unsigned char ucButtonNumber);
void IPT_fn_vGetCenterForPadNumber(unsigned char ucPadNumber, signed char* p_cJoystickXCenter, signed char* p_cJoystickYCenter);
void IPT_fn_vGetGlobalVectorForPadNumber(unsigned char ucPadNumber, struct MTH3D_tdstVector_* p_stGlobalVector);
short IPT_fn_vGetHAxisForPadNumber(unsigned char ucPadNumber);
void IPT_fn_vGetJoystickAxesForPadNumber(unsigned char ucPadNumber, IPT_tdxHandleToEntryElement *p_hJoyAxeX, IPT_tdxHandleToEntryElement *p_hJoyAxeY);
void IPT_fn_vGetJoystickAxesForPadNumber2(unsigned char ucPadNumber, IPT_tdxHandleToEntryElement *p_hJoyAxeX, IPT_tdxHandleToEntryElement *p_hJoyAxeY);
void IPT_fn_vGetKeyboardAxesForPadNumber(unsigned char ucPadNumber, IPT_tdxHandleToEntryElement *p_hLeft, IPT_tdxHandleToEntryElement *p_hRight, IPT_tdxHandleToEntryElement *p_hUp, IPT_tdxHandleToEntryElement *p_hDown, IPT_tdxHandleToEntryElement *p_hSpeedUp);
void IPT_fn_vGetMinMaxAxeXForPadNumber(unsigned char ucPadNumber, signed char* p_cJoystickXmin, signed char* p_cJoystickXmax);
void IPT_fn_vGetMinMaxAxeYForPadNumber(unsigned char ucPadNumber, signed char* p_cJoystickYmin, signed char* p_cJoystickYmax);
void IPT_fn_vSetAllOutputValueForPadNumber(unsigned char ucPadNumber, struct MTH3D_tdstVector_* p_stGlobalVector, short wHorizontalAxis, short wVerticalAxis, MTH_tdxReal xAnalogForce, MTH_tdxReal xTrueAnalogForce, MTH_tdxReal xRotationAngle, int lSector);
void IPT_fn_vSetAnalogForceForPadNumber(unsigned char ucPadNumber, MTH_tdxReal xAnalogForce);
void IPT_fn_vSetCenterForPadNumber(unsigned char ucPadNumber, signed char cJoystickXCenter, signed char cJoystickYCenter);
void IPT_fn_vSetGlobalVectorForPadNumber(unsigned char ucPadNumber, struct MTH3D_tdstVector_* p_stGlobalVector);
void IPT_fn_vSetHAxisForPadNumber(unsigned char ucPadNumber, short wHorizontalAxis);
void IPT_fn_vSetJoystickAxesForPadNumber(unsigned char ucPadNumber, IPT_tdxHandleToEntryElement hJoyAxeX, IPT_tdxHandleToEntryElement hJoyAxeY);
void IPT_fn_vSetJoystickAxesForPadNumber2(unsigned char ucPadNumber, IPT_tdxHandleToEntryElement hJoyAxeX, IPT_tdxHandleToEntryElement hJoyAxeY, IPT_tdxHandleToEntryElement hJoyAxeX1, IPT_tdxHandleToEntryElement hJoyAxeY1);
void IPT_fn_vSetKeyAndPadButtonForPadNumber(unsigned char ucPadNumber, unsigned char ucButtonNumber, IPT_tdxHandleToEntryElement hPadButton, IPT_tdxHandleToEntryElement hKeyButton);
void IPT_fn_vSetKeyboardAxesForPadNumber(unsigned char ucPadNumber, IPT_tdxHandleToEntryElement hLeft, IPT_tdxHandleToEntryElement hRight, IPT_tdxHandleToEntryElement hUp, IPT_tdxHandleToEntryElement hDown, IPT_tdxHandleToEntryElement hSpeedUp);
void IPT_fn_vSetKeyboardCancelInertiaForPadNumber(unsigned char ucPadNumber, ACP_tdxBool bCancelInertia);
void IPT_fn_vSetMinMaxAxeXForPadNumber(unsigned char ucPadNumber, signed char cJoystickXmin, signed char cJoystickXmax);
void IPT_fn_vSetMinMaxAxeYForPadNumber(unsigned char ucPadNumber, signed char cJoystickYmin, signed char cJoystickYmax);
void IPT_fn_vSetRotationAngleForPadNumber(unsigned char ucPadNumber, MTH_tdxReal xRotationAngle);
void IPT_fn_vSetSectorForPadNumber(unsigned char ucPadNumber, int lSector);
void IPT_fn_vSetTrueAnalogForceForPadNumber(unsigned char ucPadNumber, MTH_tdxReal xTrueAnalogForce);
void IPT_fn_vSetVAxisForPadNumber(unsigned char ucPadNumber, short wVerticalAxis);
short IPT_fn_wGetVAxisForPadNumber(unsigned char ucPadNumber);
MTH_tdxReal IPT_fn_xGetAnalogForceForPadNumber(unsigned char ucPadNumber);
MTH_tdxReal IPT_fn_xGetRotationAngleForPadNumber(unsigned char ucPadNumber);
int IPT_fn_xGetSectorForPadNumber(unsigned char ucPadNumber);
MTH_tdxReal IPT_fn_xGetTrueAnalogForceForPadNumber(unsigned char ucPadNumber);

ACP_tdxBool IPT_fn_bIsValidJoystick(unsigned char ucPadNumber);

#endif
