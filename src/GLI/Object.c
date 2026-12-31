#include "GLI.h"

void __cdecl GLI_vSetGlobalAlpha(MTH_tdxReal xAlpha)
{
    if (xAlpha > 255.0f)
        GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
    else if (xAlpha < 0.0f)
        GLI_BIG_GLOBALS->xGlobalAlpha = 0.0f;
    else
        GLI_BIG_GLOBALS->xGlobalAlpha = xAlpha * (1.0f / 255.0f);
}

void GLI_vSetGlobalAlphaRatio(MTH_tdxReal xAlpha)
{
    if (xAlpha > 1.0f)
        GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
    else if (xAlpha < 0.0f)
        GLI_BIG_GLOBALS->xGlobalAlpha = 0.0f;
    else
        GLI_BIG_GLOBALS->xGlobalAlpha = xAlpha;
}

MTH_tdxReal GLI_vGetGlobalAlpha(void)
{
    return GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f;
}

MTH_tdxReal GLI_xGetGlobalAlpha(void)
{
    return GLI_BIG_GLOBALS->xGlobalAlpha;
}
