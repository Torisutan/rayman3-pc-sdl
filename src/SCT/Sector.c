#include <stddef.h>
#include <math.h>
#include "AI.h"
#include "GAM.h"
#include "acp_base.h"
#include "HDL.h"
#include "MAT.h"
#include "MTH.h"
#include "GEO.h"
#include "HMU.h"
#include "IPT.h"
#include "LST.h"
#include "MEC.h"
#include "SCT.h"
#include "POS.h"
#include "SPO.h"

#define MTH3D_M_vMiddleVector(_d, _a, _b) { MTH3D_M_vAddVector((_d), (_a), (_b)); (_d)->xX /= 2.0f; (_d)->xY /= 2.0f; (_d)->xZ /= 2.0f; }


unsigned char g_ucSCTModuleId = C_ucModuleNotInitialized;
static __inline int SECT_M_bIsInBorderBox(struct MTH3D_tdstVector_* _p_stPosition, SECT_tdxHandleOfSectorObject _hSector)
{
    struct MTH3D_tdstVector_ stMin;
    struct MTH3D_tdstVector_ stMax;
    MTH3D_M_vCopyVector(&stMin, &_hSector->stMinMaxPoints[0]);
    MTH3D_M_vCopyVector(&stMax, &_hSector->stMinMaxPoints[1]);
    if (_p_stPosition->xX < stMin.xX || _p_stPosition->xX > stMax.xX)
        return 0;
    if (_p_stPosition->xY < stMin.xY || _p_stPosition->xY > stMax.xY)
        return 0;
    if (_p_stPosition->xZ < stMin.xZ || _p_stPosition->xZ > stMax.xZ)
        return 0;
    return 1;
}

void SECT_fn_vSetHandleOfLightsInDNMLightsList(SECT_tdxHandleOfElementLstDNMLights hDNMLightsElement, GLI_tdxHandleToLight hDNMLights)
{
    hDNMLightsElement->hDNMLights = hDNMLights;
}

void SECT_fn_vIsolateCharListNode(SECT_tdxHandleOfElementLstCharacter hNode)
{
    LST2_M_DynamicIsolate(hNode);
}

void SECT_fn_vSetCharacterPointerInCharacterList(SECT_tdxHandleOfElementLstCharacter hCharacterElement, HIE_tdxHandleToSuperObject hSectorSuperObject)
{
    hCharacterElement->hPointerOfCharacter = hSectorSuperObject;
}

void SECT_fn_vGetMinPointInBorder(SECT_tdxHandleOfSectorObject _hSector, struct MTH3D_tdstVector_* _p_stMinPoint)
{
    MTH3D_M_vCopyVector(_p_stMinPoint, &_hSector->stMinMaxPoints[0]);
}

void SECT_fn_vGetMaxPointInBorder(SECT_tdxHandleOfSectorObject _hSector, struct MTH3D_tdstVector_* _p_stMaxPoint)
{
    MTH3D_M_vCopyVector(_p_stMaxPoint, &_hSector->stMinMaxPoints[1]);
}

SECT_tdxHandleOfElementLstCharacter SECT_fn_hCreateElementLstCharacter(void)
{
    SECT_tdxHandleOfElementLstCharacter hCharacterElement;

    hCharacterElement = (struct SECT_tdstListOfSOCharacters_ *)HMU_fn_p_vMalloc(sizeof(struct SECT_tdstListOfSOCharacters_), 0);
    LST2_M_DynamicInitElement(hCharacterElement);
    return hCharacterElement;
}

void SECT_fn_vGetCenterOfBorder (SECT_tdxHandleOfSectorObject _hSector,
								 struct MTH3D_tdstVector_			 *_p_stCenter)
{
    MTH3D_M_vAddVector(_p_stCenter, &_hSector->stMinMaxPoints[0], &_hSector->stMinMaxPoints[1]);
    MTH3D_M_vDivScalarVector(_p_stCenter, _p_stCenter, MTH_C_2);
}

