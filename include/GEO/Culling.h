#ifndef __GEO_CULLING_H__
#define __GEO_CULLING_H__

#include "MTH/MTH3d.h"

struct GLD_tdstViewportAttributes_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

extern MTH_tdxReal GEO_g_xOoZFarTransparencyZone;
extern MTH_tdxReal GEO_g_xZFar;
extern MTH_tdxReal GEO_g_xZFarTransparencyLevel;
extern MTH_tdxReal GEO_g_xZFarTransparencyZone;
extern struct MTH3D_tdstVector_ gs_stCameraPosInGlobal;

void GEO_fn_vComputeCameraParametersForCulling(struct GLD_tdstViewportAttributes_* p_stVpt, MTH_tdxReal _xZFar);
long GEO_lCullingBox(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stMin, struct MTH3D_tdstVector_ *p_stMax, long _lCullingResult);
void GEO_vSetZFar(MTH_tdxReal _xZ);
void GEO_vSetZFarTransparencyZone(MTH_tdxReal _xZ);
MTH_tdxReal GEO_xGetZFarTransparencyLevel(void);
MTH_tdxReal GEO_xGetZFarTransparencyZone(void);
void GEO_xReinitZFarTransparencyLevel(void);
MTH_tdxReal GEO_xGetZFar(void);
int GEO_lCullingSphere(struct GLD_tdstViewportAttributes_* p_stVpt, struct MTH3D_tdstVector_* p_stSphereCenter, MTH_tdxReal xRadius, struct MAT_tdstTransformation_* p_stMatrix, int _lCullingResult);

#define GEO_C_lCullingDown			0x08
#define GEO_C_lCullingFar				0x20
#define GEO_C_lCullingIn				0x7f
#define GEO_C_lCullingIntersect	0x40
#define GEO_C_lCullingLeft			0x01
#define GEO_C_lCullingNear			0x10
#define GEO_C_lCullingOut				0x00
#define GEO_C_lCullingRight			0x02
#define GEO_C_lCullingUp				0x04

long GEO_lCullingSphereNoMMM( struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stShereCenter, MTH_tdxReal xRadius, struct MAT_tdstTransformation_ *p_stMatrix, long _lCullingresult);

void GEO_vCreateCullingMaterial(void);

#endif
