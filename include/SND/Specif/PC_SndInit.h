#ifndef __PC_SNDINIT_H__
#define __PC_SNDINIT_H__

#include <windows.h>

/* what the sound module needs from the platform when it starts */
struct SND_tdstInitStruct
{
    HINSTANCE hProcessInstance;
    HWND      hMainWindow;
    HANDLE    hMutexDX;
};

#endif
