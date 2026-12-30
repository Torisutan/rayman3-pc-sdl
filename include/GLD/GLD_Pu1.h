#ifndef __GLD_GLD_PU1_H__
#define __GLD_GLD_PU1_H__

/* what a picture waits for before it is shown */
enum GLD_tdeSynchro_
{
    C_DefaultSynchro = 0xFE,
    C_NoSynchro = 0xFF
};

#define GLD_bFlipDevice(hDevice) GLD_bFlipDeviceWithSynchro(hDevice, C_NoSynchro)

#endif
