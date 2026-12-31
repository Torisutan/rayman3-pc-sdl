#ifndef __GEO_GEOBDVOL_H__
#define __GEO_GEOBDVOL_H__

#include "HDL.h"
#include "MTH/MTH3d.h"

struct MTH3D_tdstVector_;

struct GEO_tdstGeometricObject_;

struct GEO_tdstBoundingSphere_
{
	struct MTH3D_tdstVector_	stCenterPoint;
	MTH_tdxReal			xRadius;
};

void GEO_fn_vAddObjectToSphere(struct GEO_tdstGeometricObject_ *p_stObj, struct MTH3D_tdstVector_ *p_stCenter, MTH_tdxReal *p_xRadius);
void GEO_fn_vComputeBoundingSphereOfTwoSpheres(struct MTH3D_tdstVector_* _p_stReturnedSphereCenter, MTH_tdxReal * _p_xReturnedSphereRadius, struct MTH3D_tdstVector_* _p_stFirstSphereCenter, MTH_tdxReal _xFirstSphereRadius, struct MTH3D_tdstVector_* _p_stSecondSphereCenter, MTH_tdxReal _xSecondSphereRadius);

void GEO_xGrowSphereWithPoint( struct MTH3D_tdstVector_ *p_stOutCenter, MTH_tdxReal *p_xOutRadius, struct MTH3D_tdstVector_ *p_stInCenter, MTH_tdxReal xInRadius, struct MTH3D_tdstVector_ *p_stPoint);
void GEO_xMergeSpheres( struct MTH3D_tdstVector_ *p_stOutCenter, MTH_tdxReal *p_xOutRadius, struct MTH3D_tdstVector_ *p_stCenterA, MTH_tdxReal xRadiusA, struct MTH3D_tdstVector_ *p_stCenterB, MTH_tdxReal xRadiusB);

#endif
