#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MAT.h"
#include "MTH.h"
#include "ERM.h"
#include "GAM.h"
#include "GEO.h"
#include "GLI.h"
#include "HMU.h"
#include "IPT.h"
#include "SAI.h"
#include "SCT.h"
#include "SPO.h"
#include "TXT.h"


#define C_Light_SAIInitFlags ((SAI_tdeFlags)0x32)

#define LIGHT_OF(_s) (((_s)->ulTypeOfLinkedObject != HIE_C_ulActor ? NULL : (_s)->hLinkedObject.p_stCharacter)->h_MSLight)

MS_tdxHandleToMSLight __cdecl fn_h_LightRealAlloc(void);
void __cdecl fn_vLightInitValueSAI(MS_tdxHandleToMSLight _h_MSLight);
void __cdecl fn_vLightFreeInitValueSAI(MS_tdxHandleToMSLight _h_MSLight);
void fn_vMSLightSetLightNodeInSector(MS_tdxHandleToMSLight _hMSLight,SECT_tdxHandleOfElementLstDNMLights _hLightNode);

ACP_tdxBool g_bShowLight = 0;

static __inline void LU_vSetTranslation(POS_tdxHandleToPosition _hMatrix, struct MTH3D_tdstVector_* _p_stTrans)
{
    if (_hMatrix->eType == MAT_eTransform_Identity) _hMatrix->eType = MAT_eTransform_Translation;
    MTH4D_fn_vCopy3DTo4DVector(&_hMatrix->stTransformMatrix.stCol_3, _p_stTrans);
}

static __inline void LU_vGetTranslation(POS_tdxHandleToPosition _hMatrix, struct MTH3D_tdstVector_* _p_stTrans)
{
    MTH4D_fn_vCopy4DTo3DVector(_p_stTrans, &_hMatrix->stTransformMatrix.stCol_3);
}

struct GLI_tdstLight_ **__cdecl fn_pp_stMSLightGetLight(MS_tdxHandleToMSLight h_MSLight)
{
    return(&(h_MSLight->p_stLight));
}

void __cdecl fn_vMSCreateLightWithType(void *h_MSLight, long lTypeOfLight)
{
    GLI_xCreateLight((struct GLI_tdstLight_ **)fn_pp_stMSLightGetLight(h_MSLight), lTypeOfLight);
}

MTH_tdxReal __cdecl fn_xMSLightGetFar(void *h)
{
    MTH_tdxReal xFar,xNear;

    GLI_vGetLightNearFar(fn_p_stMSLightGetLight(h), &xNear, &xFar);
    return xFar;
}

void __cdecl fn_vMSLightSetLight(MS_tdxHandleToMSLight h_MSLight, struct GLI_tdstLight_ *p_stLight)
{
    h_MSLight->p_stLight = p_stLight;
}

MTH_tdxReal fn_xMSLightGetGiroStep(MS_tdxHandleToMSLight h_MSLight)
{
    return(h_MSLight->xStepGiro);
}

void fn_vMSLightSetGiroAngle(MS_tdxHandleToMSLight h_MSLight,MTH_tdxReal xAngle)
{
 h_MSLight->xGiroAngle=xAngle;
}

MTH_tdxReal fn_xMSLightGetGiroAngle(MS_tdxHandleToMSLight h_MSLight)
{
 return(h_MSLight->xGiroAngle);
}

MTH_tdxReal fn_xMSLightGetPulseStep(MS_tdxHandleToMSLight h_MSLight)
{
 return(h_MSLight->xStepPulse);
}

void fn_xMSLightSetPulseStep(MS_tdxHandleToMSLight h_MSLight,MTH_tdxReal xStep)
{
 h_MSLight->xStepPulse=xStep;
}

MTH_tdxReal fn_xMSLightGetPulseMaxRange(MS_tdxHandleToMSLight h_MSLight)
{
 return(h_MSLight->xMaxRangePulse);
}

void fn_vMSLightSetOffset(MS_tdxHandleToMSLight h_MSLight,MTH_tdxReal xX,MTH_tdxReal xY,MTH_tdxReal xZ)
{
	MTH3D_M_vSetXofVector(&h_MSLight->stOffsetVect,xX);
	MTH3D_M_vSetYofVector(&h_MSLight->stOffsetVect,xY);
	MTH3D_M_vSetZofVector(&h_MSLight->stOffsetVect,xZ);
}

