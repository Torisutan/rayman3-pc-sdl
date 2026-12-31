#ifndef __GAM_ACTIONS_MS_MICRO_H__
#define __GAM_ACTIONS_MS_MICRO_H__

#include "HDL.h"

#include "acp_base.h"
#include "GAM/InitEnum.h"
#include "MTH/MTH3d.h"
#include "SND/sndtype.h"

struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct tdstEngineObject_;

struct tdstMicro_ {
    POS_tdxHandleToPosition hMicroMatrix;
    ACP_tdxBool bIsActive;
};

struct LST2_tdstAnchorToMIC_tdxHandleToMicroDyn {
    MIC_tdxHandleToMicro hFirstElementDyn;
    MIC_tdxHandleToMicro hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct tdstIndexMicros_ {
    MIC_tdxHandleToMicro hNextBrotherDyn;
    MIC_tdxHandleToMicro hPrevBrotherDyn;
    struct LST2_tdstAnchorToMIC_tdxHandleToMicroDyn* hFatherDyn;
    int lIndex;
    struct tdstEngineObject_* hMicroObj;
};

void GAM_fn_vChangeCharacterForMicro(HIE_tdxHandleToSuperObject _hCharacter);
long RetMicroSonoreFILTRE(long s32_ObjectId);
int fn_bGetMicroNormal(int s32_ObjectId, struct _stVector* pst_Vector);
int fn_bGetMicroTangent(int s32_ObjectId, struct _stVector* pst_Vector);
int fn_bGetMicroVelocity(int s32_ObjectId, struct _stVector* pst_Vector);
struct tdstEngineObject_* fn_hReturnHandleMicroFromIndex(int lIndex);
float fn_rClampValue(float r_Value);
long fn_rGetMicroCoordinateX(long s32_ObjectId);
long fn_rGetMicroCoordinateY(long s32_ObjectId);
long fn_rGetMicroCoordinateZ(long s32_ObjectId);
long fn_rGetMicroNormalX(long s32_ObjectId);
long fn_rGetMicroNormalY(long s32_ObjectId);
long fn_rGetMicroNormalZ(long s32_ObjectId);
long fn_rGetMicroTangentX(long s32_ObjectId);
long fn_rGetMicroTangentY(long s32_ObjectId);
long fn_rGetMicroTangentZ(long s32_ObjectId);
long fn_rGetMicroVelocityX(long s32_ObjectId);
long fn_rGetMicroVelocityY(long s32_ObjectId);
long fn_rGetMicroVelocityZ(long s32_ObjectId);
void fn_vAddMicro(struct tdstEngineObject_* hEngObj);
void fn_vDeleteMicro(struct tdstEngineObject_* _hEngObj);
void fn_vInitMicrosFunction(void);
void fn_vMicroAlloc(struct tdstEngineObject_* p_stObject);
void fn_vMicroCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vMicroDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vMicroFree(struct tdstEngineObject_* p_stObject);
void fn_vMicroInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vMicroSetActivationFlag(struct tdstEngineObject_* hEngObj, MS_tdxHandleToMicro h_MS_Micro, ACP_tdxBool _bActive);
void fn_vRemoveAllMicros(void);
unsigned int fn_ulMicroSizeOf(void);


struct tdstIndexMicrosList_ {
    struct LST2_tdstAnchorToMIC_tdxHandleToMicroDyn hMicrosList;
};

#endif
