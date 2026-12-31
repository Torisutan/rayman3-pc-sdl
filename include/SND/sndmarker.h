#ifndef __SND_SNDMARKER_H__
#define __SND_SNDMARKER_H__

/* which markers the next sound asked for tells */
enum SND_eMarkers
{
    SND_E_NoMarkers = 0,
    SND_E_LipsMarkers = 1,
    SND_E_MusicMarkers = 2
};

#ifdef __cplusplus
extern "C"
{
#endif

extern unsigned char g_bUseMarkersForNextRequest;   /* SND_eMarkers */
extern char g_szMarker[2];                          /* the last marker of a voice */

#ifdef __cplusplus
}
#endif

#endif