struct MTH3D_tdstVector_* fn_p_stMSLightGetOffset(MS_tdxHandleToMSLight h_MSLight)
{
    return(&h_MSLight->stOffsetVect);
}

MTH_tdxReal fn_xMSLightGetOffsetX(MS_tdxHandleToMSLight h_MSLight)
{
    return h_MSLight->stOffsetVect.xX;
}

MTH_tdxReal fn_xMSLightGetOffsetY(MS_tdxHandleToMSLight h_MSLight)
{
    return h_MSLight->stOffsetVect.xY;
}

MTH_tdxReal fn_xMSLightGetOffsetZ(MS_tdxHandleToMSLight h_MSLight)
{
    return h_MSLight->stOffsetVect.xZ;
}

struct GEO_tdstGeometricObject_ *__cdecl fn_pCreateCone(MTH_tdxReal xS, MTH_tdxReal yS, MTH_tdxReal zS, MTH_tdxReal xRadius)
{
    struct GEO_tdstGeometricObject_ *p_stSphere;
    struct MTH3D_tdstVector_         stCenter;
    short                    hElement;
    ACP_tdxHandleOfMaterial  hMaterial;
    struct GEO_tdstColor_            stColor;

    GEO_vCreateGeometricObject(&p_stSphere, 2, 1);
    MTH3D_M_vSetVectorElements(&stCenter, xS, yS, zS);
    GEO_vSetPointOfObject(p_stSphere, &stCenter, 0);
    MTH3D_M_vSetVectorElements(&stCenter,xS-MTH_M_xConstFloatToReal(0.1f),yS,zS);
    GEO_vSetPointOfObject(p_stSphere, &stCenter, 1);
    GEO_vCreateElementCones(p_stSphere, &hElement, 1);
    GEO_vSetPointsOfIndexedCone(p_stSphere, hElement, 0, 1, 0);
    GEO_vSetRadiusOfIndexedCone(p_stSphere, hElement, 0, xRadius);
    GLI_xCreateMaterial(&hMaterial);

    stColor.xR = (float)0;
    stColor.xG = (float)0;
    stColor.xB = (float)0;
    stColor.xA = (float)0;
    GLI_xSetMaterialAmbientCoef(hMaterial, &stColor);
    stColor.xR = (float)0;
    stColor.xG = (float)0;
    stColor.xB = (float)0;
    stColor.xA = (float)0;
    GLI_xSetMaterialDiffuseCoef(hMaterial, &stColor);
    stColor.xR = (float)0;
    stColor.xG = (float)0;
    stColor.xB = (float)0;
    stColor.xA = (float)0;
    GLI_xSetMaterialSpecularCoef(hMaterial, 0, &stColor);
    stColor.xR = (float)0;
    stColor.xG = (float)0;
    stColor.xB = (float)0;
    stColor.xA = (float)0;
    GLI_xSetMaterialColor(hMaterial, &stColor);

    GLI_xSetMaterialType(hMaterial, 2042);
    GEO_vSetGameMaterialOfIndexedCone(p_stSphere, hElement, 0, (struct GMT_tdstGameMaterial_ *)hMaterial);
    GEO_vEndModifyObject(p_stSphere);
    return p_stSphere;
}

unsigned int fn_ulLightSizeOf(void)
{
    return(sizeof(struct tdstMSLight_));
}

void __cdecl fn_vLightAlloc(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
    {
        M_GameFatalError(E_uwGameMiniStructObjectNull);
    }
    if (p_stObject->h_MSLight != NULL)
    {
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);
    }
    p_stObject->h_MSLight = fn_h_LightRealAlloc();
    fn_vLightInitValueSAI(p_stObject->h_MSLight);
}

