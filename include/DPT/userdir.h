#ifndef __DPT_USERDIR_H__
#define __DPT_USERDIR_H__

#include "acp_base.h"

/* where the settings, the saved games and the pictures of the album are. In this order:
     RAYMAN3_USER_DIR, a folder for all of them (for programs that start the game)
     the folder of the game, when it holds "portable.txt"
     the folders of the user
   What the user has from before is copied there once; the old files stay */
void DPT_fn_vInitUserFolder(void);

char *DPT_fn_szGetUbiIniFile(void);
char *DPT_fn_szGetSaveGameFolder(void);
char *DPT_fn_szGetSnapShotFolder(void);
char *fn_szGetSaveGamePathOfUbiIni(void);
ACP_tdxBool DPT_fn_bCreateFolder(const char *szFolder);

/* the working directory becomes the folder with the data of the game: RAYMAN3_GAME_DIR, that of the program, or the one it was started in */
ACP_tdxBool DPT_fn_bGoToGameFolder(void);
/* the same; when it is in none of them, the folder the player chose before, or a dialog asks for it */
ACP_tdxBool DPT_fn_bFindGameFolder(void);

#endif
