#ifndef SND_SPECIF_PC_TIME_HPP
#define SND_SPECIF_PC_TIME_HPP

/* the processor's clock cycles since it was started */
unsigned __int64 SND_fn_ui64GetCycles(void);
/* in units of 100 nanoseconds */
unsigned __int64 SND_fn_ui64GetSystemTime(void);

#endif
