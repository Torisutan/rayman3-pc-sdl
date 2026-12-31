#ifndef SND_SNDSYSTEM_HPP
#define SND_SNDSYSTEM_HPP

#include <windows.h>

struct sUsndParams
{
    sUsndParams(HWND hWnd);
    HWND           m_hWnd;
    int            m_iFormat;
    unsigned int   m_uiNbChannels;
    unsigned int   m_uiFrequency;
    unsigned char  m_ucNbBits;
    unsigned short m_uwNbBlockBytes;
    unsigned int   m_uiBufferTime;
    unsigned int   m_uiReadAheadTime;
};

void usnd_vInitSystem(const sUsndParams *p_stParams);
void usnd_vDesInitSystem(void);
extern "C" void usnd_vUpdateSystem(void);

#endif
