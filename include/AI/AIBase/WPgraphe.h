#ifndef __AI_AIBASE_WPGRAPHE_H__
#define __AI_AIBASE_WPGRAPHE_H__
#include "HDL.h"
#include "MTH/MTH_Real.h"

#define WPG_C_lMaxWeight 0x7FFFFFFF        /* no way found yet */

struct MTH3D_tdstVector_;
struct WP_tdstListOfArc_;
struct WP_tdstWayPoint_;

struct LST2_tdstAnchorToWP_tdhGraphNodeDyn {
    WP_tdhGraphNode hFirstElementDyn;
    WP_tdhGraphNode hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct WP_tdstGraphNode_ {
    WP_tdhGraphNode hNextBrotherDyn;
    WP_tdhGraphNode hPrevBrotherDyn;
    struct LST2_tdstAnchorToWP_tdhGraphNodeDyn* hFatherDyn;
    WP_tdhWayPoint m_hWayPoint;
    int m_lTypeOfWP;
    int m_lTypeOfWPInit;
    WP_tdHandleOfListOfArc m_hListOfArc;
};

struct WP_tdstGraph_ {
    struct LST2_tdstAnchorToWP_tdhGraphNodeDyn m_hListOfNode;
};

struct tdstGraphChainedListNode_ {
    struct WP_tdstGraph_* GraphChainedListNodeInfo;
    struct tdstGraphChainedListNode_* p_NextGraphChainedListNode;
};

WP_tdHandleOfGraph WPG_fn_hBuildOrderedPathFromAtoB(WP_tdHandleOfGraph _hGraph, WP_tdhGraphNode _hStartingNode, WP_tdhGraphNode _hEndingNode, int bIsRandom);
WP_tdHandleOfListOfArc WPG_fn_hGetArcList(WP_tdhGraphNode hSrcNode);
WP_tdHandleOfGraph WPG_fn_hGetNearestGraph(struct MTH3D_tdstVector_* _p_stPos);
WP_tdhWayPoint WPG_fn_hGetWaypointOfGraph(WP_tdHandleOfGraph hGraph, int iIndex, long * _plTypeOfWP);
int WPG_fn_hRecursiveBuildBestOrderedPathFromAtoB(WP_tdhGraphNode _hStartingNode, WP_tdhGraphNode _hEndingNode, WP_tdhGraphNode *_p_hListOfUsefulNodes, int _iNbOfElementInTheGraph, WP_tdhGraphNode *_p_hListOfResultNodes, int bIsRandom);
int WPG_fn_lAddArcToWayPoint(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hSrcWayPoint, WP_tdhWayPoint hDstWayPoint, int lWeight, unsigned int ulCapability);
long WPG_fn_lAddWayPoint(WP_tdHandleOfGraph _hGraph, WP_tdhWayPoint _hWayPoint, long _lTypeOfWP);
struct WP_tdstGraph_* WPG_fn_lBuildOrderedPath(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hStartWP, int bIsCircular, int bIsRandom);
struct WP_tdstGraph_* WPG_fn_lBuildRandomPath(WP_tdHandleOfGraph _hGraph, WP_tdhWayPoint _hStartWP, int _bIsCircular);
int WPG_fn_lChangeLinkCapabilities(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hSrcWayPoint, WP_tdhWayPoint hDstWayPoint, unsigned int ulCapability, int lValue);
int WPG_fn_lChangeLinkWeight(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hSrcWayPoint, WP_tdhWayPoint hDstWayPoint, int lWeight);
int WPG_fn_lGetLinkCapabilities(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hSrcWayPoint, WP_tdhWayPoint hDstWayPoint, unsigned long * p_ulCapability);
int WPG_fn_lGetLinkWeight(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hSrcWayPoint, WP_tdhWayPoint hDstWayPoint, long * p_lWeight);
int WPG_fn_lNumberOfWaypointOfGraph(WP_tdHandleOfGraph hGraph);
struct WP_tdstGraph_* WPG_fn_lShortestPath(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hSrcWayPoint, WP_tdhWayPoint hDstWayPoint, unsigned long ulCapability);
void WPG_fn_vClearAllocMode(void);
void WPG_fn_vDestroy(WP_tdHandleOfGraph hGraph);
void WPG_fn_vReinitAllGraphs(void);
void WPG_fn_vReinitGraph(WP_tdHandleOfGraph hGraph);
MTH_tdxReal WPG_xGetCloserWPDistInGraph(WP_tdHandleOfGraph _hGraph, struct MTH3D_tdstVector_* _p_stPos);

#endif
