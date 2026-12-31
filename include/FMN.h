#ifndef __FMN_H__
#define __FMN_H__

#include "FMN/filemng.h"
#include "FMN/sceecd.h"

extern struct {
    char ax_cPhysicBuffer[2080];
    int p_cBuffer;
    int lBufferLength;
    int lBufferStartPosition;
    int lBufferIndex;
    int pstHandle;
    int lFilePosition;
    int lFileSize;
    int p_lEntries;
} FMN_ax_stFiles[8];

#endif
