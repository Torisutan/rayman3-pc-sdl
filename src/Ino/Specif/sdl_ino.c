/* sdl_ino.c : keyboard, mouse and pads through SDL. Keys keep DirectInput's numbers: the data and the saves hold them. */
#include <SDL3/SDL.h>
#include "INO.h"
#include "INO/Keyboard.h"

#define C_lWheelStep      120       /* one notch, as Windows counts it */
#define C_ucNbMouseButton 4
#define C_ucNbPadButton   12
#define C_wTriggerPressed 0x2000
#define C_lAxisRange      32767
#define C_ulRumbleTime    200       /* milliseconds: the pad falls silent when the game no longer reads it */

/* scan codes; SDL has the same table for Windows, except that Pause has another place there */
static const SDL_Scancode gs_a_eScancode[256] =
{
    [DIK_ESCAPE] = SDL_SCANCODE_ESCAPE,
    [DIK_1] = SDL_SCANCODE_1,
    [DIK_2] = SDL_SCANCODE_2,
    [DIK_3] = SDL_SCANCODE_3,
    [DIK_4] = SDL_SCANCODE_4,
    [DIK_5] = SDL_SCANCODE_5,
    [DIK_6] = SDL_SCANCODE_6,
    [DIK_7] = SDL_SCANCODE_7,
    [DIK_8] = SDL_SCANCODE_8,
    [DIK_9] = SDL_SCANCODE_9,
    [DIK_0] = SDL_SCANCODE_0,
    [DIK_MINUS] = SDL_SCANCODE_MINUS,
    [DIK_EQUALS] = SDL_SCANCODE_EQUALS,
    [DIK_BACK] = SDL_SCANCODE_BACKSPACE,
    [DIK_TAB] = SDL_SCANCODE_TAB,
    [DIK_Q] = SDL_SCANCODE_Q,
    [DIK_W] = SDL_SCANCODE_W,
    [DIK_E] = SDL_SCANCODE_E,
    [DIK_R] = SDL_SCANCODE_R,
    [DIK_T] = SDL_SCANCODE_T,
    [DIK_Y] = SDL_SCANCODE_Y,
    [DIK_U] = SDL_SCANCODE_U,
    [DIK_I] = SDL_SCANCODE_I,
    [DIK_O] = SDL_SCANCODE_O,
    [DIK_P] = SDL_SCANCODE_P,
    [DIK_LBRACKET] = SDL_SCANCODE_LEFTBRACKET,
    [DIK_RBRACKET] = SDL_SCANCODE_RIGHTBRACKET,
    [DIK_RETURN] = SDL_SCANCODE_RETURN,
    [DIK_LCONTROL] = SDL_SCANCODE_LCTRL,
    [DIK_A] = SDL_SCANCODE_A,
    [DIK_S] = SDL_SCANCODE_S,
    [DIK_D] = SDL_SCANCODE_D,
    [DIK_F] = SDL_SCANCODE_F,
    [DIK_G] = SDL_SCANCODE_G,
    [DIK_H] = SDL_SCANCODE_H,
    [DIK_J] = SDL_SCANCODE_J,
    [DIK_K] = SDL_SCANCODE_K,
    [DIK_L] = SDL_SCANCODE_L,
    [DIK_SEMICOLON] = SDL_SCANCODE_SEMICOLON,
    [DIK_APOSTROPHE] = SDL_SCANCODE_APOSTROPHE,
    [DIK_GRAVE] = SDL_SCANCODE_GRAVE,
    [DIK_LSHIFT] = SDL_SCANCODE_LSHIFT,
    [DIK_BACKSLASH] = SDL_SCANCODE_BACKSLASH,
    [DIK_Z] = SDL_SCANCODE_Z,
    [DIK_X] = SDL_SCANCODE_X,
    [DIK_C] = SDL_SCANCODE_C,
    [DIK_V] = SDL_SCANCODE_V,
    [DIK_B] = SDL_SCANCODE_B,
    [DIK_N] = SDL_SCANCODE_N,
    [DIK_M] = SDL_SCANCODE_M,
    [DIK_COMMA] = SDL_SCANCODE_COMMA,
    [DIK_PERIOD] = SDL_SCANCODE_PERIOD,
    [DIK_SLASH] = SDL_SCANCODE_SLASH,
    [DIK_RSHIFT] = SDL_SCANCODE_RSHIFT,
    [DIK_MULTIPLY] = SDL_SCANCODE_KP_MULTIPLY,
    [DIK_LMENU] = SDL_SCANCODE_LALT,
    [DIK_SPACE] = SDL_SCANCODE_SPACE,
    [DIK_CAPITAL] = SDL_SCANCODE_CAPSLOCK,
    [DIK_F1] = SDL_SCANCODE_F1,
    [DIK_F2] = SDL_SCANCODE_F2,
    [DIK_F3] = SDL_SCANCODE_F3,
    [DIK_F4] = SDL_SCANCODE_F4,
    [DIK_F5] = SDL_SCANCODE_F5,
    [DIK_F6] = SDL_SCANCODE_F6,
    [DIK_F7] = SDL_SCANCODE_F7,
    [DIK_F8] = SDL_SCANCODE_F8,
    [DIK_F9] = SDL_SCANCODE_F9,
    [DIK_F10] = SDL_SCANCODE_F10,
    [DIK_NUMLOCK] = SDL_SCANCODE_NUMLOCKCLEAR,
    [DIK_SCROLL] = SDL_SCANCODE_SCROLLLOCK,
    [DIK_NUMPAD7] = SDL_SCANCODE_KP_7,
    [DIK_NUMPAD8] = SDL_SCANCODE_KP_8,
    [DIK_NUMPAD9] = SDL_SCANCODE_KP_9,
    [DIK_SUBTRACT] = SDL_SCANCODE_KP_MINUS,
    [DIK_NUMPAD4] = SDL_SCANCODE_KP_4,
    [DIK_NUMPAD5] = SDL_SCANCODE_KP_5,
    [DIK_NUMPAD6] = SDL_SCANCODE_KP_6,
    [DIK_ADD] = SDL_SCANCODE_KP_PLUS,
    [DIK_NUMPAD1] = SDL_SCANCODE_KP_1,
    [DIK_NUMPAD2] = SDL_SCANCODE_KP_2,
    [DIK_NUMPAD3] = SDL_SCANCODE_KP_3,
    [DIK_NUMPAD0] = SDL_SCANCODE_KP_0,
    [DIK_DECIMAL] = SDL_SCANCODE_KP_PERIOD,
    [0x56] = SDL_SCANCODE_NONUSBACKSLASH,
    [DIK_F11] = SDL_SCANCODE_F11,
    [DIK_F12] = SDL_SCANCODE_F12,
    [DIK_NUMPADENTER] = SDL_SCANCODE_KP_ENTER,
    [DIK_RCONTROL] = SDL_SCANCODE_RCTRL,
    [DIK_DIVIDE] = SDL_SCANCODE_KP_DIVIDE,
    [DIK_SYSRQ] = SDL_SCANCODE_PRINTSCREEN,
    [DIK_RMENU] = SDL_SCANCODE_RALT,
    [DIK_PAUSE] = SDL_SCANCODE_PAUSE,
    [DIK_HOME] = SDL_SCANCODE_HOME,
    [DIK_UP] = SDL_SCANCODE_UP,
    [DIK_PRIOR] = SDL_SCANCODE_PAGEUP,
    [DIK_LEFT] = SDL_SCANCODE_LEFT,
    [DIK_RIGHT] = SDL_SCANCODE_RIGHT,
    [DIK_END] = SDL_SCANCODE_END,
    [DIK_DOWN] = SDL_SCANCODE_DOWN,
    [DIK_NEXT] = SDL_SCANCODE_PAGEDOWN,
    [DIK_INSERT] = SDL_SCANCODE_INSERT,
    [DIK_DELETE] = SDL_SCANCODE_DELETE,
    [DIK_LWIN] = SDL_SCANCODE_LGUI,
    [DIK_RWIN] = SDL_SCANCODE_RGUI,
    [DIK_APPS] = SDL_SCANCODE_APPLICATION,
};

