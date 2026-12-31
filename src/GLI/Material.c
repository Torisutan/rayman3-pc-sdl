#include "GLI.h"
#include "GAM.h"

#include "GEO.h"
#include "ago.h"
#include "MTH.h"
#include "GLI/Specif/PC_DeviceCaps.h"
#include "GLI/Specif/mater_st.h"
#include "HMU/Scr/HMU_Mem.h"

char GLI_g_a50_szTextureName[50][255];
unsigned long GLI_g_ulNbTextureNames;

unsigned long gs_lActualRefreshNumberForScolledTextures;

void GLI_Material_fn_vInitMultiTexturePart(ACP_tdxHandleOfMaterial _hVisualMat);

float gs_fCoefOfMultiplicationForAnimatedTexture = MTH_C_ZERO;
int g_AlphabetCharacterPointer = 0;
#define C_xMaxScrollingTimeStep 167.0f

static MTH_tdxReal gs_xScrollingTimeStep;

void GLI_vMakeMaterialOfFist(ACP_tdxHandleOfMaterial hMaterial)
{
    hMaterial->a_stMultiMaterial[0].c_Operator = GLI_C_ucOperatorAddLit;
    hMaterial->ulMaterialType &= GLI_C_lIsWriteZBuffer;
}

void __cdecl GLI_xCreateMaterial( ACP_tdxHandleOfMaterial *hMaterial )
{
    GEO_M_CPAMalloc( *hMaterial, struct GLI_tdstMaterial_ *, sizeof(struct GLI_tdstMaterial_), E_uwGEONotEnoughtMemory );

    (*hMaterial)->stAmbient.xR = MTH_C_ZERO;
    (*hMaterial)->stAmbient.xG = 0.1f;
    (*hMaterial)->stAmbient.xB = 0.1f;
    (*hMaterial)->stDiffuse.xR = 0.8f;
    (*hMaterial)->stDiffuse.xG = 0.8f;
    (*hMaterial)->stDiffuse.xB = 0.8f;
    (*hMaterial)->ulMaterialType = GLI_C_lAllIsEnable;
    (*hMaterial)->ulCoefChangeCounter = 0;
    (*hMaterial)->ulMultiTextureType = 0;
    (*hMaterial)->p_stFistAnimatedTExtureNode = NULL;
    (*hMaterial)->p_stActualAnimatedTExtureNode = NULL;
    (*hMaterial)->uwNumberOfDisplayNode = 0;
    (*hMaterial)->xActualDisplayTimeSinceStartOfLastTexture = gs_fCoefOfMultiplicationForAnimatedTexture;
    (*hMaterial)->dwActualRefreshNumber = gs_lActualRefreshNumberForScolledTextures;
    GLI_vUnLockAnimatedTexture(*hMaterial);
    GLI_Material_fn_vInitMultiTexturePart(*hMaterial);
}

void __cdecl GLI_xDeleteMaterial( ACP_tdxHandleOfMaterial hMaterial )
{
    HMU_fn_vFree((void **)&hMaterial, 0);
}

void __cdecl GLI_xSetMaterialAmbientCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	hMaterial->stAmbient = *p_stColor;
	hMaterial->ulCoefChangeCounter++;
}

void __cdecl GLI_xGetMaterialAmbientCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	*p_stColor = hMaterial->stAmbient;
}

void __cdecl GLI_xSetMaterialColor( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	hMaterial->stColor = *p_stColor;
	hMaterial->ulCoefChangeCounter++;
}

void __cdecl GLI_xGetMaterialColor( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	*p_stColor = hMaterial->stColor;
}

void __cdecl GLI_xSetMaterialDiffuseCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	hMaterial->stDiffuse = *p_stColor;
	hMaterial->ulCoefChangeCounter++;
}

void __cdecl GLI_xGetMaterialDiffuseCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	*p_stColor = hMaterial->stDiffuse;
}

void __cdecl GLI_xGetMaterialType( ACP_tdxHandleOfMaterial hMaterial, unsigned long *xMType )
{
	*xMType = hMaterial->ulMaterialType;
}

void __cdecl GLI_vSetMaterialAsChromed ( ACP_tdxHandleOfMaterial hMaterial , long bChromed )
{
    if (bChromed != 0) {
        hMaterial->ulMaterialType &= (GLI_C_lAllIsEnable - GLI_C_lIsNotChromed);
    } else {
        hMaterial->ulMaterialType |= GLI_C_lIsNotChromed;
    }
}

