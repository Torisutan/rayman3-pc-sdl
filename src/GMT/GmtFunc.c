#include <stddef.h>
#include "AI.h"
#include "ERM.h"
#include "MTH.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "GmtVProt.h"

unsigned char g_ucGmtModuleId = 255;

struct GMT_tdstGameMaterial_* (*GMT_p_fn_hVirtualCreate)(void);

void (*GMT_p_fn_vVirtualDestroy)(struct GMT_tdstGameMaterial_*);

void (*GMT_p_fn_vVirtualCopy)(struct GMT_tdstGameMaterial_*, struct GMT_tdstGameMaterial_*);

unsigned short GMT_fn_hGetCollideMaterialIdentifier(GMT_tdxHandleToCollideMaterial hCollideMaterial)
{
    return hCollideMaterial->xIdentifier;
}

struct MTH3D_tdstVector_* GMT_fn_p_stGetCollideMaterialDirectionHandle(GMT_tdxHandleToCollideMaterial hCollideMaterial)
{
    return &hCollideMaterial->stDirection;
}

MTH_tdxReal GMT_fn_xGetCollideMaterialCoeff(GMT_tdxHandleToCollideMaterial hCollideMaterial)
{
    return hCollideMaterial->xCoeff;
}

unsigned short GMT_fn_wGetCollideMaterialTypeForAi(GMT_tdxHandleToCollideMaterial hCollideMaterial)
{
    return hCollideMaterial->wTypeForAi;
}

ACP_tdxBool GMT_fn_xMultipleTestCollideIdentifier(GMT_tdxHandleToCollideMaterial hCollideMaterial, unsigned short xMask)
{
    unsigned short xIdentifier;

    xIdentifier = GMT_fn_hGetCollideMaterialIdentifier(hCollideMaterial);
    xIdentifier = (unsigned short)(xIdentifier & xMask);

    if (xIdentifier == xMask)
        return 1;
    else
        return 0;
}

void GMT_fn_vResetEntireMask(unsigned short* p_xMask)
{
    *p_xMask = 0;
}

void GMT_fn_vInitFor3DOS(void)
{
    GMT_p_fn_hVirtualCreate = GMT_fn_hCreateFor3DOS;
    GMT_p_fn_vVirtualCopy = GMT_fn_vCopyFor3DOS;
    GMT_p_fn_vVirtualDestroy = GMT_fn_vDestroyFor3DOS;
    GMT_fn_vInitGameMaterialErrorAndMemory();
}

GMT_tdxHandleToGameMaterial GMT_fn_hCreateFor3DOS(void)
{
    GMT_tdxHandleToGameMaterial hGameMat;

    hGameMat = (struct GMT_tdstGameMaterial_*)HMU_fn_p_vMalloc(sizeof(struct GMT_tdstGameMaterial_), 0);
    if (hGameMat != NULL) {
        hGameMat->hSoundMaterial = -1;
        hGameMat->hCollideMaterial = GMT_C_InvalidCollideMaterial;
        return hGameMat;
    }
    return NULL;
}

void GMT_fn_vCopyFor3DOS(GMT_tdxHandleToGameMaterial hDst, GMT_tdxHandleToGameMaterial hSrc)
{
    hDst->hSoundMaterial = hSrc->hSoundMaterial;
    hDst->hCollideMaterial = hSrc->hCollideMaterial;
}

void GMT_fn_vDestroyFor3DOS(GMT_tdxHandleToGameMaterial hGameMat)
{
    HMU_fn_vFree((void**)&hGameMat, 0);
}

void GMT_fn_vInitGameMaterialErrorAndMemory(void)
{
    if (g_ucGmtModuleId == 255)
        g_ucGmtModuleId = Erm_fn_ucInitErrMsg();
}

int GMT_fn_b_ulIsValid(GMT_tdxHandleToGameMaterial hGameMat)
{
    return hGameMat != (struct GMT_tdstGameMaterial_*)0xCDCDCDCD && hGameMat != NULL;
}

int GMT_fn_hGetSoundMaterial(GMT_tdxHandleToGameMaterial hGameMat)
{
    return hGameMat->hSoundMaterial;
}

GMT_tdxHandleToCollideMaterial GMT_fn_hGetCollideMaterial(GMT_tdxHandleToGameMaterial hGameMat)
{
    return hGameMat->hCollideMaterial;
}

ACP_tdxBool GMT_fn_xTestCollideIdentifierTypeOfGameMaterial(GMT_tdxHandleToGameMaterial hGameMat, short wType)
{
    GMT_tdxHandleToCollideMaterial hCollideMaterial;

    hCollideMaterial = GMT_fn_hGetCollideMaterial(hGameMat);
    if (hCollideMaterial == GMT_C_InvalidCollideMaterial)
        return 0;
    return GMT_fn_xTestCollideMaterialTypeOfIdentifier(hCollideMaterial, wType);
}

ACP_tdxBool GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(GMT_tdxHandleToGameMaterial hGameMat, unsigned short xMask)
{
    GMT_tdxHandleToCollideMaterial hCollideMaterial;

    if (xMask == 0)
        return 1;
    hCollideMaterial = GMT_fn_hGetCollideMaterial(hGameMat);
    if (hCollideMaterial == NULL || hCollideMaterial == GMT_C_InvalidCollideMaterial)
        return 0;
    return GMT_fn_xMultipleTestCollideIdentifier(hCollideMaterial, xMask);
}
