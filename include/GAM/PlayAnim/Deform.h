#ifndef __GAM_PLAYANIM_DEFORM_H__
#define __GAM_PLAYANIM_DEFORM_H__

#include "MAT.h"
#include "GEO.h"
#include "PO.h"
#include "GLI/Specif/VisuS_st.h"

/* objects deformed for one picture */
#define PLA_C_ulMaxSwapInfos 256
#define PLA_C_ulMaxDeformedPoints 5000      /* of one object */
#define PLA_C_ulMaxDeformationLinks 256
#define PLA_C_uwWholeInfluence 0xFFFF

/* a deformed object takes the place of the one in the objects table until the next picture */
struct stSwapInfo_ {
    struct GEO_tdstGeometricObject_ stGeoObjTemp;
    struct GEO_tdstGeometricObject_ stGeoObjTempSHW;
    union GEO_tduVSObject_ ax_pstGeoObjTemp[2];
    struct PO_tdstPhysicalObject_** pp_stPhysicalObject;
    struct PO_tdstPhysicalObject_* p_stPhysicalObject;
    struct PO_tdstPhysicalObject_ stPhysicalObject;
    struct GEO_tdstVisualSet_ stVisualSet;
    struct HIE_tdstSuperObject_* p_stSuperObject;
};

struct stDeformationMatricesInfo_ {
    unsigned char bUsed;
    struct MAT_tdstTransformation_ stMatrix;
    struct MAT_tdstTransformation_ stMatrixForNormalsInverted;
    struct MAT_tdstTransformation_ stMatrixForNormals;
};

#endif
