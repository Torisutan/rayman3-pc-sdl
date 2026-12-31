#ifndef __GLI_SPECIF_DISPMODE_H__
#define __GLI_SPECIF_DISPMODE_H__
#include "acp_base.h"

typedef struct GLI_tdstDisplayMode_ {
    ACP_tdxBool bFullScreen;
    long lWidth;
    long lHeight;
    long lBitsPerPixel;
} GLI_tdstDisplayMode;

extern GLI_tdstDisplayMode GLI_g_stDisplayMode;

long GLI_fn_lIsFullScreenMode(void);
long GLI_fn_lDisplayModeWidth(void);
long GLI_fn_lDisplayModeHeight(void);
long GLI_fn_lDisplayModeBPP(void);
void GLI_fn_vDoCompleteFadeOut(unsigned long ulNumberOfFrame);
void GLI_fn_vDoCompleteFadeIn(unsigned long ulNumberOfFrame);
void GLI_fn_vInitInstantFadeIn(unsigned int ulNumberOfFrame);

long GLI_fn_iSaveCurrentDisplayMode(void);
long GLI_fn_lGetBrightness(void);
long GLI_fn_lGetCurrentDisplayMode(void);
long GLI_fn_lGetDisplayModeDescription(long lMode, char *szName);
long GLI_fn_lGetNumberOfDisplayModes(void);
long GLI_lIsDisplayModeAvailable(long lSlot);
long GLI_fn_lRequestNewDisplayMode(long lSlot);

#endif
