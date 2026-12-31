#ifndef __GLI_SPECIF_PC_QUADS_H__
#define __GLI_SPECIF_PC_QUADS_H__

#include "GLI/Specif/GLI_Drivers.h"
#include "HDL.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/d3d8.h"
#include "MTH/MTH3d.h"

struct GEO_tdstElementIndexedTriangles_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstMaterial_;
struct MAT_tdstTransformation_;

extern ACP_tdxHandleOfMaterial GLI_g_hQuadMaterial;
extern GLI_tdstSpriteVertex *GLI_g_p_stQuadVertex;
extern GLI_tdstSpriteVertex *GLI_g_p_stQuadVertices;
extern struct MTH3D_tdstVector_ GLI_g_stXVect;
extern struct MTH3D_tdstVector_ GLI_g_stYVect;
extern struct GLD_tdstViewportAttributes_ *GLI_g_p_stCurrentViewport;

struct GLI_tdstDriverBuffer_ *GLI_p_stCreateQuadVertexBuffer(long lNbVertices);
struct GLI_tdstDriverBuffer_ *GLI_p_stCreateQuadIndexBuffer(long lNbQuads);
void GLI_v_CalculateInverseCamMat(struct MAT_tdstTransformation_ *p_stInverse, struct GLD_tdstViewportAttributes_ *p_stVpt);
void GLI_vDrawHatchedTriangles(struct GEO_tdstElementIndexedTriangles_ *p_stElement);

#endif
