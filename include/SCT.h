#ifndef __SCT_H__
#define __SCT_H__

#include "SCT/Sector.h"
#include "SCT/SectExt.h"
#include "SCT/SectList.h"
#include "SCT/Sectdraw.h"
#include "SCT/Sectmir.h"

struct GLD_tdstViewportAttributes_;
struct SECT_tdstSector_;

extern ACP_tdxBool g_bMirrorOnly;
extern unsigned char g_ucSCTModuleId;

void GLI_vSetModifierIntensity(long lParam1, long lParam2);

#endif
