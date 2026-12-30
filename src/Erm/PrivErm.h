#ifndef __ERM_PRIVERM_H__
#define __ERM_PRIVERM_H__

#include <stdlib.h>

void exit(int);

#include "Erm/Specif/ErmBreak.h"

#define Erm_M_AnErrorWasRaised() Erm_M_vBreak()
#define Erm_M_Error_Exit() \
{ \
    Erm_M_AnErrorWasRaised(); \
    if (p_fn_ExitAppliCallBack) \
        p_fn_ExitAppliCallBack(); \
}

#endif
