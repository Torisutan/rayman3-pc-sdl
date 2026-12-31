#ifndef __GAM_INITENG_H__
#define __GAM_INITENG_H__

#include "HDL.h"
#include "acp_base.h"
#include "MAT/matsprot.h"
#include "GAM/GameMenu2D/SoundMenu2D.h"

struct HIE_tdstSuperObject_;

enum tdeDisplayFixMode_
{
 DFM_DisplayAll       = 0xff,
 DFM_DisplayHitPoints = 0x01,
 DFM_DisplayGameSave  = 0x02,
 DFM_DisplayNothing   = 0x00,
 DFM_NumberOfMode
};

enum tdeInputMode_
{
 IM_Normal,
 IM_Commands,
 IM_NumberOfMode
};

extern ACP_tdxBool g_bFrozenWhenStart;
extern HIE_tdxHandleToSuperObject g_a_hSOCurrentMainSector[4];
extern union _SND_tduRefEvt g_stBeginMapSoundEvent;
extern int gp_lBeginMapSoundEventID;
extern ACP_tdxBool g_bBeginMapSoundEventFlag;
extern HIE_tdxHandleToSuperObject g_hLoadedSuperObjectRoot;

int GLD_bClearViewportWithChoice(short hDev, short hVP, short sChoice);
void GLI_fn_vInitInstantFadeIn(unsigned int ulNumberOfFrame);
void fn_vDesInitLevelLoop(void);
void fn_vFirstInitEngine(void);
void fn_vInitLevelLoop(void);
unsigned char EngineIsFrozen(void);
int GLD_bSetBackgroundColorForDevice(short hDevice, unsigned int crRGB);
void fn_vDesInitDeadLoop(void);
void fn_vInitDeadLoop(void);
void fn_vInitGameLoop(void);
void fn_vReinitTheMap(void);
void fn_vReinitTheStaticHierarchie(HIE_tdxHandleToSuperObject hSuperObject);
void fn_vLastDesinitEngine(void);

void fn_vSaveInitialPosOfDynSpos(void);
void fn_vCreateVertexBuffersOfFamilies(long _lPass);
void fn_vCreateVertexBuffersOfSectors(long _lPass);

void fn_vVerifySomeProgramVariables(void);

extern unsigned char g_ucCreatesBuffersOfFamilies;

struct stDynSpoInitialPosition {
    HIE_tdxHandleToSuperObject hDynSpo;
    struct MAT_tdstTransformation_ stMatrix;
};

#endif
