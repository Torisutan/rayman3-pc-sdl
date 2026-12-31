#ifndef __GLI_TEXTURE_H__
#define __GLI_TEXTURE_H__

#include "HDL.h"

void GLI_fn_vCloseBigFileTextures(void);
void GLI_vRefreshAllCyclingTextures(float);

struct GLI_tdstTexture_;

/* where the ini file wants the textures */
#define GLI_C_lTextureModeVram     0
#define GLI_C_lTextureModeVramPlus 1
#define GLI_C_lTextureModeVram4    2
#define GLI_C_lTextureModeVram8    3
#define GLI_C_lTextureModeAgp4     4
#define GLI_C_lTextureModeAgp8     5
#define GLI_C_lTextureModeAgp      6

void GLI_vDeleteMaterialAndTexture(ACP_tdxHandleOfMaterial hMaterial);
void __cdecl GLI_fn_vOpenBigFileTextures(char *p_szArchivePath);
void GLI_vComputeTextures(unsigned char ucChannel);
void __cdecl GLI_PC_fn_vParseTexturesMemIni(char *szValue);
long GLI_lReadTextureFile(struct GLI_tdstTexture_ *p_stTexture, char *szFileName, void *p_vBuffer);
long GLI_lReadTexture(struct GLI_tdstTexture_ *p_stTexture, void *p_vBuffer);
void GLI_vPrintTextureError(struct GLI_tdstTexture_ *p_stTexture, long lError, char *szText);
void GLI_vResetTextures(void);
void __cdecl GLI_TEX_vSignalCurrentMemoryChannel(unsigned char ucChannel);
struct GLI_tdstTexture_ *__cdecl GLI_p_stCreateTextureWithSize(unsigned short uwHeight, unsigned short uwWidth);
long GLI_DRV_lGetTextureSize(struct GLI_tdstTexture_ *p_stTexture, long lFormat);
void GLI_vReleaseAllTextures(void);
void GLI_vDownLoadAllTextures(void);
void GLI_xCreateTexture(struct GLI_tdstTexture_ **h_stTexture);

struct FIL_tdstConcatFile_;
extern FIL_tdxHandleToConcatFile GLI_g_hConcatTexturesFile;
ACP_tdxBool GLI_bLoadSnapShotTexture(char *p_szFileName, ACP_tdxHandleOfMaterial *p_hMaterial);
void GLI_vReleaseSnapShotTextures(void);
void GLI_vRestoreSnapShotTextures(void);

#endif
