#ifndef __GLI_SPECIF_PC_DEVICE_H__
#define __GLI_SPECIF_PC_DEVICE_H__

#include "GLI/Specif/GLI_Drivers.h"
#include "HDL.h"

/* what the name of a texture asks for: _reflect1, _reflect2, _heatfx */
enum {
    GLI_C_lTextureEffectNone = 0,
    GLI_C_lTextureEffectReflectionMask = 1,
    GLI_C_lTextureEffectReflection = 2,
    GLI_C_lTextureEffectHeat = 3
};

extern unsigned int GLI_g_ulAdapter;
extern unsigned int GLI_g_ulVertexShader;
extern ACP_tdxBool GLI_g_bDeviceHasStencil;
extern ACP_tdxBool GLI_g_bTexturesCompressed;

extern char GLI_g_szSnapShotFormat[];

void GLI_vCreateDevice(int bFullScreen, unsigned int ulWidth, unsigned int ulHeight, unsigned int ulBPP);
void GLI_vCloseDevice(void);
void GLI_vClearDevice(ACP_tdxBool bClearZBuffer, ACP_tdxBool bClearTarget, unsigned int ulColor);
void GLI_vClearZBuffer(int lParam1, int lParam2, int lParam3, int lParam4);
void GLI_DRV_vFlipDeviceWithSyncro(void);
unsigned int GLI_ulIsObjectInTransition(ACP_tdxHandleOfObject hObject);
void GLI_vCreateVertexBuffersOfAllObjects(void);
void GLI_vFreeVertexBuffersOfAllObjects(void);
void GLI_vParseDisplayMode(char *p_szMode);
void GLI_vSetTnL(unsigned char ucValue);
void GLI_vSetTrilinear(unsigned char ucValue);
void GLI_vSetAdapter(unsigned int ulAdapter);
void GLI_vSetTexturesCompressed(unsigned char ucValue);
ACP_tdxBool GLI_bIsTnL(void);
ACP_tdxBool GLI_bDoesSnapShotExist(char *p_szName);
void GLI_vFreeSnapShot(void);
void GLI_vDisableMipMapping(void);
void GLI_vEnd2DSpritesWithUVs(void);

struct GLD_tdstViewportAttributes_;
struct GLI_tdst2DUVValues_;
struct GLI_tdstMaterial_;
struct MTH3D_tdstVector_;
void GLI_vAskToTakePicture(void);
void GLI_vDisplayWorldTriangle(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *a3_stPoint, struct GLI_tdst2DUVValues_ *a3_stUV, ACP_tdxHandleOfMaterial hMaterial);
void GLI_vSaveSnapShot(char *p_szName);
ACP_tdxBool GLI_bGetFrontBuffer(unsigned int ulWidth, unsigned int ulHeight, unsigned char *p_ucBuffer);
ACP_tdxBool GLI_bGetReducedBackBuffer(unsigned int ulWidth, unsigned int ulHeight, unsigned char *p_ucBuffer);

extern int GLI_g_lDeviceIsFullScreen;
extern int GLI_g_lDeviceBPP;
extern struct GLI_tdstDriverMaterial_ GLI_g_stDriverMaterial;

#endif
