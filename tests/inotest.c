/* inotest.c : pads (INO/Specif/sdl_ino.c, INO/INO.c) with a virtual pad of SDL, and their vibration (INO/effect.c)
 * against what DirectInput does with a constant force and its envelope. No real pad is touched. python -I tools/inotest.py
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <SDL3/SDL.h>
#include "ERM.h"
#include "INO.h"
#include "INO/INO.h"
#include "INO/Keyboard.h"
#include "INO/effect.h"
#include "IPT.h"
#include "MMG.h"

long IPT_g_lCameraHorizontalAxis = 2;
long IPT_g_lCameraVerticalAxis = 5;

/* what INO.c needs of the memory and error modules */
unsigned char g_ucMmgModuleId;
void Erm_fn_ClearLastError(unsigned int ulChannelId) { }
unsigned char Erm_fn_ucInitErrMsg(void) { return 1; }
void Erm_fn_v_UpdateLastError(unsigned short a, unsigned char b, unsigned int c, unsigned short uwError, int d, unsigned char e, unsigned char f, char *g) { printf("error %u\n", uwError); }
unsigned short Erm_fn_uwCheckError(unsigned char ucModuleId, unsigned long ulChannelId) { return 0; }
void Mmg_fn_v_InitMmg(unsigned char ucModuleId, unsigned char ucMaxBlocksNb, unsigned long ulMaxNbDynamicMalloc) { }
void Mmg_fn_v_SetModeAlloc(unsigned char ucModuleId, unsigned char ucNewMode, unsigned char ucChannel) { }
void *fn_p_vGenAlloc(unsigned int ulSize, unsigned char ucChannel) { return malloc(ulSize); }
void fn_vGenFree(void *p_vMemBlock, unsigned char ucChannel) { free(p_vMemBlock); }

static int gs_iBad = 0;
static int gs_iRumble = -1;

static void fn_vCheck(const char *szWhat, double dIs, double dShould, double dTolerance)
{
    if (fabs(dIs - dShould) > dTolerance && gs_iBad++ < 30)
        printf("%s: %g, should be %g\n", szWhat, dIs, dShould);
}

static bool SDLCALL fn_bRumble(void *pvUser, Uint16 uwLow, Uint16 uwHigh)
{
    gs_iRumble = uwLow;
    fn_vCheck("both motors alike", uwHigh, uwLow, 0);
    return true;
}

static SDL_JoystickID fn_ulPlugIn(void)
{
    SDL_VirtualJoystickDesc stPad;

    SDL_INIT_INTERFACE(&stPad);
    stPad.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    stPad.naxes = SDL_GAMEPAD_AXIS_COUNT;
    stPad.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    stPad.name = "inotest";
    stPad.Rumble = fn_bRumble;
    return SDL_AttachVirtualJoystick(&stPad);
}

static SDL_Joystick *fn_p_stGetPad(SDL_JoystickID ulId)
{
    SDL_Joystick *p_stPad = SDL_GetJoystickFromID(ulId);
    int           i;

    for (i = 0; p_stPad && i < SDL_GAMEPAD_AXIS_COUNT; i++)
        SDL_SetJoystickVirtualAxis(p_stPad, i, i < SDL_GAMEPAD_AXIS_LEFT_TRIGGER ? 0 : -32768);
    return p_stPad;
}

static void fn_vRead(struct stDevice *pDevice)
{
    SDL_UpdateJoysticks();
    fn_vCheck("read", INO_M_wReadDevice(pDevice), 1, 0);
}

