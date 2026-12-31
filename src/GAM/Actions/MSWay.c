#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "GAM.h"
#include "ERM.h"
#include "HMU.h"
#include "IPT.h"
#include "LST.h"
#include "MEC.h"
#include "PO.h"
#include "SCT.h"

#define MSWay_M_vDesinitPath(_hWay)                                            \
    {                                                                          \
        MS_tdxHandleToMSWay _hMacroWay = (_hWay);                                      \
        if (_hMacroWay)                                                        \
        {                                                                      \
            if (fn_bScriptTransitionDeallocationCondition())                   \
            {                                                                  \
                if (_hMacroWay->m_hPath)                                       \
                    WPG_fn_vDestroy(_hMacroWay->m_hPath);                      \
            }                                                                  \
            _hMacroWay->m_hPath = NULL;                                        \
            _hMacroWay->m_lIndex = -1;                                         \
            _hMacroWay->m_bIsCircular = 0;                                     \
        }                                                                      \
    }

MS_tdxHandleToMSWay __cdecl fn_h_MSWayRealAlloc(void);

unsigned int fn_ulMSSoundSizeOf(void)
{
    return(sizeof(struct tdstMSSound_));
}

void fn_vMSWayAlloc(struct tdstEngineObject_ *p_stObject)
{
  if (p_stObject==NULL)
    M_GameFatalError(E_uwGameMiniStructObjectNull);

  if (MSWAY_M_hGetMSWayFromEngineObject(p_stObject)!=MSWAY_M_hInvalidMsWayHandle)
    M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

  MSWAY_M_hGetMSWayFromEngineObject(p_stObject) = fn_h_MSWayRealAlloc();
}

MS_tdxHandleToMSWay __cdecl fn_h_MSWayRealAlloc(void)
{
    MS_tdxHandleToMSWay h_MSWay;

    h_MSWay = (struct tdstMSWay_*)M_p_GameMallocInHLM(fn_ulMSWaySizeOf());
    MSWay_fn_vInitPath(h_MSWay);

    return(h_MSWay);
}

void fn_vMSWayFree(struct tdstEngineObject_ *p_stObject)
{
  MS_tdxHandleToMSWay hMSWay;

  if (p_stObject==NULL)
    M_GameFatalError(E_uwGameMiniStructObjectNull);

  hMSWay = MSWAY_M_hGetMSWayFromEngineObject(p_stObject);
  if (hMSWay==MSWAY_M_hInvalidMsWayHandle)
    M_GameFatalError(E_uwGameMiniStructNull);

  MSWay_fn_vDesinitPath(hMSWay);
}

void fn_vMSWayDesinit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit)
{
  MS_tdxHandleToMSWay hMSWay;

  if (p_stObject==NULL)
    M_GameFatalError(E_uwGameMiniStructObjectNull);

  hMSWay = MSWAY_M_hGetMSWayFromEngineObject(p_stObject);
  if (hMSWay==MSWAY_M_hInvalidMsWayHandle)
    M_GameFatalError(E_uwGameMiniStructNull);

  MSWay_fn_vDesinitPath(hMSWay);
}

void fn_vMSWayInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    MS_tdxHandleToMSWay hMSWay;

    fn_vPushAllocModeAccordingToEngineObject(p_stObject);

    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    hMSWay = p_stObject->h_MSWay;
    if (!hMSWay) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }

    MSWay_fn_vInitPath(hMSWay);

    GAM_fn_vPopAllocMode();
}

void __cdecl fn_vMSWayCopyClone(struct tdstEngineObject_ *_p_stObjectDest, struct tdstEngineObject_ *_p_stObjectSrc)
{
    MSWay_fn_vDesinitPath(_p_stObjectDest->h_MSWay);

    memcpy(_p_stObjectDest->h_MSWay, _p_stObjectSrc->h_MSWay, fn_ulMSWaySizeOf());
    MSWay_fn_vInitPath(_p_stObjectDest->h_MSWay);
}

void MSWay_fn_vInitPath(MS_tdxHandleToMSWay hWay)
{
    MSWay_fn_vDesinitPath(hWay);
}