void __cdecl GLI_xSetMaterialTexture( ACP_tdxHandleOfMaterial hMaterial, struct GLI_tdstTexture_ *p_stTexture )
{
	hMaterial->a_stMultiMaterial[0].pst_Texture = p_stTexture;
	hMaterial->a_stMultiMaterial[0].c_UVSource = 0;
	hMaterial->a_stMultiMaterial[0].c_ColorOperator = GLI_C_ucColorOperatorLit;
	hMaterial->ulNbTextureStages = 1;
	if (p_stTexture)
	{
		if (hMaterial->a_stMultiMaterial[0].ulTextureProperties & GLI_C_ulTextureChromaKey)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = GLI_C_ucOperatorChromaKey;
			return;
		}
		if (hMaterial->a_stMultiMaterial[0].ulTextureProperties & GLI_C_ulTextureAdd)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = GLI_C_ucOperatorAdd;
			return;
		}
		if (hMaterial->a_stMultiMaterial[0].ulTextureProperties & GLI_C_ulTextureMultiply)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = GLI_C_ucOperatorMultiply;
			return;
		}
		if (hMaterial->a_stMultiMaterial[0].ulTextureProperties & GLI_C_ulTextureMultiply2X)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = GLI_C_ucOperatorMultiply2X;
			return;
		}
		if (p_stTexture->ulTextureCaps & GLI_C_ulTextureIsTransparent)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = GLI_C_ucOperatorTransparent;
			return;
		}
		if (p_stTexture->ulTextureCaps & GLI_C_ulTextureUsesAmbient)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = GLI_C_ucOperatorTransparent;
			return;
		}
	}
	hMaterial->a_stMultiMaterial[0].c_Operator = GLI_C_ucOperatorOpaque;
}

void __cdecl GLI_xSetMaterialTextureScrollingCoef( ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long bSwitch , MTH_tdxReal fUSpeed , MTH_tdxReal fVSpeed )
{
	if (fUSpeed != MTH_C_ZERO)
	{
		hMaterial->a_stMultiMaterial[0].c_Flags |= GLI_C_ucLayerScrollsU;
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0] = fUSpeed;
	}
	else
	{
		hMaterial->a_stMultiMaterial[0].c_Flags &= ~GLI_C_ucLayerScrollsU;
		hMaterial->a_stMultiMaterial[0].c_Flags |= GLI_C_ucLayerIsMoved;
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0] = fUSpeed;
	}
	if (fVSpeed != MTH_C_ZERO)
	{
		hMaterial->a_stMultiMaterial[0].c_Flags |= GLI_C_ucLayerScrollsV;
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1] = fVSpeed;
	}
	else
	{
		hMaterial->a_stMultiMaterial[0].c_Flags &= ~GLI_C_ucLayerScrollsV;
		hMaterial->a_stMultiMaterial[0].c_Flags |= GLI_C_ucLayerIsMoved;
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1] = fVSpeed;
	}
}

void __cdecl GLI_xSetMaterialTextureDecalage( ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long bSwitch , MTH_tdxReal fUSpeed , MTH_tdxReal fVSpeed )
{
	if (bSwitch)
	{
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0] = hMaterial->a_stMultiMaterial[0].a2_fDynamicTrans[0] = fUSpeed;
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1] = hMaterial->a_stMultiMaterial[0].a2_fDynamicTrans[1] = fVSpeed;
		if ((fUSpeed != MTH_C_ZERO) || (fVSpeed != MTH_C_ZERO))
			hMaterial->a_stMultiMaterial[0].c_Flags |= GLI_C_ucLayerIsMoved;
	}
}

ACP_tdxBool GLI_xGetMultiTextureScrolling(ACP_tdxHandleOfMaterial hMaterial, long lNumberOfTexture, MTH_tdxReal *p_fUSpeed, MTH_tdxReal *p_fVSpeed)
{
	return 1;
}