SECT_tdxHandleOfElementLstDNMLights SECT_fn_hCreateElementLstDNMLights(void)
{
    SECT_tdxHandleOfElementLstDNMLights hDNMLightsElement;

    hDNMLightsElement = (struct SECT_tdstListOfDNMLights_ *)HMU_fn_p_vMalloc(sizeof(struct SECT_tdstListOfDNMLights_), 0);
    LST2_M_DynamicInitElement(hDNMLightsElement);
    return hDNMLightsElement;
}

int SECT_fn_bIsInBorderBox (struct MTH3D_tdstVector_ *_p_stPosition, SECT_tdxHandleOfSectorObject _hSector)
{
    struct MTH3D_tdstVector_ stMin, stMax;

    SECT_fn_vGetMinPointInBorder(_hSector, &stMin);
    SECT_fn_vGetMaxPointInBorder(_hSector, &stMax);

    if ((_p_stPosition->xX < stMin.xX) || (_p_stPosition->xX > stMax.xX))
        return FALSE;

    if ((_p_stPosition->xY < stMin.xY) || (_p_stPosition->xY > stMax.xY))
        return FALSE;

    if ((_p_stPosition->xZ < stMin.xZ) || (_p_stPosition->xZ > stMax.xZ))
        return FALSE;

    return TRUE;
}

HIE_tdxHandleToSuperObject SECT_fn_hResearchInWhatSectorIAm(HIE_tdxHandleToSuperObject SECT_hFatherSector, struct MTH3D_tdstVector_* p_stAbsolutePosition)
{
    SECT_tdxHandleOfSectorObject hSectorObject;
    HIE_tdxHandleToSuperObject hSectorWhereIAm;
    HIE_tdxHandleToSuperObject hVirtualSectorWhereIAm;
    HIE_tdxHandleToSuperObject hCurrentSector;
    HIE_tdxHandleToSuperObject hLastSector = NULL;
    struct MTH3D_tdstVector_ stDistance;
    ACP_tdxIndex xInd;
    MTH_tdxReal xNearDistance;
    MTH_tdxReal xCurrentDistance;
    MTH_tdxReal xVirtualDistance;
    signed char cCurrentPriority;
    signed char cVirtualPriority;

    cCurrentPriority = C_SectorMinPriority;
    cVirtualPriority = C_SectorMinPriority;
    xCurrentDistance = MTH_C_InfinitPlus;
    xVirtualDistance = MTH_C_InfinitPlus;
    xNearDistance = MTH_C_InfinitPlus;
    hSectorWhereIAm = NULL;
    hVirtualSectorWhereIAm = NULL;

    HIE_M_ForEachChildOf(SECT_hFatherSector,hCurrentSector,xInd)
    {

        hSectorObject = (struct SECT_tdstSector_*) HIE_fn_hGetSuperObjectObject(hCurrentSector);

        hLastSector = hCurrentSector;

        if (SECT_fn_bIsInBorderBox(p_stAbsolutePosition, hSectorObject))
        {
            SECT_fn_vGetCenterOfBorder(hSectorObject, &stDistance);
            MTH3D_M_vSubVector(&stDistance, &stDistance, p_stAbsolutePosition);
            xNearDistance = MTH3D_M_xNormVector(&stDistance);
            if (!hSectorObject->xVirtual)
            {
                if (hSectorObject->cPriority > cCurrentPriority)
                {
                    hSectorWhereIAm = hCurrentSector;
                    xCurrentDistance = xNearDistance;
                    cCurrentPriority = hSectorObject->cPriority;
                }
                else if ((hSectorObject->cPriority == cCurrentPriority) && (xNearDistance < xCurrentDistance))
                {
                    hSectorWhereIAm = hCurrentSector;
                    xCurrentDistance = xNearDistance;
                }
            }
            else
            {
                if (hSectorObject->cPriority > cVirtualPriority)
                {
                    hVirtualSectorWhereIAm = hCurrentSector;
                    xVirtualDistance = xNearDistance;
                    cVirtualPriority = hSectorObject->cPriority;
                }
                else if ((hSectorObject->cPriority == cVirtualPriority) && (xNearDistance < xVirtualDistance))
                {
                    hVirtualSectorWhereIAm = hCurrentSector;
                    xVirtualDistance = xNearDistance;
                }
            }
        }
    }

    if (hSectorWhereIAm == NULL)
        hSectorWhereIAm = hVirtualSectorWhereIAm;

    if (hSectorWhereIAm == NULL)
        hSectorWhereIAm = hLastSector;

    return hSectorWhereIAm;
}

