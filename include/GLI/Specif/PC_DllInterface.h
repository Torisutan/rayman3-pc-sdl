#ifndef __GLI_SPECIF_PC_DLLINTERFACE_H__
#define __GLI_SPECIF_PC_DLLINTERFACE_H__

struct GLI_tdstTexture_;

void GLI_vSetLightMapTexture(struct GLI_tdstTexture_ *p_stTexture);
void GLI_vResetCurrentCamera(void);

long GLI_DRV_bEndScene(void);

#endif
