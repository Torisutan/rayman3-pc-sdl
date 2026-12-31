#ifndef __IPT_P5_IPT_SCPT_H__
#define __IPT_P5_IPT_SCPT_H__
#include "HDL.h"

extern unsigned char g_ucIPTModuleId;

IPT_tdxHandleToKeyWordElement IPT_fn_hAllocKeyWord(void);

char* IPT_fn_p_szGetNameOfKeyName(unsigned short uwKeyCode, unsigned char ucFrenchOrAmerican);

struct IPT_tdstEntryElement_;
IPT_tdxHandleToEntryElement IPT_fn_hGetEntryActionHandle(char *_szKeyActionName);

#endif
