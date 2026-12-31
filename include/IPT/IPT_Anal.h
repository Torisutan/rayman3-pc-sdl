#ifndef __IPT_IPT_ANAL_H__
#define __IPT_IPT_ANAL_H__
#include "HDL.h"
#include "acp_base.h"
#include "MTH/MTH_Real.h"

struct IPT_tdstEntryElement_;

ACP_tdxBool IPT_fn_bIsEntryActionValid(IPT_tdxHandleToEntryElement _hEntryElement);
ACP_tdxBool IPT_fn_bIsInvalidated(IPT_tdxHandleToEntryElement _hEntryElement);
ACP_tdxBool IPT_fn_bIsJustInvalidated(IPT_tdxHandleToEntryElement _hEntryElement);
ACP_tdxBool IPT_fn_bIsJustValidated(IPT_tdxHandleToEntryElement _hEntryElement);
ACP_tdxBool IPT_fn_bIsValidated(IPT_tdxHandleToEntryElement _hEntryElement);
MTH_tdxReal IPT_fn_xGetAnalogicValue(IPT_tdxHandleToEntryElement _hEntryElement);
void IPT_fn_vReadInput(unsigned int ulCurrentTime);

#endif
