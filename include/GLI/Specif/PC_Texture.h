#ifndef __GLI_SPECIF_PC_TEXTURE_H__
#define __GLI_SPECIF_PC_TEXTURE_H__

/* p_vBuffer: room for the biggest bitmap of the textures with its levels */
void GLI_DRV_vDownLoadAllTextures(void *p_vBuffer);
void GLI_DRV_vDownLoadTexturesOfChannel(unsigned char ucChannel, void *p_vBuffer);
void GLI_vUnloadTexture(unsigned char ucChannel);

#endif
