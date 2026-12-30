#include <string.h>
#include "AI.h"
#include "ERM.h"
#include "FIL.h"
#include "FMN.h"
#include "HMU.h"
#include "GAM/transition.h"
#include "PLD.h"
#include "LDR/Specif/u_string.h"

void FIL_fn_vFirstInit(void)
{
    if (g_ucFILModuleId == 255)
        g_ucFILModuleId = Erm_fn_ucInitErrMsg();
    g_stInternalGeneral.ucDisplayInformation = 255;
}
