#ifndef __GLI_SPECIF_PC_DRAWMAT_H__
#define __GLI_SPECIF_PC_DRAWMAT_H__

#include "GLI/Specif/d3d8.h"

struct GLI_tdstElementBuffers_;

extern D3DMATRIX GLI_g_stTextureMatrix;
extern struct GLI_tdstMultiMaterial_ *GLI_g_p_stCurrentMultiMaterial;

void GLI_vPrepareHatchedMaterial(void);
void GLI_vPrepareMaterial(void);
void GLI_vRefreshFog(void);
long GLI_DRV_bBeginScene(void);
void GLI_vSetZWriteOfMaterial(void);
void GLI_vSetMaterialStatesOfSortedElement(void);
void GLI_vSetMaterialStatesOfWorldSprites(void);
void GLI_vPrepareMultiTextureMaterial(unsigned long ulFunction);
long GLI_lSetNextTextureStage(long *p_lStage, struct GLI_tdstElementBuffers_ *p_stBuffers, unsigned long ulFunction);

void FUN_00480c60(void);
void FUN_00481450(void);
void FUN_00481c40(void);
void FUN_00482420(void);
void FUN_00482d60(void);

struct GEO_tdstElementIndexedTriangles_;
void GLI_vSelectMultiTextureFunctionWithRLI(struct GEO_tdstElementIndexedTriangles_ *p_stElement, float **d_dfVertexTransparency);
void GLI_vSelectMultiTextureFunctionWithoutRLI(struct GEO_tdstElementIndexedTriangles_ *p_stElement);

void GLI_vSetMaterialStates(void);

extern float GLI_g_xAddedBrightness;
extern int GLI_g_bTextureTransformIsOff;

#endif
