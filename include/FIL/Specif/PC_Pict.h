#ifndef _PC_PICT_H_
#define _PC_PICT_H_
#include "acp_base.h"

/* ulFormat: the bits of the components */
/* half of a pixel, all components at once: shifted by one, without the bits that fall into the next component */
#define FIL_C_ulHalf888    0x7F7F7F
#define FIL_C_ulHalf8888   0x7F7F7F7F
#define FIL_C_uwHalf565    0x7BEF
#define FIL_C_uwHalf4444   0x7777
#define FIL_C_uwHalf1555   0x3DEF
#define FIL_C_uwAlpha1555  0x8000

#define FIL_C_ulFormat8    8
#define FIL_C_ulFormat88   88
#define FIL_C_ulFormat565  565
#define FIL_C_ulFormat888  888
#define FIL_C_ulFormat1555 1555
#define FIL_C_ulFormat1888 1888
#define FIL_C_ulFormat4444 4444
#define FIL_C_ulFormat8888 8888

/* in front of the picture when a pixel has one byte */
#define FIL_C_ulPaletteSize 0x400

struct FIL_tdstGF_
{
    unsigned char *p_ucBitMap;
    unsigned char ucNumberOfLod;
    unsigned char ucBytesPerPixel;
    unsigned long ulWidth;
    unsigned long ulHeight;
    unsigned long ulFormat;
};

struct FIL_tdstPictureFile_
{
    ACP_tdxBool bInMemory;
    char *p_cData;
    char *p_cStart;
};

struct FIL_tdstGFHeader_
{
    unsigned long ulFormat;
    unsigned long ulWidth;
    unsigned long ulHeight;
    unsigned char ucBytesPerPixel;
    unsigned char ucNumberOfLod;
    unsigned char ucRepeatByte;
    unsigned char *p_ucBitMap;
};

/* what a .gf file has of it */
#define FIL_C_ulGFHeaderSize 15

/* lType */
#define FIL_C_lPixelInteger 0
#define FIL_C_lPixelFloat   1

struct FIL_tdstPixel_
{
    long lType;
    union { unsigned long ulValue; float fValue; } a4_uComponent[4];
};

/* uwType: "BM" */
#define FIL_C_uwTypeBMP 0x4D42

/* ucImageType */
/* a run of pixels: this bit for one that is repeated, the rest is the number less one */
#define FIL_C_ucTGARepeated     0x80
#define FIL_C_ucTGACountMask    0x7F
#define FIL_C_ucTGAAlpha8       8       /* ucDescriptor: eight bits of alpha */
#define FIL_C_ucTGAPalette      1
#define FIL_C_ucTGATrueColor    2
#define FIL_C_ucTGAGrey         3
#define FIL_C_ucTGATrueColorRLE 10

#pragma pack(push, 1)
struct FIL_tdstBMPFileHeader_
{
    unsigned short uwType;
    unsigned long ulSize;
    unsigned long ulReserved;
    unsigned long ulOffBits;
};

struct FIL_tdstBMPInfoHeader_
{
    unsigned long ulSize;
    unsigned long ulWidth;
    unsigned long ulHeight;
    unsigned short uwPlanes;
    unsigned short uwBitCount;
    unsigned long ulCompression;
    unsigned long ulSizeImage;
    unsigned long ulXPelsPerMeter;
    unsigned long ulYPelsPerMeter;
    unsigned long ulClrUsed;
    unsigned long ulClrImportant;
};

struct FIL_tdstTGAHeader_
{
    unsigned char ucImageIdLength;
    unsigned char ucColorMapType;
    unsigned char ucImageType;
    unsigned short uwColorMapOrigin;
    unsigned short uwColorMapLength;
    unsigned char ucColorMapEntrySize;
    unsigned short uwXOrigin;
    unsigned short uwYOrigin;
    unsigned short uwWidth;
    unsigned short uwHeight;
    unsigned char ucBitsPerPixel;
    unsigned char ucDescriptor;
};

struct FIL_tdstBMPHeader_
{
    struct FIL_tdstBMPFileHeader_ stFileHeader;
    struct FIL_tdstBMPInfoHeader_ stInfoHeader;
};
#pragma pack(pop)

struct FIL_tdstBMP_
{
    struct FIL_tdstBMPHeader_ stHeader;
    unsigned char *p_ucBitMap;
};

struct FIL_tdstTGA_
{
    struct FIL_tdstTGAHeader_ stHeader;
    unsigned char *p_ucImageId;
    unsigned char *p_ucColorMap;
    unsigned char *p_ucBitMap;
};

#endif
