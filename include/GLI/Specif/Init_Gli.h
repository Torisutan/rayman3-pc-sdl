#ifndef __GLI_SPECIF_INIT_GLI_H__
#define __GLI_SPECIF_INIT_GLI_H__

#include <windows.h>

struct GLI_tdstTexture_;

extern unsigned long GLI_g_ulFrameLength;

void GLI_vActivateEffects(unsigned long ulMask, BOOL bSet);
void GLI_vInitLightMap(struct GLI_tdstTexture_ *p_stTexture);

struct GLI_tdstMaterial_;
extern struct GLI_tdstMaterial_ * gs_hDefaultMaterial;

#endif