/* The order of a PlayStation 2 pad: triangle, circle, cross, square, L2, R2, L1, R1, select, L3, R3, start. The actions in
   the data of the game are made for it (jump 2, hit 3, crouch 4, pause 11), an Xbox pad was all wrong in retail. */
static const SDL_GamepadButton gs_a_ePadButton[C_ucNbPadButton] =
{
    SDL_GAMEPAD_BUTTON_NORTH, SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_WEST,
    SDL_GAMEPAD_BUTTON_INVALID, SDL_GAMEPAD_BUTTON_INVALID,     /* the triggers are axes */
    SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, SDL_GAMEPAD_BUTTON_BACK,
    SDL_GAMEPAD_BUTTON_LEFT_STICK, SDL_GAMEPAD_BUTTON_RIGHT_STICK, SDL_GAMEPAD_BUTTON_START
};
#define C_ulPadL2 (1u << 4)
#define C_ulPadR2 (1u << 5)

/* for a pad or joystick SDL does not know: button 1 is the game's button 1 and so on, as in retail */
#define C_szLayout "xinput,Joystick,y:b0,b:b1,a:b2,x:b3,lefttrigger:b4,righttrigger:b5,leftshoulder:b6,rightshoulder:b7,back:b8,leftstick:b9,rightstick:b10," \
                   "start:b11,dpup:h0.1,dpright:h0.2,dpdown:h0.4,dpleft:h0.8,leftx:a0,lefty:a1,"
