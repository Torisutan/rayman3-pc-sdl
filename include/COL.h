#ifndef __COL_H__
#define __COL_H__

#include "COL/Box.h"
#include "COL/CollElts.h"
#include "COL/CollGO.h"
#include "COL/CollGOCo.h"
#include "COL/CollObj.h"
#include "COL/CsEltEdg.h"
#include "COL/CsSphElt.h"
#include "COL/Futil.h"
#include "COL/Inters.h"
#include "COL/IntersEd.h"
#include "COL/IntersGO.h"
#include "COL/OctreeGO.h"

struct COL_tdstGVForCollision_;

#define R3_COL_H

extern int gs_hVisualMaterial;
extern int COL_g_d_xSelectedFaceIndexList;
extern ACP_tdxIndex COL_g_xNumberOfFacesLimit;
extern short COL_g_xOctreeMaxDepth;
extern ACP_tdxIndex COL_g_xTotalNumberOfFacesLimit;

ACP_tdxBool COL_fn_bIsCollisionPossibleStaticSphereWithStaticIndexedTriangle(struct COL_tdstGVForCollision_* p_stGV);
MTH_tdxReal MTH_xDot3N(MTH_tdxReal _x1, MTH_tdxReal _x2, MTH_tdxReal _y1, MTH_tdxReal _y2, MTH_tdxReal _z1, MTH_tdxReal _z2);

#endif
