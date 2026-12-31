#ifndef __GLI_MATERIAL_H__
#define __GLI_MATERIAL_H__

#include "HDL.h"

struct GEO_tdstColor_;
struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;

/* uwFlags of a material */
#define GLI_C_uwMaterialAnimationLocked 0x01
#define GLI_C_uwMaterialHatched         0x04    /* drawn as sprites along hatch lines */
#define GLI_C_uwMaterialHatchAnimated   0x08    /* the sprites' texture holds frames */
#define GLI_C_uwMaterialHatchAligned    0x10    /* the sprites turn around the axis of their line */
#define GLI_C_uwMaterialOnlyShadow      0x20    /* not drawn, its elements only make the shadow volume */

/* bSwitch of GLI_xSetMaterialTextureScrollingOnOff */
enum {
    GLI_C_lScrollingStop = 0,
    GLI_C_lScrollingScroll = 1,
    GLI_C_lScrollingMove = 2
};

long GLI_lGetCurrentAnimatedTextureNumber(ACP_tdxHandleOfMaterial hMaterial);
long GLI_lGetMaterialNumberOfAnimatedTexture(ACP_tdxHandleOfMaterial hMaterial);
void GLI_xGetMaterialAmbientCoef(ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_* p_stColor);
void GLI_xGetMaterialColor(ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_* p_stColor);
void GLI_xGetMaterialDiffuseCoef(ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_* p_stColor);
void GLI_xGetMaterialSpecularCoef(ACP_tdxHandleOfMaterial hMaterial, long * p_lSpecularExponent, struct GEO_tdstColor_* p_stColor);
void GLI_xGetMaterialTextureScrollingCoef(ACP_tdxHandleOfMaterial hMaterial, long lNumberOfTexture, long * p_bSwitch, MTH_tdxReal * p_fUSpeed, MTH_tdxReal * p_fVSpeed);
void GLI_xSetMaterialTextureDecalage(ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long bSwitch , MTH_tdxReal fUSpeed , MTH_tdxReal fVSpeed);
void GLI_xSetMaterialTextureScrollingCoef(ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long bSwitch , MTH_tdxReal fUSpeed , MTH_tdxReal fVSpeed);
void GLI_xSetMaterialTextureScrollingOnOff(ACP_tdxHandleOfMaterial hMaterial,long bSwitch);
void GLI_vLockAnimatedTexture(ACP_tdxHandleOfMaterial _hMaterial);
void GLI_vSetCurrentAnimatedTextureNumber(ACP_tdxHandleOfMaterial hMaterial, long lTextureNumber);
void GLI_vSetMaterialAsChromed(ACP_tdxHandleOfMaterial hMaterial , long bChromed);
void GLI_vUnLockAnimatedTexture(ACP_tdxHandleOfMaterial _hMaterial);
void GLI_xSetMaterialAmbientCoef(ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_* p_stColor);
void GLI_xSetMaterialColor(ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_* p_stColor);
void GLI_xSetMaterialDiffuseCoef(ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_* p_stColor);
void GLI_xSetMaterialSpecularCoef(ACP_tdxHandleOfMaterial hMaterial, int lSpecularExponent, struct GEO_tdstColor_* p_stColor);
void GLI_vMakeMaterialOfFist(ACP_tdxHandleOfMaterial hMaterial);
void GLI_xCreateMaterial(ACP_tdxHandleOfMaterial *hMaterial);
void GLI_xSetMaterialType(ACP_tdxHandleOfMaterial hMaterial, unsigned int xMType);
long GLI_Material_fn_lSetTextureOp(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex, long _lTextureOp);
void GLI_xSetMaterialTexture(ACP_tdxHandleOfMaterial hMaterial, struct GLI_tdstTexture_* p_stTexture);

ACP_tdxBool GLI_xGetMultiTextureScrolling(ACP_tdxHandleOfMaterial hMaterial, long lNumberOfTexture, MTH_tdxReal *p_fUSpeed, MTH_tdxReal *p_fVSpeed);
void GLI_xRefreshAnimatedTexture(ACP_tdxHandleOfMaterial hMaterial);
long __cdecl GLI_lIsHatchedMaterial(ACP_tdxHandleOfMaterial _hMaterial);
void GLI_Material_fn_vInitMultiTexturePart(ACP_tdxHandleOfMaterial _hVisualMat);
long __cdecl GLI_lIsAnimatedHatchedMaterial(ACP_tdxHandleOfMaterial _hMaterial);
long __cdecl GLI_lIsAlignedHatchedMaterial(ACP_tdxHandleOfMaterial _hMaterial);
long __cdecl GLI_Material_fn_lSetTexture(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex, struct GLI_tdstTexture_ *_p_stTexture);
struct GLI_tdstTexture_ *__cdecl GLI_Material_fn_hGetTexture(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex);
void __cdecl GLI_xDeleteMaterial( ACP_tdxHandleOfMaterial hMaterial );
void GLI_vInitMaterialAnimation(struct GLI_tdstMaterial_ *p_stMaterial);

unsigned long __cdecl GLI_Material_fn_ulGetTextureOp(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex);


#endif
