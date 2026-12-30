#ifndef __GAM_SPECIF_PC_INITENG_H__
#define __GAM_SPECIF_PC_INITENG_H__

#include "acp_base.h"
void fn_vInitSoundDataDirectories(void);
void fn_vInitEngineWhenInitApplication(void);

struct GLI_tdstTexture_;
extern struct GLI_tdstTexture_* GLI_g_p_stLightMapTexture;

#endif
