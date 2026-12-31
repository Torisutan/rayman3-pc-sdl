#ifndef __INO_INOMAIN_H__
#define __INO_INOMAIN_H__
#include "acp_base.h"

struct stAxisCaps {
    long m_lCenter;
    long m_lRange;
    long m_lThreshold;
};

struct stDevCaps {
    unsigned char m_ucNbButtons;
    unsigned long m_ulCapsFlags;
    unsigned char m_ucForceFeedBack;
};

struct stDevState {
    unsigned char m_ucStatus;
};

struct stDevice {
    unsigned short m_uwType;
    struct stDevCaps *m_p_stCaps;
    struct stDevState *m_p_stState;
    unsigned long m_ulLastTimeCount;
    short m_wHistoricSize;
    short m_wHistoricHead;
    short m_wRecordNumber;
    void *m_pvHistoric;
    short (*m_pfnRead)(struct stDevice*);
};

struct stDevice* INO_fn_hCreateDevice(unsigned short _uwType, short _wHistoricSize);
void INO_fn_vRelease(void);
short INO_fn_wActivateDevice(struct stDevice* _hDev);
short INO_fn_wDeactivateDevice(struct stDevice* _hDev);
short INO_fn_wInvalidateHandle(struct stDevice** hDev);
short INO_fn_wReadAllDevices(unsigned short _uwType);

#define INO_C_ucActivated           (1 << 4)
#define INO_C_ucButtonDown          0x80
#define INO_C_ucConnected           1
#define INO_C_ucKeyDown             INO_C_ucButtonDown
#define INO_C_uwJoystick            0x14
#define INO_C_uwKeyboard	         0x13
#define INO_C_uwMouse		         0x12
#define INO_C_wNbMaxAxis            8
#define INO_C_wNbMaxDevice          20
#define INO_M_bIsConnected(hDev) (((hDev)->m_p_stState->m_ucStatus & INO_C_ucConnected) != 0)
#define INO_M_ucNbButtons(hDev)  ((hDev)->m_p_stCaps->m_ucNbButtons)
#define INO_M_wReadDevice(hDev)  ((hDev)->m_pfnRead(hDev))

#endif
