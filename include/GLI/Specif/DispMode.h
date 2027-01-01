#ifndef __GLI_SPECIF_DISPMODE_H__
#define __GLI_SPECIF_DISPMODE_H__
#include "acp_base.h"

typedef struct GLI_tdstDisplayMode_ {
    ACP_tdxBool bFullScreen;
    int lWidth;
    int lHeight;
    int lBitsPerPixel;
} GLI_tdstDisplayMode;

extern GLI_tdstDisplayMode GLI_g_stDisplayMode;

int GLI_fn_lIsFullScreenMode(void);
int GLI_fn_lDisplayModeWidth(void);
int GLI_fn_lDisplayModeHeight(void);
int GLI_fn_lDisplayModeBPP(void);
void GLI_fn_vDoCompleteFadeOut(unsigned int ulNumberOfFrame);
void GLI_fn_vDoCompleteFadeIn(unsigned int ulNumberOfFrame);
void GLI_fn_vInitInstantFadeIn(unsigned int ulNumberOfFrame);

int GLI_fn_iSaveCurrentDisplayMode(void);
int GLI_fn_lGetBrightness(void);
int GLI_fn_lGetCurrentDisplayMode(void);
int GLI_fn_lGetDisplayModeDescription(int lMode, char *szName);
int GLI_fn_lGetNumberOfDisplayModes(void);
int GLI_lIsDisplayModeAvailable(int lSlot);
int GLI_fn_lRequestNewDisplayMode(int lSlot);

#endif