void __cdecl GLI_xGetMaterialTextureScrollingCoef(ACP_tdxHandleOfMaterial hMaterial, long lNumberOfTexture, long * p_bSwitch, MTH_tdxReal * p_fUSpeed, MTH_tdxReal * p_fVSpeed)
{
    *p_fUSpeed = hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0];
    *p_fVSpeed = hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1];
    if (hMaterial->a_stMultiMaterial[0].c_Flags & (GLI_C_ucLayerScrollsU | GLI_C_ucLayerScrollsV))
    {
        *p_bSwitch = 1;
    }
    else
    {
        if (hMaterial->a_stMultiMaterial[0].c_Flags & GLI_C_ucLayerIsMoved)
        {
            *p_bSwitch = 2;
        }
        else
        {
            *p_bSwitch = 0;
        }
    }
}

void __cdecl GLI_xSetMaterialTextureScrollingOnOff( ACP_tdxHandleOfMaterial hMaterial,long bSwitch)
{
	if (bSwitch
	    && MTH_M_bEqual(hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0], MTH_C_ZERO)
	    && MTH_M_bEqual(hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1], MTH_C_ZERO))
		return;
	switch (bSwitch)
	{
	case GLI_C_lScrollingStop:
		hMaterial->a_stMultiMaterial[0].c_Flags &= ~(GLI_C_ucLayerScrollsU | GLI_C_ucLayerScrollsV | GLI_C_ucLayerIsMoved);
		break;
	case GLI_C_lScrollingScroll:
		hMaterial->a_stMultiMaterial[0].c_Flags &= ~GLI_C_ucLayerIsMoved;
		break;
	case GLI_C_lScrollingMove:
		hMaterial->a_stMultiMaterial[0].c_Flags &= ~(GLI_C_ucLayerScrollsU | GLI_C_ucLayerScrollsV);
		break;
	}
}

long __cdecl GLI_lGetMaterialNumberOfAnimatedTexture( ACP_tdxHandleOfMaterial hMaterial )
{
	return hMaterial->uwNumberOfDisplayNode;
}

long __cdecl GLI_lGetCurrentAnimatedTextureNumber( ACP_tdxHandleOfMaterial hMaterial )
{
    struct GLI_tdstAnimatedTextureNode_ *p_Node;
    long lNumber = 1;

    p_Node = hMaterial->p_stFistAnimatedTExtureNode;
    while (p_Node != hMaterial->p_stActualAnimatedTExtureNode)
    {
        lNumber ++;
        p_Node = p_Node->p_stNextDisplayNode ;
    }
    if (p_Node == hMaterial->p_stActualAnimatedTExtureNode)
        return lNumber;
    else
        return 0;
}

void __cdecl GLI_vSetCurrentAnimatedTextureNumber(ACP_tdxHandleOfMaterial hMaterial, long lTextureNumber)
{
    struct GLI_tdstAnimatedTextureNode_ *p_Node;
    long lNumber = 1;

    p_Node = hMaterial->p_stFistAnimatedTExtureNode;
    while (p_Node && lNumber != lTextureNumber)
    {
        lNumber++;
        p_Node = p_Node->p_stNextDisplayNode;
    }
    hMaterial->p_stActualAnimatedTExtureNode = p_Node ? p_Node : hMaterial->p_stFistAnimatedTExtureNode;
    GLI_xGetMaterialType(hMaterial, (unsigned long*)&lNumber);
    GLI_xSetMaterialTexture(hMaterial, hMaterial->p_stActualAnimatedTExtureNode->p_stTexture);
    GLI_xSetMaterialType(hMaterial, lNumber);
}

void __cdecl GLI_vLockAnimatedTexture(ACP_tdxHandleOfMaterial _hMaterial)
{
	_hMaterial->uwFlags |= GLI_C_uwMaterialAnimationLocked;
}

void __cdecl GLI_vUnLockAnimatedTexture(ACP_tdxHandleOfMaterial _hMaterial)
{
	_hMaterial->uwFlags &= ~GLI_C_uwMaterialAnimationLocked;
}

unsigned long __cdecl GLI_ulGetMaterialFlags(ACP_tdxHandleOfMaterial _hMaterial)
{
	return _hMaterial->uwFlags;
}

void GLI_vRefreshAllCyclingTextures(MTH_tdxReal xValue)
{
    if (xValue < C_xMaxScrollingTimeStep)
        gs_xScrollingTimeStep = xValue;
    else
        gs_xScrollingTimeStep = C_xMaxScrollingTimeStep;
    gs_lActualRefreshNumberForScolledTextures++;
    gs_fCoefOfMultiplicationForAnimatedTexture += xValue;
}

