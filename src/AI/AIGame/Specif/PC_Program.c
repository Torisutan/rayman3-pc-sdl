#include <windows.h>
#include "AI/AIGame/Specif/PC_Program.h"

unsigned long AI_fn_ulGetProgramAddress(void)
{
    return (unsigned long)GetModuleHandle(NULL);
}
