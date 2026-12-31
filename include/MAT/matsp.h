#ifndef __MAT_MATSP_H__
#define __MAT_MATSP_H__
#include "HDL.h"
#include "acp_base.h"
#include "MTH/MTH_Real.h"

struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;
struct MTH4D_tdstMatrix_;
struct MTH4D_tdstVector_;

enum MAT_tdeTranformationType_ {
    MAT_eTransform_Uninitialized = 0,
    MAT_eTransform_Identity = 1,
    MAT_eTransform_Translation = 2,
    MAT_eTransform_Zoom = 3,
    MAT_eTransform_Scale = 4,
    MAT_eTransform_Rotation = 5,
    MAT_eTransform_RotationZoom = 6,
    MAT_eTransform_RotationScale = 7,
    MAT_eTransform_ComplexRotationScale = 8,
    MAT_eTransform_Undefined = 9,
};

#define MTH_ABS_IN_PLACE(_value) _value = (float)fabs((double)(_value));
#define MAT_COPY_VECTOR(_stDest, _stSource) (*(struct MAT_v4*)&(_stDest) = *(struct MAT_v4*)&(_stSource))

struct MAT_v4 { float a, b, c, d; };

ACP_tdxBool MAT_fn_bAreEquivalent(POS_tdxHandleToPosition _hTransform1, POS_tdxHandleToPosition _hTransform2);
ACP_tdxBool MAT_fn_bAreEquivalentWithEps(POS_tdxHandleToPosition _hTransform1, POS_tdxHandleToPosition _hTransform2, MTH_tdxReal _xEps);
void MAT_fn_vApplyOnVector(struct MTH3D_tdstVector_* _p_stDest, POS_tdxHandleToPosition _hTransform, struct MTH3D_tdstVector_* _p_stSource);
void MAT_fn_vCompose(POS_tdxHandleToPosition _hDest, POS_tdxHandleToPosition _hA, POS_tdxHandleToPosition _hB);
void MAT_fn_vComposeWithoutTranslation(POS_tdxHandleToPosition _hDest, POS_tdxHandleToPosition _hA, POS_tdxHandleToPosition _hB);
void MAT_fn_vFastInvert(POS_tdxHandleToPosition _hDest, POS_tdxHandleToPosition _hSource);
void MAT_fn_vInitTransformationAndType(POS_tdxHandleToPosition _hTransform, enum MAT_tdeTranformationType_ _eType, struct MTH3D_tdstVector_* _p_stI, struct MTH3D_tdstVector_* _p_stJ, struct MTH3D_tdstVector_* _p_stK, struct MTH3D_tdstVector_* _p_stTranslation);
void MAT_fn_vInitTransformationWithNonDiagonalScale(POS_tdxHandleToPosition _hTransform, struct MTH3D_tdstVector_* _p_stScale, struct MTH4D_tdstVector_* _p_stQuat);
void MAT_fn_vInvert(POS_tdxHandleToPosition _hDest, POS_tdxHandleToPosition _hSource);
void MAT_fn_vMulScaleTranspose(struct MTH4D_tdstMatrix_* _p_stDest, struct MTH4D_tdstMatrix_* _p_stSrc, struct MTH4D_tdstVector_* _p_stScale);
void MAT_fn_vRotateVector(struct MTH3D_tdstVector_* _p_stDest, POS_tdxHandleToPosition _hTransform, struct MTH3D_tdstVector_* _p_stSource);
void MAT_fn_vTranslate(POS_tdxHandleToPosition _hTransform, struct MTH3D_tdstVector_* _p_stTranslation);
void MTH4D_fn_vInvertRotationMatrix2(struct MTH4D_tdstMatrix_* _p_stDest, struct MTH4D_tdstMatrix_* _p_stSource);
void MTH4D_fn_vMulMatrixVertexWithoutBuffer(struct MTH4D_tdstVector_* _p_stResult,
                                            struct MTH4D_tdstMatrix_* _p_stMatrix,
                                            struct MTH4D_tdstVector_* _p_stVector);
void MTH4D_fn_vSetIdentityMatrix(struct MTH4D_tdstMatrix_* _p_stMatrix);

#define MAT_M_bTransformHasScale(_hTransform) \
	((_hTransform)->eType == MAT_eTransform_Scale || (_hTransform)->eType == MAT_eTransform_Zoom || \
	 (_hTransform)->eType == MAT_eTransform_RotationScale || (_hTransform)->eType == MAT_eTransform_RotationZoom || \
	 (_hTransform)->eType == MAT_eTransform_ComplexRotationScale)

__inline MTH_tdxReal MTH_xMulSubMul(float _a, float _b, float _c, float _d)
{
    float _r;
    _r = _a * _b - _c * _d;
    return _r;
}

struct MTH3D_tdstMatrix_;
void MAT_fn_vSetTransformation(POS_tdxHandleToPosition _hTransform, struct MTH3D_tdstMatrix_* _p_stMatrix, struct MTH3D_tdstVector_* _p_stTranslation);

#endif
