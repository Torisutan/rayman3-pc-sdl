#ifndef __SPO_HIEMACRO_H__
#define __SPO_HIEMACRO_H__

#include "HDL.h"
#include "acp_base.h"

struct HIE_tdstSuperObject_;

void HIE_fn_SO_SwitchSuperImposedTab(int lParam);
void HIE_fn_SO_vClearSuperimposedFlag(HIE_tdxHandleToSuperObject _hSO);
void HIE_fn_SO_vSetSuperimposedFlag(HIE_tdxHandleToSuperObject _hSO);
HIE_tdxHandleToSuperObject HIE_fn_hGetElementFormFixViewport(ACP_tdxIndex xIndex);

#define HIE_fn_SO_bHasZoomInsteadOfScale( _hSO ) (HIE_M_xGetSuperObjectMember( _hSO, ulFlags ) & HIE_C_Flag_ulZoomInsteadOfScale)

#endif
