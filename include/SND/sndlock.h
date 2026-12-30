#ifndef __SND_SNDLOCK_H__
#define __SND_SNDLOCK_H__

/* the sound library's global lock, for C (src/SND/sndthread.cpp) */
void *SND_fn_pvLock(void);
void SND_fn_vUnlock(void);

#endif
