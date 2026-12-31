#ifndef __COL_INTERS_H__
#define __COL_INTERS_H__

#include "MTH/MTH_Real.h"
#include "acp_base.h"

struct MTH3D_tdstVector_;

ACP_tdxBool INT_fn_bDetectIntersectSegmentWithBox(struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVect12, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint, MTH_tdxReal * _p_xT);
ACP_tdxBool INT_fn_bDetectIntersectSegmentWithSphere(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct MTH3D_tdstVector_* p_stSphereCenter, MTH_tdxReal xSphereRadius);
ACP_tdxBool INT_fn_bDetectIntersectSegmentWithTriangle(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVertex2, struct MTH3D_tdstVector_* p_stVertex3, struct MTH3D_tdstVector_* p_stNormal, MTH_tdxReal xDPlan);
ACP_tdxBool INT_fn_bFastRejectIntersectSegmentWithSphere(struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVect12, struct MTH3D_tdstVector_* p_stSphereCenter, MTH_tdxReal xSphereRadius);
ACP_tdxBool INT_fn_bFastRejectIntersectSegmentWithTriangle(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVertex2, struct MTH3D_tdstVector_* p_stVertex3);
ACP_tdxBool INT_fn_bGetInclusionPointInBox(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint);
ACP_tdxBool INT_fn_bGetInclusionPointInSphere(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stSphereCenter, MTH_tdxReal xSphereRadius);
ACP_tdxBool INT_fn_bGetPointInTriangle(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stVertex0, struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVertex2, struct MTH3D_tdstVector_* p_stNormal);
ACP_tdxBool INT_fn_bIntersectBoxWithBox(struct MTH3D_tdstVector_* p_stMinPoint1, struct MTH3D_tdstVector_* p_stMaxPoint1, struct MTH3D_tdstVector_* p_stMinPoint2, struct MTH3D_tdstVector_* p_stMaxPoint2);
ACP_tdxBool INT_fn_bIntersectSegmentWithBox(struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVertex2, struct MTH3D_tdstVector_* p_stVect12, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint, MTH_tdxReal * p_xT, struct MTH3D_tdstVector_* p_stHit, struct MTH3D_tdstVector_* p_stNormal);
ACP_tdxBool INT_fn_bIntersectSegmentWithCylinder(struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVect12, struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, MTH_tdxReal xCylinderRadius, MTH_tdxReal * p_xTSegment, struct MTH3D_tdstVector_* p_stHitSegment, struct MTH3D_tdstVector_* p_stHitLine);
ACP_tdxBool INT_fn_bIntersectSegmentWithSphere(struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVect12, struct MTH3D_tdstVector_* p_stSphereCenter, MTH_tdxReal xSphereRadius, MTH_tdxReal * p_xT, struct MTH3D_tdstVector_* p_stHit, struct MTH3D_tdstVector_* p_stNormal);
ACP_tdxBool INT_fn_bIntersectSegmentWithTriangle(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVertex2, struct MTH3D_tdstVector_* p_stVertex3, struct MTH3D_tdstVector_* p_stNormal, MTH_tdxReal xDPlan, MTH_tdxReal * p_xT, struct MTH3D_tdstVector_* p_stHit);
ACP_tdxBool INT_fn_bIntersectSegmentWithTriangle2(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVertex2, struct MTH3D_tdstVector_* p_stVertex3, struct MTH3D_tdstVector_* p_stNormal, MTH_tdxReal xDPlan, MTH_tdxReal xDotProduct, MTH_tdxReal * p_xT, struct MTH3D_tdstVector_* p_stHit);
ACP_tdxBool INT_fn_bIntersectSphereWithBox(struct MTH3D_tdstVector_* p_stCenter, MTH_tdxReal xRadius, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint);
ACP_tdxBool INT_fn_bIntersectSphereWithSphere(struct MTH3D_tdstVector_* p_stCenter1, MTH_tdxReal xRadius1, struct MTH3D_tdstVector_* p_stCenter2, MTH_tdxReal xRadius2);
unsigned int INT_fn_ulGetPositionPointWithBox(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint);
MTH_tdxReal INT_fn_xDistancePointToLine(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, MTH_tdxReal * p_xT, struct MTH3D_tdstVector_* p_stHit);
ACP_tdxIndex INT_fn_xTrinomeResolution(MTH_tdxReal xA, MTH_tdxReal xB, MTH_tdxReal xC, MTH_tdxReal * p_xT1, MTH_tdxReal * p_xT2);
unsigned char ucPlaneCrossingdetect(struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVect12, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint, MTH_tdxReal xT, signed char cFace);
ACP_tdxBool INT_fn_bIntersectSemiAxeWithSphere(struct MTH3D_tdstVector_ *p_stVertex1, struct MTH3D_tdstVector_ *p_stVect12, struct MTH3D_tdstVector_ *p_stSphereCenter, MTH_tdxReal xSphereRadius, ACP_tdxBool *p_bBack, MTH_tdxReal *p_xT, struct MTH3D_tdstVector_ *p_stHit, struct MTH3D_tdstVector_ *p_stNormal);

#define INT_C_xNoSolution   0
#define INT_C_xOneSolution  1
#define INT_C_xTwoSolutions 2
#define MTH_M_xMulAdd( A, T, B ) ( MTH_M_xAdd(MTH_M_xMul((A),(T)),(B)) )

#endif
