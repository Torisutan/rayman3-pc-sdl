#ifndef __GLI_SPECIF_TEXTU_ST_H__
#define __GLI_SPECIF_TEXTU_ST_H__
#include "MTH/MTH_Real.h"

/* ulTextureCaps */
#define GLI_C_ulTextureIsTransparent  0x00000008
#define GLI_C_ulTextureIsAdditive     0x00000020
#define GLI_C_ulTextureIsChromaKeyed  0x00000100    /* one bit of alpha */
#define GLI_C_ulTextureUsesAmbient    0x00000200    /* its sprites have the ambient color of the material */
#define GLI_C_ulTextureIsInFile       0x00008000
#define GLI_C_ulTextureIsGradient     0x00020000    /* the file holds one line, the square is computed from it */

struct GLI_tdstDriverTexture_;

struct GLI_tdstTexture_ {
    int bIsAvailable;
    unsigned char ucIsLoaded;
    unsigned char ucQualityLevel;
    void* p_vBitMap;
    void* p_vColorTable;
    struct GLI_tdstDriverTexture_* p_stSpecParam;
    unsigned int ulTextureCaps;
    unsigned short uwHeight;
    unsigned short uwWidth;
    unsigned short uwRealHeight;
    unsigned short uwRealWidth;
    MTH_tdxReal xAddU;
    MTH_tdxReal xAddV;
    int lIncrementIsEnable;
    unsigned int ulChromakeyColorRGBA;
    unsigned int ulBlendColorRGBA;
    int lNumberOfLod;
    unsigned int ulCompressionCounter;
    unsigned int ulTypeOfCompression;
    unsigned int ulTypeOfMipMapping;
    struct GLI_tdstTexture_* p_TextureOfSubstitution;
    unsigned char ucBilinearMode;
    unsigned char ucCyclingMode;
    char szFileName[128];
};

#endif