void MSWay_fn_vDesinitPath(MS_tdxHandleToMSWay hWay)
{
    if (hWay)
    {

        if (fn_bScriptTransitionDeallocationCondition())
        {
            if (hWay->m_hPath)
            {

                WPG_fn_vDestroy(hWay->m_hPath);
            }
        }
        hWay->m_hPath = NULL;
        hWay->m_lIndex = -1;
        hWay->m_bIsCircular = 0;
    }
}

void MSWay_fn_vSetPath(MS_tdxHandleToMSWay hWay, WP_tdHandleOfGraph hPath, signed char _bIsCircular)
{
    if ((hWay != 0) && (hPath != 0)) {
        if (hWay->m_hPath != 0) {
            WPG_fn_vDestroy(hWay->m_hPath);
        }
        hWay->m_hPath = hPath;
        hWay->m_lIndex = 0;
        hWay->m_bIsCircular = _bIsCircular;
    }
}

int MSWay_fn_lGetNumberWayPointInPath(MS_tdxHandleToMSWay hWay)
{
    if (hWay != NULL)
    {
        if (hWay->m_hPath != NULL)
            return hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
    }
    return -1;
}

int MSWay_fn_lGetCurrentIndexInPath(MS_tdxHandleToMSWay hWay)
{
    if (hWay != NULL)
    {
        if (hWay->m_hPath != NULL)
            return hWay->m_lIndex;
    }
    return -1;
}

int MSWay_fn_lGetLastIndexInPath(MS_tdxHandleToMSWay hWay)
{
    if (hWay != NULL)
    {
        if (hWay->m_hPath != NULL)
            return hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn - 1;
    }
    return -1;
}

int MSWay_fn_lGetFirstIndexInPath(MS_tdxHandleToMSWay hWay)
{
    if (hWay != NULL)
    {
        if (hWay->m_hPath != NULL)
            return 0;
    }
    return -1;
}

int MSWay_fn_lSetCurrentIndexInPath(MS_tdxHandleToMSWay hWay, int _lIndex)
{
    int lNbOfElts;

    if ((hWay != NULL) && (hWay->m_hPath != NULL))
    {
        lNbOfElts = hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        if (hWay->m_bIsCircular)
        {
            _lIndex %= lNbOfElts;
            if (_lIndex < 0)
                _lIndex += lNbOfElts;
        }
        if (_lIndex >= lNbOfElts)
            _lIndex = lNbOfElts - 1;
        if (_lIndex < 0)
            _lIndex = 0;
        hWay->m_lIndex = _lIndex;
        return hWay->m_lIndex;
    }
    return -1;
}

int MSWay_fn_lLookForWPInMSWay(MS_tdxHandleToMSWay _hWay, WP_tdhWayPoint _hWayPoint)
{
{
    int lNbOfElts;
    int iIndex;
    WP_tdhGraphNode hElement;
    if ((_hWay != NULL) && (_hWay->m_hPath != NULL))
    {
        lNbOfElts = _hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        LST2_M_DynamicForEachElementOf(&_hWay->m_hPath->m_hListOfNode, hElement, iIndex)
        {
            if (_hWayPoint == hElement->m_hWayPoint)
                return lNbOfElts - iIndex - 1;
        }
    }
    return -1;
}
}

int MSWay_fn_lIncrementCurrentIndexInPath(MS_tdxHandleToMSWay hWay, int iStep)
{
    int lNbOfElts;

    if (hWay == NULL)
        return -1;

    if (hWay->m_hPath != NULL)
    {
        lNbOfElts = hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        if (hWay->m_bIsCircular)
        {
            hWay->m_lIndex += iStep;
            hWay->m_lIndex %= lNbOfElts;
            if (hWay->m_lIndex < 0)
                hWay->m_lIndex += lNbOfElts;
            return hWay->m_lIndex;
        }

        if ((hWay->m_lIndex + iStep >= 0) && (hWay->m_lIndex + iStep < lNbOfElts))
        {
            hWay->m_lIndex += iStep;
            return hWay->m_lIndex;
        }
    }

    return -1;
}