static void fn_vTestPad(void)
{
    static const struct { int iButton, iNumber; } a10_stButton[10] = { { SDL_GAMEPAD_BUTTON_NORTH, 0 }, { SDL_GAMEPAD_BUTTON_EAST, 1 }, { SDL_GAMEPAD_BUTTON_SOUTH, 2 }, { SDL_GAMEPAD_BUTTON_WEST, 3 },
        { SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, 6 }, { SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 7 }, { SDL_GAMEPAD_BUTTON_BACK, 8 }, { SDL_GAMEPAD_BUTTON_LEFT_STICK, 9 }, { SDL_GAMEPAD_BUTTON_RIGHT_STICK, 10 },
        { SDL_GAMEPAD_BUTTON_START, 11 } };
    struct stDevice             *pDevice;
    struct INO_tdstJoyState_ *p_stJoy;
    SDL_Joystick                *p_stPad;
    SDL_JoystickID               ulId;
    int                          i;

    fn_vCheck("no pad", INO_fn_wGetNbDevices(INO_C_uwJoystick), 0, 0);
    fn_vCheck("no pad to open", INO_fn_hCreateDevice(INO_C_uwJoystick, 2) != NULL, 0, 0);
    ulId = fn_ulPlugIn();
    SDL_PumpEvents();
    fn_vCheck("a pad plugged in", INO_fn_wGetNbDevices(INO_C_uwJoystick), 1, 0);
    pDevice = INO_fn_hCreateDevice(INO_C_uwJoystick, 2);
    if (pDevice == NULL)
    {
        printf("the pad does not open: %s\n", SDL_GetError());
        gs_iBad++;
        return;
    }
    p_stJoy = INO_M_pJoyState(pDevice);
    p_stPad = fn_p_stGetPad(ulId);
    fn_vCheck("still one pad", INO_fn_wGetNbDevices(INO_C_uwJoystick), 1, 0);
    fn_vCheck("vibrates", pDevice->m_p_stCaps->m_ucForceFeedBack, 1, 0);
    fn_vRead(pDevice);
    fn_vCheck("at rest: buttons", p_stJoy->ulButtons, 0, 0);
    fn_vCheck("at rest: directions", p_stJoy->uwDirection, 0, 0);
    for (i = 0; i < 10; i++)
    {
        SDL_SetJoystickVirtualButton(p_stPad, a10_stButton[i].iButton, true);
        fn_vRead(pDevice);
        fn_vCheck("button", p_stJoy->ulButtons, 1 << a10_stButton[i].iNumber, 0);
        fn_vCheck("button before", INO_fn_ulGetHistoricRecordFirstDword(pDevice, 1), 0, 0);
        SDL_SetJoystickVirtualButton(p_stPad, a10_stButton[i].iButton, false);
        fn_vRead(pDevice);
    }
    for (i = 0; i < 2; i++)
    {
        SDL_SetJoystickVirtualAxis(p_stPad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER + i, 32767);
        fn_vRead(pDevice);
        fn_vCheck("trigger", p_stJoy->ulButtons, 1 << (4 + i), 0);
        SDL_SetJoystickVirtualAxis(p_stPad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER + i, -32768);
    }
    for (i = -32768; i <= 32767; i += 257)      /* a tenth of the way is dead, the rest goes from 0 to 1 */
    {
        double dWay = fabs(i / 32767.0), dValue = dWay <= 0.1 ? 0 : (dWay - 0.1) / 0.9 * (i < 0 ? -1 : 1);

        SDL_SetJoystickVirtualAxis(p_stPad, SDL_GAMEPAD_AXIS_LEFTX, (Sint16)i);
        SDL_SetJoystickVirtualAxis(p_stPad, SDL_GAMEPAD_AXIS_RIGHTY, (Sint16)i);
        fn_vRead(pDevice);
        fn_vCheck("left stick", INO_fn_xGetJoyAxisValue(pDevice, INO_E_AxisX), dValue, 0.0002);
        fn_vCheck("left stick, other axis", INO_fn_xGetJoyAxisValue(pDevice, INO_E_AxisY), 0, 0);
        fn_vCheck("camera", INO_fn_xGetJoyAxisValue(pDevice, IPT_g_lCameraVerticalAxis), dValue, 0.0002);
    }
    fn_p_stGetPad(ulId);
    SDL_SetJoystickVirtualButton(p_stPad, SDL_GAMEPAD_BUTTON_DPAD_UP, true);
    fn_vRead(pDevice);
    fn_vCheck("directional pad", p_stJoy->uwDirection, C_ulJoyUp, 0);
    SDL_DetachVirtualJoystick(ulId);
    SDL_PumpEvents();
    fn_vCheck("unplugged, its place is kept", INO_fn_wGetNbDevices(INO_C_uwJoystick), 1, 0);
    fn_vRead(pDevice);
    fn_vCheck("unplugged: directions", p_stJoy->uwDirection, 0, 0);
    ulId = fn_ulPlugIn();
    SDL_PumpEvents();
    fn_vCheck("plugged in again", INO_fn_wGetNbDevices(INO_C_uwJoystick), 1, 0);
    p_stPad = fn_p_stGetPad(ulId);
    SDL_SetJoystickVirtualButton(p_stPad, SDL_GAMEPAD_BUTTON_SOUTH, true);
    fn_vRead(pDevice);
    fn_vCheck("plugged in again: button", p_stJoy->ulButtons, 1 << 2, 0);

    /* one after the other through the device: 0.5 until stopped, then a short one that takes over */
    fn_vCheck("first effect", INO_fn_cCreateAndLaunchConstantFFBEffect(1, pDevice, 0, 0, 0.5f, -1, 0, 0), 0, 0);
    INO_fn_vForceFeedBackRunTime(1, pDevice);
    fn_vCheck("strength", gs_iRumble / 65535.0, 0.5, 0.001);
    fn_vCheck("second effect", INO_fn_cCreateAndLaunchConstantFFBEffect(1, pDevice, 0, 0, 1, 0.05f, 0, 0), 1, 0);
    INO_fn_vForceFeedBackRunTime(1, pDevice);
    fn_vCheck("strength of the second", gs_iRumble / 65535.0, 1, 0.001);
    INO_fn_vPauseAllFFBEffectForAllDevice(1);
    INO_fn_vForceFeedBackRunTime(1, pDevice);
    fn_vCheck("paused", gs_iRumble, 0, 0);
    SDL_Delay(80);
    INO_fn_vForceFeedBackRunTime(1, pDevice);
    INO_fn_vResumeAllFFBEffectForAllDevice();
    INO_fn_vForceFeedBackRunTime(1, pDevice);
    fn_vCheck("goes on where it was", gs_iRumble / 65535.0, 1, 0.001);
    SDL_Delay(80);
    INO_fn_vForceFeedBackRunTime(1, pDevice);
    fn_vCheck("over", gs_iRumble, 0, 0);
    fn_vCheck("its number is free, the first one's is not", INO_fn_cCreateAndLaunchConstantFFBEffect(1, pDevice, 0, 0, 1, 1, 0, 0), 1, 0);
}

