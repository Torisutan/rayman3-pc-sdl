#ifndef __GAM_ENGINE_H__
#define __GAM_ENGINE_H__
#include "acp_base.h"

extern int bChangedGamedataDirectory;
extern unsigned char g_a4_ucSectorDisplayPriority[4];
extern ACP_tdxBool g_bSectorDisplayPriorityFixed;

void DEMO_fn_vCloseFirstInit(void);
ACP_tdxBool fn_bEndOfGame(void);
ACP_tdxBool fn_bEndOfOneStep(void);
void fn_vChooseTheGoodDesInit(void);
void fn_vChooseTheGoodInit(void);
void fn_vOneTrame(void);

void fn_vNoEngine(int lUnused);
void fn_vNoDisplay(unsigned char ucViewport);
extern void (*p_fn_vDisplayAll)(unsigned char);
extern void (*p_fn_vEngine)(int);
extern void (*p_fn_vReadInput)(void);

int fn_iGetCurrentLanguage(void);

#endif
