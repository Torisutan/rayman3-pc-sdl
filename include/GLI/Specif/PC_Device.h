#ifndef __GLI_SPECIF_PC_DEVICE_H__
#define __GLI_SPECIF_PC_DEVICE_H__

#include "GLI/Specif/d3d8.h"
#include "HDL.h"

/* what the name of a texture asks for: _reflect1, _reflect2, _heatfx */
enum {
    GLI_C_lTextureEffectNone = 0,
    GLI_C_lTextureEffectReflectionMask = 1,
    GLI_C_lTextureEffectReflection = 2,
    GLI_C_lTextureEffectHeat = 3
};

extern HWND GLI_g_hWindow;
extern IDirect3D8 *GLI_g_p_stD3D;
extern unsigned long GLI_g_ulAdapter;
extern unsigned long GLI_g_ulVertexShader;
extern unsigned char GLI_g_bDeviceHasStencil;
extern unsigned char GLI_g_bTexturesCompressed;

extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
extern char GLI_g_szSnapShotFormat[];

void GLI_vCreateDevice(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBPP);
void GLI_vCloseDevice(void);
void GLI_vClearDevice(BOOL bClearZBuffer, BOOL bClearTarget, unsigned long ulColor);
void GLI_vClearZBuffer(long lParam1, long lParam2, long lParam3, long lParam4);
void GLI_DRV_vFlipDeviceWithSyncro(void);
unsigned long GLI_ulIsObjectInTransition(ACP_tdxHandleOfObject hObject);
void GLI_vCreateVertexBuffersOfAllObjects(void);
void GLI_vFreeVertexBuffersOfAllObjects(void);
void GLI_vParseDisplayMode(char *p_szMode);
void GLI_vParseDeviceIdentifier(char *p_szIdentifier);
void GLI_vSetTnL(unsigned char ucValue);
void GLI_vSetTrilinear(unsigned char ucValue);
void GLI_vSetAdapter(unsigned long ulAdapter);
void GLI_vSetTexturesCompressed(unsigned char ucValue);
unsigned char GLI_bIsTnL(void);
BOOL GLI_bDoesSnapShotExist(char *p_szName);
void GLI_vFreeSnapShot(void);
void GLI_vDisableMipMapping(void);
void GLI_vEnd2DSpritesWithUVs(void);
void GLI_vReportD3DError(HRESULT hr);

struct GLD_tdstViewportAttributes_;
struct GLI_tdst2DUVValues_;
struct GLI_tdstMaterial_;
struct MTH3D_tdstVector_;
void GLI_vAskToTakePicture(void);
void GLI_vDisplayWorldTriangle(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *a3_stPoint, struct GLI_tdst2DUVValues_ *a3_stUV, struct GLI_tdstMaterial_ *hMaterial);
void GLI_vSaveSnapShot(char *p_szName);
BOOL GLI_bGetFrontBuffer(unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer);
BOOL GLI_bGetReducedBackBuffer(unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer);

extern long GLI_g_lDeviceIsFullScreen;
extern long GLI_g_lDeviceBPP;
extern D3DMATERIAL8 GLI_g_stD3DMaterial;
extern D3DFORMAT GLI_g_eAdapterFormat;

#endif
