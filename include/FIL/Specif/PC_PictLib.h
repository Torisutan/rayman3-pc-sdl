#ifndef __FIL_SPECIF_PC_PICTLIB_H__
#define __FIL_SPECIF_PC_PICTLIB_H__

#include <stdio.h>
#include <setjmp.h>
#include <jpeglib.h>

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

#endif
