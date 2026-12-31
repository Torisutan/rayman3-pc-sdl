#ifndef __FIL_SPECIF_PATH_H__
#define __FIL_SPECIF_PATH_H__

/* The paths of the game are written as on Windows: "\" or "/" between the parts, upper and lower case do not matter.
   Everything that asks the system for a file goes through here. */
#include <stdio.h>
#include "HDL.h"
#include "acp_base.h"

#define FIL_C_lMaxSystemPath 1024

/* a name looked for in a folder, whatever its letters */
struct FIL_tdstWantedName_
{
    char *szName;                   /* gets the letters the name has on the disk */
    size_t ulLength;
};

/* what FIL_fn_vSearchInFile looks for and has found */
struct FIL_tdstSearch_
{
    const char *szEnd;              /* the names end with this */
    unsigned long ulAttrib;
    char **d_szNames;
    int iNbNames;
};

#ifdef __cplusplus
extern "C" {
#endif

/* szSystem: the same file as the system wants it named; FIL_C_lMaxSystemPath letters. Returns szSystem */
char *FIL_fn_szGetSystemPath(const char *szPath, char *szSystem);

FILE *FIL_fn_p_stOpen(const char *szPath, const char *szMode);
ACP_tdxBool FIL_fn_bDoesPathExist(const char *szPath);
ACP_tdxBool FIL_fn_bRemoveFile(const char *szPath);
/* with those above it; TRUE when it is there already */
ACP_tdxBool FIL_fn_bMakeFolder(const char *szFolder);

ACP_tdxBool FIL_fn_bSetCurrentFolder(const char *szFolder);
/* without a separator at the end */
ACP_tdxBool FIL_fn_bGetCurrentFolder(char *szFolder, long lSize);

/* adds the names that fit, in order of the alphabet. szPattern: a folder, then "*", "*.*" or "*.ext"; ulAttrib: FIL_C_ulAttrib... */
void FIL_fn_vSearchInFile(FIL_tdxHandleToFileNameList hFileNameList, const char *szPattern, unsigned long ulAttrib);

#ifdef __cplusplus
}
#endif

#endif
