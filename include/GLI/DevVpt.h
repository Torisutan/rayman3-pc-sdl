#ifndef __GLI_DEVVPT_H__
#define __GLI_DEVVPT_H__

#include "acp_base.h"
#include "GLD/GLD_Pu1.h"
#include "GLD/GLD_Pub.h"
struct GLD_stDevice;
struct GLD_tdstViewportAttributes_;

#define C_NB_MAX_VPT_IN_DEV         16

struct GLD_stViewport
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;
    int                                 bIsLocked;
};

struct GLD_stDevice
{
    struct GLD_tdstDeviceAttributes_ stDevAttrib;
    struct GLD_stViewport           *pstViewports[ C_NB_MAX_VPT_IN_DEV ];
    int                              lWriteInProgress;
    unsigned int                    a7_dwPCReserved[7];
};

void __cdecl GLD_PC_fn_vRestartFrameTimer(void);
struct GLD_stDevice * __cdecl GLD_pGetDevice(short hDev);
void GLD_vActivateViewport(struct GLD_tdstViewportAttributes_ *pstViewAttrib);

struct GLD_tdstDeviceAttributes_;
/* GLD_bClearViewportWithChoice */
#define GLD_C_sClearPicture 1
#define GLD_C_sClearZBuffer 2

ACP_tdxBool GLD_bFlipDeviceWithSynchro(short hDev, enum GLD_tdeSynchro_ eSynchro);
ACP_tdxBool GLD_bIsDeviceHandleValid(short hDev);
ACP_tdxBool GLD_bClearDevice(short hDev);
void GLD_fn_vChangeSizeOfDevice(short hDev, unsigned int ulWidth, unsigned int ulHeight);      /* with its viewports and their cameras */
ACP_tdxBool GLD_bCreateDevice(struct GLD_tdstDeviceAttributes_ *pstDevAttrib, short *p_hDev);

#endif
