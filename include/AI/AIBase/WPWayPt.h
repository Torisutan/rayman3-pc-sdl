#ifndef __AI_AIBASE_WPWAYPT_H__
#define __AI_AIBASE_WPWAYPT_H__

#include "HDL.h"
#include "MTH/MTH3d.h"
#include "acp_base.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;

struct WP_tdstWayPoint_ {
    struct MTH3D_tdstVector_ m_stVertex;
    MTH_tdxReal m_xRadius;
    HIE_tdxHandleToSuperObject m_hSuperObject;
};

extern float g_DistanceWaypointMax;
extern float g_DistanceWaypointMin;

void WPG_fn_vSetAllocMode(void);
ACP_tdxBool WP_fnb_WayPoint_IsDynamic(WP_tdhWayPoint _hWayPoint);
void WP_fnv_WayPoint_ComputeLocation(WP_tdhWayPoint _hWayPoint, struct MTH3D_tdstVector_* _p_stVertex);
void WP_fnv_WayPoint_GetVertex(WP_tdhWayPoint _hWayPoint, struct MTH3D_tdstVector_* _pstVector);
void WP_fnv_WayPoint_SetRadius(WP_tdhWayPoint _hWayPoint, MTH_tdxReal _xNewRadius);
void WP_fnv_WayPoint_SetVertex(WP_tdhWayPoint _hWayPoint, struct MTH3D_tdstVector_* _pstNewVector);
float WP_fnx_WayPoint_GetRadius(WP_tdhWayPoint _hWayPoint);
void fn_vSetDistanceWaypointMax(MTH_tdxReal xDistWP);
void fn_vSetDistanceWaypointMin(MTH_tdxReal xDistWP);
MTH_tdxReal fn_xGetDistanceWaypointMax(void);
MTH_tdxReal fn_xGetDistanceWaypointMin(void);

#endif
