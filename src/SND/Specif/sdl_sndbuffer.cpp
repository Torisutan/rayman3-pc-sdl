#include <SDL3/SDL_audio.h>
#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_mutex.h>
#include <SDL3/SDL_stdinc.h>
#include "SND/Specif/sdl_sndbuffer.hpp"

using namespace usnd;

#define C_uiFramesAtOnce  256
#define C_fMinFrequency   100.0f
#define C_fMaxFrequency   100000.0f
#define C_lSilence        (-10000)

/* hundredths of a decibel */
static const long gs_a128_lVolume[128] =
{
    -10000, -4216, -3632, -3284, -3035, -2841, -2682, -2547, -2431, -2327, -2235, -2152,
    -2075, -2005, -1940, -1880, -1823, -1770, -1720, -1672, -1627, -1584, -1543, -1504,
    -1467, -1431, -1396, -1363, -1331, -1300, -1271, -1242, -1214, -1187, -1160, -1135,
    -1110, -1086, -1063, -1040, -1017, -996, -974, -954, -934, -914, -894, -875,
    -857, -839, -821, -804, -786, -770, -753, -737, -721, -706, -690, -675,
    -660, -646, -632, -618, -604, -590, -577, -563, -550, -537, -525, -512,
    -500, -488, -476, -464, -452, -441, -429, -418, -407, -396, -385, -375,
    -364, -354, -343, -333, -323, -313, -303, -294, -284, -274, -265, -256,
    -247, -237, -228, -219, -211, -202, -193, -185, -176, -168, -159, -151,
    -143, -135, -127, -119, -111, -103, -95, -87, -80, -72, -65, -57,
    -50, -43, -35, -28, -21, -14, -7, 0
};
static const long gs_a129_lPan[129] =
{
    -9999, -8801, -7414, -6603, -6027, -5580, -5214, -4904, -4636, -4398, -4186, -3993,
    -3817, -3654, -3503, -3362, -3230, -3105, -2987, -2875, -2769, -2667, -2569, -2476,
    -2386, -2299, -2215, -2134, -2056, -1979, -1905, -1833, -1763, -1694, -1627, -1562,
    -1497, -1435, -1373, -1312, -1253, -1194, -1137, -1080, -1024, -968, -914, -860,
    -806, -754, -701, -649, -598, -547, -496, -445, -395, -345, -296, -246,
    -197, -147, -98, -49, 0, 49, 98, 147, 197, 246, 296, 345,
    395, 445, 496, 547, 598, 649, 701, 754, 806, 860, 914, 968,
    1024, 1080, 1137, 1194, 1253, 1312, 1373, 1435, 1497, 1562, 1627, 1694,
    1763, 1833, 1905, 1979, 2056, 2134, 2215, 2299, 2386, 2476, 2569, 2667,
    2769, 2875, 2987, 3105, 3230, 3362, 3503, 3654, 3817, 3993, 4186, 4398,
    4636, 4904, 5214, 5580, 6027, 6603, 7414, 8801, 9999
};

static SDL_Mutex       *gs_p_stLock = NULL;
static SDL_AudioStream *gs_p_stStream = NULL;
static sSoundBuffer    *gs_p_stFirst = NULL;
static unsigned int     gs_uiFrequency = 44100;

static float fn_fGain(long lHundredths)
{
    return lHundredths <= C_lSilence ? 0.0f : SDL_powf(10.0f, lHundredths / 2000.0f);
}

static float fn_fSample(const sSoundBuffer *p_stBuffer, Sint64 llFrame, unsigned int uiChannel)
{
    unsigned int uiIndex;

    if (p_stBuffer->m_bLoop)
        llFrame = (llFrame + p_stBuffer->m_uiNbFrames) % p_stBuffer->m_uiNbFrames;
    else if (llFrame < 0 || llFrame >= p_stBuffer->m_uiNbFrames)
        return 0.0f;
    uiIndex = (unsigned int)llFrame * p_stBuffer->m_uiNbChannels + (p_stBuffer->m_uiNbChannels > 1 ? uiChannel : 0);
    if (p_stBuffer->m_b16Bits)
        return ((const Sint16 *)p_stBuffer->m_p_ucData)[uiIndex] / 32768.0f;
    return (p_stBuffer->m_p_ucData[uiIndex] - 128) / 128.0f;
}

