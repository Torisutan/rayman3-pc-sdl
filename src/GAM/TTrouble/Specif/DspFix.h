#ifndef __GAM_TTROUBLE_SPECIF_DSPFIX_H__
#define __GAM_TTROUBLE_SPECIF_DSPFIX_H__
#include "acp_base.h"

struct tdstDisplayVignetteDuringPlaying_ {
    ACP_tdxBool bAskToDisplayVignette;
    char szName[256];
};

extern struct tdstDisplayVignetteDuringPlaying_ g_stDisplayVignetteDuringPlaying;

void fn_vDisplayFix(unsigned char ucIndex);
void fn_vAskToDisplayVignette(char *_szName);

#endif
