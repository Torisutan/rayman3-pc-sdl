#include "AI.h"
#include "MTH.h"
#include "COL.h"
#include "GAM.h"
#include "IPT.h"

float g_DistanceWaypointMin = 0.0f;
float g_DistanceWaypointMax = 0.0f;

float WP_fnx_WayPoint_GetRadius(WP_tdhWayPoint _hWayPoint)
{
    return _hWayPoint->m_xRadius;
}

void WPG_fn_vSetAllocMode(void)
{
    GAM_fn_vPushAllocMode(2);
}

void fn_vSetDistanceWaypointMin(MTH_tdxReal xDistWP)
{
    g_DistanceWaypointMin = xDistWP;
}

void fn_vSetDistanceWaypointMax(MTH_tdxReal xDistWP)
{
    g_DistanceWaypointMax = xDistWP;
}

MTH_tdxReal fn_xGetDistanceWaypointMin(void)
{
    return g_DistanceWaypointMin;
}

MTH_tdxReal fn_xGetDistanceWaypointMax(void)
{
    return g_DistanceWaypointMax;
}

void WP_fnv_WayPoint_GetVertex(WP_tdhWayPoint _hWayPoint, struct MTH3D_tdstVector_* _pstVector)
{
    *_pstVector = _hWayPoint->m_stVertex;
}

void WP_fnv_WayPoint_SetVertex(WP_tdhWayPoint _hWayPoint, struct MTH3D_tdstVector_* _pstNewVector)
{
    _hWayPoint->m_stVertex = *_pstNewVector;
}

void WP_fnv_WayPoint_SetRadius(WP_tdhWayPoint _hWayPoint, MTH_tdxReal _xNewRadius)
{
    _hWayPoint->m_xRadius = _xNewRadius;
}

ACP_tdxBool WP_fnb_WayPoint_IsDynamic(WP_tdhWayPoint _hWayPoint)
{
    return _hWayPoint->m_hSuperObject != NULL;
}

void WP_fnv_WayPoint_ComputeLocation(WP_tdhWayPoint _hWayPoint, struct MTH3D_tdstVector_* _p_stVertex)
{
    struct MTH3D_tdstVector_ stWPVertex;

    if (_hWayPoint->m_hSuperObject)
    {
        stWPVertex = _hWayPoint->m_stVertex;
        MAT_fn_vApplyOnVertex(_p_stVertex, _hWayPoint->m_hSuperObject->hGlobalMatrix, &stWPVertex);
    }
    else
        *_p_stVertex = _hWayPoint->m_stVertex;
}