MS_tdxHandleToMSLight __cdecl fn_h_LightRealAlloc(void)
{
    MS_tdxHandleToMSLight h_MSLight;

    h_MSLight = M_p_GameMallocInHLM(fn_ulLightSizeOf());
    fn_vMSLightSetGiroAngle(h_MSLight, 0.0f);
    fn_vMSLightSetOffset(h_MSLight, 0.0f, 0.0f, 0.0f);
    fn_vMSCreateLightWithType(h_MSLight, 1);
    h_MSLight->hLightInSector = SECT_fn_hCreateElementLstDNMLights();
    return h_MSLight;
}

void __cdecl fn_vLightFree(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
    {
        M_GameFatalError(E_uwGameMiniStructObjectNull);
    }
    if (p_stObject->h_MSLight == NULL)
    {
        M_GameFatalError(E_uwGameMiniStructNull);
    }
    fn_vLightFreeInitValueSAI(p_stObject->h_MSLight);
}

void fn_vLightInit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
	struct MAT_tdstTransformation_ *p_stMatrix,stMatrix2;
	HIE_tdxHandleToSuperObject hSuperObjFather;

	if (p_stObject==NULL)
		M_GameFatalError(E_uwGameMiniStructObjectNull);

	if (p_stObject->h_MSLight==NULL)
		M_GameFatalError(E_uwGameMiniStructNull);

	switch(eObjectInit)
	{
	case OTI_MapLoaded:
		fn_vLightInitValueSAI(p_stObject->h_MSLight);
		fn_vLightSavedValueSAI(p_stObject->h_MSLight);
	/* falls through */
	case OTI_WhenGameStart:
		if ((short)GLI_lGetLightType(fn_p_stMSLightGetLight(p_stObject->h_MSLight))!=GLI_C_lHotSpotLight)
		{
			p_stObject->h_MSLight->p_stVisuLight=fn_pCreateSphere(fn_xMSLightGetOffsetX(p_stObject->h_MSLight),fn_xMSLightGetOffsetY(p_stObject->h_MSLight),fn_xMSLightGetOffsetZ(p_stObject->h_MSLight),MTH_M_xConstFloatToReal(0.2f));
		}
		else
		{
			p_stObject->h_MSLight->p_stVisuLight=fn_pCreateCone(fn_xMSLightGetOffsetX(p_stObject->h_MSLight),fn_xMSLightGetOffsetY(p_stObject->h_MSLight),fn_xMSLightGetOffsetZ(p_stObject->h_MSLight),MTH_C_ONE);
		}

	/* falls through */
	case OTI_AlwaysCreated:
	case OTI_PlayerDead:
	case OTI_ReinitTheMap:
	case OTI_LoadSavedGame:


		hSuperObjFather=M_GetSuperObject(p_stObject);
		if (hSuperObjFather!=NULL)
		{
			p_stMatrix=HIE_fn_hGetSuperObjectMatrix(hSuperObjFather);
			MAT_fn_vInvertRotation(&stMatrix2,p_stMatrix);
			MAT_fn_vNormalize(&stMatrix2);
			GLI_xSetLightMatrix ( fn_p_stMSLightGetLight(p_stObject->h_MSLight) , &stMatrix2);
		}
		break;
	}
}

void __cdecl fn_vLightInitValueSAI(MS_tdxHandleToMSLight _h_MSLight)
{
    GLI_vStoreLightForInit(_h_MSLight->p_stLight, C_Light_SAIInitFlags);
    SAI_fn_bInsertMTHVectorInTable((void *)&_h_MSLight->stOffsetVect, C_Light_SAIInitFlags);
    SAI_fn_bInsertMTHVectorInTable((void *)&_h_MSLight->stAngle, C_Light_SAIInitFlags);
    SAI_fn_bInsertCharInTable((void *)&_h_MSLight->bPulsing, C_Light_SAIInitFlags);
    SAI_fn_bInsertMTHRealInTable((void *)&_h_MSLight->xStepPulse, C_Light_SAIInitFlags);
    SAI_fn_bInsertMTHRealInTable((void *)&_h_MSLight->xMaxRangePulse, C_Light_SAIInitFlags);
    SAI_fn_bInsertCharInTable((void *)&_h_MSLight->bLocalLight, C_Light_SAIInitFlags);
    SAI_fn_bInsertCharInTable((void *)&_h_MSLight->bOnlyLocalLight, C_Light_SAIInitFlags);
    SAI_fn_bInsertCharInTable((void *)&_h_MSLight->bGiroPhare, C_Light_SAIInitFlags);
    SAI_fn_bInsertMTHRealInTable((void *)&_h_MSLight->xStepGiro, C_Light_SAIInitFlags);
    SAI_fn_bInsertMTHRealInTable((void *)&_h_MSLight->xGiroAngle, C_Light_SAIInitFlags);
}

