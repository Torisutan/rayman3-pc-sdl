#ifndef __GAM_STRUCTUR_OBJECTS_H__
#define __GAM_STRUCTUR_OBJECTS_H__

#include "HDL.h"
#include "GAM/InitEnum.h"

struct tdst3dData_;
struct tdstBrain_;
struct tdstCineinfo_;
struct tdstCollSet_;
struct tdstDynam_;
struct tdstMSLight_;
struct tdstMSSound_;
struct tdstMSWay_;
struct tdstMicro_;
struct tdstSectInfo_;
struct tdstStandardGame_;

struct tdstEngineObject_ {
    struct tdst3dData_* h_3dData;
    MS_tdxHandleToStandardGame h_StandardGame;
    MS_tdxHandleToDynam h_Dynam;
    MS_tdxHandleToBrain h_Brain;
    MS_tdxHandleToCineinfo h_Cineinfo;
    MS_tdxHandleToCollSet h_CollSet;
    MS_tdxHandleToMSWay h_MSWay;
    MS_tdxHandleToMSLight h_MSLight;
    MS_tdxHandleToSectInfo h_SectInfo;
    MS_tdxHandleToMicro h_Micro;
    MS_tdxHandleToMSSound h_MSSound;
};

typedef void (*td_p_fn_vCopyCloneMSFunction)(struct tdstEngineObject_*, struct tdstEngineObject_*);
typedef unsigned int (*td_p_fn_ulSizeOfFunction)(void);
typedef void (*td_p_fn_vAllocFunction)(struct tdstEngineObject_*);
typedef void (*td_p_fn_vFreeFunction)(struct tdstEngineObject_*);
typedef void (*td_p_fn_vInitFunction)(struct tdstEngineObject_*, enum tdeObjectTreeInit_);
typedef void (*td_p_fn_vDesinitFunction)(struct tdstEngineObject_*, enum tdeObjectTreeInit_);

struct tdstStructureHandleFunction_ {
    td_p_fn_vCopyCloneMSFunction p_fn_vCopyCloneMSFunction;
    td_p_fn_ulSizeOfFunction p_fn_ulSizeOfFunction;
    td_p_fn_vAllocFunction p_fn_vAllocFunction;
    td_p_fn_vFreeFunction p_fn_vFreeFunction;
    td_p_fn_vInitFunction p_fn_vInitFunction;
    td_p_fn_vDesinitFunction p_fn_vDesinitFunction;
};

#endif