WP_tdhWayPoint MSWay_fn_hGetWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex)
{
    int lNbOfElts;
    WP_tdhGraphNode hElement;
    int i;
    int k;

    if ((hWay != NULL) && (hWay->m_hPath != NULL))
    {
        lNbOfElts = hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        if (hWay->m_bIsCircular)
        {
            if (lNbOfElts == 0)
                return NULL;
            iIndex %= lNbOfElts;
            if (iIndex < 0)
                iIndex += lNbOfElts;
        }
        else
        {
            if ((iIndex < 0) || (iIndex >= lNbOfElts))
                return NULL;
        }
        k = lNbOfElts - iIndex - 1;
        LST2_M_DynamicGetElementNumber(&hWay->m_hPath->m_hListOfNode, hElement, k, i);
        return hElement->m_hWayPoint;
    }
    return NULL;
}

unsigned int MSWay_fn_ulGetCapsForNextWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex)
{
    int lNbOfElts;
    unsigned long ulNewCaps;
    WP_tdhWayPoint hWayPoint2;
    WP_tdhWayPoint hWayPoint1;

    if ((hWay != NULL) && (hWay->m_hPath != NULL))
    {
        lNbOfElts = hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        if (hWay->m_bIsCircular)
        {
            iIndex %= lNbOfElts;
            if (iIndex < 0)
                iIndex += lNbOfElts;
        }
        if ((iIndex >= 0) && (iIndex < lNbOfElts))
        {
            hWayPoint1 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex);
            hWayPoint2 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex + 1);
            if (hWayPoint2 != NULL)
            {
                return (WPG_fn_lGetLinkCapabilities(hWay->m_hPath, hWayPoint1, hWayPoint2, &ulNewCaps) == -1) ? 0 : ulNewCaps;
            }
        }
    }
    return 0;
}

int MSWay_fn_lChangeCapsForNextWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex, unsigned int ulNewCaps, int lValue)
{
    int lNbOfElts;
    WP_tdhWayPoint hWayPoint2;
    WP_tdhWayPoint hWayPoint1;

    if ((hWay != NULL) && (hWay->m_hPath != NULL))
    {
        lNbOfElts = hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        if (hWay->m_bIsCircular)
        {
            iIndex %= lNbOfElts;
            if (iIndex < 0)
                iIndex += lNbOfElts;
        }
        if ((iIndex >= 0) && (iIndex < lNbOfElts))
        {
            hWayPoint1 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex);
            hWayPoint2 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex + 1);
            if (hWayPoint2 != NULL)
            {
                return WPG_fn_lChangeLinkCapabilities(hWay->m_hPath, hWayPoint1, hWayPoint2, ulNewCaps, lValue);
            }
        }
    }
    return -1;
}

int MSWay_fn_lGetWeightForNextWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex)
{
    int lNbOfElts;
    long lValue;
    WP_tdhWayPoint hWayPoint2;
    WP_tdhWayPoint hWayPoint1;

    if ((hWay != NULL) && (hWay->m_hPath != NULL))
    {
        lNbOfElts = hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        if (hWay->m_bIsCircular)
        {
            iIndex %= lNbOfElts;
            if (iIndex < 0)
                iIndex += lNbOfElts;
        }
        if ((iIndex >= 0) && (iIndex < lNbOfElts))
        {
            hWayPoint1 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex);
            hWayPoint2 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex + 1);
            if (hWayPoint2 != NULL)
            {
                return (WPG_fn_lGetLinkWeight(hWay->m_hPath, hWayPoint1, hWayPoint2, &lValue) == -1) ? 0 : lValue;
            }
        }
    }
    return 0;
}

int MSWay_fn_lChangeWeightForNextWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex, int lWeight)
{
    int lNbOfElts;
    WP_tdhWayPoint hWayPoint2;
    WP_tdhWayPoint hWayPoint1;

    if ((hWay != NULL) && (hWay->m_hPath != NULL))
    {
        lNbOfElts = hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        if (hWay->m_bIsCircular)
        {
            iIndex %= lNbOfElts;
            if (iIndex < 0)
                iIndex += lNbOfElts;
        }
        if ((iIndex >= 0) && (iIndex < lNbOfElts))
        {
            hWayPoint1 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex);
            hWayPoint2 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex + 1);
            if (hWayPoint2 != NULL)
            {
                return WPG_fn_lChangeLinkWeight(hWay->m_hPath, hWayPoint1, hWayPoint2, lWeight);
            }
        }
    }
    return -1;
}
