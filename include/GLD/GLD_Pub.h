#ifndef __GLD_GLD_PUB_H__
#define __GLD_GLD_PUB_H__
#include "MTH/MTH_Real.h"

struct GLI_tdstSpecificAttributesFor3D_;

struct stPOINT {
    int x;
    int y;
};

struct stRECT {
    int left;
    int top;
    int right;
    int bottom;
};

struct GLD_tdstDeviceAttributes_ {
    unsigned int dwHeight;
    unsigned int dwWidth;
    MTH_tdxReal xPixelDimensionX;
    MTH_tdxReal xPixelDimensionY;
    char *p_cVirtualScreen;
    int lPitch;
    int p_sZBuffer;
    unsigned int dwFullScreenModeX;
    unsigned int dwFullScreenModeY;
    unsigned int dwFullScreenModeBpp;
    int bFullScreen;
    struct stPOINT pClientOnPrimary;
    struct stRECT rtClientRect;
    struct stRECT rtWindowRect;
};

struct GLD_tdstViewportAttributes_ {
    unsigned int dwInitialHeight;
    unsigned int dwInitialWidth;
    unsigned int dwHeight;
    unsigned int dwWidth;
    unsigned int dwTopInPix;
    unsigned int dwBottomInPix;
    unsigned int dwLeftInPix;
    unsigned int dwRightInPix;
    unsigned int dwTopInPixForClip;
    unsigned int dwBottomInPixForClip;
    unsigned int dwLeftInPixForClip;
    unsigned int dwRightInPixForClip;
    unsigned int dwWidthInPercent;
    unsigned int dwHeightInPercent;
    unsigned int dwClipTopInPix;
    unsigned int dwClipBottomInPix;
    unsigned int dwClipLeftInPix;
    unsigned int dwClipRightInPix;
    unsigned int dwClipTopInPerMille;
    unsigned int dwClipBottomInPerMille;
    unsigned int dwClipLeftInPerMille;
    unsigned int dwClipRightInPerMille;
    int iOffsetPosX;
    int iOffsetPosY;
    char *p_cVirtualScreen;
    int lPitch;
    void *p_vSpecificToXD;
    short hDevice;
    short hViewport;
};

ACP_tdxBool GLD_bWriteToViewportFinished(short hDevice, short hVP);
ACP_tdxBool GLD_bCreateViewport(short, struct GLD_tdstViewportAttributes_*, short*);
ACP_tdxBool GLD_bGetDeviceAttributes(short hDev, struct GLD_tdstDeviceAttributes_* p_stAttrib);
ACP_tdxBool GLD_bGiveSpecificAttributesToViewport(short hDev, short hVP, struct GLI_tdstSpecificAttributesFor3D_* p_stAttrib);
ACP_tdxBool GLD_bSetViewportPosition(short hDev, short hVP, struct GLD_tdstViewportAttributes_* p_stAttrib);
ACP_tdxBool GLD_bEndWriteToDevice(short hDevice, struct GLD_tdstViewportAttributes_* p_stAttr);

typedef short GLD_tdhDevice;
typedef short GLD_tdhViewport;

ACP_tdxBool GLD_bDeleteDevice(short hDev);

#endif