#define C_szLayoutCamera "rightx:a2,righty:a3,"

static struct
{
    struct stDevice *p_stDevice;
    SDL_Gamepad     *p_stGamepad;       /* NULL: unplugged, the next new pad takes the place */
} gs_a_stPort[INO_C_wNbMaxDevice];

static SDL_AtomicInt gs_stPadsChanged;
static short         gs_wNbPads;
static float         gs_xWheel;

static bool SDLCALL fn_bWatchEvent(void *p_vUserData, SDL_Event *p_stEvent)
{
    if (p_stEvent->type == SDL_EVENT_JOYSTICK_ADDED || p_stEvent->type == SDL_EVENT_GAMEPAD_ADDED || p_stEvent->type == SDL_EVENT_GAMEPAD_REMOVED)
        SDL_SetAtomicInt(&gs_stPadsChanged, 1);
    else if (p_stEvent->type == SDL_EVENT_MOUSE_WHEEL)
        gs_xWheel += p_stEvent->wheel.y;
    return true;
}

ACP_tdxBool INO_fn_bInitDevices(void)
{
    /* without pads there are still the keyboard and the mouse */
    SDL_InitSubSystem(SDL_INIT_GAMEPAD);
    SDL_AddEventWatch(fn_bWatchEvent, NULL);
    SDL_SetAtomicInt(&gs_stPadsChanged, 1);
    return 1;
}

void INO_fn_vReleaseDevices(void)
{
    SDL_RemoveEventWatch(fn_bWatchEvent, NULL);
    if (SDL_WasInit(SDL_INIT_GAMEPAD))
        SDL_QuitSubSystem(SDL_INIT_GAMEPAD);
}

static int fn_iGetPort(struct stDevice *pDevice)
{
    int i;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        if (gs_a_stPort[i].p_stDevice == pDevice)
            return i;
    return -1;
}

static void fn_vOpenPad(int iPort, SDL_JoystickID ulId)
{
    SDL_Gamepad *p_stGamepad = SDL_OpenGamepad(ulId);

    gs_a_stPort[iPort].p_stGamepad = p_stGamepad;
    gs_a_stPort[iPort].p_stDevice->m_p_stCaps->m_ucForceFeedBack =
        p_stGamepad != NULL && SDL_GetBooleanProperty(SDL_GetGamepadProperties(p_stGamepad), SDL_PROP_GAMEPAD_CAP_RUMBLE_BOOLEAN, false);
}

/* only where there is no other pad: some keyboards and mice call themselves joysticks, too */
static SDL_JoystickID *fn_a_ulGetPads(int *p_iNbPads)
{
    SDL_JoystickID *a_ulId = SDL_GetGamepads(p_iNbPads);
    int             i, iNbJoysticks = 0;

    if (a_ulId != NULL && *p_iNbPads > 0)
        return a_ulId;
    SDL_free(a_ulId);
    a_ulId = SDL_GetJoysticks(&iNbJoysticks);
    for (i = 0; a_ulId != NULL && i < iNbJoysticks; i++)
    {
        SDL_JoystickType eType = SDL_GetJoystickTypeForID(a_ulId[i]);

        /* pedals and throttles do not rest in the middle: the camera would turn for ever */
        SDL_SetGamepadMapping(a_ulId[i], eType == SDL_JOYSTICK_TYPE_UNKNOWN || eType == SDL_JOYSTICK_TYPE_GAMEPAD ? C_szLayout C_szLayoutCamera : C_szLayout);
    }
    SDL_free(a_ulId);
    return SDL_GetGamepads(p_iNbPads);
}

