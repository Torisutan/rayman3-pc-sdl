#ifndef __POS_POSPROTO_H__
#define __POS_POSPROTO_H__

#include <string.h>

#include "GAM/Actions/cineinfo.h"
#include "MAT/matsprot.h"
#include "MTH/MTH_dble.h"
#include "MTH/MTH_fopt.h"

void POS_fn_vInvertMatrix(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hSource);
#define M_CheckPointer(a)

static __inline struct MTH3D_tdstVector_ *POS_fn_p_stGetTranslationVector(struct MAT_tdstTransformation_* _hMatrix)
{
	return (struct MTH3D_tdstVector_ *)&_hMatrix->stTransformMatrix.stCol_3;
}

static __inline
void POS_fn_vCopyMatrix (struct MAT_tdstTransformation_* _hDst, struct MAT_tdstTransformation_* _hSrc)
{
	M_CheckPointer(_hDst);
	M_CheckPointer(_hSrc);
	memcpy (_hDst , _hSrc , sizeof (struct MAT_tdstTransformation_));
}

static __inline void POS_fn_vGetTranslationVector(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stTrs)
{
	struct MTH3D_tdstVector_ *p_stColumn = POS_fn_p_stGetTranslationVector(_hMatrix);
	MTH3D_M_vCopyVector(_p_stTrs, p_stColumn);
}

static __inline struct MTH3D_tdstVector_ *POS_fn_vGetTranslationVectorReadOnly(struct MAT_tdstTransformation_* _hMatrix)
{
	return (struct MTH3D_tdstVector_ *)&_hMatrix->stTransformMatrix.stCol_3;
}

static __inline void POS_fn_vSetTranslationVector(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stTrs)
{
	struct MTH4D_tdstVector_ *p_stColumn = (struct MTH4D_tdstVector_ *)POS_fn_p_stGetTranslationVector(_hMatrix);
	if (_hMatrix->eType == MAT_eTransform_Identity)
		_hMatrix->eType = MAT_eTransform_Translation;
	MTH3D_M_vCopyVector((struct MTH3D_tdstVector_ *)p_stColumn, _p_stTrs);
	p_stColumn->xW = 1.0f;
}

static __inline void POS_fn_vSetTranslationVectorInlined(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stTrs)
{
	if (_hMatrix->eType == MAT_eTransform_Identity)
		_hMatrix->eType = MAT_eTransform_Translation;
	MTH3D_M_vCopyVector((struct MTH3D_tdstVector_ *)&_hMatrix->stTransformMatrix.stCol_3, _p_stTrs);
	_hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
}

static __inline
void POS_fn_vSetZTranslationInlined( struct MAT_tdstTransformation_* _hMatrix, MTH_tdxReal _xZ )
{
	if (_hMatrix->eType == MAT_eTransform_Identity)
		_hMatrix->eType = MAT_eTransform_Translation;
	_hMatrix->stTransformMatrix.stCol_3.xZ = _xZ;
}

void POS_fn_vInvertIsoMatrix(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hSource);
void POS_fn_vMulMatrixVector(struct MTH3D_tdstVector_ *_p_stDest, struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stSource);
void POS_fn_vRotateVector(struct MTH3D_tdstVector_ *_p_stDest, struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stSource);
void POS_fn_vSetRotationMatrix(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stI, struct MTH3D_tdstVector_ *_p_stJ, struct MTH3D_tdstVector_ *_p_stK);
void POS_fn_vMulMatrixVertex(struct MTH3D_tdstVector_ *_p_stDest, struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stSource);
void POS_fn_vMulMatrixMatrix(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hA, struct MAT_tdstTransformation_* _hB);
void POS_fn_vSetIdentityMatrix(struct MAT_tdstTransformation_* _hMatrix);
MTH_tdxReal POS_fn_xGetMaxScale(struct MAT_tdstTransformation_* _hMatrix);
void POS_fn_vRotatePositionAroundAxis(struct MAT_tdstTransformation_* _hPos, struct MTH3D_tdstVector_* _p_stAxisVector, MTH_tdxReal _xAngle);
void POS_fn_vGetRotationMatrix(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stI, struct MTH3D_tdstVector_ *_p_stJ, struct MTH3D_tdstVector_ *_p_stK);

#endif
