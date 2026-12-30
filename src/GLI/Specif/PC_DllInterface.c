#include "GLI.h"
#include "TEX.H"

#include <stddef.h>
#include "GLI/Specif/PC_DllInterface.h"


void FUN_00470ed0(struct GLI_tdstTexture_ *p_stTexture)
{
    GLI_BIG_GLOBALS->p_stLightMapTexture = p_stTexture;
}

void GLI_vSignalCurrentMemoryChannel(unsigned char ucChannel)
{
    GLI_TEX_vSignalCurrentMemoryChannel(ucChannel);
}

void __cdecl GLI_fn_vDrawMirror(int bDetected)
{
    GLI_BIG_GLOBALS->lAMirrorIsDetected = (bDetected != 0) ? 3 : 0;
}

void GLI_vResetCurrentCamera(void)
{
    GLI_BIG_GLOBALS->p_stCurrentCamera = NULL;
}
