#ifndef SND_SNDTIME_HPP
#define SND_SNDTIME_HPP

/* cycles of a processor with 3 GHz (sdl_timer.c) */
unsigned __int64 SND_fn_ui64GetCycles(void);
/* since 1601, in units of 100 nanoseconds */
unsigned __int64 SND_fn_ui64GetSystemTime(void);

#endif
