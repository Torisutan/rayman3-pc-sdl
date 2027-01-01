#ifndef __VIG_SPECIF_PC_VIGNETTE_H__
#define __VIG_SPECIF_PC_VIGNETTE_H__
#include "acp_base.h"
#include "MTH/MTH_Real.h"

struct GLI_PC_stProgressUi
{
    char                szName[0x208];
    unsigned char       ucBitsPerPixel;
    struct GLI_tdstPicture_ *p_stPicture;
    unsigned char      *p_ucBuffer;
    int                lBufferDimC;
    int                lBufferDim8;
    unsigned char       ucProgressBarEnabled;
    unsigned int       ulProgressBarDivisor;
    unsigned int       ulProgressBarAccum;
    unsigned int       ulProgressBarLastPos;
    unsigned int       ulProgressBarCurPos;
    unsigned int       ulBarXStart;
    unsigned int       ulBarYStart;
    unsigned int       ulBarXEnd;
    unsigned int       ulBarYEnd;
    MTH_tdxReal               a_xBorderBlend[4];
    MTH_tdxReal               a_xBackgroundBlend[4];
    MTH_tdxReal               a_xCornerBlend[4][4];
};

extern struct GLI_PC_stProgressUi VIG_g_stActualVignette;

void VIG_fn_vDisplayVignette(ACP_tdxBool bFade);
void VIG_fn_vRefreshBarToVignette(unsigned int old_progress, unsigned int new_progress);
void VIG_fn_vSetPointToMemoryBuffer(int lX, int lY, MTH_tdxReal *a_xColor);
void VIG_fn_vAddBarToVignette(void);
void VIG_fn_vFreeVignette(void);
void VIG_fn_vOpenBigFileVignette(char *p_szArchivePath);
void VIG_fn_vCloseBigFileVignette(void);
void VIG_fn_vRefreshActualVignette(void);
void GLI_RefreshUiSurfaceUnsynchronized(void);
void VIG_fn_vAddToProgressBar(int lIncrement);
void VIG_fn_vLoadVignetteInStructure(char *p_szName);

void __cdecl GLI_PC_fn_vSetOverlayDevice(unsigned short p_uArg1, unsigned short p_uArg2, void *h_pGdiHandle);
void VIG_fn_vFirstInit(void);
void __cdecl VIG_fn_vInitVignette(void);

#endif
