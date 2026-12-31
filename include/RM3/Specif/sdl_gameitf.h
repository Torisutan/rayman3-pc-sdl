#ifndef __RM3_SPECIF_SDL_GAMEITF_H__
#define __RM3_SPECIF_SDL_GAMEITF_H__

struct SDL_Window;

/* the program without what is different on every system: window, cursor, messages, pause */
struct SDL_Window *GAM_fn_p_stGetWindow(void);
/* the renderer asked for could not begin: the one before it again, in a window of its own; 0 when there is none */
int GAM_fn_bGoBackToLastDriver(void);
void GAM_fn_vInitTexts(const char *szLanguage);
int GAM_fn_iRunGame(const char *szCmdLine, int bFullScreen);

#endif
