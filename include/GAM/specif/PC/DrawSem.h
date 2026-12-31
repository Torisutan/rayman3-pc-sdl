#ifndef GAM_SPECIF_PC_DRAWSEM_H
#define GAM_SPECIF_PC_DRAWSEM_H

/* the semaphore of who draws */
void GAM_fn_vWaitDrawSemaphore(void *hSemaphore);
void GAM_fn_vReleaseDrawSemaphore(void *hSemaphore);

#endif