/* between two samples: the curve through both that keeps the slope of their neighbours */
static float fn_fInterpolate(const sSoundBuffer *p_stBuffer, unsigned int uiChannel)
{
    Sint64 llFrame = (Sint64)(p_stBuffer->m_ui64Pos >> 32);
    float  f = (Uint32)p_stBuffer->m_ui64Pos / 4294967296.0f;
    float  f1 = fn_fSample(p_stBuffer, llFrame, uiChannel);
    float  f0, f2, f3;

    if (f == 0.0f)
        return f1;
    f0 = fn_fSample(p_stBuffer, llFrame - 1, uiChannel);
    f2 = fn_fSample(p_stBuffer, llFrame + 1, uiChannel);
    f3 = fn_fSample(p_stBuffer, llFrame + 2, uiChannel);
    return f1 + 0.5f * f * (f2 - f0 + f * (2.0f * f0 - 5.0f * f1 + 4.0f * f2 - f3 + f * (3.0f * (f1 - f2) + f3 - f0)));
}

static void fn_vMixBuffer(sSoundBuffer *p_stBuffer, float *p_fOut, unsigned int uiNbFrames)
{
    Uint64       ui64Step = ((Uint64)p_stBuffer->m_uiFrequency << 32) / gs_uiFrequency;
    Uint64       ui64End = (Uint64)p_stBuffer->m_uiNbFrames << 32;
    Uint64       ui64Half = ui64End / 2;
    float        a2_fGain[C_uiNbChannels];
    float        a2_fStep[C_uiNbChannels];
    unsigned int i, uiChannel;

    a2_fGain[0] = fn_fGain(p_stBuffer->m_lVolume) * fn_fGain(p_stBuffer->m_lPan > 0 ? -p_stBuffer->m_lPan : 0);
    a2_fGain[1] = fn_fGain(p_stBuffer->m_lVolume) * fn_fGain(p_stBuffer->m_lPan < 0 ? p_stBuffer->m_lPan : 0);
    for (uiChannel = 0; uiChannel < C_uiNbChannels; uiChannel++)
    {
        if (p_stBuffer->m_bNewStart)
            p_stBuffer->m_a2_fGain[uiChannel] = a2_fGain[uiChannel];
        a2_fStep[uiChannel] = (a2_fGain[uiChannel] - p_stBuffer->m_a2_fGain[uiChannel]) / uiNbFrames;
    }
    p_stBuffer->m_bNewStart = false;
    for (i = 0; i < uiNbFrames && p_stBuffer->m_bPlaying; i++)
    {
        Uint64 ui64Pos = p_stBuffer->m_ui64Pos;

        for (uiChannel = 0; uiChannel < C_uiNbChannels; uiChannel++)
            p_fOut[i * C_uiNbChannels + uiChannel] += fn_fInterpolate(p_stBuffer, uiChannel) * (p_stBuffer->m_a2_fGain[uiChannel] + a2_fStep[uiChannel] * i);
        p_stBuffer->m_ui64Pos += ui64Step;
        if ((ui64Pos < ui64Half && p_stBuffer->m_ui64Pos >= ui64Half) || p_stBuffer->m_ui64Pos >= ui64End)
            p_stBuffer->m_bHalfPlayed = true;
        if (p_stBuffer->m_ui64Pos >= ui64End)
        {
            if (p_stBuffer->m_bLoop)
                p_stBuffer->m_ui64Pos %= ui64End;
            else
            {
                p_stBuffer->m_ui64Pos = 0;
                p_stBuffer->m_bPlaying = false;
            }
        }
    }
    for (uiChannel = 0; uiChannel < C_uiNbChannels; uiChannel++)
        p_stBuffer->m_a2_fGain[uiChannel] = a2_fGain[uiChannel];
}