void GLI_xRefreshAnimatedTexture(ACP_tdxHandleOfMaterial hMaterial)
{
    struct GLI_tdstMultiMaterial_ *p_stStage;
    unsigned long ulSavedMaterialType;
    unsigned long ulNbSteps;
    MTH_tdxReal xCos, xSin, xTmp;
    MTH_tdxReal xDisplayTime;
    MTH_tdxReal xElapsedTime;
    MTH_tdxReal xNbLoops;
    unsigned char c_Flags;

    if (hMaterial->dwActualRefreshNumber != gs_lActualRefreshNumberForScolledTextures)
    {
        p_stStage = hMaterial->a_stMultiMaterial - 1;
        do
        {
            c_Flags = (++p_stStage)->c_Flags;
            if (c_Flags & GLI_C_ucLayerScrollsU)
                p_stStage->a2_fDynamicTrans[0] += gs_xScrollingTimeStep * p_stStage->a2_fSpeedTrans[0];
            if (c_Flags & GLI_C_ucLayerScrollsV)
                p_stStage->a2_fDynamicTrans[1] += gs_xScrollingTimeStep * p_stStage->a2_fSpeedTrans[1];
            if (c_Flags & GLI_C_ucLayerRotates)
            {
                ulNbSteps = (long)(gs_xScrollingTimeStep + 0.5f);
                switch (ulNbSteps)
                {
                    default:
                        xCos = 1.0f;
                        xSin = 0.0f;
                        while (ulNbSteps >= 2)
                        {
                            MTH_tdxReal xC = p_stStage->a2_fSpeedRot2[0];
                            MTH_tdxReal xS = p_stStage->a2_fSpeedRot2[1];

                            xTmp = xC * xCos - xS * xSin;
                            xSin = xC * xSin + xS * xCos;
                            xCos = xTmp;
                            ulNbSteps -= 2;
                        }
                        while (ulNbSteps >= 1)
                        {
                            MTH_tdxReal xC = p_stStage->a2_fSpeedRot[0];
                            MTH_tdxReal xS = p_stStage->a2_fSpeedRot[1];
                            MTH_tdxReal xT = xC * xCos - xS * xSin;
                            xSin = xC * xSin + xS * xCos;
                            xCos = xT;
                            ulNbSteps -= 1;
                        }
                        break;
                    case 2:
                        xCos = p_stStage->a2_fSpeedRot2[0];
                        xSin = p_stStage->a2_fSpeedRot2[1];
                        break;
                    case 1:
                        xCos = p_stStage->a2_fSpeedRot[0];
                        xSin = p_stStage->a2_fSpeedRot[1];
                        break;
                }
                xTmp = xCos * p_stStage->a2_fDynamicRot[0] - xSin * p_stStage->a2_fDynamicRot[1];
                p_stStage->a2_fDynamicRot[1] = xSin * p_stStage->a2_fDynamicRot[0] + xCos * p_stStage->a2_fDynamicRot[1];
                p_stStage->a2_fDynamicRot[0] = xTmp;
            }
        } while (c_Flags & GLI_C_ucLayerIsFollowed);

        if (hMaterial->a_stMultiMaterial[0].pst_Texture && hMaterial->uwNumberOfDisplayNode > 1 && !(hMaterial->uwFlags & GLI_C_uwMaterialAnimationLocked))
        {
            g_bHasTextureAnimationFinished = 0;
            if (g_bTakeCareOfAnimationCoordination)
            {
                hMaterial->p_stActualAnimatedTExtureNode = hMaterial->p_stFistAnimatedTExtureNode;
                xDisplayTime = hMaterial->p_stActualAnimatedTExtureNode->xDisplayTime * GLI_g_stCaps.fRefreshRate * g_AGO_AnimTimeScale;
                xElapsedTime = gs_fCoefOfMultiplicationForAnimatedTexture - g_BaseTimeForParticleAnimation;
                if (xElapsedTime > hMaterial->uwNumberOfDisplayNode * xDisplayTime)
                {
                    xElapsedTime /= hMaterial->uwNumberOfDisplayNode * xDisplayTime;
                    xNbLoops = (float)floor(xElapsedTime);
                    g_BaseTimeForParticleAnimation += hMaterial->uwNumberOfDisplayNode * xNbLoops * xDisplayTime;
                }
                while (gs_fCoefOfMultiplicationForAnimatedTexture - g_BaseTimeForParticleAnimation > xDisplayTime)
                {
                    g_BaseTimeForParticleAnimation += xDisplayTime;
                    if (hMaterial->p_stActualAnimatedTExtureNode->p_stNextDisplayNode)
                        hMaterial->p_stActualAnimatedTExtureNode = hMaterial->p_stActualAnimatedTExtureNode->p_stNextDisplayNode;
                    else
                    {
                        if (g_bOneShotAnim)
                        {
                            g_bHasTextureAnimationFinished = 1;
                            break;
                        }
                        hMaterial->p_stActualAnimatedTExtureNode = hMaterial->p_stFistAnimatedTExtureNode;
                    }
                    xDisplayTime = hMaterial->p_stActualAnimatedTExtureNode->xDisplayTime * GLI_g_stCaps.fRefreshRate * g_AGO_AnimTimeScale * 0.75f;
                }
            }
            else if (MTH_M_bGreaterZero(hMaterial->p_stActualAnimatedTExtureNode->xDisplayTime))
            {
                xDisplayTime = hMaterial->p_stActualAnimatedTExtureNode->xDisplayTime * GLI_g_stCaps.fRefreshRate;
                xElapsedTime = gs_fCoefOfMultiplicationForAnimatedTexture - hMaterial->xActualDisplayTimeSinceStartOfLastTexture;
                if (xElapsedTime > hMaterial->uwNumberOfDisplayNode * xDisplayTime)
                {
                    xElapsedTime /= hMaterial->uwNumberOfDisplayNode * xDisplayTime;
                    xNbLoops = (float)floor(xElapsedTime);
                    hMaterial->xActualDisplayTimeSinceStartOfLastTexture += hMaterial->uwNumberOfDisplayNode * xNbLoops * xDisplayTime;
                }
                while (gs_fCoefOfMultiplicationForAnimatedTexture - hMaterial->xActualDisplayTimeSinceStartOfLastTexture > xDisplayTime)
                {
                    hMaterial->xActualDisplayTimeSinceStartOfLastTexture += xDisplayTime;
                    if (hMaterial->p_stActualAnimatedTExtureNode->p_stNextDisplayNode)
                        hMaterial->p_stActualAnimatedTExtureNode = hMaterial->p_stActualAnimatedTExtureNode->p_stNextDisplayNode;
                    else
                        hMaterial->p_stActualAnimatedTExtureNode = hMaterial->p_stFistAnimatedTExtureNode;
                    xDisplayTime = hMaterial->p_stActualAnimatedTExtureNode->xDisplayTime * GLI_g_stCaps.fRefreshRate;
                }
            }

            GLI_xGetMaterialType(hMaterial, &ulSavedMaterialType);
            GLI_xSetMaterialTexture(hMaterial, hMaterial->p_stActualAnimatedTExtureNode->p_stTexture);
            GLI_xSetMaterialType(hMaterial, ulSavedMaterialType);
        }
    }
    if (!g_bTakeCareOfAnimationCoordination)
        hMaterial->dwActualRefreshNumber = gs_lActualRefreshNumberForScolledTextures;
}

