#include "GLI/Area2D.h"
#include "GAM.h"
#include "GLD.h"

ACP_tdxBool GLI_g_bPictureIn2DArea = FALSE;

unsigned int GLI_fn_ulGet2DWidth(unsigned int ulWidth)
{
    struct GLD_tdstDeviceAttributes_ stDevAttrib;

    if (!GLD_bGetDeviceAttributes(g_stEngineStructure.hGLDDevice, &stDevAttrib) || stDevAttrib.dwWidth * 3 <= stDevAttrib.dwHeight * 4)
        return ulWidth;
    return ulWidth * (stDevAttrib.dwHeight * 4) / (stDevAttrib.dwWidth * 3);
}

int GLI_fn_lGet2DLeft(unsigned int ulWidth)
{
    return (int)(ulWidth - GLI_fn_ulGet2DWidth(ulWidth)) / 2;
}
