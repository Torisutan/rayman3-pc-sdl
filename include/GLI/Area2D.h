#ifndef __GLI_AREA2D_H__
#define __GLI_AREA2D_H__

#include "acp_base.h"

struct GLD_tdstViewportAttributes_;

#ifdef __cplusplus
extern "C" {
#endif

/* Menus, texts and the display in the game were made for 4:3. On a wider screen they keep their shape in the middle of it: all of them
   calculate with the width of that area, and who draws adds its left side. On 4:3 and narrower screens the area is the whole width. */
unsigned int GLI_fn_ulGet2DWidth(unsigned int ulWidth);     /* the part of a viewport with this width */
int GLI_fn_lGet2DLeft(unsigned int ulWidth);
float GLI_fn_fGetPercentBeside2DArea(unsigned int ulWidth);      /* the width of one side in percent of the area: as far as a display moves to stand at the edge of the screen */
void GLI_fn_vDrawBlackSides(struct GLD_tdstViewportAttributes_ *p_stVpt);     /* beside the area; nothing on 4:3 and narrower screens */

/* set while a picture of the whole width is drawn that belongs to the area, a menu's; others (fades, effects) cover the screen */
extern ACP_tdxBool GLI_g_bPictureIn2DArea;

#ifdef __cplusplus
}
#endif

#endif
