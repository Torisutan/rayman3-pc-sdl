#ifndef __GEO_GEO_ED_ELEMED_H__
#define __GEO_GEO_ED_ELEMED_H__
#include "acp_base.h"
#include "MTH/MTH_Real.h"

struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstMaterial_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

long GEO_lMainCullingSphere(struct GLD_tdstViewportAttributes_* p_stVpt, struct MTH3D_tdstVector_* p_stShereCenter, MTH_tdxReal xRadius, struct MAT_tdstTransformation_* p_stMatrix, struct MAT_tdstTransformation_* p_stObjectMatrix, long _lCullingResult);
void GEO_vSetElementVisibleInPortalFlag(struct GEO_tdstGeometricObject_* hObject, short hElement, ACP_tdxBool bVisible);
void GEO_vSetVisualMaterialOfIndexedTriangles(struct GEO_tdstGeometricObject_* hObject, short hElement, struct GLI_tdstMaterial_* hVisualMaterial);

#endif