void SCT_fn_vTestChangeSectorWithHistory(void* _pUnused, struct MTH3D_tdstVector_* _p_stAfterAbsolutePosition, HIE_tdxHandleToSuperObject *_p_hSectorSOWhereIWas)
{
    SECT_tdxHandleOfElementLstCollisionInteraction hCollisionNode;
    SECT_tdxHandleOfSectorObject hSectorObject;
    SECT_tdxHandleOfSectorObject hCurrentSectorObject;
    HIE_tdxHandleToSuperObject hCurrentSector;
    HIE_tdxHandleToSuperObject hCollideSector;
    long iInd;

    hCurrentSector = *_p_hSectorSOWhereIWas;
    hCurrentSectorObject = (struct SECT_tdstSector_*) HIE_fn_hGetSuperObjectObject(hCurrentSector);
    if (SECT_fn_bIsInBorderBox(_p_stAfterAbsolutePosition, hCurrentSectorObject) && !hCurrentSectorObject->xVirtual)
    {
        SECT_M_ForEachCollisionNodeInCollisionInteractionList(hCurrentSector, hCollisionNode, iInd)
        {
            hCollideSector = SECT_GetSectorInCollisionList(hCollisionNode);
            hSectorObject = (struct SECT_tdstSector_*) HIE_fn_hGetSuperObjectObject(hCollideSector);
            if (hSectorObject->cPriority <= hCurrentSectorObject->cPriority)
                return;
            else if (!hSectorObject->xVirtual && SECT_fn_bIsInBorderBox(_p_stAfterAbsolutePosition, hSectorObject))
            {
                *_p_hSectorSOWhereIWas = hCollideSector;
                return;
            }
        }
        return;
    }

    SECT_M_ForEachCollisionNodeInCollisionInteractionList(hCurrentSector, hCollisionNode, iInd)
    {
        hCollideSector = SECT_GetSectorInCollisionList(hCollisionNode);
        hSectorObject = (struct SECT_tdstSector_*) HIE_fn_hGetSuperObjectObject(hCollideSector);
        if (!hSectorObject->xVirtual && SECT_fn_bIsInBorderBox(_p_stAfterAbsolutePosition, hSectorObject))
        {
            *_p_hSectorSOWhereIWas = hCollideSector;
            return;
        }
    }
    *_p_hSectorSOWhereIWas = SECT_fn_hResearchInWhatSectorIAm(HIE_fn_hGetSuperObjectFather(hCurrentSector), _p_stAfterAbsolutePosition);
}

void SECT_fn_vIsolateDNMLightsListNode(SECT_tdxHandleOfElementLstDNMLights hNode)
{
    LST2_M_DynamicIsolate(hNode);
}

void SECT_fn_vAddTailCharListNode(HIE_tdxHandleToSuperObject hSector, SECT_tdxHandleOfElementLstCharacter hNode)
{
    LST2_M_DynamicAddTail(&hSector->hLinkedObject.p_stSector->stListOfCharacters, hNode);
}

void SECT_fn_vAddHeadCharListNode(HIE_tdxHandleToSuperObject hSector, SECT_tdxHandleOfElementLstCharacter hNode)
{
    LST2_M_DynamicAddHead(&hSector->hLinkedObject.p_stSector->stListOfCharacters, hNode);
}

void SECT_fn_vAddTailDNMLightsListNode(HIE_tdxHandleToSuperObject hSector, SECT_tdxHandleOfElementLstDNMLights hNode)
{
    LST2_M_DynamicAddTail(&hSector->hLinkedObject.p_stSector->stListOfDNMLights, hNode);
}

ACP_tdxBool SECT_fn_bIsThisSectorVirtual(HIE_tdxHandleToSuperObject _hSprObjSector)
{
    return ((struct SECT_tdstSector_ *)_hSprObjSector->hLinkedObject.p_stSector)->xVirtual;
}

