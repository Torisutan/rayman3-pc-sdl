#ifndef __GAM_INPUT_H__
#define __GAM_INPUT_H__

extern unsigned char g_ucDisplayCenters;

void fn_vEngineReadInput(void);
void fn_vAnalyse3DOSSpecialInputActions(void);

extern int a_lCheatCodeVariable[];

extern void (*a_p_fnCheatCodeFonction[])(void);

#endif
