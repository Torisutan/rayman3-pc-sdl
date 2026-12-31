/* paced.c : a sound device for ALSA that nobody hears: it takes sound as fast as a real one, 44100 Hz, and writes it to a file.
 * The null device of ALSA takes everything at once, a game then plays its sounds in a hurry.
 *     gcc -m32 -shared -fPIC -O2 -DPIC paced.c -lasound -o libasound_module_pcm_paced.so
 * FOLDER/sound-PROCESS-NUMBER.raw: left and right, 16 bits; the time of the first sample, in milliseconds of the clock since the start of
 * the system, stands in the file of the same name with .time. Where the game was late there is silence. */
#include <alsa/asoundlib.h>
#include <alsa/pcm_external.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define C_uiRate      44100
#define C_uiFrameSize 4

typedef struct
{
    snd_pcm_ioplug_t io;
    char             szFolder[512];
    FILE            *p_stFile;
    int              bRuns;
    long long        llStart;       /* nanoseconds when the first frame was played */
    long long        llWritten;     /* frames since then, silence included */
    long long        llSilence;     /* of them, what this device put in */
} tdstPaced;

static long long fn_llNow(void)
{
    struct timespec st;

    clock_gettime(CLOCK_MONOTONIC, &st);
    return st.tv_sec * 1000000000LL + st.tv_nsec;
}

static void fn_vSilence(tdstPaced *p, long long llFrames)
{
    static const char a_cNothing[4096];

    p->llWritten += llFrames;
    p->llSilence += llFrames;
    for (llFrames *= C_uiFrameSize; llFrames > 0 && p->p_stFile; llFrames -= (long long)sizeof(a_cNothing))
        fwrite(a_cNothing, 1, llFrames < (long long)sizeof(a_cNothing) ? (size_t)llFrames : sizeof(a_cNothing), p->p_stFile);
}

/* frames played, never more than were written */
static long long fn_llPlayed(tdstPaced *p)
{
    long long ll;

    if (!p->bRuns)
        return 0;
    ll = (fn_llNow() - p->llStart) * C_uiRate / 1000000000LL;
    if (ll > p->llWritten)
        fn_vSilence(p, ll - p->llWritten);
    return ll;
}

static int fn_iStart(snd_pcm_ioplug_t *io)
{
    tdstPaced *p = io->private_data;

    p->bRuns = 1;
    p->llStart = fn_llNow();
    return 0;
}

static int fn_iStop(snd_pcm_ioplug_t *io)
{
    ((tdstPaced *)io->private_data)->bRuns = 0;
    return 0;
}

static int fn_iPrepare(snd_pcm_ioplug_t *io)
{
    tdstPaced  *p = io->private_data;
    static int  s_iNumber;
    char        szName[600];
    FILE       *p_stTime;

    p->bRuns = 0;
    p->llWritten = p->llSilence = 0;
    if (p->p_stFile)
        fclose(p->p_stFile);
    snprintf(szName, sizeof(szName), "%s/sound-%d-%02d.raw", p->szFolder, getpid(), s_iNumber++);
    p->p_stFile = fopen(szName, "wb");
    strcpy(strrchr(szName, '.'), ".time");
    p_stTime = fopen(szName, "w");
    if (p_stTime)
    {
        fprintf(p_stTime, "%lld\n", fn_llNow() / 1000000);
        fclose(p_stTime);
    }
    return 0;
}

static snd_pcm_sframes_t fn_lPointer(snd_pcm_ioplug_t *io)
{
    tdstPaced *p = io->private_data;
    long long  llPlayed = fn_llPlayed(p);

    return (snd_pcm_sframes_t)((llPlayed - p->llSilence) % io->buffer_size);
}

static snd_pcm_sframes_t fn_lTransfer(snd_pcm_ioplug_t *io, const snd_pcm_channel_area_t *p_stAreas, snd_pcm_uframes_t ulOffset, snd_pcm_uframes_t ulSize)
{
    tdstPaced *p = io->private_data;

    fn_llPlayed(p);
    if (p->p_stFile)
        fwrite((char *)p_stAreas->addr + (p_stAreas->first + p_stAreas->step * ulOffset) / 8, C_uiFrameSize, ulSize, p->p_stFile);
    p->llWritten += ulSize;
    return (snd_pcm_sframes_t)ulSize;
}

static int fn_iClose(snd_pcm_ioplug_t *io)
{
    tdstPaced *p = io->private_data;

    if (p->p_stFile)
        fclose(p->p_stFile);
    close(io->poll_fd);
    free(p);
    return 0;
}

static const snd_pcm_ioplug_callback_t gs_stCallback =
{
    .start = fn_iStart, .stop = fn_iStop, .pointer = fn_lPointer, .transfer = fn_lTransfer, .prepare = fn_iPrepare, .close = fn_iClose
};

SND_PCM_PLUGIN_DEFINE_FUNC(paced)
{
    static const unsigned int a_uiAccess[] = { SND_PCM_ACCESS_RW_INTERLEAVED, SND_PCM_ACCESS_MMAP_INTERLEAVED };
    static const unsigned int a_uiFormat[] = { SND_PCM_FORMAT_S16_LE };
    snd_config_iterator_t i, next;
    const char *szFolder = ".";
    tdstPaced *p;
    int iError;

    (void)root;
    snd_config_for_each(i, next, conf)
    {
        snd_config_t *p_stEntry = snd_config_iterator_entry(i);
        const char *szId;

        if (snd_config_get_id(p_stEntry, &szId) >= 0 && !strcmp(szId, "folder"))
            snd_config_get_string(p_stEntry, &szFolder);
    }
    if (stream != SND_PCM_STREAM_PLAYBACK)
        return -EINVAL;
    p = calloc(1, sizeof(*p));
    if (!p)
        return -ENOMEM;
    snprintf(p->szFolder, sizeof(p->szFolder), "%s", szFolder);
    p->io.version = SND_PCM_IOPLUG_VERSION;
    p->io.name = "a device that nobody hears";
    p->io.callback = &gs_stCallback;
    p->io.private_data = p;
    p->io.poll_fd = open("/dev/null", O_WRONLY);
    p->io.poll_events = POLLOUT;
    iError = snd_pcm_ioplug_create(&p->io, name, stream, mode);
    if (iError < 0)
    {
        close(p->io.poll_fd);
        free(p);
        return iError;
    }
    snd_pcm_ioplug_set_param_list(&p->io, SND_PCM_IOPLUG_HW_ACCESS, 2, a_uiAccess);
    snd_pcm_ioplug_set_param_list(&p->io, SND_PCM_IOPLUG_HW_FORMAT, 1, a_uiFormat);
    snd_pcm_ioplug_set_param_minmax(&p->io, SND_PCM_IOPLUG_HW_CHANNELS, 2, 2);
    snd_pcm_ioplug_set_param_minmax(&p->io, SND_PCM_IOPLUG_HW_RATE, C_uiRate, C_uiRate);
    snd_pcm_ioplug_set_param_minmax(&p->io, SND_PCM_IOPLUG_HW_PERIOD_BYTES, 256, 65536);
    snd_pcm_ioplug_set_param_minmax(&p->io, SND_PCM_IOPLUG_HW_PERIODS, 2, 64);
    snd_pcm_ioplug_set_param_minmax(&p->io, SND_PCM_IOPLUG_HW_BUFFER_BYTES, 1024, 1 << 20);
    *pcmp = p->io.pcm;
    return 0;
}

SND_PCM_PLUGIN_SYMBOL(paced);