/* gives the new pads to the ports that lost theirs, then counts */
static void fn_vUpdatePads(void)
{
    SDL_JoystickID *a_ulId;
    int             i, j, iNbPads = 0, iNbPorts = 0, iNbWaiting = 0;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
    {
        if (gs_a_stPort[i].p_stDevice == NULL)
            continue;
        iNbPorts++;
        if (gs_a_stPort[i].p_stGamepad != NULL && !SDL_GamepadConnected(gs_a_stPort[i].p_stGamepad))
        {
            SDL_CloseGamepad(gs_a_stPort[i].p_stGamepad);
            gs_a_stPort[i].p_stGamepad = NULL;
        }
    }
    a_ulId = fn_a_ulGetPads(&iNbPads);
    for (j = 0; a_ulId != NULL && j < iNbPads; j++)
    {
        if (SDL_GetGamepadFromID(a_ulId[j]) != NULL)        /* open already */
            continue;
        for (i = 0; i < INO_C_wNbMaxDevice; i++)
            if (gs_a_stPort[i].p_stDevice != NULL && gs_a_stPort[i].p_stGamepad == NULL)
                break;
        if (i < INO_C_wNbMaxDevice)
            fn_vOpenPad(i, a_ulId[j]);
        else
            iNbWaiting++;
    }
    SDL_free(a_ulId);
    gs_wNbPads = (short)(iNbPorts + iNbWaiting);
}

short INO_fn_wGetNbDevices(unsigned short uwType)
{
    if (uwType != INO_C_uwJoystick)
        return 1;
    if (SDL_SetAtomicInt(&gs_stPadsChanged, 0))
        fn_vUpdatePads();
    return gs_wNbPads;
}

static ACP_tdxBool fn_bOpenPort(struct stDevice *pDevice)
{
    struct INO_tdstAxisDeviceCaps_ *p_stCaps = (struct INO_tdstAxisDeviceCaps_ *)pDevice->m_p_stCaps;
    SDL_JoystickID *a_ulId;
    int             i, iNbPads = 0, iPort = fn_iGetPort(NULL);

    if (iPort < 0)
        return 0;
    a_ulId = fn_a_ulGetPads(&iNbPads);
    for (i = 0; a_ulId != NULL && i < iNbPads; i++)
        if (SDL_GetGamepadFromID(a_ulId[i]) == NULL)
            break;
    if (a_ulId != NULL && i < iNbPads)
    {
        gs_a_stPort[iPort].p_stDevice = pDevice;
        fn_vOpenPad(iPort, a_ulId[i]);
    }
    SDL_free(a_ulId);
    SDL_SetAtomicInt(&gs_stPadsChanged, 1);
    if (gs_a_stPort[iPort].p_stGamepad == NULL)
    {
        gs_a_stPort[iPort].p_stDevice = NULL;
        return 0;
    }
    p_stCaps->m_ucNbButtons = C_ucNbPadButton;
    p_stCaps->ucNbAxes = 4;
    for (i = 0; i < INO_C_wNbMaxAxis; i++)
    {
        p_stCaps->a_stAxis[i].m_lCenter = 0;
        p_stCaps->a_stAxis[i].m_lRange = C_lAxisRange;
        p_stCaps->a_stAxis[i].m_lThreshold = C_lAxisRange >> 1;
    }
    return 1;
}

ACP_tdxBool INO_fn_bOpenDevice(struct stDevice *pDevice)
{
    if (pDevice->m_uwType == INO_C_uwJoystick)
        return fn_bOpenPort(pDevice);
    if (pDevice->m_uwType == INO_C_uwMouse)
        pDevice->m_p_stCaps->m_ucNbButtons = C_ucNbMouseButton;
    return 1;
}

void INO_fn_vCloseDevice(struct stDevice *pDevice)
{
    int iPort = fn_iGetPort(pDevice);

    if (iPort < 0)
        return;
    if (gs_a_stPort[iPort].p_stGamepad != NULL)
        SDL_CloseGamepad(gs_a_stPort[iPort].p_stGamepad);
    gs_a_stPort[iPort].p_stGamepad = NULL;
    gs_a_stPort[iPort].p_stDevice = NULL;
    SDL_SetAtomicInt(&gs_stPadsChanged, 1);
}

/* input is for the window in front only */
static bool fn_bHasFocus(void)
{
    return SDL_GetKeyboardFocus() != NULL;
}

/* DirectInput always knew the latest; some of the game's loops wait for a key without fetching messages */
static void fn_vFetchInput(void)
{
    if (SDL_IsMainThread())
        SDL_PumpEvents();
}

