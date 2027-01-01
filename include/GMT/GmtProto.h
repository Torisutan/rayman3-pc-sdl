#ifndef __GMT_GMTPROTO_H__
#define __GMT_GMTPROTO_H__

#include "HDL.h"
#include "MTH/MTH3d.h"
#include "acp_base.h"

struct GMT_tdstCollideMaterial_ {
    short wTypeOfZone;
    unsigned short xIdentifier;
    struct MTH3D_tdstVector_ stDirection;
    MTH_tdxReal xCoeff;
    unsigned short wTypeForAi;
};

struct GMT_tdstGameMaterial_ {
    int hSoundMaterial;
    GMT_tdxHandleToCollideMaterial hCollideMaterial;
};

#define GMT_C_InvalidCollideMaterial ((struct GMT_tdstCollideMaterial_*)-1)

int GMT_fn_b_ulIsValid(GMT_tdxHandleToGameMaterial hGameMat);
void GMT_fn_vInitFor3DOS(void);
void GMT_fn_vInitGameMaterialErrorAndMemory(void);
void GMT_fn_vResetEntireMask(unsigned short* p_xMask);
ACP_tdxBool GMT_fn_xMultipleTestCollideIdentifier(GMT_tdxHandleToCollideMaterial hCollideMaterial, unsigned short xMask);
ACP_tdxBool GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(GMT_tdxHandleToGameMaterial hGameMat, unsigned short xMask);
ACP_tdxBool GMT_fn_xTestCollideIdentifierTypeOfGameMaterial(GMT_tdxHandleToGameMaterial hGameMat, short wType);
ACP_tdxBool GMT_fn_xTestCollideMaterialTypeOfIdentifier(GMT_tdxHandleToCollideMaterial _hCollideMat, unsigned short _uwType);

#define GMT_C_ulInvalidHandle ((struct GMT_tdstGameMaterial_*)(ptrdiff_t)(int)0xcdcdcdcd)   /* as WideArea.c widens it */

#endif