void __cdecl fn_vLightFreeInitValueSAI(MS_tdxHandleToMSLight _h_MSLight)
{
    GLI_vRemoveLightForInit(_h_MSLight->p_stLight, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->stOffsetVect, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->stAngle, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->bPulsing, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->xStepPulse, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->xMaxRangePulse, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->bLocalLight, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->bOnlyLocalLight, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->bGiroPhare, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->xStepGiro, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->xGiroAngle, C_Light_SAIInitFlags);
}

void fn_vLightDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!p_stObject->h_MSLight) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
}

void __cdecl fn_vLightCopyClone(struct tdstEngineObject_ *_p_stObjectDest, struct tdstEngineObject_ *_p_stObjectSrc)
{
    struct GLI_tdstLight_ *p_stLight;
    SECT_tdxHandleOfElementLstDNMLights hLightInSector;

    p_stLight      = fn_p_stMSLightGetLight(_p_stObjectDest->h_MSLight);
    hLightInSector = fn_hMSLightGetLightNodeInSector(_p_stObjectDest->h_MSLight);

    memcpy(_p_stObjectDest->h_MSLight, _p_stObjectSrc->h_MSLight, fn_ulLightSizeOf());

    fn_vMSLightSetLight(_p_stObjectDest->h_MSLight, p_stLight);
    GLI_vCopyLight(fn_p_stMSLightGetLight(_p_stObjectDest->h_MSLight),
                   fn_p_stMSLightGetLight(_p_stObjectSrc->h_MSLight));
    fn_vMSLightSetLightNodeInSector(_p_stObjectDest->h_MSLight, hLightInSector);
}

SECT_tdxHandleOfElementLstDNMLights fn_hMSLightGetLightNodeInSector(MS_tdxHandleToMSLight _hMSLight)
{
    return _hMSLight->hLightInSector;
}

void fn_vMSLightSetLightNodeInSector(MS_tdxHandleToMSLight _hMSLight,SECT_tdxHandleOfElementLstDNMLights _hLightNode)
{
   _hMSLight->hLightInSector = _hLightNode;
}

void fn_vMSLightSetTypeOfLight(MS_tdxHandleToMSLight h_MSLight, long lTypeOfLight)
{
    GLI_vSetLightType(fn_p_stMSLightGetLight(h_MSLight), lTypeOfLight);
}

unsigned char fn_ucMSLightGetOnOff(MS_tdxHandleToMSLight h_MSLight)
{
    long lOnOff;
    GLI_xGetLightState(fn_p_stMSLightGetLight(h_MSLight), &lOnOff);
    return lOnOff;
}

void fn_vMSLightSetOnOff(MS_tdxHandleToMSLight h_MSLight, unsigned char ucOnOff)
{
    GLI_xSetLightState(fn_p_stMSLightGetLight(h_MSLight), ucOnOff);
}

void fn_vMSLightSetNearFar(MS_tdxHandleToMSLight h_MSLight, MTH_tdxReal xNear, MTH_tdxReal xFar)
{
    GLI_vSetLightNearFar(fn_p_stMSLightGetLight(h_MSLight), xNear, xFar);
}

void fn_vMSLightSetLittleAlpha(MS_tdxHandleToMSLight h_MSLight, MTH_tdxReal xLittleAlpha)
{
    MTH_tdxReal xLittleIni;
    MTH_tdxReal xBigIni;
    GLI_vGetLightAlphas(fn_p_stMSLightGetLight(h_MSLight), &xLittleIni, &xBigIni);
    GLI_vSetLightAlphas(fn_p_stMSLightGetLight(h_MSLight), xLittleAlpha, xBigIni);
}