void GLI_Material_fn_vInitMultiTexturePart(ACP_tdxHandleOfMaterial _hVisualMat)
{
	struct GLI_tdstMultiMaterial_ *pst_MTM;
	struct GLI_tdstMultiMaterial_ *pst_LastMTM;
	unsigned long ulIndex;

	memset(_hVisualMat->a_stMultiMaterial, 0, sizeof(_hVisualMat->a_stMultiMaterial));
	pst_MTM = _hVisualMat->a_stMultiMaterial;
	pst_LastMTM = pst_MTM + 4;
	for (ulIndex = 0; pst_MTM < pst_LastMTM; pst_MTM++, ulIndex++)
	{
		pst_MTM->c_Operator = GLI_C_ucOperatorNone;
		pst_MTM->fScaleV = 1.0f;
		pst_MTM->fScaleU = 1.0f;
		pst_MTM->a2_fDynamicRot[0] = 1.0f;
		pst_MTM->a2_fSpeedRot2[0] = 1.0f;
		pst_MTM->a2_fSpeedRot[0] = 1.0f;
		pst_MTM->ulSetMaterialFunction = ulIndex;
	}
}

long __cdecl GLI_Material_fn_lSetTexture(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex, struct GLI_tdstTexture_ *_p_stTexture)
{
	long i;

	if (_lIndex >= 0 && _lIndex < 4)
	{
		if (_lIndex + 1 > (long)_hVisualMat->ulNbTextureStages)
		{
			_hVisualMat->ulNbTextureStages = _lIndex + 1;
			_hVisualMat->a_stMultiMaterial[_lIndex].c_Flags = 0;
			for (i = 0; i < _lIndex; i++)
				_hVisualMat->a_stMultiMaterial[i].c_Flags |= GLI_C_ucLayerIsFollowed;
		}
		else if (_lIndex + 1 == (long)_hVisualMat->ulNbTextureStages && _p_stTexture == NULL)
		{
			_hVisualMat->ulNbTextureStages--;
			if (_lIndex > 0)
				_hVisualMat->a_stMultiMaterial[_lIndex - 1].c_Flags &= ~GLI_C_ucLayerIsFollowed;
		}
		_hVisualMat->a_stMultiMaterial[_lIndex].pst_Texture = _p_stTexture;
		return 1;
	}
	return 0;
}

