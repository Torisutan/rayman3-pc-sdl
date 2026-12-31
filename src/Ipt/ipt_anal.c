#include <stddef.h>
#include "AI.h"
#include "ERM.h"
#include <limits.h>

#include "IPT.h"
#include "acp_base.h"

#include "INO.h"
#include "INO/INO.h"

#define IPT_PC_wPollDevice(hDevice) INO_M_wReadDevice((struct stDevice *)(hDevice))

void __cdecl IPT_fn_vReadInput(unsigned int ulCurrentTime)
{
    unsigned long          i;
    IPT_tdxHandleToEntryElement hEntryElement;
    unsigned char          ucIsActionValid;
    unsigned char          ucAnyDeviceHasInput = IPT_C_FALSE;
    long                   lState;

    IPT_fn_vInitNewPads(TRUE);
    if (IPT_g_hInputStructure.ucOnePadActivate == IPT_C_ActivateDevice)
    {
        if ((short)INO_fn_wReadAllDevices(INO_C_uwJoystick) != 0)
            ucAnyDeviceHasInput = IPT_C_TRUE;
    }

    if (IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        if (IPT_PC_wPollDevice(IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle) != 0)
            ucAnyDeviceHasInput = IPT_C_TRUE;
    }

    if (IPT_PC_g_bMouseEnabled != 0 &&
        IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        if (IPT_PC_wPollDevice(IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].hDeviceHandle) != 0)
            ucAnyDeviceHasInput = IPT_C_TRUE;
    }

    if (IPT_fn_bIsEnabled())
    {
        if (ucAnyDeviceHasInput == IPT_C_TRUE)
        {

            IPT_fn_vActualizeHistoric();
            IPT_g_hInputStructure.bAtLeastOneActionIsValidated = 0;

            for (i = 0; i < IPT_g_hInputStructure.ulNumberOfEntryElement; i++)
            {
                hEntryElement = &IPT_g_hInputStructure.d_stEntryElementArray[i];
                if (hEntryElement->bIsActivate == IPT_C_TRUE)
                {
                    ucIsActionValid = IPT_fn_bIsEntryActionValid(hEntryElement);
                    IPT_g_hInputStructure.bAtLeastOneActionIsValidated |= ucIsActionValid;

                    if (ucIsActionValid == IPT_C_TRUE && (unsigned char)IPT_fn_bIsValidated(hEntryElement))
                    {
                        lState = hEntryElement->lState + 1;
                        if (lState > LONG_MAX)
                            lState = LONG_MAX;
                        hEntryElement->lState = lState;
                    }
                    else if (ucIsActionValid == IPT_C_FALSE && (unsigned char)IPT_fn_bIsInvalidated(hEntryElement))
                    {
                        lState = hEntryElement->lState - 1;
                        if (lState < LONG_MIN)
                            lState = LONG_MIN;
                        hEntryElement->lState = lState;
                    }
                    else if (ucIsActionValid == IPT_C_FALSE && (unsigned char)IPT_fn_bIsValidated(hEntryElement))
                        hEntryElement->lState = -1;
                    else if (ucIsActionValid == IPT_C_TRUE && (unsigned char)IPT_fn_bIsInvalidated(hEntryElement))
                        hEntryElement->lState = 1;
                }
            }
        }
        IPT_fn_vForceFeedBackRunTime(ulCurrentTime);
    }
}

ACP_tdxBool IPT_fn_bIsJustValidated(IPT_tdxHandleToEntryElement _hEntryElement)
{
    return (_hEntryElement && (_hEntryElement->lState == 1)) ? (unsigned char)1 : (unsigned char)0;

}

ACP_tdxBool IPT_fn_bIsValidated(IPT_tdxHandleToEntryElement _hEntryElement)
{
    return ((_hEntryElement != NULL) && (_hEntryElement->lState > 0)) ?
        (unsigned char)1 : (unsigned char)0;
}

ACP_tdxBool IPT_fn_bIsJustInvalidated(IPT_tdxHandleToEntryElement _hEntryElement)
{
    return ((_hEntryElement != NULL) && (_hEntryElement->lState == -1)) ?
        (unsigned char)1 : (unsigned char)0;
}

ACP_tdxBool IPT_fn_bIsInvalidated(IPT_tdxHandleToEntryElement _hEntryElement)
{
    return ((_hEntryElement == NULL) || (_hEntryElement->lState < 0)) ?
        (unsigned char)1 : (unsigned char)0;
}

long IPT_fn_lHowManyFrame(IPT_tdxHandleToEntryElement hEntryElement)
{
    return hEntryElement != NULL ? hEntryElement->lState : -2;
}

unsigned long IPT_fn_ulHowManyAbsoluteFrame(IPT_tdxHandleToEntryElement hEntryElement)
{
    return hEntryElement != NULL ? (hEntryElement->lState >= 0 ? hEntryElement->lState : -hEntryElement->lState) : 0;
}

MTH_tdxReal IPT_fn_xGetAnalogicValue(IPT_tdxHandleToEntryElement _hEntryElement)
{
    if (_hEntryElement != NULL)
        return _hEntryElement->xAnalogicValue;
    return 0.0f;
}

ACP_tdxBool IPT_fn_bAKeyJustPressed(void)
{
    unsigned short uwKeyCode;
    struct IPT_tdstScriptValue_* p_hScriptKeyValue;
    struct IPT_tdstKeyAndPadDefine_* p_stKeyAndPadDefine;
    struct stDevice* hKeyboard;

    hKeyboard = IPT_g_hInputStructure.a_stDevice[1].hDeviceHandle;
    p_hScriptKeyValue = IPT_g_hScriptKeyValue;
    while (p_hScriptKeyValue->swKeyValue != -1)
    {
        uwKeyCode = p_hScriptKeyValue->swKeyValue;
        if (INO_PC_M_bKeyJustPressed(INO_PC_M_pKeyboardState(hKeyboard), p_hScriptKeyValue->swKeyValue))
        {
            p_stKeyAndPadDefine = IPT_gd_hKeyAndPadDefine;
            while (p_stKeyAndPadDefine->uwBasedKey != 0xFFFF)
            {
                if (uwKeyCode == p_stKeyAndPadDefine->uwBasedKey)
                    return 1;
                p_stKeyAndPadDefine++;
            }
        }
        p_hScriptKeyValue++;
    }
    return 0;
}

ACP_tdxBool IPT_fn_bAButtonPadJustPressed(void)
{
    int j;
    int i;
    struct stDevice* hPad;

    if (IPT_g_hInputStructure.ucOnePadActivate == IPT_C_ActivateDevice)
    {
        for (i = 2; i < IPT_E_NumberOfDeviceEvent; i++)
        {
            j = 12;
            hPad = IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle;
            if (hPad == NULL || hPad->m_uwType != INO_C_uwJoystick)     /* FIX(BUGS.md#110) */
                continue;
            do
            {
                if (((IPT_g_ulPadAndJoyButtonFlag[j - 12] & INO_PC_M_pJoyState(hPad)->ulButtons) == IPT_g_ulPadAndJoyButtonFlag[j - 12]) &&
                    !((IPT_g_ulPadAndJoyButtonFlag[j - 12] & INO_PC_ulGetHistoricRecordFirstDword(hPad, 1)) == IPT_g_ulPadAndJoyButtonFlag[j - 12]))
                {
                    return 1;
                }
                j++;
            } while (j <= IPT_E_PadLastButton);
        }
    }
    return 0;
}

ACP_tdxBool IPT_fn_bAtLeastOneActionIsValidated(void)
{
    return IPT_g_hInputStructure.bAtLeastOneActionIsValidated;
}
