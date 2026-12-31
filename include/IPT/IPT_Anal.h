#ifndef __IPT_IPT_ANAL_H__
#define __IPT_IPT_ANAL_H__
#include "acp_base.h"
#include "MTH/MTH_Real.h"

struct IPT_tdstEntryElement_;

ACP_tdxBool IPT_fn_bIsEntryActionValid(struct IPT_tdstEntryElement_* _hEntryElement);
ACP_tdxBool IPT_fn_bIsInvalidated(struct IPT_tdstEntryElement_* _hEntryElement);
ACP_tdxBool IPT_fn_bIsJustInvalidated(struct IPT_tdstEntryElement_* _hEntryElement);
ACP_tdxBool IPT_fn_bIsJustValidated(struct IPT_tdstEntryElement_* _hEntryElement);
ACP_tdxBool IPT_fn_bIsValidated(struct IPT_tdstEntryElement_* _hEntryElement);
MTH_tdxReal IPT_fn_xGetAnalogicValue(struct IPT_tdstEntryElement_* _hEntryElement);
void IPT_fn_vReadInput(unsigned int ulCurrentTime);

#endif
