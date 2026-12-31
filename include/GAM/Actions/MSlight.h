#ifndef __GAM_ACTIONS_MSLIGHT_H__
#define __GAM_ACTIONS_MSLIGHT_H__

#include "GAM/InitEnum.h"
#include "HDL.h"
#include "MTH/MTH3d.h"

struct GEO_tdstGeometricObject_;
struct GLI_tdstLight_;
struct HIE_tdstSuperObject_;
struct SECT_tdstListOfDNMLights_;
struct tdstEngineObject_;

struct tdstMSLight_ {
    ACP_tdxBool bLocalLight;
    ACP_tdxBool bOnlyLocalLight;
    ACP_tdxBool bGiroPhare;
    ACP_tdxBool bPulsing;
    struct MTH3D_tdstVector_ stOffsetVect;
    struct MTH3D_tdstVector_ stAngle;
    MTH_tdxReal xStepGiro;
    MTH_tdxReal xStepPulse;
    MTH_tdxReal xMaxRangePulse;
    MTH_tdxReal xGiroAngle;
    struct GLI_tdstLight_* p_stLight;
    struct GEO_tdstGeometricObject_* p_stVisuLight;
    struct SECT_tdstListOfDNMLights_* hLightInSector;
    unsigned char ucNbRLIUse;
    unsigned char ucFirstRLI;
    unsigned char ucSecondRLI;
    float ucBlendPercent;
};

extern ACP_tdxBool g_bShowLight;

struct GEO_tdstGeometricObject_* fn_pCreateSphere(MTH_tdxReal x, MTH_tdxReal y, MTH_tdxReal z, MTH_tdxReal xRadius);
GLI_tdxHandleToLight HIE_fn_hGetSuperObjectLight(struct HIE_tdstSuperObject_* p_SuperObjPerso);
ACP_tdxBool fn_bMSLightGetGiroPhare(struct tdstMSLight_* h_MSLight);
ACP_tdxBool fn_bMSLightGetLocalLight(struct tdstMSLight_* h_MSLight);
ACP_tdxBool fn_bMSLightGetOnlyLocalLight(struct tdstMSLight_* h_MSLight);
ACP_tdxBool fn_bMSLightGetPulse(struct tdstMSLight_* h_MSLight);
struct SECT_tdstListOfDNMLights_ *fn_hMSLightGetLightNodeInSector(struct tdstMSLight_* _hMSLight);
struct GEO_tdstGeometricObject_* fn_pCreateCone(MTH_tdxReal xS, MTH_tdxReal yS, MTH_tdxReal zS, MTH_tdxReal xRadius);
struct GLI_tdstLight_* fn_p_stMSLightGetLight(struct tdstMSLight_* h_MSLight);
unsigned char fn_ucGetNumberOfRLIFromCharacter(struct HIE_tdstSuperObject_* hSprObj, unsigned char* p_ucIndex1, unsigned char* p_ucIndex2, MTH_tdxReal * p_xPercent);
unsigned char fn_ucMSLightGetOnOff(struct tdstMSLight_* h_MSLight);
unsigned int fn_ulLightSizeOf(void);
void fn_vLightAlloc(struct tdstEngineObject_* p_stObject);
void fn_vLightCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vLightDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vLightFree(struct tdstEngineObject_* p_stObject);
void fn_vLightInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vMSLightSetBigAlpha(struct tdstMSLight_* h_MSLight, MTH_tdxReal xBigAlpha);
void fn_vMSLightSetColorRGBA(struct tdstMSLight_* h_MSLight, MTH_tdxReal xR, MTH_tdxReal xG, MTH_tdxReal xB, MTH_tdxReal xA);
void fn_vMSLightSetGiroPhare(struct tdstMSLight_* h_MSLight, ACP_tdxBool bOnOff, MTH_tdxReal xStep);
void fn_vMSLightSetLittleAlpha(struct tdstMSLight_* h_MSLight, MTH_tdxReal xLittleAlpha);
void fn_vMSLightSetLocalLight(struct tdstMSLight_* h_MSLight, ACP_tdxBool bLocalLight);
void fn_vMSLightSetNearFar(struct tdstMSLight_* h_MSLight, MTH_tdxReal xNear, MTH_tdxReal xFar);
void fn_vMSLightSetOnOff(struct tdstMSLight_* h_MSLight, unsigned char ucOnOff);
void fn_vMSLightSetOnlyLocalLight(struct tdstMSLight_* h_MSLight, ACP_tdxBool bOnlyLocalLight);
void fn_vMSLightSetPulse(struct tdstMSLight_* h_MSLight, ACP_tdxBool bOnOff, MTH_tdxReal xStep, MTH_tdxReal xMaxRange);
void fn_vMSLightSetRLIParameter(struct tdstMSLight_* hMSLight, int lNbRLI, int lIndex1, int lIndex2, int lPercent);
void fn_vMSLightSetTypeOfLight(struct tdstMSLight_* h_MSLight, long lTypeOfLight);
void fn_vUpdateLight(struct HIE_tdstSuperObject_* hSupObject);
MTH_tdxReal fn_xComputeAngleOfPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso);

typedef struct tdstMSLight_ *MS_tdxHandleToMSLight;

void fn_vLightSavedValueSAI(struct tdstMSLight_* h_MSLight);

#endif
