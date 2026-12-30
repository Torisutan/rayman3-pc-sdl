#ifndef __GLI_SPECIF_PC_SURFACE_H__
#define __GLI_SPECIF_PC_SURFACE_H__

#include "GLD/GLD_Pub.h"
#include "GLI/Specif/d3d8.h"

struct GLD_stPixelFormat;
struct IDirect3DTexture8;

#define GLI_C_lSizeOfBlitTexture 512
/* ulFlags of GLI_fn_vCopySurface, DDBLT_DONOTWAIT of DirectDraw; Direct3D 8 has no use for it */
#define GLI_C_ulBlitDoNotWait 0x08000000

extern IDirect3DSurface8 *GLI_g_p_stBackBuffer;

unsigned char GLI_fn_ucCreateSurfaceForBlit(IDirect3DSurface8 **pp_stSurface, long lWidth, long lHeight, unsigned char ucBitsPerPixelWanted);
unsigned char *GLI_fn_p_ucLockSurfaceForBlit(IDirect3DSurface8 *p_stSurface);
void GLI_fn_vUnlockSurfaceForBlit(IDirect3DSurface8 *p_stSurface, unsigned char **pp_ucBuffer);
void GLI_fn_vGetPixelFormatOfSurfaceForBlit(IDirect3DSurface8 *p_stSurface, struct GLD_stPixelFormat *p_stPixelFormat);
void GLI_vCreateBlitTexture(void);
void GLI_vReleaseBlitTexture(void);
unsigned char GLI_ucCreateVideoTexture(IDirect3DTexture8 **pp_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned char ucBPP);
void GLI_vReleaseVideoTexture(IDirect3DTexture8 **pp_stTexture);
void *GLI_p_vLockVideoTexture(IDirect3DTexture8 *p_stTexture, long *p_lPitch);
void GLI_vUnlockVideoTexture(IDirect3DTexture8 *p_stTexture, void **pp_vBuffer);
void GLI_vGetPixelFormatOfVideoTexture(IDirect3DTexture8 *p_stTexture, struct GLD_stPixelFormat *p_stPixelFormat);
void GLI_vDrawVideoTexture(struct IDirect3DTexture8 *p_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulLeft, unsigned long ulTop, unsigned long ulRight, unsigned long ulBottom, unsigned long ulFlags);
void GLI_vReleaseRenderSurface(void);
void GLI_vCopy24To32BitsPerPixel(unsigned char *p_ucDst, unsigned char *p_ucSrc, long lWidth, long lHeight);
BOOL GLD_bGetFrontBuffer(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer);
BOOL GLD_bGetReducedBackBuffer(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer);
long GLI_lComputeSizeOfTexture(signed char cPixelSize, signed char cNumberOfLod, long lHeight, long lWidth);

void GLI_fn_vFreeSurfaceForBlit(IDirect3DSurface8 **pp_stSurface);
void __cdecl GLI_fn_vBlitSurfaceForBlitInBackBuffer(IDirect3DSurface8 *p_stSurface, long lWidth, long lHeight, long lLeft, long lTop, long lRight, long lBottom, long lParam);

struct GLI_tdstTexture_;
long __cdecl GLI_lGetBitsPerPixelOfFormat(D3DFORMAT eFormat);
void __cdecl GLI_vBeginRenderInTexture(void);
void __cdecl GLI_vEndRenderInTexture(void);
struct GLI_tdstTexture_ *__cdecl GLI_p_stGetRenderTexture(void);

void __cdecl GLI_fn_vCopySurface(IDirect3DSurface8 *p_stDst, RECT *p_stDstRect, IDirect3DSurface8 *p_stSrc, RECT *p_stSrcRect, unsigned long ulFlags, long lParam1, long lParam2);
unsigned char __cdecl GLI_ucIsTextureFormatSupported(D3DFORMAT eFormat);

#endif