/* a joystick SDL has no layout for: its buttons in their own order, the hat, the second stick for the camera unless it is a wheel */
static void fn_vTestJoystick(SDL_JoystickType eType, bool bCamera)
{
    SDL_VirtualJoystickDesc   stDesc;
    struct stDevice          *pDevice;
    struct INO_tdstJoyState_ *p_stJoy;
    SDL_Joystick             *p_stStick;
    SDL_JoystickID            ulId;
    int                       i;

    SDL_INIT_INTERFACE(&stDesc);
    stDesc.type = (Uint16)eType;
    stDesc.naxes = 4;
    stDesc.nbuttons = 12;
    stDesc.nhats = 1;
    stDesc.name = "inotest joystick";
    stDesc.product_id = (Uint16)(1 + eType);
    ulId = SDL_AttachVirtualJoystick(&stDesc);
    SDL_PumpEvents();
    fn_vCheck("joystick: SDL has no layout", SDL_IsGamepad(ulId), 0, 0);
    fn_vCheck("joystick plugged in", INO_fn_wGetNbDevices(INO_C_uwJoystick), 1, 0);
    pDevice = INO_fn_hCreateDevice(INO_C_uwJoystick, 2);
    if (pDevice == NULL)
    {
        printf("the joystick does not open: %s\n", SDL_GetError());
        gs_iBad++;
        return;
    }
    p_stJoy = INO_M_pJoyState(pDevice);
    p_stStick = SDL_GetJoystickFromID(ulId);
    fn_vRead(pDevice);
    fn_vCheck("joystick at rest", p_stJoy->ulButtons + p_stJoy->uwDirection, 0, 0);
    for (i = 0; i < 12; i++)
    {
        SDL_SetJoystickVirtualButton(p_stStick, i, true);
        fn_vRead(pDevice);
        fn_vCheck("joystick button", p_stJoy->ulButtons, 1 << i, 0);
        SDL_SetJoystickVirtualButton(p_stStick, i, false);
    }
    SDL_SetJoystickVirtualHat(p_stStick, 0, SDL_HAT_UP);
    fn_vRead(pDevice);
    fn_vCheck("hat", p_stJoy->uwDirection, C_ulJoyUp, 0);
    SDL_SetJoystickVirtualHat(p_stStick, 0, SDL_HAT_CENTERED);
    for (i = 0; i < 4; i++)
        SDL_SetJoystickVirtualAxis(p_stStick, i, 32767);
    fn_vRead(pDevice);
    fn_vCheck("joystick x", INO_fn_xGetJoyAxisValue(pDevice, INO_E_AxisX), 1, 0.001);
    fn_vCheck("joystick y", INO_fn_xGetJoyAxisValue(pDevice, INO_E_AxisY), 1, 0.001);
    fn_vCheck("joystick camera across", INO_fn_xGetJoyAxisValue(pDevice, IPT_g_lCameraHorizontalAxis), bCamera, 0.001);
    fn_vCheck("joystick camera up", INO_fn_xGetJoyAxisValue(pDevice, IPT_g_lCameraVerticalAxis), bCamera, 0.001);
    SDL_DetachVirtualJoystick(ulId);
    SDL_PumpEvents();
}

