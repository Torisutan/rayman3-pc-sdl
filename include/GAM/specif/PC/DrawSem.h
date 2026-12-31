#ifndef GAM_SPECIF_PC_DRAWSEM_H
#define GAM_SPECIF_PC_DRAWSEM_H

/* the semaphore of who draws */
#define GAM_PC_M_bReleaseDrawSemaphore(hSemaphore) ReleaseSemaphore((hSemaphore), 1, NULL)
#define GAM_PC_M_ulWaitDrawSemaphore(hSemaphore)   WaitForSingleObject((hSemaphore), INFINITE)

#endif