void fn_vMSLightSetBigAlpha(MS_tdxHandleToMSLight h_MSLight, MTH_tdxReal xBigAlpha)
{
    MTH_tdxReal xLittleIni;
    MTH_tdxReal xBigIni;
    GLI_vGetLightAlphas(fn_p_stMSLightGetLight(h_MSLight), &xLittleIni, &xBigIni);
    GLI_vSetLightAlphas(fn_p_stMSLightGetLight(h_MSLight), xLittleIni, xBigAlpha);
}

void fn_vMSLightSetColor(MS_tdxHandleToMSLight h_MSLight, struct GEO_tdstColor_* p_stColor)
{
    GLI_xSetLightColor(fn_p_stMSLightGetLight(h_MSLight), p_stColor);
}

void fn_vMSLightSetColorRGBA(MS_tdxHandleToMSLight h_MSLight, MTH_tdxReal xR, MTH_tdxReal xG, MTH_tdxReal xB, MTH_tdxReal xA)
{
    struct GEO_tdstColor_ stColor;
    stColor.xR = xR;
    stColor.xG = xG;
    stColor.xB = xB;
    stColor.xA = xA;
    fn_vMSLightSetColor(h_MSLight, &stColor);
}

struct GLI_tdstLight_* fn_p_stMSLightGetLight(MS_tdxHandleToMSLight h_MSLight)
{
    return h_MSLight->p_stLight;
}

void fn_vMSLightSetLocalLight(MS_tdxHandleToMSLight h_MSLight, ACP_tdxBool bLocalLight)
{
    h_MSLight->bLocalLight = bLocalLight;
}

ACP_tdxBool fn_bMSLightGetLocalLight(MS_tdxHandleToMSLight h_MSLight)
{
    return h_MSLight->bLocalLight;
}

void fn_vMSLightSetOnlyLocalLight(MS_tdxHandleToMSLight h_MSLight, ACP_tdxBool bOnlyLocalLight)
{
    h_MSLight->bOnlyLocalLight = bOnlyLocalLight;
}

ACP_tdxBool fn_bMSLightGetOnlyLocalLight(MS_tdxHandleToMSLight h_MSLight)
{
    return h_MSLight->bOnlyLocalLight;
}

void fn_vMSLightSetGiroPhare(MS_tdxHandleToMSLight h_MSLight, ACP_tdxBool bOnOff, MTH_tdxReal xStep)
{
    h_MSLight->bGiroPhare = bOnOff;
    h_MSLight->xStepGiro = xStep;
}

ACP_tdxBool fn_bMSLightGetGiroPhare(MS_tdxHandleToMSLight h_MSLight)
{
    return h_MSLight->bGiroPhare;
}

void fn_vMSLightSetPulse(MS_tdxHandleToMSLight h_MSLight, ACP_tdxBool bOnOff, MTH_tdxReal xStep, MTH_tdxReal xMaxRange)
{
    h_MSLight->bPulsing = bOnOff;
    h_MSLight->xStepPulse = xStep;
    h_MSLight->xMaxRangePulse = xMaxRange;
}

ACP_tdxBool fn_bMSLightGetPulse(MS_tdxHandleToMSLight h_MSLight)
{
    return h_MSLight->bPulsing;
}

void fn_vMSLightGetDirection(MS_tdxHandleToMSLight h_MSLight, MTH_tdxReal * p_xX, MTH_tdxReal * p_xY, MTH_tdxReal * p_xZ)
{
	*p_xX = MTH3D_M_xGetXofVector(&h_MSLight->stAngle);
	*p_xY = MTH3D_M_xGetYofVector(&h_MSLight->stAngle);
	*p_xZ = MTH3D_M_xGetZofVector(&h_MSLight->stAngle);
}

