#ifndef __SPO_HIEEXT_H__
#define __SPO_HIEEXT_H__

#include "HDL.h"
#include "acp_base.h"

struct HIE_tdstSuperObject_;

HIE_tdxHandleToSuperObject HIE_fn_hForceGetSuperObjectNextBrother(HIE_tdxHandleToSuperObject _hSprObj);
HIE_tdxHandleToSuperObject HIE_fn_hForceGetSuperObjectPrevBrother(HIE_tdxHandleToSuperObject _hSprObj);
HIE_tdxHandleToSuperObject HIE_fn_hGetChildNumber(HIE_tdxHandleToSuperObject _hParent, int _lNumber);
struct HIE_tdstSuperObject_* HIE_fn_p_stCreateSuperObjectTab(int lSize);
void HIE_fn_vChangeFather(HIE_tdxHandleToSuperObject _hSprObj, HIE_tdxHandleToSuperObject _hNewFather, ACP_tdxBool _bAtHead);
void HIE_fn_vComputeNewRelativeMatrix(HIE_tdxHandleToSuperObject _hSprObj);
void HIE_fn_vInitGlobalMatrixFrameCounter(int lValue);
void HIE_fn_vInvalidateAllGlobalMatrices(void);
void HIE_fn_vInvalidateHierarchy(HIE_tdxHandleToSuperObject _hSprObj);
void HIE_fn_vInvalidateOneGlobalMatrix(HIE_tdxHandleToSuperObject _hSprObj);
void HIE_fn_vIsolate(HIE_tdxHandleToSuperObject _hSprObj);
void HIE_fn_vPushMatrix(HIE_tdxHandleToSuperObject _hSprObj);
void HIE_fn_vRefreshHierarchy(HIE_tdxHandleToSuperObject _hSprObj);

#define HIE_M_ForEachMovingChildOf(_hSprObj,_hChild,_hNextChild,_i) \
for														\
(														\
	(_i)=0,(_hChild)=HIE_fn_hGetSuperObjectFirstChild(_hSprObj),(_hNextChild)=HIE_fn_hForceGetSuperObjectNextBrother(_hChild);		\
	HIE_fn_bIsSuperObjectValid(_hChild);									\
	(_i)++,(_hChild)=(_hNextChild),(_hNextChild)=HIE_fn_hForceGetSuperObjectNextBrother(_hChild)			\
)

#endif