ACP_tdxBool INO_fn_bIsKeyDown(unsigned char ucKey)
{
    fn_vFetchInput();
    return fn_bHasFocus() && SDL_GetKeyboardState(NULL)[gs_a_eScancode[ucKey]];
}

short INO_fn_wReadKeyboard(struct stDevice *pDevice)
{
    struct INO_tdstKeyboardState_ *p_stState = INO_M_pKeyboardState(pDevice);
    unsigned char *a_ucKey = p_stState->a_ucTabKey[p_stState->wCurrentTab];
    const bool    *a_bDown;
    int            i;

    fn_vFetchInput();
    if (!fn_bHasFocus())
        return 0;
    a_bDown = SDL_GetKeyboardState(NULL);
    for (i = 0; i < 256; i++)
        a_ucKey[i] = gs_a_eScancode[i] != SDL_SCANCODE_UNKNOWN && a_bDown[gs_a_eScancode[i]] ? INO_C_ucKeyDown : 0;
    return 1;
}

unsigned short INO_fn_uwGetAsciiOfKey(unsigned short uwKey)
{
    SDL_Scancode eScancode = uwKey < 256 ? gs_a_eScancode[uwKey] : SDL_SCANCODE_UNKNOWN;
    SDL_Keycode  ulKey;

    switch (eScancode)
    {
    case SDL_SCANCODE_UNKNOWN:     return 0;
    case SDL_SCANCODE_KP_DIVIDE:   return '/';
    case SDL_SCANCODE_KP_MULTIPLY: return '*';
    case SDL_SCANCODE_KP_MINUS:    return '-';
    case SDL_SCANCODE_KP_PLUS:     return '+';
    case SDL_SCANCODE_KP_ENTER:    return '\r';
    default:                       break;
    }
    if (eScancode >= SDL_SCANCODE_KP_1 && eScancode <= SDL_SCANCODE_KP_PERIOD)
        return SDL_GetModState() & SDL_KMOD_NUM ? "1234567890."[eScancode - SDL_SCANCODE_KP_1] : 0;
    ulKey = SDL_GetKeyFromScancode(eScancode, SDL_GetModState(), false);
    return ulKey < 0x100 && ulKey != SDLK_DELETE ? (unsigned short)ulKey : 0;      /* the texts of the game are in Latin 1 */
}

static long fn_lLimitMove(float xMove)
{
    return (long)SDL_clamp(xMove, -(float)INO_C_lMaxMouseMove, (float)INO_C_lMaxMouseMove);
}

short INO_fn_wReadMouse(struct stDevice *pDevice)
{
    struct INO_tdstMouseState_ *p_stMouse = (struct INO_tdstMouseState_ *)pDevice->m_p_stState;
    SDL_MouseButtonFlags ulButtons;
    float xMoveX, xMoveY, xWheel = gs_xWheel;
    int   iWidth = 0, iHeight = 0;

    /* taken without the focus, too: else all of it would come at once later */
    ulButtons = SDL_GetRelativeMouseState(&xMoveX, &xMoveY);
    gs_xWheel = 0.0f;
    if (!fn_bHasFocus())
        return 0;
    p_stMouse->lRawX = fn_lLimitMove(xMoveX);
    p_stMouse->lRawY = fn_lLimitMove(xMoveY);
    p_stMouse->lRawZ = fn_lLimitMove(xWheel * C_lWheelStep);
    p_stMouse->ulButtons = (ulButtons & SDL_BUTTON_LMASK ? 1 << 0 : 0) | (ulButtons & SDL_BUTTON_RMASK ? 1 << 1 : 0)
                         | (ulButtons & SDL_BUTTON_MMASK ? 1 << 2 : 0) | (ulButtons & SDL_BUTTON_X1MASK ? 1 << 3 : 0);
    if (SDL_GetWindowSize(SDL_GetKeyboardFocus(), &iWidth, &iHeight) && iWidth > 1 && iHeight > 1)
    {
        p_stMouse->fPosX = SDL_clamp(p_stMouse->fPosX + p_stMouse->lRawX / (float)(iWidth - 1), 0.0f, 1.0f);
        p_stMouse->fPosY = SDL_clamp(p_stMouse->fPosY + p_stMouse->lRawY / (float)(iHeight - 1), 0.0f, 1.0f);
    }
    return 1;
}

