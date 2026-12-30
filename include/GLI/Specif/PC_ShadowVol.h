#ifndef __GLI_SPECIF_PC_SHADOWVOL_H__
#define __GLI_SPECIF_PC_SHADOWVOL_H__

#include "HDL.h"

struct GLD_tdstViewportAttributes_;
struct MTH4D_tdstMatrix_;
struct MTH3D_tdstVector_;
struct GEO_tdstGeometricObject_;
struct GEO_tdstTripledIndex_;
struct MAT_tdstTransformation_;

typedef struct GLI_tdstShadowVolume_ {
    long lNotUsed;
    void *p_vElement;
    struct MTH4D_tdstMatrix_ *p_stMatrix;
    struct GEO_tdstGeometricObject_ *p_stObj;
    unsigned long ulNbPoints;
    unsigned long ulNbFaces;
    struct MTH3D_tdstVector_ *d_stPoints;
    struct GEO_tdstTripledIndex_ *d_stFaces;
    struct MAT_tdstTransformation_ *p_stTransformation;
} GLI_tdstShadowVolume;

extern ACP_tdxHandleOfMaterial GLI_g_hShadowMaterial;
extern unsigned char GLI_g_bDynShadowIsOn;

unsigned char GLI_ucAddShadowVolume(void *p_vElement, long lNotUsed);
void GLI_vResetShadowVolumes(void);
void GLI_vDrawDynamicShadows(struct GLD_tdstViewportAttributes_ *p_stVpt);

void GLI_vComputeShadowVolumeOfObject(void);

void GLI_vCreateShadowMaterial(void);
void GLI_vComputeEdgesOfObject(void);

extern unsigned long GLI_g_ulNbHatchTextures;

#endif