MTH_tdxReal fn_xComputeAngleOfPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct MTH3D_tdstVector_ p_stI;
    struct MTH3D_tdstVector_ p_stJ;
    struct MTH3D_tdstVector_ p_stK;
    MTH_tdxReal xAngle;
    MTH_tdxReal xSin;
    MTH_tdxReal xCos;
    MTH_tdxReal xHalfPi = 1.57079632679489661923f;

    MAT_fn_vGetRotationVectors(p_SuperObjPerso->hLocalMatrix, &p_stI, &p_stJ, &p_stK);
    xCos = p_stI.xX;
    xSin = p_stI.xY;
    if ((xCos > 1.175495e-38f) && (xCos < 1.175495e-38f))
    {
        xAngle = MTH_M_xATan(xSin / xCos);
        if (xCos < 0.0f)
        {
            xAngle = 3.14159265358979323846f + xAngle; }
        if (xAngle < 0.0f)
        {
            xAngle = 6.28318530717958647692f + xAngle; }
        else if (!(xAngle < 6.28318530717958647692f))
        {
            xAngle = xAngle - 6.28318530717958647692f; }
    }
    else
    {
        if (xSin >= 0.0f)
        {
            xAngle = xHalfPi; }
        else
        {
            xAngle = MTH_M_xNeg(xHalfPi); }
    }
    return xAngle;
}

void fn_vUpdateLight(HIE_tdxHandleToSuperObject hSupObject)
{
    if ((M_GetEngineObject(hSupObject)->h_MSLight) && (fn_ucMSLightGetOnOff(M_GetEngineObject(hSupObject)->h_MSLight)))
    {
        struct MAT_tdstTransformation_ *p_stMatrix, stMatrix2, stMatrix3;
        struct MAT_tdstTransformation_ stMatrixD;
        struct MTH3D_tdstVector_ stDirection;
        struct MTH3D_tdstVector_ stTransVect, stOffsetVect;
        static MTH_tdxReal x = 0, y = 0, z = 0;
        static float step = 0.2f;
        MTH_tdxReal xAnglePerso;

        xAnglePerso = fn_xComputeAngleOfPerso(hSupObject);
        p_stMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hSupObject);
        stMatrix2 = *p_stMatrix;


        memcpy(&stOffsetVect, fn_p_stMSLightGetOffset(M_GetEngineObject(hSupObject)->h_MSLight), sizeof(struct MTH3D_tdstVector_));

        MAT_fn_vSetIdentity(&stMatrix3);
        LU_vSetTranslation(&stMatrix3, &stOffsetVect);
        fn_vTurnMatrixZ(&stMatrix3, xAnglePerso);
        LU_vGetTranslation(&stMatrix3, &stOffsetVect);

        LU_vGetTranslation(p_stMatrix, &stTransVect);
        MTH3D_M_vAddVector(&stTransVect, &stTransVect, &stOffsetVect);

        fn_vMSLightGetDirection(M_GetEngineObject(hSupObject)->h_MSLight, &x, &y, &z);
        fn_vTurnMatrixZ(&stMatrix2, z);
        fn_vTurnMatrixX(&stMatrix2, x);
        if (y)
            fn_vTurnMatrixY(&stMatrix2, y);

        LU_vSetTranslation(&stMatrix2, &stTransVect);

        if (g_bShowLight)
        {
            MTH3D_M_vSetVectorElements(&stDirection, -1.0f, 0.0f, 0.0f);
            MAT_fn_vSetIdentity(&stMatrixD);
            LU_vSetTranslation(&stMatrixD, &stDirection);
            fn_vTurnMatrixX(&stMatrixD, x);
            fn_vTurnMatrixY(&stMatrixD, y);
            fn_vTurnMatrixZ(&stMatrixD, z);
        }


        if (fn_bMSLightGetGiroPhare(M_GetEngineObject(hSupObject)->h_MSLight))
        {
            y = fn_xMSLightGetGiroAngle(M_GetEngineObject(hSupObject)->h_MSLight);
            fn_vTurnMatrixZ(&stMatrix2, y);

            if (g_bShowLight)
                fn_vTurnMatrixZ(&stMatrixD, y);

            LU_vSetTranslation(&stMatrix2, &stTransVect);
            y += fn_xMSLightGetGiroStep(M_GetEngineObject(hSupObject)->h_MSLight);
            if (y > MTH_C_2Pi)
            {
                y = 0;
            }
            fn_vMSLightSetGiroAngle(M_GetEngineObject(hSupObject)->h_MSLight, y);
        }


        if (fn_bMSLightGetPulse(M_GetEngineObject(hSupObject)->h_MSLight))
        {
            x = fn_xMSLightGetFar(M_GetEngineObject(hSupObject)->h_MSLight);
            step = fn_xMSLightGetPulseStep(M_GetEngineObject(hSupObject)->h_MSLight);
            x += step;
            if ((x > fn_xMSLightGetPulseMaxRange(M_GetEngineObject(hSupObject)->h_MSLight)) || (x < 0))
            {
                step = -step;
                x += 2 * step;
            }
            fn_xMSLightSetPulseStep(M_GetEngineObject(hSupObject)->h_MSLight, step);
            GLI_vSetLightNearFar(fn_p_stMSLightGetLight(M_GetEngineObject(hSupObject)->h_MSLight), 0, x);
        }

        GLI_xSetLightMatrix(fn_p_stMSLightGetLight(M_GetEngineObject(hSupObject)->h_MSLight), &stMatrix2);

        if (g_bShowLight)
        {
            MTH3D_M_vCopyVector(&stDirection, (struct MTH3D_tdstVector_*)&stMatrixD.stTransformMatrix.stCol_3);
            MTH3D_M_vAddVector(&stDirection, &stDirection, fn_p_stMSLightGetOffset(M_GetEngineObject(hSupObject)->h_MSLight));
            GEO_vSetPointOfObject(M_GetEngineObject(hSupObject)->h_MSLight->p_stVisuLight, &stDirection, 1);
        }
    }
}

