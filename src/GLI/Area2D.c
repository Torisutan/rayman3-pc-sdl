#include "GLI/Area2D.h"
#include "GAM.h"
#include "GLD.h"
#include "GLI/Specif/PC_DrawObj.h"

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

float GLI_fn_fGetPercentBeside2DArea(unsigned int ulWidth)
{
    return 100.0f * (float)GLI_fn_lGet2DLeft(ulWidth) / (float)GLI_fn_ulGet2DWidth(ulWidth);
}

void GLI_fn_vDrawBlackSides(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    float fLeft = (float)GLI_fn_lGet2DLeft(p_stVpt->dwWidth);

    if (fLeft <= 0.0f)
        return;
    GLI_vDraw2DRectangleWithColor(0.0f, fLeft, 0.0f, (float)p_stVpt->dwHeight, NULL, 0xFF000000);
    GLI_vDraw2DRectangleWithColor((float)p_stVpt->dwWidth - fLeft, (float)p_stVpt->dwWidth, 0.0f, (float)p_stVpt->dwHeight, NULL, 0xFF000000);
}
