#ifndef SND_SNDINIFILE_HPP
#define SND_SNDINIFILE_HPP

#include "SND/sndtype.h"

/* dll/SND_CPA.INI may change the distances of the roll-off; what is not in it stays as it is */
void SND_fn_vReadIniRollOff(RollOffParam *p_stRollOff);

#endif
