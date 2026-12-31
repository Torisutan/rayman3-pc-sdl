#ifndef __GAM_COLLISIO_H__
#define __GAM_COLLISIO_H__

#include "HDL.h"
#include "MTH/MTH_Real.h"
#include <math.h>

struct COL_tdstCollideObject_;
struct DNM_stMecObstacle;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;

struct GEO_tdstGeometricObject_;

void COL_fn_vNewStaticCollisionForCharacter(HIE_tdxHandleToSuperObject _hCharacter, HIE_tdxHandleToSuperObject _hSector, struct MAT_tdstTransformation_* _p_stStartMatrix, struct MAT_tdstTransformation_* _p_stEndMatrix);
void COL_fn_vStaticCollisionWithPartOfTreeForSector(struct HIE_tdstSuperObject_ *_p_stEngineObj, struct HIE_tdstSuperObject_ *_p_stSuperObj, struct COL_tdstCollideObject_ *_p_stDynamicGeoColl, struct MAT_tdstTransformation_ *_p_stStartMatrix, struct MAT_tdstTransformation_ *_p_stEndMatrix);
void fn_vNewTestStaticCollideFor2Characters(HIE_tdxHandleToSuperObject hCharacter, struct COL_tdstCollideObject_* _hDynamicZdm, HIE_tdxHandleToSuperObject hStaticCharacter, struct MAT_tdstTransformation_* p_stStartMatrix, struct MAT_tdstTransformation_* p_stEndMatrix);
int COL_lHaveITakeSThgIntoTheMug(struct DNM_stMecObstacle* _a_stResultObstacle, struct HIE_tdstSuperObject_* _p_stSupObj, struct MAT_tdstTransformation_* _p_stStartPosition, struct MAT_tdstTransformation_* _p_stEndPosition);

static __inline MTH_tdxReal MTH3D_M_xNorm3(MTH_tdxReal xX, MTH_tdxReal xY, MTH_tdxReal xZ)
{
    MTH_tdxReal xResult;
    xResult = xX * xX + xY * xY + xZ * xZ; xResult = (float)sqrt((double)(xResult));
    return xResult;
}

#endif
