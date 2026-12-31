#include "AI.h"
#include "IPO.h"
#include "SCT.h"
#include "SVG.h"

HIE_tdxHandleToSuperObject fn_hGetPortalCamera(IPO_tdxHandleToInstanciatedPhysicalObject hIPO)
{
    return hIPO->hPortalCamera;
}
