#ifndef __GAM_MAINCHAR_H__
#define __GAM_MAINCHAR_H__
#include "HDL.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstFamilyList_;

struct LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn {
    MC_tdxHandleToMainCharacterNode hFirstElementDyn;
    MC_tdxHandleToMainCharacterNode hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct tdstNodeMainCharacter_ {
    HIE_tdxHandleToSuperObject hNewCharacterForTheNextFrame;
    HIE_tdxHandleToSuperObject hCharacter;
    MC_tdxHandleToMainCharacterNode hNextBrotherDyn;
    MC_tdxHandleToMainCharacterNode hPrevBrotherDyn;
    struct LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn* hFatherDyn;
};

HIE_tdxHandleToSuperObject MC_fn_hGetCharacterInMainCharacterNode(MC_tdxHandleToMainCharacterNode hMainCharNode);
MC_tdxHandleToMainCharacterNode MC_fn_hGetFirstMainCharNode(void);
HIE_tdxHandleToSuperObject MC_fn_hGetNewMainCharacter(MC_tdxHandleToMainCharacterNode hMainCharNode);
MC_tdxHandleToMainCharacterNode MC_fn_hGetNextMainCharNode(MC_tdxHandleToMainCharacterNode hMainCharNode);
void MC_fn_vSetCharacterInMainCharacterNode(MC_tdxHandleToMainCharacterNode hMainCharNode, HIE_tdxHandleToSuperObject hCharacter);
void MC_fn_vSetNewMainCharacter(MC_tdxHandleToMainCharacterNode hMainCharNode, HIE_tdxHandleToSuperObject hCharacter);
void SND_fn_vResetLastMarker(void);
int fn_bGetVectorFromPhonem(struct MTH3D_tdstVector_* p_stVector, char cPhonem, struct tdstFamilyList_* p_stFamily);
unsigned char MC_fn_ucIsCharacterInMainCharacterList(HIE_tdxHandleToSuperObject hCharacter);

#endif
