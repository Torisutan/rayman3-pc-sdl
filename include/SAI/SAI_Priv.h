#ifndef __SAI_SAI_PRIV_H__
#define __SAI_SAI_PRIV_H__
#include "acp_base.h"

struct SAI_tdstInternalStructure_;
struct SAI_tdstListEntry_;

extern unsigned char g_ucSAIModuleId;

ACP_tdxBool SAI_fn_bFreeAnElementFromList(struct SAI_tdstInternalStructure_* p_stInternalStructure, void* p_stData, unsigned short eUserFlags);
ACP_tdxBool SAI_fn_bInitAllTableWhen(struct SAI_tdstInternalStructure_* p_stInternalStructure, unsigned short eUserFlags);
ACP_tdxBool SAI_fn_bInsertAnElementInList(struct SAI_tdstInternalStructure_ *p_stInternalStructure, void *p_stData, unsigned int ulSizeOfData, SAI_tdeFlags eTypeOfData, SAI_tdeFlags eUserFlags);
ACP_tdxBool SAI_fn_bRestoreAnElementFromList(struct SAI_tdstListEntry_* hListEntry);
struct SAI_tdstListEntry_* fn_hSearchAnElementInList(struct SAI_tdstInternalStructure_* p_stInternalStructure, void* p_vData, unsigned short eUserFlags);
unsigned short SAI_fn_eVerifyFlags(unsigned short eFlags);

void SAI_fn_vIsolateLevelListEntries(void);

#endif
