#include <stdio.h>
#include <string.h>
#include "SND/snddatadirectory.hpp"
#include "SND/sndinifile.hpp"

extern "C"
{
#include "FIL/FIL_Ini.h"
}

static const char gs_czIni[] = "dll\\SND_CPA.INI";
static const char gs_czNone[] = "None";

static void fn_vReadDistance(const char *czPath, const char *czKey, SndReal *p_rDistance)
{
    char  cz_Value[1024];
    float f_Value;

    FIL_fn_ulGetProfileString("Options", czKey, gs_czNone, cz_Value, sizeof(cz_Value) - 1, czPath);
    if (strcmp(cz_Value, gs_czNone) && sscanf(cz_Value, "%f", &f_Value) == 1)
        *p_rDistance = (SndReal)(f_Value * 65536.0f);
}

void SND_fn_vReadIniRollOff(RollOffParam *p_stRollOff)
{
    char cz_Path[1024];

    if (SND_fn_bResolveFileName(gs_czIni, cz_Path))
    {
        fn_vReadDistance(cz_Path, "SXD_DIST_SATUR", &p_stRollOff->rDistSatur);
        fn_vReadDistance(cz_Path, "SXD_DIST_BACK", &p_stRollOff->rDistBackGround);
    }
}
