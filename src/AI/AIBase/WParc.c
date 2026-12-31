#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "ActParam.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "ERM.h"
#include "GEO.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "LST.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "MEC.h"
#include "AIMacros.h"

struct WP_tdstArc_ *WPARC_CreateArc(WP_tdhGraphNode hNode, long lWeight, unsigned long ulCapability);
void WPARC_fn_vDestroyArc(WP_tdHandleOfArc hArc);

void fn_vOnAIErm_M_UpdateLastError(unsigned short FatalErrorNum, char* szMsg)
{
    Erm_fn_v_UpdateLastError(67, g_ucAIModuleId, 0, FatalErrorNum, -1, 255, 255, szMsg);
}

void WPARCLST_fn_vDestroy(WP_tdHandleOfListOfArc hList)
{
    WP_tdHandleOfArc hElement, hNextElement;
    int i;

    if (fn_bScriptTransitionDeallocationCondition())
    {
        WPG_fn_vSetAllocMode();
        if (hList)
        {
            LST2_M_DynamicForEachMovingElementOf(&hList->m_hArc, hElement, hNextElement, i)
            {
                LST2_M_DynamicIsolate(hElement);
                WPARC_fn_vDestroyArc(hElement);
            }
            HMU_fn_vFree((void **)&hList, 1);
            hList = NULL;
        }
        WPG_fn_vClearAllocMode();
    }
}

void __cdecl WPARCLST_fn_vAdd(WP_tdHandleOfListOfArc hListOfArc, WP_tdhGraphNode hNode,
                              long lWeight, unsigned long ulCapability)
{
    WP_tdHandleOfArc hNewArc;
    signed char bOK = 0;
    int i;
    WP_tdHandleOfArc hElement;

    if (hListOfArc) {
        LST2_M_DynamicForEachElementOf(&hListOfArc->m_hArc, hElement, i)
        {
            if (hElement->m_hNode == hNode) {
                hElement->m_ulCapabilityInit = ulCapability;
                hElement->m_ulCapability = ulCapability;
                hElement->m_lWeightInit = lWeight;
                hElement->m_lWeight = lWeight;
                bOK = 1;
                break;
            }
        }
        if (bOK == 0) {
            hNewArc = WPARC_CreateArc(hNode, lWeight, ulCapability);
            if (hNewArc) {
                LST2_M_DynamicAddTail(&hListOfArc->m_hArc, hNewArc);
            }
        }
    }
}

int WPARCLST_fn_lChangeCapabilities(WP_tdHandleOfListOfArc hListOfArc, WP_tdhGraphNode hNode, unsigned int ulCapability, int lValue)
{
    struct WP_tdstArc_* param0;

    if (hListOfArc && hNode)
    {
        for (param0 = hListOfArc->m_hArc.hFirstElementDyn; param0; param0 = param0->hNextBrotherDyn)
        {
            if (param0->m_hNode == hNode)
            {
                switch (lValue)
                {
                    case eChangeCaps_Add:
                    case eChangeCaps_AddOnlyHere:
                        param0->m_ulCapability |= ulCapability;
                        break;
                    case eChangeCaps_Set:
                    case eChangeCaps_SetOnlyHere:
                        param0->m_ulCapability = ulCapability;
                        break;
                    case eChangeCaps_Sub:
                        param0->m_ulCapability &= ~ulCapability;
                        break;
                    case eChangeCaps_Clear:
                        param0->m_ulCapability = 0;
                        break;
                }
                return 0;
            }
        }
    }
    return -1;
}

int WPARCLST_fn_lGetCapabilities(WP_tdHandleOfListOfArc hListOfArc, WP_tdhGraphNode hNode, unsigned long * p_ulCapability)
{
    WP_tdHandleOfArc hElement;

    if (hListOfArc && hNode)
    {
        for (hElement = hListOfArc->m_hArc.hFirstElementDyn; hElement; hElement = hElement->hNextBrotherDyn)
        {
            if (hElement->m_hNode == hNode)
            {
                *p_ulCapability = hElement->m_ulCapability;
                return 0;
            }
        }
    }
    return -1;
}

int WPARCLST_fn_lChangeWeight(WP_tdHandleOfListOfArc hListOfArc, WP_tdhGraphNode hNode, int lWeight)
{
    WP_tdHandleOfArc hElement;
    if (hListOfArc && hNode) {
        hElement = hListOfArc->m_hArc.hFirstElementDyn;
        if (hElement) {
            do {
                if (hElement->m_hNode == hNode) {
                    hElement->m_lWeight = lWeight;
                    return 0;
                }
                hElement = hElement->hNextBrotherDyn;
            } while (hElement);
        }
    }
    return -1;
}

int WPARCLST_fn_lGetWeight(WP_tdHandleOfListOfArc hListOfArc, WP_tdhGraphNode hNode, long * p_lWeight)
{
    WP_tdHandleOfArc hElement;
    if (hListOfArc && hNode) {
        hElement = hListOfArc->m_hArc.hFirstElementDyn;
        if (hElement) {
            do {
                if (hElement->m_hNode == hNode) {
                    *p_lWeight = hElement->m_lWeight;
                    return 0;
                }
                hElement = hElement->hNextBrotherDyn;
            } while (hElement);
        }
    }
    return -1;
}

struct WP_tdstArc_ *WPARC_CreateArc(WP_tdhGraphNode hNode, long lWeight, unsigned long ulCapability)
{
    WP_tdHandleOfArc hNewArc;

    WPG_fn_vSetAllocMode();
    hNewArc = (struct WP_tdstArc_ *)HMU_fn_p_vMalloc(sizeof(struct WP_tdstArc_), 1);

    if (hNewArc != NULL)
    {
        LST2_M_DynamicInitElement(hNewArc);
        hNewArc->m_hNode = hNode;
        hNewArc->m_ulCapabilityInit = ulCapability;
        hNewArc->m_ulCapability = ulCapability;
        hNewArc->m_lWeightInit = lWeight;
        hNewArc->m_lWeight = lWeight;
    }
    WPG_fn_vClearAllocMode();
    return (hNewArc);
}

void WPARC_fn_vDestroyArc(WP_tdHandleOfArc hArc)
{
    WPG_fn_vSetAllocMode();
    if (hArc != NULL)
    {
        HMU_fn_vFree((void **)&hArc, 1);
        hArc = NULL;
    }
    WPG_fn_vClearAllocMode();
}