signed char fn_cGetSectorCameraType(HIE_tdxHandleToSuperObject _hSprObjSector)
{
    return ((struct SECT_tdstSector_ *)_hSprObjSector->hLinkedObject.p_stSector)->cCameraType;
}

int SECT_fn_cSetWantedActivity(HIE_tdxHandleToSuperObject _hSectorObject, signed char _cWantedActivity)
{
    SECT_tdxHandleOfSectorObject hSector;

    hSector = _hSectorObject->hLinkedObject.p_stSector;
    if (_cWantedActivity == SECT_C_cActivityNotSet)
        return 0;
    if (hSector->cWantedActivity == _cWantedActivity)
        return 0;
    switch (hSector->cWantedActivity)
    {
    case SECT_C_cActivityNotSet:
        hSector->cWantedActivity = _cWantedActivity;
        break;
    case SECT_C_cInactive:
        if (_cWantedActivity == SECT_C_cActive)
        {
            hSector->cWantedActivity = _cWantedActivity;
        }
        break;
    }
    if (_cWantedActivity == SECT_C_cActive && !hSector->ucInList)
    {
        SECT_fn_vAddSectorInList(_hSectorObject);
    }
    return 1;
}

int SECT_fn_bIsSectorNewlyActive(HIE_tdxHandleToSuperObject _hSectorObject)
{
    struct SECT_tdstSector_* param0 = _hSectorObject->hLinkedObject.p_stSector;
    return (param0->cWantedActivity == SECT_C_cActive) && (param0->cCurrentActivity != param0->cWantedActivity);
}

int SECT_fn_bIsSectorNewlyInactive(HIE_tdxHandleToSuperObject _hSectorObject)
{
    struct SECT_tdstSector_* param0 = _hSectorObject->hLinkedObject.p_stSector;
    return (param0->cWantedActivity == SECT_C_cInactive) && (param0->cCurrentActivity != param0->cWantedActivity);
}

HIE_tdxHandleToSuperObject SECT_fn_hResolveSectorNextActivity(HIE_tdxHandleToSuperObject _hSectorObject)
{
    SECT_tdxHandleOfSectorObject hSector;
    HIE_tdxHandleToSuperObject hNextSector;

    hSector = _hSectorObject->hLinkedObject.p_stSector;
    if (!hSector->ucInList)
        return NULL;
    hNextSector = hSector->h_NextSectorInList;
    if (SECT_fn_bIsSectorNewlyActive(_hSectorObject))
        SECT_fn_vActivateSector(_hSectorObject);
    else if (SECT_fn_bIsSectorNewlyInactive(_hSectorObject))
    {
        SECT_fn_vDesactivateSector(_hSectorObject);
        SECT_fn_vRemoveSectorFromList(_hSectorObject);
    }
    hSector->cWantedActivity = SECT_C_cActivityNotSet;
    return hNextSector;
}

void SECT_fn_vInitActivationSector(HIE_tdxHandleToSuperObject hSectorRoot)
{
    HIE_tdxHandleToSuperObject hCurrentSector;
    struct SECT_tdstSector_* param0;

    hCurrentSector = hSectorRoot->hFirstElementDyn;
    if (hCurrentSector)
    {
        do
        {
            param0 = hCurrentSector->hLinkedObject.p_stSector;
            param0->cCurrentActivity = SECT_C_cActivityNotSet;
            param0->ucInList = 0;
            param0->h_PreviousSectorInList = 0;
            param0->h_NextSectorInList = 0;
            hCurrentSector = hCurrentSector->hNextBrotherDyn;
        } while (hCurrentSector);
    }
    SECT_fnvInitGlobalsForActivity();
}

MTH_tdxReal fn_xGetSectorZFar(HIE_tdxHandleToSuperObject _hSprObjSector)
{
    return ((struct SECT_tdstSector_ *)_hSprObjSector->hLinkedObject.p_stSector)->xZFar;
}

struct MTH3D_tdstVector_* SECT_fn_p_stGetMinPointInBorder(SECT_tdxHandleOfSectorObject _hSector)
{
    return &_hSector->stMinMaxPoints[0];
}

