#ifndef __GAM_CAPS_H__
#define __GAM_CAPS_H__

struct tdstEngineObject_;

unsigned int fn_ulGetCapabilities(struct tdstEngineObject_* _p_stObject);
void fn_vAddCapabilities(struct tdstEngineObject_* _p_stObject, unsigned int _ubf32Capabilities);
void fn_vChangeCapabilities(struct tdstEngineObject_* _p_stObject, unsigned int _ubf32Capabilities, int lValue);
void fn_vSubCapabilities(struct tdstEngineObject_* _p_stObject, unsigned int _ubf32Capabilities);
void fn_vSetCapabilities(struct tdstEngineObject_* _p_stObject, unsigned int _ubf32Capabilities);

/* how capabilities (of an actor, an arc) and types of way points are changed; OnlyHere: of a graph, the other nodes lose them */
enum tdeChangeCapabilities_ {
    eChangeCaps_Add = 0,
    eChangeCaps_Set = 1,
    eChangeCaps_AddOnlyHere = 2,
    eChangeCaps_SetOnlyHere = 3,
    eChangeCaps_Sub = 4,
    eChangeCaps_Clear = 5
};

#endif
