#ifndef __SAI_SAI_PUB_H__
#define __SAI_SAI_PUB_H__
#include "acp_base.h"

ACP_tdxBool SAI_fn_bInitAllWhen(SAI_tdeFlags _eUserFlags);
ACP_tdxBool SAI_fn_bInsertArrayInTable(void* param0, unsigned int _ulSize, SAI_tdeFlags _eFlags);
ACP_tdxBool SAI_fn_bInsertCharInTable(void* _p_vValue, SAI_tdeFlags _eFlags);
ACP_tdxBool SAI_fn_bInsertFloatInTable(void* _p_vValue, SAI_tdeFlags _eFlags);
ACP_tdxBool SAI_fn_bInsertLongInTable(void* _p_vValue, SAI_tdeFlags _eFlags);
ACP_tdxBool SAI_fn_bInsertMTHRealInTable(void* _p_vValue, SAI_tdeFlags _eFlags);
ACP_tdxBool SAI_fn_bInsertMTHVectorInTable(void* _p_vValue, SAI_tdeFlags _eFlags);
ACP_tdxBool SAI_fn_bInsertPointerInTable(void* _p_vValue, SAI_tdeFlags _eFlags);
ACP_tdxBool SAI_fn_bRemoveValueFromTable(void* _p_vValue, SAI_tdeFlags _eFlags);
void* SAI_fn_p_vGetTableValuePointerOf(void* _p_vValue, unsigned short _eFlags);
ACP_tdxBool SAI_fn_bInsertBoolInTable(void* _p_vValue, unsigned char ucMask, unsigned short _eFlags);

#endif
