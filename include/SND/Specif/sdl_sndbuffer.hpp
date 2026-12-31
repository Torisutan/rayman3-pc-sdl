#ifndef SND_SPECIF_SDL_SNDBUFFER_HPP
#define SND_SPECIF_SDL_SNDBUFFER_HPP

#include <SDL3/SDL_stdinc.h>
#include "SND/sndbuffer.hpp"

#define C_uiNbChannels    2

struct usnd::sSoundBuffer
{
    sSoundBuffer  *m_p_stNext;
    unsigned char *m_p_ucData;
    unsigned int   m_uiSize;
    unsigned int   m_uiNbFrames;
    unsigned int   m_uiNbChannels;
    unsigned int   m_uiFrameSize;
    bool           m_b16Bits;
    bool           m_bPlaying;
    bool           m_bLoop;
    bool           m_bHalfPlayed;
    bool           m_bNewStart;             /* the volume starts where it should be, later it glides */
    Uint64         m_ui64Pos;               /* in frames, 32 bits behind the point */
    unsigned int   m_uiFrequency;
    long           m_lVolume;
    long           m_lPan;
    float          m_a2_fGain[C_uiNbChannels];
};

#endif
