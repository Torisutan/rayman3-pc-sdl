#ifndef __GLI_TEXTURE_H__
#define __GLI_TEXTURE_H__

#include "HDL.h"

void GLI_fn_vCloseBigFileTextures(void);
void GLI_vRefreshAllCyclingTextures(float);

struct GLI_tdstTexture_;
void GLI_vDeleteMaterialAndTexture(ACP_tdxHandleOfMaterial hMaterial);
void __cdecl GLI_fn_vOpenBigFileTextures(char *p_szArchivePath);
void GLI_vComputeTextures(unsigned char ucChannel);
void __cdecl GLI_PC_fn_vParseTexturesMemIni(char *szValue);
long GLI_lReadTextureFile(struct GLI_tdstTexture_ *p_stTexture, char *szFileName, void *p_vBuffer);
void GLI_vResetTextures(void);
void __cdecl GLI_TEX_vSignalCurrentMemoryChannel(unsigned char ucChannel);
struct GLI_tdstTexture_ *__cdecl GLI_p_stCreateTextureWithSize(unsigned short uwHeight, unsigned short uwWidth);
long FUN_00471880(struct GLI_tdstTexture_ *p_stTexture, long lFormat);
void GLI_vReleaseAllD3DTextures(void);
void GLI_vDownLoadAllTextures(void);
void GLI_xCreateTexture(struct GLI_tdstTexture_ **h_stTexture);

struct FIL_tdstConcatFile_;
extern struct FIL_tdstConcatFile_ * GLI_g_hConcatTexturesFile;
int GLI_bLoadSnapShotTexture(char *p_szFileName, ACP_tdxHandleOfMaterial *p_hMaterial);

#endif
