#ifndef __GLI_SPECIF_VISUS_ST_H__
#define __GLI_SPECIF_VISUS_ST_H__
#include "acp_base.h"
#include "MTH/MTH_Real.h"

struct GEO_tdstGeometricObject_;
struct MOR_stMorphObject_;

struct GEO_tdstVisualSet_ {
    MTH_tdxReal xLastDistance;
    ACP_tdxIndex xNbLodDefinitions;
    short xType;
    MTH_tdxReal * d_xThresholdsTable;
    union GEO_tduVSObject_* d_p_stLodDefinitions;
    void** d_hRLI;
    int lNumberOfRLI;
};

union GEO_tduVSObject_ {
    struct GEO_tdstGeometricObject_* p_stGeometricObject;
    struct MOR_stMorphObject_* p_stMorphObject;
};

#endif
