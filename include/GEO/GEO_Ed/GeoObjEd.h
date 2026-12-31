#ifndef __GEO_GEO_ED_GEOOBJED_H__
#define __GEO_GEO_ED_GEOOBJED_H__

#include "HDL.h"
#include "acp_base.h"
#include "MTH/MTH3d.h"

struct GEO_tdstGeometricObject_;

struct GEO_tdstEdge_ {
    short xPoints[2];
    struct MTH3D_tdstVector_ st_VectorPoints[2];
};

ACP_tdxHandleOfObject GEO_hAllocTMPGeometricObject(ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements);
void GEO_vCreateTMPGeometricObjectWithEdges(ACP_tdxHandleOfObject *p_hObject, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements, ACP_tdxIndex xNbEdges);

#endif
