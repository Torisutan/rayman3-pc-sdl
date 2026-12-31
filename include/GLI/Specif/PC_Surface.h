#ifndef __GLI_SPECIF_PC_SURFACE_H__
#define __GLI_SPECIF_PC_SURFACE_H__

#include "GLD/GLD_Pub.h"
#include "GLI/Specif/d3d8.h"

struct GLD_stPixelFormat;
struct GLI_tdstDriverTexture_;
struct GLI_tdstPicture_;

#define GLI_C_lSizeOfBlitTexture 512

extern IDirect3DSurface8 *GLI_g_p_stBackBuffer;

/* 16 bits per pixel or 32; black */
struct GLI_tdstPicture_ *GLI_fn_p_stCreatePicture(unsigned long ulWidth, unsigned long ulHeight, unsigned char ucBitsPerPixelWanted);
void GLI_fn_vFreePicture(struct GLI_tdstPicture_ **pp_stPicture);
void GLI_fn_vGetPixelFormatOfPicture(const struct GLI_tdstPicture_ *p_stPicture, struct GLD_stPixelFormat *p_stPixelFormat);
void GLI_vCreateBlitTexture(void);
void GLI_vReleaseBlitTexture(void);
unsigned char GLI_ucCreateVideoTexture(struct GLI_tdstDriverTexture_ **pp_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned char ucBPP);
void GLI_vReleaseVideoTexture(struct GLI_tdstDriverTexture_ **pp_stTexture);
void *GLI_p_vLockVideoTexture(struct GLI_tdstDriverTexture_ *p_stTexture, long *p_lPitch);
void GLI_vUnlockVideoTexture(struct GLI_tdstDriverTexture_ *p_stTexture, void **pp_vBuffer);
void GLI_vDrawVideoTexture(struct GLI_tdstDriverTexture_ *p_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulLeft, unsigned long ulTop, unsigned long ulRight, unsigned long ulBottom, unsigned long ulFlags);
void GLI_vReleaseRenderSurface(void);
void GLI_vCopy24To32BitsPerPixel(unsigned char *p_ucDst, unsigned char *p_ucSrc, long lWidth, long lHeight);
BOOL GLD_bGetFrontBuffer(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer);
BOOL GLD_bGetReducedBackBuffer(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer);
long GLI_lComputeSizeOfTexture(signed char cPixelSize, signed char cNumberOfLod, long lHeight, long lWidth);


struct GLI_tdstTexture_;
long __cdecl GLI_lGetBitsPerPixelOfFormat(D3DFORMAT eFormat);
void __cdecl GLI_vBeginRenderInTexture(void);
void __cdecl GLI_vEndRenderInTexture(void);
struct GLI_tdstTexture_ *__cdecl GLI_p_stGetRenderTexture(void);


#endif