void usnd::fn_vMix(float *p_fOut, unsigned int uiNbFrames)
{
    sSoundBuffer *p_stBuffer;

    SDL_memset(p_fOut, 0, uiNbFrames * C_uiNbChannels * sizeof(float));
    SDL_LockMutex(gs_p_stLock);
    for (p_stBuffer = gs_p_stFirst; p_stBuffer; p_stBuffer = p_stBuffer->m_p_stNext)
        if (p_stBuffer->m_bPlaying)
            fn_vMixBuffer(p_stBuffer, p_fOut, uiNbFrames);
    SDL_UnlockMutex(gs_p_stLock);
}

static void SDLCALL fn_vGetSound(void *pv_Param, SDL_AudioStream *p_stStream, int iNeeded, int iTotal)
{
    float a_fOut[C_uiFramesAtOnce * C_uiNbChannels];

    for (; iNeeded > 0; iNeeded -= (int)sizeof(a_fOut))
    {
        fn_vMix(a_fOut, C_uiFramesAtOnce);
        SDL_PutAudioStreamData(p_stStream, a_fOut, sizeof(a_fOut));
    }
}

static bool fn_bOpenDevice(void)
{
    SDL_AudioSpec st_Spec = { SDL_AUDIO_F32, C_uiNbChannels, (int)gs_uiFrequency };

    if (!SDL_InitSubSystem(SDL_INIT_AUDIO))
        return false;
    gs_p_stStream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &st_Spec, fn_vGetSound, NULL);
    if (!gs_p_stStream)
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    return gs_p_stStream != NULL;
}

/* FIX(BUGS.md#108): without a device the sounds still have to end, scripts wait for them: SDL then only keeps the time */
bool usnd::fn_bInitMixer(unsigned int uiFrequency)
{
    gs_uiFrequency = uiFrequency;
    if (!gs_p_stLock)
        gs_p_stLock = SDL_CreateMutex();
    if (gs_p_stStream)
        return true;
    if (!fn_bOpenDevice())
    {
        SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER, "dummy", SDL_HINT_OVERRIDE);
        if (!fn_bOpenDevice())
            return false;
    }
    return SDL_ResumeAudioStreamDevice(gs_p_stStream);
}

