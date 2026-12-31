#ifndef __GLI_SPECIF_PC_GRASSFX_H__
#define __GLI_SPECIF_PC_GRASSFX_H__

#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/GLI_Drivers.h"
struct GEO_tdstElementIndexedTriangles_;
void GLI_vClearGrassFx(void);
void GLI_vAddGrassFx(struct GEO_tdstElementIndexedTriangles_ *p_stElement);
long GLI_lIsGrassFxElement(struct GEO_tdstElementIndexedTriangles_* p_stElement);
void GLI_vSelectGrass(struct GEO_tdstElementIndexedTriangles_ *p_stElement);
void GLI_vBeginGrass(struct GLI_tdstMatrix_ *p_stMatrix);
int GLI_bNextGrassPass(void);
void GLI_vEndGrass(void);
int GLI_bIsGrassDrawn(void);

#endif
