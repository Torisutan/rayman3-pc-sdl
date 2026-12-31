#ifndef __GLI_LIGHT_H__
#define __GLI_LIGHT_H__

#include "GEO/color.h"

struct GEO_tdstColor_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstLight_;
struct MAT_tdstTransformation_;

struct tdstFogParams_ {
    float xDepthStart;
    float xDepthEnd;
    float xInfinite;
    float xBlendStart;
    float xBlendEnd;
    struct GEO_tdstColor_ stColor;
};

extern signed char GLI_cGlobalFogIsOn;
extern unsigned char GLI_g_bSaveFog;
extern struct tdstFogParams_ GLI_g_stSaveFog;
extern struct GEO_tdstColor_ GLI_stFogColor;
extern float GLI_xFogBlendFar;
extern float GLI_xFogBlendNear;
extern float GLI_xFogFar;
extern float GLI_xFogInfinite;
extern float GLI_xFogNear;

void GLI_vSetLightNearFar(struct GLI_tdstLight_ *p_stLight, MTH_tdxReal xNear, MTH_tdxReal xFar);
void GLI_xSetLightColor(struct GLI_tdstLight_*, struct GEO_tdstColor_*);
void GLI_xSetLightState(struct GLI_tdstLight_* p_stLight, long lOnOff);
unsigned short GLI_lGetLightType(struct GLI_tdstLight_* p_stLight);
void GLI_vCopyLight(struct GLI_tdstLight_* p_stDest, struct GLI_tdstLight_* p_stSrc);
void GLI_vGetLightAlphas(struct GLI_tdstLight_* p_stLight, float* p_xLittleAlpha, float* p_xBigAlpha);
void GLI_vRemoveLightForInit(struct GLI_tdstLight_* p_stLight, unsigned int eUserFlags);
void GLI_vSetLightAlphas(struct GLI_tdstLight_ *p_stLight, MTH_tdxReal xLittleAlpha, MTH_tdxReal xBigAlpha);
void GLI_vStoreLightForInit(struct GLI_tdstLight_* p_stLight, unsigned int eUserFlags);
void GLI_xCreateLight(struct GLI_tdstLight_ **h_stLight, long lTypeOfThis);
void GLI_xSetLightMatrix(struct GLI_tdstLight_* p_stLight, struct MAT_tdstTransformation_* p_stMatrix);
void GLI_xGetLightBackgroundColor(struct GLI_tdstLight_* p_stLight, struct GEO_tdstColor_* p_stColor);
MTH_tdxReal GLI_fn_xFogGetBlendFar(struct GLI_tdstLight_ *p_stLight);
float GLI_fn_xFogGetBlendNear(struct GLI_tdstLight_* p_stLight);
float GLI_fn_xFogGetFar(struct GLI_tdstLight_* p_stLight);
float GLI_fn_xFogGetInfinite(struct GLI_tdstLight_* p_stLight);
float GLI_fn_xFogGetNear(struct GLI_tdstLight_* p_stLight);
unsigned char GLI_ucGetObjectLighted(struct GLI_tdstLight_* p_stLight);
void GLI_vAddLightToViewport(struct GLD_tdstViewportAttributes_* p_stVpt, struct GLI_tdstLight_* p_stLight);
void GLI_vClearListOfLightInViewport(struct GLD_tdstViewportAttributes_ *p_stVpt);
void GLI_vFogOff(void);
void GLI_vFogOn(void);
void GLI_vPopLightsInViewport(struct GLD_tdstViewportAttributes_ *p_stVpt , unsigned long lNbLightsToPop);
void GLI_vResetTableOfActiveLightsForChar(signed char _cValue);
void GLI_vSetFog2(MTH_tdxReal xBlendStart, MTH_tdxReal xDepthStart, MTH_tdxReal xBlendEnd, MTH_tdxReal xDepthEnd, MTH_tdxReal xInfinite, struct GEO_tdstColor_ *p_stFogColor);
void GLI_xGetLightColor(struct GLI_tdstLight_* p_stLight, struct GEO_tdstColor_* p_stColor);
void GLI_xSetViewportLightsOnOff(unsigned char bOnOff);

/* xFogIsOn */
enum {
    GLI_C_lFogOff = 0,
    GLI_C_lFogOn = 1,
    GLI_C_lFogForSky = 2    /* while the sky of a sector is drawn */
};

#define GLI_C_lAmbientLight					4
#define GLI_C_lFogLight 6
#define GLI_C_lHotSpotLight					3
#define GLI_C_lMaxFog 16
#define GLI_C_lParallelLight				1
#define GLI_C_lParallelLight_With_Limit		5
#define GLI_C_lSphericalLight				2
#define GLI_C_lSphericalLightByObject		7	/* one intensity for the whole object, by its centre */
#define GLI_C_lSphericalLightNotOnActors	8

struct GEO_tdstGeometricObject_;
struct MTH3D_tdstVector_;
void GLI_vSelectLightsOfObject(struct GLI_tdstLight_ **d_p_stLights, struct GEO_tdstGeometricObject_ *p_stObj, long lNbLights);
void __cdecl GLI_vSetLightActivityForChar(int iNum, unsigned char ucState);
unsigned char GLI_bDoesLightAffectBV(struct GLI_tdstLight_ *p_stLight, struct MTH3D_tdstVector_ *p_stCenter, MTH_tdxReal xRadius);

void GLI_vGetLightNearFar(struct GLI_tdstLight_* p_stLight, float* p_xNear, float* p_xFar);
void GLI_vSetLightType(struct GLI_tdstLight_* p_stLight, unsigned short lNewType);
void GLI_xGetLightState(struct GLI_tdstLight_ *p_stLight, long *pb_lOnOff);
void GLI_vSetObjectLighted(struct GLI_tdstLight_ *p_stLight, unsigned char ucObjectLighted);

#endif
