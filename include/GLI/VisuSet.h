#ifndef __GLI_VISUSET_H__
#define __GLI_VISUSET_H__

#include "MTH/MTH_Real.h"
#include "HDL.h"

struct GEO_tdstGeometricObject_;
struct GEO_tdstVisualSet_;
struct GLD_tdstViewportAttributes_;
struct MTH3D_tdstVector_;

extern int GLI_lGetVisualSetNumbertOfLOD(struct GEO_tdstVisualSet_* p_stVisualSet);
extern struct GEO_tdstVisualSet_* GLI_p_stCreateTMPVisualSet(long lNbLOD);
void GLI_lSendVisualSetToViewportWithRLI2(struct GLD_tdstViewportAttributes_* p_stVpt, struct GEO_tdstVisualSet_* p_stVisualSet, struct MTH3D_tdstVector_* p_xCenter, int lDrawModeMask, ACP_tdxHandleToRadiosity hISI);
void GLI_vGetVisualSetLOD(struct GEO_tdstVisualSet_* p_stVisualSet, long lNumberOfLodToGet, MTH_tdxReal * p_xThreshold, struct GEO_tdstGeometricObject_** h_stObject);
void* GLI_hComputeBlendRLI(struct GEO_tdstVisualSet_* hVisualSet, unsigned char ucIndex1, unsigned char ucIndex2, short xNumISILOD, MTH_tdxReal xPercent);
ACP_tdxHandleToRadiosity GLI_hGetRLI(struct GEO_tdstVisualSet_* hVisualSet, unsigned char ucIndex);
void GLI_lSendVisualSetToViewport2(struct GLD_tdstViewportAttributes_* p_stVpt, struct GEO_tdstVisualSet_* p_stVisualSet, struct MTH3D_tdstVector_* p_xCenter, int lDrawModeMask);

struct GEO_tdstGeometricObject_* GLI_hGetVisualSetGeometricForADistance(struct GEO_tdstVisualSet_* p_stVSE, MTH_tdxReal xThreshold);

void GLI_lSendVisualSetToViewportBV2(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstVisualSet_ *p_stVisualSet, struct MTH3D_tdstVector_ *p_xCenter, MTH_tdxReal xRadiusOfSphere, int lDrawModeMask);

#endif
