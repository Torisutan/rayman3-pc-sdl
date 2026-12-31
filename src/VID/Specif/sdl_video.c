#include <SDL3/SDL.h>
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <string.h>
#include "VID/Specif/video.h"
#include "FIL/Specif/path.h"

/* the files are Bink's; FFmpeg reads them */
static struct VID_tdstVideo_ gs_stVideo;
static AVFormatContext *gs_p_stFile;
static AVCodecContext  *gs_p_stPictures;
static AVCodecContext  *gs_p_stSound;           /* NULL: without sound */
static AVStream        *gs_p_stPictureStream;
static int              gs_iSoundStream;
static AVPacket        *gs_p_stPacket;
static AVFrame         *gs_p_stPicture;
static AVFrame         *gs_p_stSamples;
static SDL_AudioStream *gs_p_stOutput;
static Uint64           gs_ui64Start;           /* when picture 1 was due, in ns */
static Uint64           gs_ui64Pause;           /* when the pause began; 0: none */

static AVCodecContext *fn_p_stOpenDecoder(const AVStream *p_stStream)
{
    const AVCodec *p_stCodec = avcodec_find_decoder(p_stStream->codecpar->codec_id);
    AVCodecContext *p_stDecoder = p_stCodec ? avcodec_alloc_context3(p_stCodec) : NULL;

    if (p_stDecoder && (avcodec_parameters_to_context(p_stDecoder, p_stStream->codecpar) < 0 || avcodec_open2(p_stDecoder, p_stCodec, NULL) < 0))
        avcodec_free_context(&p_stDecoder);
    return p_stDecoder;
}

/* what Bink made of its volume (measured) */
static float fn_fGain(long lVolume)
{
    return SDL_clamp((lVolume / 256 - 1) / 127.0f, 0.0f, 1.0f);
}

static void fn_vOpenSound(int iSoundTrack, long lVolume)
{
    AVStream *p_stFound = NULL;
    SDL_AudioSpec stSpec;
    unsigned int i;

    for (i = 0; i < gs_p_stFile->nb_streams; i++)
    {
        AVStream *p_stStream = gs_p_stFile->streams[i];

        if (p_stStream->codecpar->codec_type == AVMEDIA_TYPE_AUDIO && (p_stFound == NULL || p_stStream->id == iSoundTrack))
            p_stFound = p_stStream;
    }
    if (p_stFound == NULL || (gs_p_stSound = fn_p_stOpenDecoder(p_stFound)) == NULL)
        return;
    gs_iSoundStream = p_stFound->index;
    if (!SDL_InitSubSystem(SDL_INIT_AUDIO))
        return;
    stSpec.format = SDL_AUDIO_F32;
    stSpec.channels = gs_p_stSound->ch_layout.nb_channels;
    stSpec.freq = gs_p_stSound->sample_rate;
    gs_p_stOutput = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &stSpec, NULL, NULL);
    if (gs_p_stOutput)
        SDL_SetAudioStreamGain(gs_p_stOutput, fn_fGain(lVolume));
    else
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
}

void VID_fn_vCloseVideo(void)
{
    if (gs_p_stOutput)
    {
        SDL_DestroyAudioStream(gs_p_stOutput);
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        gs_p_stOutput = NULL;
    }
    avcodec_free_context(&gs_p_stPictures);
    avcodec_free_context(&gs_p_stSound);
    avformat_close_input(&gs_p_stFile);
    av_packet_free(&gs_p_stPacket);
    av_frame_free(&gs_p_stPicture);
    av_frame_free(&gs_p_stSamples);
    memset(&gs_stVideo, 0, sizeof(gs_stVideo));
}

struct VID_tdstVideo_ *VID_fn_p_stOpenVideo(const char *szFileName, int iSoundTrack, long lVolume)
{
    char szSystem[FIL_C_lMaxSystemPath];
    int iStream;

