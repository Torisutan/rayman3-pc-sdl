#ifndef __FIL_SPECIF_PC_PICTLIB_H__
#define __FIL_SPECIF_PC_PICTLIB_H__

#include <stdio.h>
#include "FIL/Specif/jpeglib.h"
#include "FIL/Specif/png.h"

struct FIL_tdstJPGError_
{
    struct jpeg_error_mgr stError;
    jmp_buf stJump;
};

struct FIL_tdstJPG_
{
    struct FIL_tdstJPGError_ stError;
    struct jpeg_decompress_struct stDecompress;
    struct jpeg_compress_struct stCompress;
    unsigned char *p_ucBitMap;
};

struct FIL_tdstPNG_
{
    png_byte a8_ucSignature[8];
    png_structp hPng;
    png_infop hInfo;
    png_uint_32 ulWidth;
    png_uint_32 ulHeight;
    unsigned long ulBytesPerPixel;
    unsigned long ulBytesPerLine;
    int iBitDepth;
    int iColorType;
    double dGamma;
    png_bytepp d_p_ucLine;
    png_bytep p_ucBitMap;
};

#endif
