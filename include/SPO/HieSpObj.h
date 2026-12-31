#ifndef __SPO_HIESPOBJ_H__
#define __SPO_HIESPOBJ_H__

#include "AI/AIGame/ConvFild.h"
#include "MAT/matspscl.h"
#include "SCT/Sector.h"
#include "SPO/HieConst.h"

struct HIE_tdstPickInfo_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

#define HIE_M_vPopMatrix() \
    if (HIE_g_lNbMatrixInStack) { \
        HIE_g_lNbMatrixInStack--; \
        g_p_stCurrentMatrix = HIE_g_hCurrentMatrix = HIE_g_a_hMatrixStack[HIE_g_lNbMatrixInStack - 1]; \
    }

extern int HIE_gs_lCurrentFrame;
extern unsigned int g_ulSpoMask;
extern ACP_tdxIndex g_xFixIndex;
extern ACP_tdxBool SHW_g_bCurrentlyDrawingShadow;
extern struct MAT_tdstTransformation_ PS2_MatStack[51];
extern unsigned int PS2_MatStackIndex;
extern struct HIE_tdstSuperObject_ *gd_hFixSPOSave[32];
extern struct MAT_tdstTransformation_* g_pstMatrix;
extern unsigned char gd_ucContextOfSPOSave[32];
extern struct HIE_tdstSuperObject_* gd_hFixSPO[32];

void HIE_fn_SO_SetSuperImposedClipping(HIE_tdxHandleToSuperObject _hSO, int _lTop, int _lLeft, int _lBottom, int _lRight);
void HIE_fn_SO_UnsetSuperImposedClipping(HIE_tdxHandleToSuperObject _hSO);
void HIE_fn_SO_vSetOutLineMode(HIE_tdxHandleToSuperObject _hSO, ACP_tdxBool bMode, unsigned int ulColor);
struct MAT_tdstTransformation_* HIE_fn_pGetCurrentInCamCoordsMatrixFastPS2(void);
void HIE_fn_vApplyFunctionOnHierarchy(HIE_tdxHandleToSuperObject _hSprObj, void (*_fn_vApplyFunction)(struct HIE_tdstSuperObject_*));
void HIE_fn_vInitPS2MatStack(void);
void HIE_fn_vRecUpdateGlobalMatrix(HIE_tdxHandleToSuperObject hSO);
void HIE_fn_vStartPS2MatStack(void);
void HIE_fn_vUpdateGlobalMatrix(HIE_tdxHandleToSuperObject hSO);
void MAT_M_vApplyOnVertex(struct MTH3D_tdstVector_* VectDest, POS_tdxHandleToPosition _hTransform, struct MTH3D_tdstVector_* VectA);
short fn_xIntersectSegmentWithRepositioningSuperObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, HIE_tdxHandleToSuperObject _hSprObj, struct HIE_tdstPickInfo_* p_stPickInfo, ACP_tdxIndex * p_xNbPickInfo);

#define HIE_fn_vInvalidateSuperObject(hSuperObject) {(*hSuperObject)=HIE_C_InvalidSuperObject;}

static __inline ACP_tdxBool HIE_fn_SO_bCheckChildren (HIE_tdxHandleToSuperObject _hSO)
{
	return (ACP_tdxBool)((_hSO->ulFlags & HIE_C_Flag_ulCheckChildren) >> 8);
}

static __inline ACP_tdxBool HIE_fn_SO_bHasNoTransformationMatrix(HIE_tdxHandleToSuperObject _hSO)
{
	return (ACP_tdxBool) (_hSO->ulFlags & HIE_C_Flag_ulNoTransformationMatrix);
}

static __inline ACP_tdxBool HIE_fn_SO_bIsHidden(HIE_tdxHandleToSuperObject _hSO)
{
    return (ACP_tdxBool)(_hSO->ulFlags & HIE_C_Flag_ulHidden);
}

static __inline ACP_tdxBool HIE_fn_SO_bIsNotPickable(HIE_tdxHandleToSuperObject _hSO)
{
    return (ACP_tdxBool)(_hSO->ulFlags & HIE_C_Flag_ulNotPickable);
}

static __inline ACP_tdxBool HIE_fn_SO_bIsSuperimposed(HIE_tdxHandleToSuperObject _hSO)
{
    return (ACP_tdxBool)(_hSO->ulFlags & HIE_C_Flag_ulSuperimposed);
}

static __inline unsigned long HIE_fn_SO_ulGetFlags( HIE_tdxHandleToSuperObject _hSO )
{
	return _hSO->ulFlags;
}