struct GLI_tdstTexture_ *__cdecl GLI_Material_fn_hGetTexture(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex)
{
	return _hVisualMat->a_stMultiMaterial[_lIndex].pst_Texture;
}

long __cdecl GLI_Material_fn_lSetTextureOp(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex, long _lTextureOp)
{
	if (_lIndex >= 0 && _lIndex < 4)
	{
		_hVisualMat->a_stMultiMaterial[_lIndex].c_Operator = (unsigned char)_lTextureOp;
		return 1;
	}
	return 0;
}

long __cdecl GLI_lIsAnimatedHatchedMaterial(ACP_tdxHandleOfMaterial _hMaterial)
{
	if (_hMaterial && (GLI_ulGetMaterialFlags(_hMaterial) & (GLI_C_uwMaterialHatched | GLI_C_uwMaterialHatchAnimated)) == (GLI_C_uwMaterialHatched | GLI_C_uwMaterialHatchAnimated))
		return 1;
	return 0;
}

long __cdecl GLI_lIsAlignedHatchedMaterial(ACP_tdxHandleOfMaterial _hMaterial)
{
	if (_hMaterial && (GLI_ulGetMaterialFlags(_hMaterial) & (GLI_C_uwMaterialHatched | GLI_C_uwMaterialHatchAligned)) == (GLI_C_uwMaterialHatched | GLI_C_uwMaterialHatchAligned))
		return 1;
	return 0;
}

long __cdecl GLI_lIsHatchedMaterial(ACP_tdxHandleOfMaterial _hMaterial)
{
	if (_hMaterial && (GLI_ulGetMaterialFlags(_hMaterial) & GLI_C_uwMaterialHatched))
		return 1;
	return 0;
}

unsigned long __cdecl GLI_Material_fn_ulGetTextureOp(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex)
{
	return _hVisualMat->a_stMultiMaterial[_lIndex].c_Operator;
}