void MTH4D_fn_vCopy4DTo3DVector(struct MTH3D_tdstVector_ *p_stDest, struct MTH4D_tdstVector_ *p_stSrc)
{
    p_stDest->xX = p_stSrc->xX;
    p_stDest->xY = p_stSrc->xY;
    p_stDest->xZ = p_stSrc->xZ;
}

static unsigned char fn_ucGetNumberOfRLI(MS_tdxHandleToMSLight hMSLight, unsigned char* ucIndex1, unsigned char* ucIndex2, MTH_tdxReal * xPercent)
{
    if (hMSLight)
    {
        *ucIndex1 = hMSLight->ucFirstRLI;
        *ucIndex2 = hMSLight->ucSecondRLI;
        *xPercent = (float)hMSLight->ucBlendPercent * (1.0f / 100.0f);
        return hMSLight->ucNbRLIUse;
    }
    return 0;
}

unsigned char fn_ucGetNumberOfRLIFromCharacter(HIE_tdxHandleToSuperObject hSprObj, unsigned char* p_ucIndex1, unsigned char* p_ucIndex2, MTH_tdxReal * p_xPercent)
{
    unsigned char ucNbRLIUse = 0;

    if (hSprObj->ulTypeOfLinkedObject == HIE_C_ulActor)
    {
        ucNbRLIUse = fn_ucGetNumberOfRLI(M_GetMSHandle(hSprObj, MSLight), p_ucIndex1, p_ucIndex2, p_xPercent);
    }
    return ucNbRLIUse;
}

void fn_vMSLightSetRLIParameter(MS_tdxHandleToMSLight hMSLight, int lNbRLI, int lIndex1, int lIndex2, int lPercent)
{
    if (hMSLight != NULL) {
        hMSLight->ucNbRLIUse = lNbRLI;
        hMSLight->ucFirstRLI = lIndex1;
        hMSLight->ucSecondRLI = lIndex2;
        hMSLight->ucBlendPercent = (float)(unsigned char)lPercent;
    }
}

GLI_tdxHandleToLight HIE_fn_hGetSuperObjectLight(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    MS_tdxHandleToMSLight hMSLight;

    if (p_SuperObjPerso->ulTypeOfLinkedObject == HIE_C_ulActor)
    {
        hMSLight = ((p_SuperObjPerso->ulTypeOfLinkedObject != HIE_C_ulActor) ? NULL : p_SuperObjPerso->hLinkedObject.p_stCharacter)->h_MSLight;

        return (hMSLight && fn_bMSLightGetLocalLight(hMSLight) ? fn_p_stMSLightGetLight(hMSLight) : NULL);
    }
    return NULL;
}

unsigned int fn_ulDynamSizeOf(void)
{
    return(sizeof(struct tdstDynam_));
}