void usnd::fn_vDesInitMixer(void)
{
    if (gs_p_stStream)
    {
        SDL_DestroyAudioStream(gs_p_stStream);
        gs_p_stStream = NULL;
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
}

sSoundBuffer *usnd::fn_p_stCreateBuffer(const sWaveFormat *p_stFormat, unsigned int uiSize)
{
    sSoundBuffer *p_stBuffer;

    if (uiSize < p_stFormat->nBlockAlign || !p_stFormat->nBlockAlign)
        return NULL;
    p_stBuffer = (sSoundBuffer *)SDL_calloc(1, sizeof(sSoundBuffer) + uiSize);
    if (!p_stBuffer)
        return NULL;
    p_stBuffer->m_p_ucData = (unsigned char *)(p_stBuffer + 1);
    p_stBuffer->m_uiSize = uiSize;
    p_stBuffer->m_uiFrameSize = p_stFormat->nBlockAlign;
    p_stBuffer->m_uiNbFrames = uiSize / p_stFormat->nBlockAlign;
    p_stBuffer->m_uiNbChannels = p_stFormat->nChannels;
    p_stBuffer->m_b16Bits = p_stFormat->wBitsPerSample == 16;
    p_stBuffer->m_uiFrequency = p_stFormat->nSamplesPerSec;
    SDL_LockMutex(gs_p_stLock);
    p_stBuffer->m_p_stNext = gs_p_stFirst;
    gs_p_stFirst = p_stBuffer;
    SDL_UnlockMutex(gs_p_stLock);
    return p_stBuffer;
}

void usnd::fn_vDeleteBuffer(sSoundBuffer *p_stBuffer)
{
    sSoundBuffer **p_p_stLink;

    SDL_LockMutex(gs_p_stLock);
    for (p_p_stLink = &gs_p_stFirst; *p_p_stLink; p_p_stLink = &(*p_p_stLink)->m_p_stNext)
        if (*p_p_stLink == p_stBuffer)
        {
            *p_p_stLink = p_stBuffer->m_p_stNext;
            break;
        }
    SDL_UnlockMutex(gs_p_stLock);
    SDL_free(p_stBuffer);
}

void usnd::fn_vFillBuffer(sSoundBuffer *p_stBuffer, unsigned int uiPos, const void *pv_Data, unsigned int uiSize)
{
    if (uiPos > p_stBuffer->m_uiSize || uiSize > p_stBuffer->m_uiSize - uiPos)
        return;
    SDL_LockMutex(gs_p_stLock);
    SDL_memcpy(p_stBuffer->m_p_ucData + uiPos, pv_Data, uiSize);
    SDL_UnlockMutex(gs_p_stLock);
}

void usnd::fn_vPlay(sSoundBuffer *p_stBuffer, bool bLoop)
{
    SDL_LockMutex(gs_p_stLock);
    if (!p_stBuffer->m_bPlaying)
    {
        p_stBuffer->m_bNewStart = true;
        p_stBuffer->m_bHalfPlayed = false;
    }
    p_stBuffer->m_bLoop = bLoop;
    p_stBuffer->m_bPlaying = true;
    SDL_UnlockMutex(gs_p_stLock);
}

void usnd::fn_vStop(sSoundBuffer *p_stBuffer)
{
    SDL_LockMutex(gs_p_stLock);
    p_stBuffer->m_bPlaying = false;
    SDL_UnlockMutex(gs_p_stLock);
}

bool usnd::fn_bIsPlaying(sSoundBuffer *p_stBuffer)
{
    bool bPlaying;

    SDL_LockMutex(gs_p_stLock);
    bPlaying = p_stBuffer->m_bPlaying;
    SDL_UnlockMutex(gs_p_stLock);
    return bPlaying;
}

bool usnd::fn_bIsHalfPlayed(sSoundBuffer *p_stBuffer)
{
    bool bPlayed;

    SDL_LockMutex(gs_p_stLock);
    bPlayed = p_stBuffer->m_bHalfPlayed;
    p_stBuffer->m_bHalfPlayed = false;
    SDL_UnlockMutex(gs_p_stLock);
    return bPlayed;
}

void usnd::fn_vSetPos(sSoundBuffer *p_stBuffer, unsigned int uiPos)
{
    SDL_LockMutex(gs_p_stLock);
    p_stBuffer->m_ui64Pos = (Uint64)(uiPos / p_stBuffer->m_uiFrameSize % p_stBuffer->m_uiNbFrames) << 32;
    SDL_UnlockMutex(gs_p_stLock);
}

unsigned int usnd::fn_uiGetPos(sSoundBuffer *p_stBuffer)
{
    unsigned int uiPos;

    SDL_LockMutex(gs_p_stLock);
    uiPos = (unsigned int)(p_stBuffer->m_ui64Pos >> 32) * p_stBuffer->m_uiFrameSize;
    SDL_UnlockMutex(gs_p_stLock);
    return uiPos;
}

void usnd::fn_vSetVolume(sSoundBuffer *p_stBuffer, float f_Volume)
{
    SDL_LockMutex(gs_p_stLock);
    p_stBuffer->m_lVolume = gs_a128_lVolume[-(int)(f_Volume * -127.0f)];
    SDL_UnlockMutex(gs_p_stLock);
}

void usnd::fn_vSetPan(sSoundBuffer *p_stBuffer, float f_Pan)
{
    SDL_LockMutex(gs_p_stLock);
    p_stBuffer->m_lPan = gs_a129_lPan[-(int)(f_Pan * -128.0f)];
    SDL_UnlockMutex(gs_p_stLock);
}

void usnd::fn_vSetFrequency(sSoundBuffer *p_stBuffer, float f_Frequency)
{
    SDL_LockMutex(gs_p_stLock);
    p_stBuffer->m_uiFrequency = (unsigned int)SDL_clamp(f_Frequency, C_fMinFrequency, C_fMaxFrequency);
    SDL_UnlockMutex(gs_p_stLock);
}
