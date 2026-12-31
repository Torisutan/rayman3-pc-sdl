#ifndef __HMU_SCR_HMU_MAIN_H__
#define __HMU_SCR_HMU_MAIN_H__

struct sceDmaChan;
struct sceGsStoreImage;

typedef struct {
    unsigned DIR : 1;
    unsigned p0 : 1;
    unsigned MOD : 2;
    unsigned ASP : 2;
    unsigned TTE : 1;
    unsigned TIE : 1;
    unsigned STR : 1;
    unsigned p1 : 7;
    unsigned TAG : 16;
} tD_CHCR;
typedef struct {
    tD_CHCR chcr;
} sceDmaChan;
typedef struct {
    unsigned long data[14];
}  sceGsStoreImage;

struct sceGsStoreImage {
    unsigned char data[0x60];
};

#endif
