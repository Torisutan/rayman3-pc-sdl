#ifndef __GAM_ACTIONS_MSWAY_H__
#define __GAM_ACTIONS_MSWAY_H__

#include "HDL.h"

struct WP_tdstGraph_;
struct WP_tdstWayPoint_;
struct tdstEngineObject_;

struct tdstMSWay_ {
    WP_tdHandleOfGraph m_hPath;
    int m_lIndex;
    signed char m_bIsCircular;
};

WP_tdhWayPoint MSWay_fn_hGetWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex);
int MSWay_fn_lChangeCapsForNextWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex, unsigned int ulNewCaps, int lValue);
int MSWay_fn_lChangeWeightForNextWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex, int lWeight);
int MSWay_fn_lGetCurrentIndexInPath(MS_tdxHandleToMSWay hWay);
int MSWay_fn_lGetFirstIndexInPath(MS_tdxHandleToMSWay hWay);
int MSWay_fn_lGetLastIndexInPath(MS_tdxHandleToMSWay hWay);
int MSWay_fn_lGetNumberWayPointInPath(MS_tdxHandleToMSWay hWay);
int MSWay_fn_lGetWeightForNextWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex);
int MSWay_fn_lIncrementCurrentIndexInPath(MS_tdxHandleToMSWay hWay, int iStep);
int MSWay_fn_lLookForWPInMSWay(MS_tdxHandleToMSWay _hWay, WP_tdhWayPoint _hWayPoint);
int MSWay_fn_lSetCurrentIndexInPath(MS_tdxHandleToMSWay hWay, int _lIndex);
unsigned int MSWay_fn_ulGetCapsForNextWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex);
void MSWay_fn_vDesinitPath(MS_tdxHandleToMSWay hWay);
void MSWay_fn_vSetPath(MS_tdxHandleToMSWay hWay, WP_tdHandleOfGraph hPath, signed char _bIsCircular);
void fn_vMSWayAlloc(struct tdstEngineObject_* p_stObject);
void fn_vMSWayCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vMSWayDesinit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
void fn_vMSWayFree(struct tdstEngineObject_* p_stObject);
void fn_vMSWayInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
unsigned int fn_ulMSWaySizeOf(void);

void MSWay_fn_vInitPath(MS_tdxHandleToMSWay hWay);
#define MSWAY_M_hGetMSWayFromEngineObject(_EngineObject)\
 ((_EngineObject)->h_MSWay)
#define MSWAY_M_hInvalidMsWayHandle ((struct tdstMSWay_*)NULL)

#endif
