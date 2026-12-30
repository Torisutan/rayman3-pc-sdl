#ifndef __VIG_SPECIF_PC_VIGNETTE_H__
#define __VIG_SPECIF_PC_VIGNETTE_H__

struct GLI_PC_stProgressUi
{
    char                szName[0x208];
    unsigned char       ucBitsPerPixel;
    struct IDirect3DSurface8 *p_stSurface;
    unsigned char      *p_ucBuffer;
    long                lBufferDimC;
    long                lBufferDim8;
    unsigned char       ucProgressBarEnabled;
    unsigned long       ulProgressBarDivisor;
    unsigned long       ulProgressBarAccum;
    unsigned long       ulProgressBarLastPos;
    unsigned long       ulProgressBarCurPos;
    unsigned long       ulBarXStart;
    unsigned long       ulBarYStart;
    unsigned long       ulBarXEnd;
    unsigned long       ulBarYEnd;
    float               a_xBorderBlend[4];
    float               a_xBackgroundBlend[4];
    float               a_xCornerBlend[4][4];
};

extern struct GLI_PC_stProgressUi VIG_g_stActualVignette;

void VIG_fn_vDisplayVignette(unsigned char bFade);
void VIG_fn_vRefreshBarToVignette(unsigned long old_progress, unsigned long new_progress);
void VIG_fn_vSetPointToMemoryBuffer(long lX, long lY, float *a_xColor);
void VIG_fn_vAddBarToVignette(void);
void VIG_fn_vFreeVignette(void);
void VIG_fn_vOpenBigFileVignette(char *p_szArchivePath);
void VIG_fn_vCloseBigFileVignette(void);
void VIG_fn_vRefreshActualVignette(void);
void GLI_RefreshUiSurfaceUnsynchronized(void);
void VIG_fn_vAddToProgressBar(long lIncrement);
void VIG_fn_vLoadVignetteInStructure(char *p_szName);

void __cdecl GLI_PC_fn_vSetOverlayDevice(unsigned short p_uArg1, unsigned short p_uArg2, void *h_pGdiHandle);
void VIG_fn_vFirstInit(void);
void __cdecl VIG_fn_vInitVignette(void);

#endif
