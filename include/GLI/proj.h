#ifndef __GLI_PROJ_H__
#define __GLI_PROJ_H__

struct GLI_tdstAligned3DVector_ {
    float xX;
    float xY;
    float xZ;
    float ALIGN;
};

struct GLI_tdstAligned2DVector_;
struct GLI_tdstCamera_;
void GLI_xSerialProjection(struct GLI_tdstCamera_ *p_stCam, long lNbOfVertex, struct GLI_tdstAligned3DVector_ *p_stSource, struct GLI_tdstAligned2DVector_ *p_stDest);

#endif
