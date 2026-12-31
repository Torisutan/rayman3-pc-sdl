#ifndef __DPT_SPECIF_USERDIR_H__
#define __DPT_SPECIF_USERDIR_H__

#include "acp_base.h"

/* longest folder of the user, with its end: the engine's paths have room for 260 letters */
#define DPT_C_lMaxUserFolder 160

/* the folders of the user for the settings and for the saved games */
ACP_tdxBool DPT_fn_bGetSystemFolders(char *szSettings, char *szSaves);
/* where the original game has its settings */
ACP_tdxBool DPT_fn_bGetOldIniFile(char *szPath, long lSize);
/* where the system put what the original game wrote to szPath without being allowed to */
ACP_tdxBool DPT_fn_bGetVirtualPath(const char *szPath, char *szVirtual, long lSize);

/* FALSE: szFolder does not hold the data of the game */
ACP_tdxBool DPT_fn_bSetGameFolder(const char *szFolder);
/* what became of the dialog for the folder */
enum DPT_tdeDialog_ { DPT_E_DialogWaiting, DPT_E_DialogPicked, DPT_E_DialogCancelled, DPT_E_DialogFailed };

/* szRecord: the file that remembers the choice */
ACP_tdxBool DPT_fn_bGoToRecordedGameFolder(const char *szRecord);
ACP_tdxBool DPT_fn_bAskForGameFolder(const char *szRecord);

#endif
