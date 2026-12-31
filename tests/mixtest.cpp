/* mixtest.cpp : the mixer (SND/Specif/sdl_sndbuffer.cpp) against the tables of retail and what the documentation of DirectSound says a buffer does: volume and left/right in hundredths of a
 * decibel, length of a sound by its frequency, loops without a gap, the signal when a half was played, the end.
 * No device is opened. python -I tools/mixtest.py
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SND/sndbuffer.hpp"

using namespace usnd;

static int gs_iBad = 0;

static void fn_vCheck(bool bOk, const char *szWhat, double dIs, double dShould)
{
    if (!bOk && gs_iBad++ < 30)
        printf("%s: %.9g, should be %.9g\n", szWhat, dIs, dShould);
}

static sWaveFormat fn_stFormat(int iChannels, int iBits, int iFrequency)
{
    sWaveFormat st = { 1, (unsigned short)iChannels, (unsigned int)iFrequency, 0, (unsigned short)(iChannels * iBits / 8), (unsigned short)iBits, 0 };

    st.nAvgBytesPerSec = st.nBlockAlign * iFrequency;
    return st;
}

int main(void)
{
    static short a_wData[4410 * 2];
    static float a_fOut[60000 * 2];
    int i, j;

    srand(1);
    for (i = 0; i < 4410 * 2; i++)
        a_wData[i] = (short)(rand() * 2 - 32768);

    /* as it is at its own frequency: every sample unchanged, then silence, and it has ended at the start */
    for (j = 1; j <= 2; j++)
    {
        sWaveFormat st = fn_stFormat(j, 16, 44100);
        sSoundBuffer *p = fn_p_stCreateBuffer(&st, 4410 * 2 * j);

        fn_vFillBuffer(p, 0, a_wData, 4410 * 2 * j);
        fn_vSetPan(p, 0.5f);
        fn_vSetVolume(p, 1.0f);
        fn_vPlay(p, false);
        fn_vMix(a_fOut, 5000);
        for (i = 0; i < 5000; i++)
        {
            float fLeft = i < 4410 ? a_wData[i * j] / 32768.0f : 0.0f, fRight = i < 4410 ? a_wData[i * j + j - 1] / 32768.0f : 0.0f;

            fn_vCheck(a_fOut[2 * i] == fLeft, "left", a_fOut[2 * i], fLeft);
            fn_vCheck(a_fOut[2 * i + 1] == fRight, "right", a_fOut[2 * i + 1], fRight);
        }
        fn_vCheck(!fn_bIsPlaying(p), "ended", 0, 1);
        fn_vCheck(fn_uiGetPos(p) == 0, "position at the end", fn_uiGetPos(p), 0);
        fn_vDeleteBuffer(p);
    }

    /* volume and left/right: a constant value, measured in decibels */
    {
        static const float a_fVolume[] = { 1.0f, 0.75f, 0.5f, 0.25f, 0.1f, 0.0f };
        static const double a_dVolume[] = { 0.0, -2.56, -6.18, -12.42, -20.75, -100.0 };       /* retail 0x00598c98: entries 127, 95, 63, 31, 12, 0 */
        static const float a_fPan[] = { 0.0f, 0.25f, 0.5f, 0.75f, 1.0f };
        static const double a_dPan[] = { -99.99, -17.63, 0.0, 17.63, 99.99 };                  /* retail 0x00598e98: entries 0, 32, 64, 96, 128 */
        sWaveFormat st = fn_stFormat(1, 16, 22050);
        short a_wConstant[1000];
        sSoundBuffer *p = fn_p_stCreateBuffer(&st, sizeof(a_wConstant));

        for (i = 0; i < 1000; i++)
            a_wConstant[i] = 16384;
        fn_vFillBuffer(p, 0, a_wConstant, sizeof(a_wConstant));
        for (i = 0; i < 6; i++)
            for (j = 0; j < 5; j++)
            {
                double dLeft, dRight, dV = a_dVolume[i], dP = a_dPan[j];

                fn_vStop(p);
                fn_vSetVolume(p, a_fVolume[i]);
                fn_vSetPan(p, a_fPan[j]);
                fn_vPlay(p, true);
                fn_vMix(a_fOut, 100);
                dLeft = 20 * log10(a_fOut[100] / 0.5 + 1e-30);
                dRight = 20 * log10(a_fOut[101] / 0.5 + 1e-30);
                if (i == 5)
                {
                    fn_vCheck(a_fOut[100] == 0.0f && a_fOut[101] == 0.0f, "silence", a_fOut[100], 0);
                    continue;
                }
                fn_vCheck(fabs(dLeft - (dV - (dP > 0 ? dP : 0))) < 0.02, "decibels left", dLeft, dV - (dP > 0 ? dP : 0));
                fn_vCheck(fabs(dRight - (dV + (dP < 0 ? dP : 0))) < 0.02, "decibels right", dRight, dV + (dP < 0 ? dP : 0));
            }
        fn_vDeleteBuffer(p);
    }

    /* the frequency: length in frames of the output, and a sine stays a sine */
    for (i = 0; i < 4; i++)
    {
        static const float a_fFrequency[] = { 11025.0f, 22050.0f, 33000.0f, 60000.0f };
        sWaveFormat st = fn_stFormat(1, 16, 22050);
        short a_wSine[4000];
        sSoundBuffer *p = fn_p_stCreateBuffer(&st, sizeof(a_wSine));
        int iLast = 0;
        double dLength = 4000 * 44100.0 / a_fFrequency[i], dWorst = 0;

        for (j = 0; j < 4000; j++)
            a_wSine[j] = (short)floor(16000 * sin(j * 0.1) + 0.5);
        fn_vFillBuffer(p, 0, a_wSine, sizeof(a_wSine));
        fn_vSetVolume(p, 1.0f);
        fn_vSetPan(p, 0.5f);
        fn_vSetFrequency(p, a_fFrequency[i]);
        fn_vPlay(p, false);
        fn_vMix(a_fOut, 30000);
        for (j = 0; j < 30000; j++)
        {
            double dPos = j * (double)a_fFrequency[i] / 44100.0;

            if (a_fOut[2 * j] != 0.0f)
                iLast = j;
            if (dPos > 2 && dPos < 3990 && fabs(a_fOut[2 * j] - 16000 / 32768.0 * sin(dPos * 0.1)) > dWorst)
                dWorst = fabs(a_fOut[2 * j] - 16000 / 32768.0 * sin(dPos * 0.1));
        }
        fn_vCheck(fabs(iLast + 1 - dLength) <= 3, "length", iLast + 1, dLength);
        fn_vCheck(dWorst < 0.0005, "sine", dWorst, 0);
        fn_vDeleteBuffer(p);
    }

    /* a loop of two halves filled while it plays, as the streamed sounds do: no gap, no sample twice; one signal for each half */
    {
        sWaveFormat st = fn_stFormat(1, 16, 44100);
        short a_wHalf[1000];
        sSoundBuffer *p = fn_p_stCreateBuffer(&st, 2 * sizeof(a_wHalf));
        int iWritten = 0, iSignals = 0, iRead = 0, iHalf = 0;

        for (; iWritten < 2000; iWritten += 1000)
        {
            for (i = 0; i < 1000; i++)
                a_wHalf[i] = (short)((iWritten + i) % 30000 + 1);
            fn_vFillBuffer(p, iWritten * 2, a_wHalf, sizeof(a_wHalf));
        }
        fn_vSetVolume(p, 1.0f);
        fn_vSetPan(p, 0.5f);
        fn_vPlay(p, true);
        while (iRead < 100000)
        {
            fn_vMix(a_fOut, 256);
            for (i = 0; i < 256; i++, iRead++)
                fn_vCheck(a_fOut[2 * i] == (float)(iRead % 30000 + 1) / 32768.0f, "stream", a_fOut[2 * i] * 32768, iRead % 30000 + 1);
            if (fn_bIsHalfPlayed(p))
            {
                iSignals++;
                for (i = 0; i < 1000; i++)
                    a_wHalf[i] = (short)((iWritten + i) % 30000 + 1);
                fn_vFillBuffer(p, iHalf * 2000, a_wHalf, sizeof(a_wHalf));
                iHalf = !iHalf;
                iWritten += 1000;
            }
        }
        fn_vCheck(iSignals == iRead / 1000, "signals", iSignals, iRead / 1000);
        fn_vDeleteBuffer(p);
    }

    /* 8 bits: 128 is silence */
    {
        sWaveFormat st = fn_stFormat(1, 8, 44100);
        unsigned char a_uc[4] = { 128, 255, 0, 192 };
        sSoundBuffer *p = fn_p_stCreateBuffer(&st, 4);

        fn_vFillBuffer(p, 0, a_uc, 4);
        fn_vSetVolume(p, 1.0f);
        fn_vSetPan(p, 0.5f);
        fn_vPlay(p, false);
        fn_vMix(a_fOut, 4);
        fn_vCheck(a_fOut[0] == 0.0f && a_fOut[2] == 127 / 128.0f && a_fOut[4] == -1.0f && a_fOut[6] == 0.5f, "8 bits", a_fOut[2], 127 / 128.0);
        fn_vDeleteBuffer(p);
    }
    printf("%d wrong\n", gs_iBad);
    return gs_iBad != 0;
}
