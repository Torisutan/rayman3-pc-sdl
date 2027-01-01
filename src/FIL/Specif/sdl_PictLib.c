/* sdl_PictLib.c : PNG through SDL, JPEG through libjpeg. Only photos use them, if Ubi.ini names the format: the game's data has neither. */
#include <SDL3/SDL.h>
#include <stdio.h>
#include <string.h>
#include "FIL.h"
#include "HMU.h"
#include "FIL/Specif/PC_Pict.h"
#include "FIL/Specif/PC_PictLib.h"
#include "FIL/Specif/PC_ConcatFile.h"
#include "FIL/Specif/PC_Directory.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/path.h"

/* without a name the path is a picture in memory, of unknown size: no data has one of these formats there */
static void fn_vOpenToRead(struct FIL_tdstPictureFile_ *p_stFile, char *p_szPath, char *p_szFileName)
{
    char szPath[260];

    p_stFile->p_cData = NULL;
    if (p_szFileName == NULL)
        return;
    if (p_szPath != NULL && *p_szPath != 0)
        snprintf(szPath, sizeof(szPath), "%s\\%s", p_szPath, p_szFileName);
    else
        snprintf(szPath, sizeof(szPath), "%s", p_szFileName);
    FIL_fn_vOpenPictureFile(p_stFile, szPath, "rb", 0);
}

static void fn_vClearPicture(struct FIL_tdstGF_ *p_stGF)
{
    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucNumberOfLod = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->ulWidth = 0;
    p_stGF->ulHeight = 0;
    p_stGF->ulFormat = 0;
}

/* the whole file, to be freed with SDL_free */
static void *fn_p_vReadAll(FILE *pFile, size_t *p_ulSize)
{
    void *p_vData;
    long lSize;

    fseek(pFile, 0, SEEK_END);
    lSize = ftell(pFile);
    fseek(pFile, 0, SEEK_SET);
    p_vData = lSize > 0 ? SDL_malloc(lSize) : NULL;
    *p_ulSize = p_vData ? fread(p_vData, 1, lSize, pFile) : 0;
    return p_vData;
}

/* three bytes are blue, green, red; four are red, green, blue, alpha, as in the original */
void FIL_fn_vSavePNG(char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    SDL_Surface *p_stSurface;
    SDL_IOStream *p_stStream;
    FILE *pFile;
    void *p_vData;

    FIL_fn_bValidatePath("", p_szFileName);
    p_stSurface = SDL_CreateSurfaceFrom(p_stGF->ulWidth, p_stGF->ulHeight, p_stGF->ucBytesPerPixel == 4 ? SDL_PIXELFORMAT_RGBA32 : SDL_PIXELFORMAT_BGR24, p_stGF->p_ucBitMap,
                                        p_stGF->ulWidth * p_stGF->ucBytesPerPixel);
    p_stStream = SDL_IOFromDynamicMem();
    if (p_stSurface != NULL && p_stStream != NULL && SDL_SavePNG_IO(p_stSurface, p_stStream, false) && (pFile = FIL_fn_p_stOpen(p_szFileName, "wb")) != NULL)
    {
        p_vData = SDL_GetPointerProperty(SDL_GetIOProperties(p_stStream), SDL_PROP_IOSTREAM_DYNAMIC_MEMORY_POINTER, NULL);
        fwrite(p_vData, 1, (size_t)SDL_GetIOSize(p_stStream), pFile);
        fclose(pFile);
    }
    if (p_stStream != NULL)
        SDL_CloseIO(p_stStream);
    SDL_DestroySurface(p_stSurface);
}

/* SDL writes every PNG with alpha: what is opaque everywhere has three bytes */
static bool fn_bIsTransparent(SDL_Surface *p_stSurface)
{
    SDL_Surface *p_stAlpha = SDL_ConvertSurface(p_stSurface, SDL_PIXELFORMAT_RGBA32);
    bool bTransparent = false;
    int x, y;

    for (y = 0; p_stAlpha != NULL && y < p_stAlpha->h && !bTransparent; y++)
        for (x = 0; x < p_stAlpha->w && !bTransparent; x++)
            bTransparent = ((unsigned char *)p_stAlpha->pixels)[y * p_stAlpha->pitch + x * 4 + 3] != 255;
    SDL_DestroySurface(p_stAlpha);
    return bTransparent;
}

void FIL_fn_vLoadPNG(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    struct FIL_tdstPictureFile_ stFile;
    SDL_Surface *p_stRead, *p_stSurface = NULL;
    SDL_PixelFormat eFormat;
    void *p_vData;
    size_t ulSize;
    unsigned long i, ulBytesPerLine;

    fn_vOpenToRead(&stFile, p_szPath, p_szFileName);
    fn_vClearPicture(p_stGF);
    if (stFile.p_cData == NULL)
        return;
    p_vData = fn_p_vReadAll((FILE *)stFile.p_cData, &ulSize);
    FIL_fn_vClosePictureFile(&stFile);
    p_stRead = p_vData != NULL ? SDL_LoadPNG_IO(SDL_IOFromConstMem(p_vData, ulSize), true) : NULL;
    SDL_free(p_vData);
    if (p_stRead != NULL)
    {
        eFormat = fn_bIsTransparent(p_stRead) ? SDL_PIXELFORMAT_RGBA32 : SDL_PIXELFORMAT_BGR24;
        p_stSurface = SDL_ConvertSurface(p_stRead, eFormat);
        SDL_DestroySurface(p_stRead);
    }
    if (p_stSurface == NULL)
        return;
    p_stGF->ucBytesPerPixel = eFormat == SDL_PIXELFORMAT_RGBA32 ? 4 : 3;
    p_stGF->ulFormat = eFormat == SDL_PIXELFORMAT_RGBA32 ? FIL_C_ulFormat8888 : FIL_C_ulFormat888;
    p_stGF->ulWidth = p_stSurface->w;
    p_stGF->ulHeight = p_stSurface->h;
    ulBytesPerLine = p_stGF->ulWidth * p_stGF->ucBytesPerPixel;
    p_stGF->p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(ulBytesPerLine * p_stGF->ulHeight, 1);
    for (i = 0; i < p_stGF->ulHeight; i++)
        memcpy(p_stGF->p_ucBitMap + i * ulBytesPerLine, (unsigned char *)p_stSurface->pixels + i * p_stSurface->pitch, ulBytesPerLine);
    SDL_DestroySurface(p_stSurface);
}

