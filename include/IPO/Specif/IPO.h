#ifndef __IPO_SPECIF_IPO_H__
#define __IPO_SPECIF_IPO_H__
#include "HDL.h"

struct HIE_tdstSuperObject_;
struct IPO_tdstInstanciatedPhysicalObject_;

extern int INO_gs_a_bIsForceFeedBack[2];

ACP_tdxHandleToRadiosity IPO_fn_hGetRadiosity(IPO_tdxHandleToInstanciatedPhysicalObject _hInstanciatedPhysicalObject);
HIE_tdxHandleToSuperObject fn_hGetPortalCamera(IPO_tdxHandleToInstanciatedPhysicalObject hIPO);
void fn_vUpdateIsFfbTable(unsigned char _ucJoyNb);
extern int scePadInfoMode(int, int, int, int);

#endif
