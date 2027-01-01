#ifndef __GLI_PIXFMT_H__
#define __GLI_PIXFMT_H__

#include "acp_base.h"

struct GLD_stPixelFormat
{
    ACP_tdxIndex  xFormatNumber;
    ACP_tdxBool   bAlpha;
    int          lPixelNbBits;
    unsigned int ulPixelMask;
    int          lPixelNbBytes;
    int          lRedNbBits;
    int          lRedShift;
    unsigned int ulRedMask;
    int          lGreenNbBits;
    int          lGreenShift;
    unsigned int ulGreenMask;
    int          lBlueNbBits;
    int          lBlueShift;
    unsigned int ulBlueMask;
    int          lAlphaNbBits;
    int          lAlphaShift;
    unsigned int ulAlphaMask;
};

ACP_tdxBool __cdecl GLD_bGetPixelFormatOfDevice(struct GLD_stPixelFormat* p_stDstPixelFormat, short hDev, short hVP);

void __cdecl GLD_vBitmapConvert16bPixelFormat(struct GLD_stPixelFormat* p_stDstPixelFormat, struct GLD_stPixelFormat* p_stSrcPixelFormat, unsigned short *p_usBuffer, int lBufferSize);
void __cdecl GLD_vBitmapConvert24bTo16bPixelFormat(unsigned short *p_usDstBuffer, unsigned char *p_ucSrcBuffer, int lWidth, int lHeight);
void GLD_vSetDefinedPixelFormat( struct GLD_stPixelFormat* p_stPixelFormat, ACP_tdxIndex xPixelFormatNumber );

#endif
