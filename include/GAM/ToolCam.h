#ifndef __GAM_TOOLCAM_H__
#define __GAM_TOOLCAM_H__

#include "HDL.h"
#include "acp_base.h"

struct GLI_tdstCamera_;
struct HIE_tdstSuperObject_;
struct LST2_tdstAnchorTotdxHandleToNodeCameraDyn;

struct tdstNodeCamera_ {
    struct HIE_tdstSuperObject_* p_stSuperObjectCamera;
    tdxHandleToNodeCamera hNextBrotherDyn;
    tdxHandleToNodeCamera hPrevBrotherDyn;
    struct LST2_tdstAnchorTotdxHandleToNodeCameraDyn* hFatherDyn;
};

struct tdstViewportManagement_ {
    HIE_tdxHandleToSuperObject hCamera;
    HIE_tdxHandleToSuperObject hTempCamera;
    struct GLI_tdstCamera_* p_stCamera;
    ACP_tdxBool bValid;
};

void GLI_fn_vSetCameraMirrorMode(struct GLI_tdstCamera_* p_stCam, ACP_tdxBool _bMirrorMode);
ACP_tdxBool CAM_fn_bSuperObjectIsACamera(HIE_tdxHandleToSuperObject _h_SprObj);
void CAM_fn_vActualizeAViewport(long _lViewport);
void CAM_fn_vAssignCameraToAViewport(long _lViewportNumber, void *_hCamera);
void CAM_fn_vCameraManagement(void);
void CAM_fn_vInitCameras(void);
void CAM_fn_vReInitCameras(void);
void CAM_vDisplayInfo(void);
HIE_tdxHandleToSuperObject fn_hGetDebugCamera(int index);
unsigned char fn_ucToTableElement(int _n);
HIE_tdxHandleToSuperObject CAM_fn_hGetActiveCamera(long _lViewportNumber);

#define CAM_Nb_Viewport	2

#endif
