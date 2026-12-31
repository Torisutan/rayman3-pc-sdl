#ifndef __VID_H__
#define __VID_H__

#include "VID/Specif/VID_Specif.h"
#include "VID/Specif/vibuf.h"
#include "VID/VID_Pub.h"

enum {
    sceMpegCbError = 0,
    sceMpegCbNodata = 1,
    sceMpegCbStopDMA = 2,
    sceMpegCbRestartDMA = 3,
    sceMpegCbBackground = 4,
    sceMpegCbTimeStamp = 5,
    sceMpegCbStr = 6,
} ;

#define R3_VID_H

extern unsigned char g_ucVIDModuleId;

#endif
