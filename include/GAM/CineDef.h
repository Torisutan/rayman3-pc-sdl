#ifndef __GAM_CINEDEF_H__
#define __GAM_CINEDEF_H__
#include "HDL.h"
#include "acp_base.h"

struct CINE_tdstCineActor_;
struct CINE_tdstCine_;
struct MAT_tdstTransformation_;

struct tdstDemoCompressedTransform_ {
    unsigned short uwType;
    short a_sCoef[20];
};

ACP_tdxBool CINE_bCheckEndAllActors(CINE_tdxHandleToCine hCine);
void CINE_CheckEndCineActor(CINE_tdxHandleToCineActor hCineActor);
void CINE_SendRequestsBeginSounds(CINE_tdxHandleToCineActor hElement);
void CINE_SendRequestsEndSounds(CINE_tdxHandleToCineActor hElement);
CINE_tdxHandleToCine CINE_fn_hGetCineAtIndex(int iPos);
struct CINE_tdstCine_* CINE_fn_pFindCine(char* szName);
void CINE_fn_pResetCineList(void);
void SND_fn_vSetPan(int b_pan);
float fn_fUncompressNumber(short n);
void fn_vDecompressTransform(POS_tdxHandleToPosition hTransform, struct tdstDemoCompressedTransform_* _p_stCompressedTransform);
void fn_vLaunchEngineCinematics(CINE_tdxHandleToCine hCine);
void fn_vStopEngineCinematics(CINE_tdxHandleToCine hCine);

struct LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementOpt
{
    DEMO_tdxHandleToDemoSOElement hFirstElementSLk;
    DEMO_tdxHandleToDemoSOElement hLastElementSLk;
    int lNumberOfElementsSLk;
};
struct tdstDemoSOList_
{
    DEMO_tdxHandleToDemoSOElement hNextBrotherSLk;
    HIE_tdxHandleToSuperObject hCharacterSupObject;
    unsigned char ucReInit;
    unsigned char ucDeltaCounter;
    struct MTH3D_tdstVector_ _stTrs;
    struct tdstDemoCompressedTransform_ stCompressedTransform;
    short wStateNumber;
    unsigned short uwCurrentFrame;
    unsigned char ucActivate;
    unsigned char ucTransparence;
};

#endif
