#ifndef SND_SPECIF_PC_THREAD_HPP
#define SND_SPECIF_PC_THREAD_HPP

typedef unsigned long (__stdcall *tdpfn_ulThread)(void *pv_Param);

/* runs until the game ends, before the game when both have something to do */
void SND_fn_vStartThread(tdpfn_ulThread pfn_ulThread, void *pv_Param);
void SND_fn_vSleep(unsigned int uiMilliSeconds);

#endif
