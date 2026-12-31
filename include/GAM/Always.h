#ifndef __GAM_ALWAYS_H__
#define __GAM_ALWAYS_H__

#include "HDL.h"
#include "GAM/InitEnum.h"

struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct tdstEngineObject_;

struct LST2_tdstAnchorToALW_tdxHandleToModelListDyn {
    ALW_tdxHandleToModelList hFirstElementDyn;
    ALW_tdxHandleToModelList hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct tdstAlwaysModelList_ {
    ALW_tdxHandleToModelList hNextBrotherDyn;
    ALW_tdxHandleToModelList hPrevBrotherDyn;
    struct LST2_tdstAnchorToALW_tdxHandleToModelListDyn* hFatherDyn;
    int otObjectModelType;
    struct tdstEngineObject_* p_stAlwaysObject;
};

struct tdstAlways_ {
    unsigned int ulMaxNumberOfAlways;
    struct LST2_tdstAnchorToALW_tdxHandleToModelListDyn ALW_h_LstAlwaysModel;
    struct HIE_tdstSuperObject_* d_stAlwaysSuperObject;
    struct tdstEngineObject_* d_stAlwaysEngineObjectInit;
    HIE_tdxHandleToSuperObject *d_hAlwaysGenerator;
};

extern int g_bMinimalLoading;
extern struct tdstAlways_ g_stAlways;

extern void GLI_fnv_CleanAlwaysSO(HIE_tdxHandleToSuperObject h_SuperObject);
struct HIE_tdstSuperObject_* fn_p_stAllocateAlways(int otObjectModelType, struct HIE_tdstSuperObject_* p_stFatherSuperObject, HIE_tdxHandleToSuperObject _hGenerator, unsigned short uwAction, struct MAT_tdstTransformation_* p_stMatrix);
struct HIE_tdstSuperObject_* fn_p_stDemoAllocateAlways(int otObjectModelType, struct HIE_tdstSuperObject_* p_stFatherSuperObject, HIE_tdxHandleToSuperObject _hGenerator, unsigned short uwAction, struct MAT_tdstTransformation_* p_stMatrix, short wAlwaysNumber);
unsigned char fn_ucIsAlwaysGeneratedByMe(HIE_tdxHandleToSuperObject _hAlways, HIE_tdxHandleToSuperObject _hGenerator);
unsigned char fn_ucIsAnAlwaysModel(struct tdstEngineObject_* p_stEngineObject);
unsigned char fn_ucIsAnAlwaysObject(struct tdstEngineObject_* p_stEngineObject);
unsigned int fn_ulGetNumberOfAlwaysBelongingToMe(HIE_tdxHandleToSuperObject _hGenerator);
void fn_vClearUnusedAlwaysInDemoMode(void);
void fn_vInitAlwaysModel(enum tdeObjectTreeInit_ eObjIniType);
void fn_vKillAllAlways(void);
void fn_vKillAllAlwaysInNonActiveSectors(void);
void fn_vKillAllAlwaysModel(void);
void fn_vKillAllAlwaysSDLs(void);
void fn_vKillAlwaysByPersonalType(int otPersonalType);
void fn_vLastDesinitAlwaysStructure(void);

HIE_tdxHandleToSuperObject fn_hGetAlwaysGenerator(HIE_tdxHandleToSuperObject _hAlways);

#endif
