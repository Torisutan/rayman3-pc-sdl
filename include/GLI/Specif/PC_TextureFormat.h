#ifndef __GLI_SPECIF_PC_TEXTUREFORMAT_H__
#define __GLI_SPECIF_PC_TEXTUREFORMAT_H__

struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;

#define GLI_C_lNbMaxTextures 1024
#define GLI_C_ulNoMemoryChannel 0xC0DE0005

extern struct GLI_tdstTexture_ *GLI_gs_aDEFTableOfTextureAlreadyRead[GLI_C_lNbMaxTextures];
extern unsigned long GLI_gs_aDEFTableOfTextureMemoryChannels[GLI_C_lNbMaxTextures];
extern struct GLI_tdstMaterial_ **GLI_g_pArrayOfVisualMaterial;

void TEX_vSetTextureQualityLevel(struct GLI_tdstTexture_ *p_stTexture, unsigned char ucValue);
void FUN_00485940(struct GLI_tdstTexture_ *p_stTexture, unsigned char ucValue);
char *GLI_fn_p_szGetTexturesPath(void);
struct GLI_tdstMaterial_ *fn_hGetVisualMaterialFromIndex(unsigned short uwIndex);
void GLI_fn_vUnallocTextureInChannel(unsigned char ucChannel);
void GLI_fn_vUnallocAllTextures(void);
long GLI_lComputeTexturesSize(unsigned char ucChannel);
long GLI_lGetBigestSizeOfTexture(void);
long GLI_lGetBigestSizeOfTextureInChannel(unsigned char ucChannel);

void TEX_vSetTextureCyclingMode(struct GLI_tdstTexture_ *_p_stTexture, unsigned char _ucNewCyclingMode);
void TEX_vSetTextureTilingMode(struct GLI_tdstTexture_ *p_stTexture, BOOL bTilingX, BOOL bTilingY);
unsigned char TEX_ucGetTextureQualityLevel(struct GLI_tdstTexture_ *p_stTexture);

#endif
