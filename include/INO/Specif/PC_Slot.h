#ifndef __INO_SPECIF_PC_SLOT_H__
#define __INO_SPECIF_PC_SLOT_H__

#include "INO/Specif/dinput.h"

#define INO_PC_C_lDInputVersion3 0x0300     /* INO_PC_g_lDInputVersion: the DirectInput of Windows NT 4 */

#define INO_PC_C_cNbMaxEffect            3
#define INO_PC_C_cNbMaxPrecreatedEffect  20

typedef struct INO_stForceFeedBack_ {
    unsigned long        m_ulInUseUntil;
    DICONSTANTFORCE      m_stConstantForce;
    DIEFFECT             m_stEffect;
    DIENVELOPE           m_stEnvelope;
    LPDIRECTINPUTEFFECT  m_lpDIEffect;
} INO_stForceFeedBack;

typedef struct INO_PC_tdstDeviceSlot_ {
    DIDEVICEINSTANCEA     stInstance;
    LPDIRECTINPUTDEVICE8A lpDIDevice;
    INO_stForceFeedBack   m_stForceFeedBack[INO_PC_C_cNbMaxEffect];
    INO_stForceFeedBack   m_stForceFeedBackPrecreated[INO_PC_C_cNbMaxPrecreatedEffect];
    struct stDevice      *p_stDevice;
} INO_PC_tdstDeviceSlot;

#endif
