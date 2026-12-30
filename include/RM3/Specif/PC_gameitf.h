#ifndef __RM3_SPECIF_PC_GAMEITF_H__
#define __RM3_SPECIF_PC_GAMEITF_H__

/* the Windows side of the program: its window and its instance */
#include <windows.h>

HWND GAM_fn_hGetMainWindow(void);
HINSTANCE GAM_PC_fn_hGetAppInstance(void);
BOOL GAM_fn_bCreateMainWindow(HINSTANCE hInstance, int iShowCmd, BOOL bFullScreen);

/* Erm/CpaError.c: owner of the message boxes */
void Erm_fn_vSetWndHdl4Request(HWND hWin);

#endif
