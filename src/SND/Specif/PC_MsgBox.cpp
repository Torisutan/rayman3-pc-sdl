#include <windows.h>
#include <stdio.h>
#include "SND/sndclink.hpp"

void fn_vShowSoundError(const char *czMessage, const char *czFile, int iLine)
{
    char cz_Title[512];

    sprintf(cz_Title, "Error detected in file %s at line %d\r\n", czFile, iLine);
    MessageBox(NULL, cz_Title, czMessage, MB_OKCANCEL);
}