/* the rest around the middle starts at 0 again behind the dead zone, as with DirectInput */
static long fn_lGetAxis(SDL_Gamepad *p_stGamepad, SDL_GamepadAxis eAxis)
{
    long lDeadZone = C_lAxisRange * INO_C_ulDeadZone / 10000;
    long lValue = SDL_max(SDL_GetGamepadAxis(p_stGamepad, eAxis), -C_lAxisRange);
    long lSize = SDL_abs(lValue) - lDeadZone;

    if (lSize <= 0)
        return 0;
    lSize = lSize * C_lAxisRange / (C_lAxisRange - lDeadZone);
    return lValue < 0 ? -lSize : lSize;
}

/* the right stick moves the axes that the settings name for the camera */
static void fn_vSetCameraAxis(struct INO_tdstJoyState_ *p_stJoy, long lAxis, long lValue)
{
    if (lAxis > INO_E_AxisY && lAxis < INO_C_wNbMaxAxis)
        p_stJoy->a_lAxis[lAxis] = lValue;
}

short INO_fn_wReadJoystick(struct stDevice *pDevice)
{
    struct INO_tdstJoyState_ *p_stJoy = INO_M_pJoyState(pDevice);
    SDL_Gamepad *p_stGamepad;
    int          i, iPort = fn_iGetPort(pDevice);

    if (iPort < 0 || !fn_bHasFocus())
        return 0;
    SDL_memset(p_stJoy->a_lAxis, 0, sizeof(p_stJoy->a_lAxis));
    p_stJoy->ulButtons = 0;
    p_stGamepad = gs_a_stPort[iPort].p_stGamepad;
    if (p_stGamepad == NULL || !SDL_GamepadConnected(p_stGamepad))
        return 1;       /* unplugged: nothing is pressed */

    p_stJoy->a_lAxis[INO_E_AxisX] = fn_lGetAxis(p_stGamepad, SDL_GAMEPAD_AXIS_LEFTX);
    p_stJoy->a_lAxis[INO_E_AxisY] = fn_lGetAxis(p_stGamepad, SDL_GAMEPAD_AXIS_LEFTY);
    fn_vSetCameraAxis(p_stJoy, IPT_g_lCameraHorizontalAxis, fn_lGetAxis(p_stGamepad, SDL_GAMEPAD_AXIS_RIGHTX));
    fn_vSetCameraAxis(p_stJoy, IPT_g_lCameraVerticalAxis, fn_lGetAxis(p_stGamepad, SDL_GAMEPAD_AXIS_RIGHTY));
    /* the game knows no directional pad: it stands for the left stick while that one rests */
    if (p_stJoy->a_lAxis[INO_E_AxisX] == 0 && p_stJoy->a_lAxis[INO_E_AxisY] == 0)
    {
        p_stJoy->a_lAxis[INO_E_AxisX] = C_lAxisRange * (SDL_GetGamepadButton(p_stGamepad, SDL_GAMEPAD_BUTTON_DPAD_RIGHT) - SDL_GetGamepadButton(p_stGamepad, SDL_GAMEPAD_BUTTON_DPAD_LEFT));
        p_stJoy->a_lAxis[INO_E_AxisY] = C_lAxisRange * (SDL_GetGamepadButton(p_stGamepad, SDL_GAMEPAD_BUTTON_DPAD_DOWN) - SDL_GetGamepadButton(p_stGamepad, SDL_GAMEPAD_BUTTON_DPAD_UP));
    }
    for (i = 0; i < C_ucNbPadButton; i++)
        if (SDL_GetGamepadButton(p_stGamepad, gs_a_ePadButton[i]))
            p_stJoy->ulButtons |= 1u << i;
    if (SDL_GetGamepadAxis(p_stGamepad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > C_wTriggerPressed)
        p_stJoy->ulButtons |= C_ulPadL2;
    if (SDL_GetGamepadAxis(p_stGamepad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > C_wTriggerPressed)
        p_stJoy->ulButtons |= C_ulPadR2;
    return 1;
}

void INO_fn_vRumble(struct stDevice *pDevice, MTH_tdxReal xStrength)
{
    int    iPort = fn_iGetPort(pDevice);
    Uint16 uwStrength = (Uint16)(xStrength * 0xFFFF);

    if (iPort >= 0 && gs_a_stPort[iPort].p_stGamepad != NULL)
        SDL_RumbleGamepad(gs_a_stPort[iPort].p_stGamepad, uwStrength, uwStrength, C_ulRumbleTime);
}

unsigned long INO_fn_ulGetTime(void)
{
    return (unsigned long)SDL_GetTicks();
}
