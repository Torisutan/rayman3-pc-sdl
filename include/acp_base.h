#ifndef __ACP_BASE_H__
#define __ACP_BASE_H__

typedef unsigned char ACP_tdxBool;
typedef signed short ACP_tdxIndex;

#define FALSE   0
#define INLINE		static __inline
#define TRUE    1

#ifndef _WIN32
/* what the C library of Windows has besides the standard */
#include <strings.h>
#define _stricmp strcasecmp
#define _strnicmp strncasecmp
#ifdef __cplusplus
extern "C" {
#endif
char *_strupr(char *szString);
char *_strlwr(char *szString);
#ifdef __cplusplus
}
#endif
#endif

#endif
