#include <stddef.h>
#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "MEC.h"
#include "PO.h"
#include "SCT.h"

unsigned int fn_ulGetCapabilities(struct tdstEngineObject_* _p_stObject)
{
    return _p_stObject->h_StandardGame->ubf32Capabilities;
}

void fn_vAddCapabilities(struct tdstEngineObject_* _p_stObject, unsigned int _ubf32Capabilities)
{
    _p_stObject->h_StandardGame->ubf32Capabilities |= _ubf32Capabilities;
}

void fn_vSubCapabilities(struct tdstEngineObject_* _p_stObject, unsigned int _ubf32Capabilities)
{
    struct tdstStandardGame_* p_stStandardGame = _p_stObject->h_StandardGame;
    p_stStandardGame->ubf32Capabilities -= p_stStandardGame->ubf32Capabilities & _ubf32Capabilities;
}

void fn_vChangeCapabilities(struct tdstEngineObject_* _p_stObject, unsigned int _ubf32Capabilities, int lValue)
{
    switch (lValue)
    {
    case eChangeCaps_Add:
    case eChangeCaps_AddOnlyHere:
        _p_stObject->h_StandardGame->ubf32Capabilities |= _ubf32Capabilities;
        break;
    case eChangeCaps_Set:
    case eChangeCaps_SetOnlyHere:
        _p_stObject->h_StandardGame->ubf32Capabilities = _ubf32Capabilities;
        break;
    case eChangeCaps_Sub:
        _p_stObject->h_StandardGame->ubf32Capabilities -= _p_stObject->h_StandardGame->ubf32Capabilities & _ubf32Capabilities;
        break;
    case eChangeCaps_Clear:
        _p_stObject->h_StandardGame->ubf32Capabilities = 0;
        break;
    }
}

void fn_vChangeEngineMode(unsigned char eNewMode)
{
    if (g_stEngineStructure.eEngineMode == EM_ModeInvalid)

        Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 49, -1, 255, 255, NULL);

    if (eNewMode == 0 || eNewMode >= 12)

    {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 19, -1, 255, 255, NULL);
    }

    g_stEngineStructure.eEngineMode = eNewMode;
}
