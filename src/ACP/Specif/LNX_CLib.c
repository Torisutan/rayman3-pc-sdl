#include <ctype.h>
#include "acp_base.h"

/* what the C library of Windows has and that of Linux lacks, or does in another way */

char *_strupr(char *szString)
{
    char *pc;

    for (pc = szString; *pc != 0; pc++)
        *pc = toupper((unsigned char)*pc);
    return szString;
}

char *_strlwr(char *szString)
{
    char *pc;

    for (pc = szString; *pc != 0; pc++)
        *pc = tolower((unsigned char)*pc);
    return szString;
}

/* The numbers of Microsoft's library, which the game was made with: 0 to 0x7FFF, another sequence in every thread. That of glibc goes up to 0x7FFFFFFF. */
static __thread unsigned int gs_uiRandom = 1;

void ACP_fn_vSetRandomSeed(unsigned int uiSeed)
{
    gs_uiRandom = uiSeed;
}

int ACP_fn_iGetRandom(void)
{
    gs_uiRandom = gs_uiRandom * 214013 + 2531011;
    return (gs_uiRandom >> 16) & RAND_MAX;
}