static void fn_vTestEffect(void)
{
    static const double a_dTimeValue[][2] = { { 0, 0.2 }, { 0.5, 0.5 }, { 1, 0.8 }, { 2.9, 0.8 }, { 3, 0.8 }, { 3.25, 0.6 }, { 3.5, 0.4 }, { 3.9999, 0 } };
    INO_tdstEffect stEffect = { INO_E_EffectPlaying, 0.2f, 1, 0.8f, 2, 0, 1, 0 };
    MTH_tdxReal    xValue;
    int            i;

    for (i = 0; i < 8; i++)
    {
        stEffect.xTime = (float)a_dTimeValue[i][0];
        fn_vCheck("effect goes on", INO_fn_bGetEffectValue(&stEffect, &xValue), 1, 0);
        fn_vCheck("value", xValue, a_dTimeValue[i][1], 0.001);
    }
    stEffect.xTime = 4;
    fn_vCheck("effect is over", INO_fn_bGetEffectValue(&stEffect, &xValue), 0, 0);
    stEffect.xConstantTime = -1;
    stEffect.xTime = 1000;
    fn_vCheck("without an end", INO_fn_bGetEffectValue(&stEffect, &xValue), 1, 0);
    fn_vCheck("without an end: value", xValue, 0.8, 0.001);
}

int main(int argc, char **argv)
{
    SDL_Window *p_stWindow;

    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen,dummy");
    SDL_SetHint(SDL_HINT_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT, "0x0000/0x0000");
    if (!SDL_Init(SDL_INIT_VIDEO) || (p_stWindow = SDL_CreateWindow("inotest", 320, 240, 0)) == NULL)
    {
        printf("no window: %s\n", SDL_GetError());
        return 1;
    }
    SDL_RaiseWindow(p_stWindow);
    SDL_PumpEvents();
    fn_vCheck("focus", SDL_GetKeyboardFocus() != NULL, 1, 0);
    fn_vCheck("init", INO_fn_wInit(), 1, 0);
    fn_vTestEffect();
    fn_vTestPad();
    INO_fn_vRelease();
    fn_vCheck("init again", INO_fn_wInit(), 1, 0);
    fn_vTestJoystick(SDL_JOYSTICK_TYPE_UNKNOWN, true);
    INO_fn_vRelease();
    fn_vCheck("init again", INO_fn_wInit(), 1, 0);
    fn_vTestJoystick(SDL_JOYSTICK_TYPE_WHEEL, false);
    INO_fn_vRelease();
    SDL_Quit();
    printf("inotest: %d wrong\n", gs_iBad);
    return gs_iBad != 0;
}