void GLI_vInitMaterialAnimation(struct GLI_tdstMaterial_ *p_stMaterial)
{
    long i;
    struct GLI_tdstMultiMaterial_ *p_stStage;
    MTH_tdxReal fUSpeed;
    MTH_tdxReal fVSpeed;
    MTH_tdxReal fAngle;
    MTH_tdxReal fSin;
    unsigned long ulU;
    unsigned long ulV;
    unsigned long ulR;

    p_stStage = p_stMaterial->a_stMultiMaterial;
    for (i = 0; i < 4; i++, p_stStage++)
    {
        fUSpeed = p_stStage->a2_fSpeedTrans[0];
        ulU = (unsigned long)(MTH_tdllInteger)p_stStage->a2_fDynamicTrans[0];
        fVSpeed = p_stStage->a2_fSpeedTrans[1];
        ulV = (unsigned long)(MTH_tdllInteger)p_stStage->a2_fDynamicTrans[1];
        ulR = (unsigned long)(MTH_tdllInteger)p_stStage->a2_fSpeedRot[0];
        fAngle = p_stStage->a2_fSpeedRot[1];
        p_stStage->a2_fSpeedTrans[0] = 0.0f;
        p_stStage->a2_fDynamicTrans[0] = 0.0f;
        p_stStage->a2_fSpeedTrans[1] = 0.0f;
        p_stStage->a2_fDynamicTrans[1] = 0.0f;
        p_stStage->a2_fSpeedRot[0] = 1.0f;
        p_stStage->a2_fSpeedRot[1] = 0.0f;
        if (fUSpeed != 0.0f)
        {
            if ((float)ulU != 0.0f)
            {
                fUSpeed = fUSpeed / GLI_g_stCaps.fRefreshRate * 0.001f;
                p_stStage->c_Flags |= GLI_C_ucLayerScrollsU;
            }
            else
                p_stStage->c_Flags |= GLI_C_ucLayerIsMoved;
            p_stStage->a2_fSpeedTrans[0] = p_stStage->a2_fDynamicTrans[0] = fUSpeed;
        }
        if (fVSpeed != 0.0f)
        {
            if ((float)ulV != 0.0f)
            {
                fVSpeed = fVSpeed / GLI_g_stCaps.fRefreshRate * 0.001f;
                p_stStage->c_Flags |= GLI_C_ucLayerScrollsV;
            }
            else
                p_stStage->c_Flags |= GLI_C_ucLayerIsMoved;
            p_stStage->a2_fSpeedTrans[1] = p_stStage->a2_fDynamicTrans[1] = fVSpeed;
        }
        if (fAngle != 0.0f)
        {
            fAngle *= MTH_C_Pi;
            p_stStage->a2_fSpeedRot[1] = fSin = (float)sin(fAngle);
            if (fSin != 0.0f)
            {
                if ((float)ulR != 0.0f)
                {
                    fAngle = fAngle / GLI_g_stCaps.fRefreshRate * 0.001f;
                    p_stStage->a2_fDynamicRot[0] = 1.0f;
                    p_stStage->a2_fDynamicRot[1] = 0.0f;
                    p_stStage->c_Flags |= GLI_C_ucLayerRotates;
                    p_stStage->a2_fSpeedRot[0] = (float)cos(fAngle);
                    p_stStage->a2_fSpeedRot[1] = (float)sin(fAngle);
                    fAngle += fAngle;
                    p_stStage->a2_fSpeedRot2[0] = (float)cos(fAngle);
                    p_stStage->a2_fSpeedRot2[1] = (float)sin(fAngle);
                }
                else
                {
                    p_stStage->a2_fDynamicRot[0] = p_stStage->a2_fSpeedRot[0] = (float)cos(fAngle);
                    p_stStage->a2_fDynamicRot[1] = fSin;
                    p_stStage->c_Flags |= GLI_C_ucLayerIsMoved;
                }
            }
        }
        if (!(p_stStage->c_Flags & GLI_C_ucLayerIsFollowed))
            break;
    }
}

void fn_RemoveTextureFromMaterial(struct GLI_tdstMaterial_ *p_stMaterial)
{
    long i;
    unsigned long j;
    long bFound;

    for (i = 0; i < 4; i++)
    {
        if (p_stMaterial->a_stMultiMaterial[i].pst_Texture && p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName[0] && GLI_g_ulNbTextureNames < 50)
        {
            for (j = 0, bFound = 0; j < GLI_g_ulNbTextureNames && !bFound; j++)
            {
                if (strcmp(GLI_g_a50_szTextureName[j], p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName) == 0)
                    bFound = 1;
            }
            if (!bFound)
                strcpy(GLI_g_a50_szTextureName[GLI_g_ulNbTextureNames++], p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName);
        }
    }
}
#include "GEO.h"
#include "PO.h"
#include "GLI/VisuSet.h"
void fn_vSetUnusedTextures(struct tdstEngineObject_ *hPerso)
{
    struct PO_tdstPhysicalObject_ *hPhysicalObject;
    ACP_tdxHandleOfObject hObject;
    MTH_tdxReal xThreshold;
    unsigned long j;

    hPhysicalObject = (struct PO_tdstPhysicalObject_ *)hPerso->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[0].h_Target;
    if (hPhysicalObject != NULL)
    {
        GLI_vGetVisualSetLOD(hPhysicalObject->_hVisualSet, 0, &xThreshold, &hObject);
        for (j = 0; j < (unsigned long)hObject->xNbElements; j++)
            fn_RemoveTextureFromMaterial(((struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[j])->hVisualMaterial);
    }
}
