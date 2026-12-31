#ifndef __RM3_SPECIF_SDL_GAMEITF_H__
#define __RM3_SPECIF_SDL_GAMEITF_H__

struct SDL_Window;

/* the program without what is different on every system: window, cursor, messages, pause */
struct SDL_Window *GAM_fn_p_stGetWindow(void);
/* the renderer could not begin: the one in use before it, else the next of the list, in a window of its own; 0 when all were tried */
int GAM_fn_bTakeOtherDriver(void);
void GAM_fn_vInitTexts(const char *szLanguage);
int GAM_fn_iRunGame(const char *szCmdLine, int bFullScreen);

#endif
