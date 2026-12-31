#ifndef __GLI_SPECIF_PC_STENCIL_H__
#define __GLI_SPECIF_PC_STENCIL_H__

struct GLD_tdstViewportAttributes_;

#define GLI_C_ulStencilStart 0x7F        /* in the middle: the volumes count up and down */

void GLI_vClearStencil(void);
void GLI_vBeginStencilOfObject(void);
void GLI_vEndStencilOfObject(void);
void GLI_vEndShadowVolumes(struct GLD_tdstViewportAttributes_ *p_stVpt);
void GLI_vBeginFrontOfShadowVolumes(struct GLD_tdstViewportAttributes_ *p_stVpt);
void GLI_vBeginBackOfShadowVolumes(struct GLD_tdstViewportAttributes_ *p_stVpt);
void GLI_vSelectShadowedPixels(struct GLD_tdstViewportAttributes_ *p_stVpt);

#endif
