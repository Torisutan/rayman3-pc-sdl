/* videotest.c FILE.. : the pictures of the videos, against those of the original's library (tools/videotest.py) */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bink.h"
#include "VID/Specif/video.h"

/* the path layer asks for it when it lists files, which this test does not */
void *HMU_fn_p_vMalloc(unsigned int ulSize, unsigned char bTempMalloc)
{
    return malloc(ulSize);
}

int main(int argc, char *argv[])
{
    int i, iWrong = 0;

    BinkSetSoundOnOff(NULL, 0);
    for (i = 1; i < argc; i++)
    {
        HBINK hBink = BinkOpen(argv[i], BINKNOSKIP);
        struct VID_tdstVideo_ *p_stVideo = VID_fn_p_stOpenVideo(argv[i], 1, 0);
        unsigned char *p_ucOld, *p_ucNew;
        unsigned long ulPicture, ulSize, j, ulDiffer = 0, ulWorst = 0;
        double dSum = 0, dCount = 0;

        if (!hBink || !p_stVideo)
        {
            printf("%s: cannot be opened (%p, %p)\n", argv[i], (void *)hBink, (void *)p_stVideo);
            iWrong++;
            continue;
        }
        if (hBink->Width != p_stVideo->ulWidth || hBink->Height != p_stVideo->ulHeight || hBink->Frames != p_stVideo->ulNbPictures)
        {
            printf("%s: %lu x %lu, %lu pictures instead of %lu x %lu, %lu\n", argv[i], p_stVideo->ulWidth, p_stVideo->ulHeight, p_stVideo->ulNbPictures, hBink->Width, hBink->Height, hBink->Frames);
            iWrong++;
        }
        ulSize = hBink->Width * hBink->Height * 4;
        p_ucOld = (unsigned char *)calloc(ulSize, 1);
        p_ucNew = (unsigned char *)calloc(ulSize, 1);
        for (ulPicture = 1; ulPicture <= hBink->Frames; ulPicture++)
        {
            unsigned long ulHere = 0;

            BinkDoFrame(hBink);
            if (!VID_fn_bNextPicture())
            {
                printf("%s: ends before picture %lu\n", argv[i], ulPicture);
                iWrong++;
                break;
            }
            BinkCopyToBuffer(hBink, p_ucOld, hBink->Width * 4, hBink->Height, 0, 0, BINKSURFACE32 | BINKCOPYALL);
            VID_fn_vCopyPicture(p_ucNew, hBink->Width * 4, 32);
            for (j = 0; j < ulSize; j++)
                if ((j & 3) != 3)
                {
                    unsigned long d = abs(p_ucOld[j] - p_ucNew[j]);

                    dSum += d;
                    if (d > ulHere)
                        ulHere = d;
                }
            dCount += ulSize / 4 * 3;
            ulDiffer += ulHere != 0;
            if (ulHere > ulWorst)
                ulWorst = ulHere;
            if (ulPicture < hBink->Frames)
                BinkNextFrame(hBink);
        }
        printf("%s: %lu of %lu pictures differ, mean %.4f, at most %lu of 255\n", strrchr(argv[i], '/') ? strrchr(argv[i], '/') + 1 : argv[i], ulDiffer, ulPicture - 1, dSum / dCount, ulWorst);
        iWrong += ulWorst != 0;
        free(p_ucOld);
        free(p_ucNew);
        BinkClose(hBink);
        VID_fn_vCloseVideo();
    }
    printf("%d wrong\n", iWrong);
    return iWrong != 0;
}