struct MTH3D_tdstVector_* SECT_fn_p_stGetMaxPointInBorder(SECT_tdxHandleOfSectorObject _hSector)
{
    return &_hSector->stMinMaxPoints[1];
}

void SCT_fn_vFirstInit(void)
{
    if (g_ucSCTModuleId == 0xFF)
        g_ucSCTModuleId = Erm_fn_ucInitErrMsg();
}

void __cdecl SCT_fn_vGetSymMatrixOfCameraInMirror(struct MAT_tdstTransformation_ *_p_stSourceMatrix,                                            struct MAT_tdstTransformation_ *_p_stMirrorMatrix,
                                            struct MTH3D_tdstVector_         *_p_stReflectedPoint,
                                            struct MTH3D_tdstVector_         *_p_stPlaneNormal,
                                            struct MTH3D_tdstVector_         *_p_stPlanePoint)
{
    struct MAT_tdstTransformation_ stInvSource;
    struct MAT_tdstTransformation_ stReflection;
    struct MAT_tdstTransformation_ stTmp;
    struct MTH3D_tdstVector_         stReflected;
    MTH_tdxReal              t;
    struct MTH3D_tdstVector_         stTrans;
    struct MTH3D_tdstMatrix_         stSymmetry;
    MTH_tdxReal              xXX, xYY, xZZ, xXY, xXZ, xYZ;

    POS_fn_vSetIdentityMatrix(&stInvSource);
    POS_fn_vInvertMatrix(&stInvSource, _p_stSourceMatrix);
    POS_fn_vSetIdentityMatrix(&stReflection);

    xXX = MTH_M_xSub(MTH_C_ONE, MTH_M_xMul(MTH_C_2, MTH_M_xMul(_p_stPlaneNormal->xX, _p_stPlaneNormal->xX)));
    xYY = MTH_M_xSub(MTH_C_ONE, MTH_M_xMul(MTH_C_2, MTH_M_xMul(_p_stPlaneNormal->xY, _p_stPlaneNormal->xY)));
    xZZ = MTH_M_xSub(MTH_C_ONE, MTH_M_xMul(MTH_C_2, MTH_M_xMul(_p_stPlaneNormal->xZ, _p_stPlaneNormal->xZ)));
    xXY = MTH_M_xMul(MTH_M_xMul(_p_stPlaneNormal->xX, _p_stPlaneNormal->xY), -2.0f);
    xXZ = MTH_M_xMul(MTH_M_xMul(_p_stPlaneNormal->xX, _p_stPlaneNormal->xZ), -2.0f);
    xYZ = MTH_M_xMul(MTH_M_xMul(_p_stPlaneNormal->xY, _p_stPlaneNormal->xZ), -2.0f);
    MTH3D_M_vSetVectorElements(&stSymmetry.stCol_0, xXX, xXY, xXZ);
    MTH3D_M_vSetVectorElements(&stSymmetry.stCol_1, xXY, xYY, xYZ);
    MTH3D_M_vSetVectorElements(&stSymmetry.stCol_2, xXZ, xYZ, xZZ);
    POS_fn_vSetRotationMatrix(&stReflection, &stSymmetry.stCol_0, &stSymmetry.stCol_1, &stSymmetry.stCol_2);

    POS_fn_vGetTranslationVector(&stInvSource, &stTrans);
    MTH3D_M_vSubVector(&stReflected, &stTrans, _p_stPlanePoint);
    t = MTH_M_xMul(MTH3D_M_xDotProductVector(&stReflected, _p_stPlaneNormal), -2.0f);
    MTH3D_M_vMulScalarVector(&stReflected, t, _p_stPlaneNormal);
    MTH3D_M_vAddVector(&stReflected, &stReflected, &stTrans);

    stTmp = stInvSource;
    POS_fn_vMulMatrixMatrix(&stInvSource, &stReflection, &stTmp);
    POS_fn_vSetTranslationVector(&stInvSource, &stReflected);
    MTH3D_M_vCopyVector(_p_stReflectedPoint, &stReflected);

    POS_fn_vSetIdentityMatrix(_p_stMirrorMatrix);
    POS_fn_vInvertMatrix(_p_stMirrorMatrix, &stInvSource);
}
