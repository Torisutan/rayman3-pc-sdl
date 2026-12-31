#ifndef __IPT_IPT_DEF_H__
#define __IPT_IPT_DEF_H__

#define IPT_C_AZERTYKeyBoardType  1
#define IPT_C_ActivateDevice         2
#define IPT_C_Duplicate   0
#define IPT_C_Exchange    1
#define IPT_C_FALSE 0
#define IPT_C_NoDuplicate 2
#define IPT_C_TRUE  1
#define IPT_C_cJoystickRange         50     /* the axes of a pad go this far each way until it is calibrated */
#define IPT_C_ulNbElementsWithPad    3      /* key word, number of the pad, button; two without the pad */
#define IPT_C_ValideDevice           1

/* swPadAction of a key word for the mouse */
enum tdeMouseAction_ {
    IPT_E_MouseLeft = 3,
    IPT_E_MouseRight = 4,
    IPT_E_MouseNone = 5,
    IPT_E_MouseMiddle = 6,
    IPT_E_MouseLeftOrRight = 7,
    IPT_E_MouseLeftAndRight = 8
};

enum tdeMouseAxis_ {
    IPT_E_MouseAxisX = 0,
    IPT_E_MouseAxisY = 1,
    IPT_E_MouseAxisZ = 2
};

#define IPT_C_ulMouseButtonLeft      1
#define IPT_C_ulMouseButtonRight     2
#define IPT_C_ulMouseButtonMiddle    4

#endif
