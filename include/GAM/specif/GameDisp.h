#ifndef __GAM_SPECIF_GAMEDISP_H__
#define __GAM_SPECIF_GAMEDISP_H__

struct GLD_tdstViewportAttributes_;

signed char GAM_MultiVP_fn_bWriteFrameToViewPort(unsigned char _ucIndex);
ACP_tdxBool GLD_bBeginWriteToDevice(short hDevice);
ACP_tdxBool GLD_bRequestWriteToViewport(short hDevice, short hViewport, struct GLD_tdstViewportAttributes_* p_stAttr, ACP_tdxBool* p_bWriteEnabled);

#endif
