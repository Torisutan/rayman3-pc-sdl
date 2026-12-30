#ifndef __GLI_SPECIF_PC_TEXTUREFORMAT_H__
#define __GLI_SPECIF_PC_TEXTUREFORMAT_H__

struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;

extern struct GLI_tdstTexture_ *GLI_gs_aDEFTableOfTextureAlreadyRead[1024];
extern unsigned long GLI_gs_aDEFTableOfTextureMemoryChannels[1024];
extern struct GLI_tdstMaterial_ **GLI_g_pArrayOfVisualMaterial;

void TEX_vSetTextureQualityLevel(struct GLI_tdstTexture_ *p_stTexture, unsigned char ucValue);
void FUN_00485940(struct GLI_tdstTexture_ *p_stTexture, unsigned char ucValue);
char *FUN_00489fd0(void);
struct GLI_tdstMaterial_ *fn_hGetVisualMaterialFromIndex(unsigned short uwIndex);
void GLI_fn_vUnallocTextureInChannel(unsigned char ucChannel);
void GLI_fn_vUnallocAllTextures(void);
long GLI_lComputeTexturesSize(unsigned char ucChannel);
long GLI_lGetBigestSizeOfTexture(void);
long FUN_00499960(unsigned char ucChannel);

void TEX_vSetTextureCyclingMode(struct GLI_tdstTexture_ *_p_stTexture, unsigned char _ucNewCyclingMode);
void TEX_vSetTextureTilingMode(struct GLI_tdstTexture_ *p_stTexture, BOOL bTilingX, BOOL bTilingY);
unsigned char TEX_ucGetTextureQualityLevel(struct GLI_tdstTexture_ *p_stTexture);

#endif
