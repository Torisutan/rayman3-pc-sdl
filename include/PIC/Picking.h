#ifndef __PIC_PICKING_H__
#define __PIC_PICKING_H__

#include "acp_base.h"
struct GEO_tdstGeometricObject_;
struct MTH3D_tdstVector_;
int PIC_bIntersectSegmentWithGeometricObject(struct MTH3D_tdstVector_ *p_stCameraPos, struct MTH3D_tdstVector_ *p_stVertex12, struct GEO_tdstGeometricObject_ *p_stObject , GLI_tdstPickedObject *p_stPickedObject);

#endif