static __inline ACP_tdxBool HIE_fn_bGetSuperObjectExcluLight(HIE_tdxHandleToSuperObject _hSprObj)
{
	return (unsigned char)((_hSprObj->ulFlags & HIE_C_Flag_ExcluLight) >> 16);
}

static __inline ACP_tdxBool HIE_fn_bIsGlobalMatrixValid(HIE_tdxHandleToSuperObject _hSprObj)
{
	long lFrame;

	lFrame = HIE_M_xGetSuperObjectMember(_hSprObj,lLastComputeFrame);
	return (ACP_tdxBool) (lFrame == HIE_gs_lCurrentFrame || lFrame == HIE_C_lCounterNotValid);
}

static __inline MTH_tdxReal HIE_fn_fGetSuperObjectTransparenceLevel(HIE_tdxHandleToSuperObject _hSuperObj)
{
	return( HIE_M_xGetSuperObjectMember( _hSuperObj,fTransparenceLevel ) );
}

static __inline long HIE_fn_hGetIndexFromSuperObjectTabAndElement(HIE_tdxHandleToSuperObject _hTab, HIE_tdxHandleToSuperObject _hElement)
{
	return _hElement-_hTab;
}

static __inline void * HIE_fn_hGetSuperObjectBoundingVolume(HIE_tdxHandleToSuperObject _hSprObj)
{
		return (HIE_M_xGetSuperObjectMember(_hSprObj, hCollideBoundingVolume));
}

static __inline HIE_tdxHandleToSuperObject HIE_fn_hGetSuperObjectFather(HIE_tdxHandleToSuperObject _hSprObj)
{
	return HIE_M_hGetSuperObjectFather(_hSprObj);
}

static __inline HIE_tdxHandleToSuperObject HIE_fn_hGetSuperObjectFirstChild(HIE_tdxHandleToSuperObject _hSprObj)
{
	return HIE_M_hFirstChild(_hSprObj);
}

static __inline GEO_tdxHandleToMatrix HIE_fn_hGetSuperObjectGlobalMatrix(HIE_tdxHandleToSuperObject _hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj,hGlobalMatrix);
}

static __inline GEO_tdxHandleToMatrix HIE_fn_hGetSuperObjectMatrix(HIE_tdxHandleToSuperObject _hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj,hLocalMatrix);
}

static
__inline long HIE_fn_lGetNumberOfChildren(HIE_tdxHandleToSuperObject _hSprObj)
{
	return HIE_M_lGetNumberOfChildren(_hSprObj);
}

static __inline long HIE_fn_lGetSuperObjectDrawMask(HIE_tdxHandleToSuperObject _hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj, lDrawModeMask);
}

static __inline unsigned long HIE_fn_ulGetSuperObjectType(HIE_tdxHandleToSuperObject _hSprObj)
{
    return HIE_M_xGetSuperObjectMember(_hSprObj,ulTypeOfLinkedObject);
}

static __inline void HIE_fn_vSetSuperObjectDrawMask(HIE_tdxHandleToSuperObject _hSprObj, long _lDrawMask)
{
	_hSprObj->lDrawModeMask = _lDrawMask;
}

static __inline void HIE_fn_vSetSuperObjectTransparenceLevel(HIE_tdxHandleToSuperObject _hSuperObj, float _fTransparenceLevel)
{
	_hSuperObj->fTransparenceLevel = _fTransparenceLevel;
}

static __inline void HIE_fn_vSuperObjectAddHead(HIE_tdxHandleToSuperObject _hNewFather, HIE_tdxHandleToSuperObject _hSprObj)
{
	HIE_M_vAddHead(_hNewFather, _hSprObj);
}

static __inline void HIE_fn_vSuperObjectAddTail(HIE_tdxHandleToSuperObject _hNewFather, HIE_tdxHandleToSuperObject _hSprObj)
{
	HIE_M_vAddTail(_hNewFather, _hSprObj);
}

static __inline void HIE_fn_vValidateGlobalMatrix(HIE_tdxHandleToSuperObject _hSprObj)
{
	HIE_M_vSetSuperObjectMember(_hSprObj, lLastComputeFrame, HIE_gs_lCurrentFrame);
}

__inline MTH_tdxReal MAT_M_xGetMaxScale(POS_tdxHandleToPosition _hTransform)
{
    if ((unsigned int)(_hTransform->eType - MAT_eTransform_Identity) <= 1 || _hTransform->eType == MAT_eTransform_Rotation)
        return 1.0f;
    return MAT_fn_xGetMaxScaleNonOpt(_hTransform);
}

void HIE_fn_vPushOnCameraMatrixStack(HIE_tdxHandleToSuperObject _hSprObj);

void HIE_fn_vComputeNewRelativeScaleMatrix(HIE_tdxHandleToSuperObject _hSprObj);

#endif
