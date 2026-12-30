#ifndef __IPT_P5_IPT_SCPT_H__
#define __IPT_P5_IPT_SCPT_H__

extern unsigned char g_ucIPTModuleId;

struct IPT_tdstKeyWordElement_* IPT_fn_hAllocKeyWord(void);

char* IPT_fn_p_szGetNameOfKeyName(unsigned short uwKeyCode, unsigned char ucFrenchOrAmerican);

struct IPT_tdstEntryElement_;
struct IPT_tdstEntryElement_* IPT_fn_hGetEntryActionHandle(char *_szKeyActionName);

#endif
