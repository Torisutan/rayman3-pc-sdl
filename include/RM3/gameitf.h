#ifndef __RM3_GAMEITF_H__
#define __RM3_GAMEITF_H__

extern short g_h_AllCm_MainDisplayDevice;

short fn_hGetGLDDevice(unsigned int _ulValue);
void fn_v_EngMain_EmptyFunction__Fv(void);

int GAM_fn_bIsApplicationRunning(void);
void GAM_fn_vTreatMessages(void);
void GAM_fn_vClipCursor(void);
void GAM_fn_vUnclipCursor(void);
int GAM_fn_iPauseApplication(int _iReason);
int GAM_fn_iRestoreApplication(int _iReason);
void *fn_hGetDrawSemaphore(void);

void GAM_fn_vActivateClipCursor(void);
char *GAM_fn_szGetCmdLine(void);

/* the game goes on with another renderer, NULL: the same, and another Gli_Mode, NULL: the same; both are kept in Ubi.ini */
struct GLI_tdstDriver_;
void GAM_fn_vAskForScreen(const struct GLI_tdstDriver_ *p_stDriver, const char *szMode);

int GAM_fn_bIsSecondGame(void);
int GAM_fn_bGetDesktopSize(int *p_iWidth, int *p_iHeight);      /* in points of the picture */

#endif