    av_log_set_level(AV_LOG_QUIET);
    if (avformat_open_input(&gs_p_stFile, FIL_fn_szGetSystemPath(szFileName, szSystem), NULL, NULL) < 0)
        return NULL;
    iStream = av_find_best_stream(gs_p_stFile, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
    gs_p_stPacket = av_packet_alloc();
    gs_p_stPicture = av_frame_alloc();
    gs_p_stSamples = av_frame_alloc();
    if (iStream >= 0)
    {
        gs_p_stPictureStream = gs_p_stFile->streams[iStream];
        gs_p_stPictures = fn_p_stOpenDecoder(gs_p_stPictureStream);
    }
    if (gs_p_stPictures == NULL || gs_p_stPacket == NULL || gs_p_stPicture == NULL || gs_p_stSamples == NULL
        || gs_p_stPictureStream->avg_frame_rate.num <= 0 || gs_p_stPictureStream->avg_frame_rate.den <= 0)
    {
        VID_fn_vCloseVideo();
        return NULL;
    }
    gs_stVideo.ulWidth = gs_p_stPictures->width;
    gs_stVideo.ulHeight = gs_p_stPictures->height;
    gs_stVideo.ulNbPictures = (unsigned long)gs_p_stPictureStream->duration;
    fn_vOpenSound(iSoundTrack, lVolume);
    return &gs_stVideo;
}

void VID_fn_vStartVideo(void)
{
    if (gs_stVideo.ulPicture != 0)
    {
        av_seek_frame(gs_p_stFile, gs_p_stPictureStream->index, 0, AVSEEK_FLAG_BACKWARD);
        avcodec_flush_buffers(gs_p_stPictures);
        if (gs_p_stSound)
            avcodec_flush_buffers(gs_p_stSound);
        gs_stVideo.ulPicture = 0;
    }
    gs_ui64Pause = 0;
    gs_ui64Start = SDL_GetTicksNS();
    if (gs_p_stOutput)
        SDL_ResumeAudioStreamDevice(gs_p_stOutput);
}

int VID_fn_iGetNbPicturesDue(void)
{
    AVRational stRate = gs_p_stPictureStream->avg_frame_rate;
    Uint64 ui64Time = (gs_ui64Pause ? gs_ui64Pause : SDL_GetTicksNS()) - gs_ui64Start;

    return (int)(ui64Time * stRate.num / (SDL_NS_PER_SECOND * stRate.den)) + 1 - (int)gs_stVideo.ulPicture;
}

void VID_fn_vRest(unsigned long ulTime)
{
    SDL_Delay(ulTime);
}

static void fn_vPlaySamples(void)
{
    if (gs_p_stSamples->format == AV_SAMPLE_FMT_FLTP)
        SDL_PutAudioStreamPlanarData(gs_p_stOutput, (const void * const *)gs_p_stSamples->extended_data, gs_p_stSamples->ch_layout.nb_channels, gs_p_stSamples->nb_samples);
    else if (gs_p_stSamples->format == AV_SAMPLE_FMT_FLT)
        SDL_PutAudioStreamData(gs_p_stOutput, gs_p_stSamples->data[0], gs_p_stSamples->nb_samples * gs_p_stSamples->ch_layout.nb_channels * sizeof(float));
}

/* the sound in front of the picture goes to the output on the way */
ACP_tdxBool VID_fn_bNextPicture(void)
{
    while (avcodec_receive_frame(gs_p_stPictures, gs_p_stPicture) < 0)
    {
        if (av_read_frame(gs_p_stFile, gs_p_stPacket) < 0)
            return FALSE;
        if (gs_p_stPacket->stream_index == gs_p_stPictureStream->index)
            avcodec_send_packet(gs_p_stPictures, gs_p_stPacket);
        else if (gs_p_stOutput && gs_p_stPacket->stream_index == gs_iSoundStream)
        {
            avcodec_send_packet(gs_p_stSound, gs_p_stPacket);
            while (avcodec_receive_frame(gs_p_stSound, gs_p_stSamples) >= 0)
                fn_vPlaySamples();
        }
        av_packet_unref(gs_p_stPacket);
    }
    gs_stVideo.ulPicture++;
    return TRUE;
}

/* colours as Bink's, to the last bit: every part is cut off for itself, towards 0 (tools/videotest.py) */
#define C_iOne          0x10000
#define C_iYToAll       76309
#define C_iVToRed       104597
#define C_iUToGreen     25675
#define C_iVToGreen     53279
#define C_iUToBlue      132206
#define C_iBlack        16
#define C_iNoColour     128

static unsigned char fn_ucClamp(int iValue)
{
    return (unsigned char)SDL_clamp(iValue, 0, 255);
}

void VID_fn_vCopyPicture(void *p_vDest, long lPitch, long lNbBits)
{
    const AVFrame *p_stPicture = gs_p_stPicture;
    unsigned long x, y;

    if (p_stPicture->format != AV_PIX_FMT_YUV420P)
        return;
    for (y = 0; y < gs_stVideo.ulHeight; y++)
    {
        const unsigned char *p_ucY = p_stPicture->data[0] + (int)y * p_stPicture->linesize[0];
        const unsigned char *p_ucU = p_stPicture->data[1] + (int)(y / 2) * p_stPicture->linesize[1];
        const unsigned char *p_ucV = p_stPicture->data[2] + (int)(y / 2) * p_stPicture->linesize[2];
        unsigned long  *p_ulDest = (unsigned long *)((char *)p_vDest + y * lPitch);
        unsigned short *p_uwDest = (unsigned short *)p_ulDest;

        for (x = 0; x < gs_stVideo.ulWidth; x++)
        {
            int iY = SDL_max(p_ucY[x] - C_iBlack, 0) * C_iYToAll / C_iOne, iU = p_ucU[x / 2] - C_iNoColour, iV = p_ucV[x / 2] - C_iNoColour;
            unsigned int uiRed = fn_ucClamp(iY + iV * C_iVToRed / C_iOne);
            unsigned int uiGreen = fn_ucClamp(iY - iU * C_iUToGreen / C_iOne - iV * C_iVToGreen / C_iOne);
            unsigned int uiBlue = fn_ucClamp(iY + iU * C_iUToBlue / C_iOne);

            if (lNbBits == 16)
                p_uwDest[x] = (unsigned short)((uiRed >> 3) << 11 | (uiGreen >> 2) << 5 | uiBlue >> 3);
            else
                p_ulDest[x] = 0xFF000000u | uiRed << 16 | uiGreen << 8 | uiBlue;
        }
    }
}

void VID_fn_vPauseVideo(ACP_tdxBool bPause)
{
    if (gs_p_stFile == NULL || bPause == (gs_ui64Pause != 0))
        return;
    if (bPause)
    {
        gs_ui64Pause = SDL_GetTicksNS();
        if (gs_p_stOutput)
            SDL_PauseAudioStreamDevice(gs_p_stOutput);
    }
    else
    {
        gs_ui64Start += SDL_GetTicksNS() - gs_ui64Pause;
        gs_ui64Pause = 0;
        if (gs_p_stOutput)
            SDL_ResumeAudioStreamDevice(gs_p_stOutput);
    }
}
