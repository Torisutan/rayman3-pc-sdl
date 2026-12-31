#include <stdio.h>
#include "SND/sndclink.hpp"

extern "C"
{
#include "Erm/CpaError.h"
}

void fn_vShowSoundError(const char *czMessage, const char *czFile, int iLine)
{
    char cz_Title[512];

    sprintf(cz_Title, "Error detected in file %s at line %d\r\n", czFile, iLine);
    Erm_fn_vShowError((char *)czMessage, cz_Title);
}
