#ifndef __AI_AIBASE_WPARC_H__
#define __AI_AIBASE_WPARC_H__
#include "HDL.h"

struct WP_tdstGraphNode_;

struct LST2_tdstAnchorToWP_tdHandleOfArcDyn {
    WP_tdHandleOfArc hFirstElementDyn;
    WP_tdHandleOfArc hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct WP_tdstArc_ {
    WP_tdHandleOfArc hNextBrotherDyn;
    WP_tdHandleOfArc hPrevBrotherDyn;
    struct LST2_tdstAnchorToWP_tdHandleOfArcDyn* hFatherDyn;
    WP_tdhGraphNode m_hNode;
    unsigned int m_ulCapability;
    unsigned int m_ulCapabilityInit;
    int m_lWeight;
    int m_lWeightInit;
};

struct WP_tdstListOfArc_ {
    struct LST2_tdstAnchorToWP_tdHandleOfArcDyn m_hArc;
};

int WPARCLST_fn_lChangeCapabilities(WP_tdHandleOfListOfArc hListOfArc, WP_tdhGraphNode hNode, unsigned int ulCapability, int lValue);
int WPARCLST_fn_lChangeWeight(WP_tdHandleOfListOfArc hListOfArc, WP_tdhGraphNode hNode, int lWeight);
int WPARCLST_fn_lGetCapabilities(WP_tdHandleOfListOfArc hListOfArc, WP_tdhGraphNode hNode, unsigned long * p_ulCapability);
int WPARCLST_fn_lGetWeight(WP_tdHandleOfListOfArc hListOfArc, WP_tdhGraphNode hNode, long * p_lWeight);
void WPARCLST_fn_vAdd(WP_tdHandleOfListOfArc hListOfArc, WP_tdhGraphNode hNode, long lWeight, unsigned long ulCapability);
void WPARCLST_fn_vDestroy(WP_tdHandleOfListOfArc hList);
WP_tdHandleOfListOfArc WPARCLST_fn_hInit(void);

#endif
