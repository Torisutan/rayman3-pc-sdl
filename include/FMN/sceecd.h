#ifndef __FMN_SCEECD_H__
#define __FMN_SCEECD_H__

struct SectorCache_ {
    unsigned int SectorNumber;
    signed char bValid;
    unsigned int lastaccess;
};

struct stFile_ {
    struct stFile_* pChild;
    unsigned int sector;
    unsigned int length;
    char name[16];
    unsigned int nb_sons;
};

#endif
