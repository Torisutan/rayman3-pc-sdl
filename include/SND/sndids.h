#ifndef __SND_SNDIDS_H__
#define __SND_SNDIDS_H__

#include <stddef.h>

/* who makes a sound: the super object, and the one of its channel; -1 none, C_s32AllActors. As wide as a pointer, which it is */
typedef ptrdiff_t SND_tdxObjectId;

/* an open channel of a sample: the sound object that plays it, 0 none */
typedef size_t SND_tdxSampleChannel;

#endif
