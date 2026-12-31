/* gl_drv.c : the table of the OpenGL driver */
#include "GliGL3vf/GliGL3vf.h"

/* the driver reads the flags itself */
static unsigned long fn_ulCreateVertexFormat(unsigned long ulFormat)
{
    return ulFormat;
}

static void fn_vDeleteVertexFormat(unsigned long ulFormat)
{
}

const GLI_tdstDriver GLI_g_stDriverGL3 =
{
    "OpenGL3",
    TRUE,
    GLI_GL3_fn_bCreateDevice,
    GLI_GL3_fn_vReleaseDevice,
    GLI_GL3_fn_vGetCaps,
    GLI_GL3_fn_vClear,
    GLI_GL3_fn_vShowPicture,
    GLI_GL3_fn_vSetRenderState,
    GLI_GL3_fn_vSetStageState,
    GLI_GL3_fn_vSetTransform,
    GLI_GL3_fn_vSetMaterial,
    GLI_GL3_fn_vSetLight,
    GLI_GL3_fn_vEnableLight,
    GLI_GL3_fn_vSetViewport,
    GLI_GL3_fn_eGetScreenFormat,
    GLI_GL3_fn_bIsTextureFormatSupported,
    GLI_GL3_fn_p_stCreateTexture,
    GLI_GL3_fn_p_stCreateRenderTexture,
    GLI_GL3_fn_p_stLoadTextureFromFile,
    GLI_GL3_fn_vReleaseTexture,
    GLI_GL3_fn_vCopyInTexture,
    GLI_GL3_fn_p_vLockTexture,
    GLI_GL3_fn_vUnlockTexture,
    GLI_GL3_fn_vSetTexture,
    GLI_GL3_fn_vSetPalette,
    GLI_GL3_fn_vSelectPalette,
    GLI_GL3_fn_bBeginRenderInTexture,
    GLI_GL3_fn_vEndRenderInTexture,
    GLI_GL3_fn_p_stCreateVertexBuffer,
    GLI_GL3_fn_p_stCreateIndexBuffer,
    GLI_GL3_fn_vReleaseBuffer,
    GLI_GL3_fn_ulGetBufferSize,
    GLI_GL3_fn_p_vLockBuffer,
    GLI_GL3_fn_bUnlockBuffer,
    fn_ulCreateVertexFormat,
    fn_vDeleteVertexFormat,
    GLI_GL3_fn_vSetVertexFormat,
    GLI_GL3_fn_vSetVertexStream,
    GLI_GL3_fn_vSetIndices,
    GLI_GL3_fn_vDrawPrimitives,
    GLI_GL3_fn_vDrawIndexedPrimitives,
    GLI_GL3_fn_vDrawPicture,
    GLI_GL3_fn_bReadDrawnPicture,
    GLI_GL3_fn_p_stGetShownPicture
};
