#ifndef __POS_POSPROTO_H__
#define __POS_POSPROTO_H__

#include <string.h>

#include "GAM/Actions/cineinfo.h"
#include "MAT/matsprot.h"
#include "MTH/MTH_dble.h"
#include "MTH/MTH_fopt.h"

void POS_fn_vInvertMatrix(POS_tdxHandleToPosition _hDest, POS_tdxHandleToPosition _hSource);
#define M_CheckPointer(a)

static __inline struct MTH3D_tdstVector_ *POS_fn_p_stGetTranslationVector(POS_tdxHandleToPosition _hMatrix)
{
	return (struct MTH3D_tdstVector_ *)&_hMatrix->stTransformMatrix.stCol_3;
}

static __inline
void POS_fn_vCopyMatrix (POS_tdxHandleToPosition _hDst, POS_tdxHandleToPosition _hSrc)
{
	M_CheckPointer(_hDst);
	M_CheckPointer(_hSrc);
	memcpy (_hDst , _hSrc , sizeof (struct MAT_tdstTransformation_));
}

static __inline void POS_fn_vGetTranslationVector(POS_tdxHandleToPosition _hMatrix, struct MTH3D_tdstVector_ *_p_stTrs)
{
	struct MTH3D_tdstVector_ *p_stColumn = POS_fn_p_stGetTranslationVector(_hMatrix);
	MTH3D_M_vCopyVector(_p_stTrs, p_stColumn);
}

static __inline struct MTH3D_tdstVector_ *POS_fn_vGetTranslationVectorReadOnly(POS_tdxHandleToPosition _hMatrix)
{
	return (struct MTH3D_tdstVector_ *)&_hMatrix->stTransformMatrix.stCol_3;
}

static __inline void POS_fn_vSetTranslationVector(POS_tdxHandleToPosition _hMatrix, struct MTH3D_tdstVector_ *_p_stTrs)
{
	struct MTH4D_tdstVector_ *p_stColumn = (struct MTH4D_tdstVector_ *)POS_fn_p_stGetTranslationVector(_hMatrix);
	if (_hMatrix->eType == MAT_eTransform_Identity)
		_hMatrix->eType = MAT_eTransform_Translation;
	MTH3D_M_vCopyVector((struct MTH3D_tdstVector_ *)p_stColumn, _p_stTrs);
	p_stColumn->xW = 1.0f;
}

static __inline void POS_fn_vSetTranslationVectorInlined(POS_tdxHandleToPosition _hMatrix, struct MTH3D_tdstVector_ *_p_stTrs)
{
	if (_hMatrix->eType == MAT_eTransform_Identity)
		_hMatrix->eType = MAT_eTransform_Translation;
	MTH3D_M_vCopyVector((struct MTH3D_tdstVector_ *)&_hMatrix->stTransformMatrix.stCol_3, _p_stTrs);
	_hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
}

static __inline
void POS_fn_vSetZTranslationInlined( POS_tdxHandleToPosition _hMatrix, MTH_tdxReal _xZ )
{
	if (_hMatrix->eType == MAT_eTransform_Identity)
		_hMatrix->eType = MAT_eTransform_Translation;
	_hMatrix->stTransformMatrix.stCol_3.xZ = _xZ;
}

void POS_fn_vInvertIsoMatrix(POS_tdxHandleToPosition _hDest, POS_tdxHandleToPosition _hSource);
void POS_fn_vMulMatrixVector(struct MTH3D_tdstVector_ *_p_stDest, POS_tdxHandleToPosition _hMatrix, struct MTH3D_tdstVector_ *_p_stSource);
void POS_fn_vRotateVector(struct MTH3D_tdstVector_ *_p_stDest, POS_tdxHandleToPosition _hMatrix, struct MTH3D_tdstVector_ *_p_stSource);
void POS_fn_vSetRotationMatrix(POS_tdxHandleToPosition _hMatrix, struct MTH3D_tdstVector_ *_p_stI, struct MTH3D_tdstVector_ *_p_stJ, struct MTH3D_tdstVector_ *_p_stK);
void POS_fn_vMulMatrixVertex(struct MTH3D_tdstVector_ *_p_stDest, POS_tdxHandleToPosition _hMatrix, struct MTH3D_tdstVector_ *_p_stSource);
void POS_fn_vMulMatrixMatrix(POS_tdxHandleToPosition _hDest, POS_tdxHandleToPosition _hA, POS_tdxHandleToPosition _hB);
void POS_fn_vSetIdentityMatrix(POS_tdxHandleToPosition _hMatrix);
MTH_tdxReal POS_fn_xGetMaxScale(POS_tdxHandleToPosition _hMatrix);
void POS_fn_vRotatePositionAroundAxis(POS_tdxHandleToPosition _hPos, struct MTH3D_tdstVector_* _p_stAxisVector, MTH_tdxReal _xAngle);
void POS_fn_vGetRotationMatrix(POS_tdxHandleToPosition _hMatrix, struct MTH3D_tdstVector_ *_p_stI, struct MTH3D_tdstVector_ *_p_stJ, struct MTH3D_tdstVector_ *_p_stK);

#endif