void FIL_fn_vSaveJPG(char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    struct FIL_tdstPictureFile_ stFile;
    struct FIL_tdstJPG_ stJPG;
    JSAMPROW p_ucLine;
    unsigned long ulBytesPerLine;

    FIL_fn_bValidatePath("", p_szFileName);
    FIL_fn_vOpenPictureFile(&stFile, p_szFileName, "wb", 0);
    if (stFile.p_cData != NULL)
    {
        FIL_fn_vSwapRedAndBlue(p_stGF);
        stJPG.stCompress.err = jpeg_std_error(&stJPG.stError.stError);
        jpeg_create_compress(&stJPG.stCompress);
        jpeg_stdio_dest(&stJPG.stCompress, (FILE *)stFile.p_cData);
        stJPG.stCompress.image_width = p_stGF->ulWidth;
        stJPG.stCompress.image_height = p_stGF->ulHeight;
        stJPG.stCompress.input_components = 3;
        stJPG.stCompress.in_color_space = JCS_RGB;
        jpeg_set_defaults(&stJPG.stCompress);
        jpeg_start_compress(&stJPG.stCompress, 1);
        ulBytesPerLine = p_stGF->ulWidth * 3;
        while (stJPG.stCompress.next_scanline < stJPG.stCompress.image_height)
        {
            p_ucLine = &p_stGF->p_ucBitMap[stJPG.stCompress.next_scanline * ulBytesPerLine];
            jpeg_write_scanlines(&stJPG.stCompress, &p_ucLine, 1);
        }
        jpeg_finish_compress(&stJPG.stCompress);
        jpeg_destroy_compress(&stJPG.stCompress);
        FIL_fn_vClosePictureFile(&stFile);
        FIL_fn_vSwapRedAndBlue(p_stGF);
    }
}

void FIL_fn_vExitOnJPGError(j_common_ptr cinfo)
{
    longjmp(((struct FIL_tdstJPGError_ *)cinfo->err)->stJump, 1);
}

void FIL_fn_vLoadJPG(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF)
{
    struct FIL_tdstPictureFile_ stFile;
    struct FIL_tdstJPG_ stJPG;
    JSAMPARRAY d_p_ucLine;
    unsigned long ulBytesPerLine;

    fn_vOpenToRead(&stFile, p_szPath, p_szFileName);
    stJPG.p_ucBitMap = NULL;
    fn_vClearPicture(p_stGF);
    if (stFile.p_cData != NULL)
    {
        stJPG.stDecompress.err = jpeg_std_error(&stJPG.stError.stError);
        stJPG.stError.stError.error_exit = FIL_fn_vExitOnJPGError;
        if (setjmp(stJPG.stError.stJump) == 0)
        {
            jpeg_create_decompress(&stJPG.stDecompress);
            jpeg_stdio_src(&stJPG.stDecompress, (FILE *)stFile.p_cData);
            if (jpeg_read_header(&stJPG.stDecompress, 1) != 0)
            {
                if (stJPG.stError.stError.num_warnings != 0)
                {
                    jpeg_destroy_decompress(&stJPG.stDecompress);
                    FIL_fn_vClosePictureFile(&stFile);
                    return;
                }
                jpeg_start_decompress(&stJPG.stDecompress);
                p_stGF->ucBytesPerPixel = (unsigned char)stJPG.stDecompress.output_components;
                p_stGF->ulWidth = stJPG.stDecompress.image_width;
                p_stGF->ulHeight = stJPG.stDecompress.image_height;
                p_stGF->ulFormat = FIL_C_ulFormat888;
                stJPG.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(stJPG.stDecompress.image_width * stJPG.stDecompress.image_height * stJPG.stDecompress.output_components, 1);
                ulBytesPerLine = stJPG.stDecompress.output_width * stJPG.stDecompress.output_components;
                d_p_ucLine = (*stJPG.stDecompress.mem->alloc_sarray)((j_common_ptr)&stJPG.stDecompress, JPOOL_IMAGE, ulBytesPerLine, 1);
                if (stJPG.p_ucBitMap != NULL && d_p_ucLine != NULL)
                {
                    while (stJPG.stDecompress.output_scanline < stJPG.stDecompress.output_height)
                    {
                        jpeg_read_scanlines(&stJPG.stDecompress, d_p_ucLine, 1);
                        memcpy(stJPG.p_ucBitMap + (stJPG.stDecompress.output_scanline - 1) * ulBytesPerLine, d_p_ucLine[0], ulBytesPerLine);
                    }
                }
            }
            jpeg_destroy_decompress(&stJPG.stDecompress);
        }
        FIL_fn_vClosePictureFile(&stFile);
        p_stGF->p_ucBitMap = stJPG.p_ucBitMap;
        if (stJPG.p_ucBitMap != NULL)
            FIL_fn_vSwapRedAndBlue(p_stGF);
    }
}
