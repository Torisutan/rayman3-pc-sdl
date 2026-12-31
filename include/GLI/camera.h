#ifndef __GLI_CAMERA_H__
#define __GLI_CAMERA_H__

#include "acp_base.h"
#include "GLI/vertex.h"
#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"

struct GLD_tdstViewportAttributes_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

struct GLI_tdstCamera_ {
    int lCameraMode;
    struct MAT_tdstTransformation_ stMatrix;
    MTH_tdxReal xAlphaX;
    MTH_tdxReal xAlphaY;
    MTH_tdxReal xNear;
    MTH_tdxReal xFar;
    MTH_tdxReal xScreen;
    struct GLI_tdst2DVertex_ stScale;
    struct GLI_tdst2DVertex_ stTrans;
    MTH_tdxReal xXProjectionRatio;
    MTH_tdxReal xYProjectionRatio;
    struct MTH3D_tdstVector_ stNormPlaneLeft;
    MTH_tdxReal xDistPlaneLeft;
    struct MTH3D_tdstVector_ stNormPlaneRight;
    MTH_tdxReal xDistPlaneRight;
    struct MTH3D_tdstVector_ stNormPlaneUp;
    MTH_tdxReal xDistPlaneUp;
    struct MTH3D_tdstVector_ stNormPlaneDown;
    MTH_tdxReal xDistPlaneDown;
    MTH_tdxReal xRatio;
    unsigned char ucCameraTransparency;
    MTH_tdxReal xTranspDist;
    ACP_tdxBool bCameraIsMirrored;
};

void GLI_vGet3DVertexFromScreenPos(struct GLD_tdstViewportAttributes_* p_stVpt, struct MTH3D_tdstVector_* p_stPos3D, MTH_tdxReal xRatioX, MTH_tdxReal xRatioY, MTH_tdxReal xSize);
void GLI_xAdjustCameraToViewport(short hDev, short hVP, struct GLI_tdstCamera_* p_stCamera);
void GLI_xCreateCamera(struct GLI_tdstCamera_** p_stCam, int lSize);
void GLI_xGetCameraMatrix(struct GLI_tdstCamera_* pCam, struct MAT_tdstTransformation_* pMat);
void GLI_xGetViewportCamera(short hDev, short hVP, struct GLI_tdstCamera_** p_stCamera);
void GLI_xSetCameraAspectAndRatio(struct GLI_tdstCamera_* p_stCam, float fAspect, float fRatio);
void GLI_xSetCameraMatrix(struct GLI_tdstCamera_* pCam, struct MAT_tdstTransformation_* pMat);
void GLI_xSetCameraNearFar(struct GLI_tdstCamera_* p_stCam, float fNear, float fFar);
void GLI_xSetCameraRatio(struct GLI_tdstCamera_* p_stCamera, float fRatio);
void GLI_xSetViewportCamera(short hDev, short hVP, struct GLI_tdstCamera_* p_stCamera);
void GLI_xGetCameraAspectAndRatio(struct GLI_tdstCamera_* p_stCam, MTH_tdxReal * p_xAlphaX, MTH_tdxReal * p_xRatio);

#define GLI_C_lIsoCamWithDistorsion     100
#define GLI_C_lIsoCamWithoutDistorsion  101
#define GLI_C_lPersCamWithDistorsion    102
#define GLI_C_lPersCamWithoutDistorsion 103

struct GLD_tdstDeviceAttributes_;
ACP_tdxBool GLI_vAdjustCameraToMirror( ACP_tdxHandleOfObject hHandleOfGometricMirror, struct MAT_tdstTransformation_ * hGlobalMatrixOfMirror, struct MAT_tdstTransformation_ * hGlobalMatrixOfCamera, struct GLI_tdstCamera_ *pstCamera, struct GLD_tdstViewportAttributes_ *p_stVpt, long lDrawModeMask);
void GLI_vCopyCamera( struct GLI_tdstCamera_ *p_stCamDest ,struct GLI_tdstCamera_ *p_stCamSource );
void GLI_xAdjustCameraToViewport2( struct GLD_tdstDeviceAttributes_ *p_stDev, struct GLD_tdstViewportAttributes_ *p_stVpt, struct GLI_tdstCamera_ *p_stCam );

#endif
