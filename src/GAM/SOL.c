#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "MEC.h"
#include "SPO.h"
#include "POS.h"

unsigned char GAM_g_ucNbMovedOnes;
struct MTH3D_tdstVector_ GAM_a_stSolTableOfMoves[GAM_C_ucMaxMovedOnes];
struct HIE_tdstSuperObject_* GAM_a_hSolTableOfMovedOnesInTrame[GAM_C_ucMaxMovedOnes];

void GAM_fn_vAddMovedOneToTable(struct HIE_tdstSuperObject_* _hSpo, struct MTH3D_tdstVector_* _p_stMove)
{
    if (GAM_g_ucNbMovedOnes < GAM_C_ucMaxMovedOnes) {
        GAM_a_hSolTableOfMovedOnesInTrame[GAM_g_ucNbMovedOnes] = _hSpo;
        MTH3D_M_vCopyVector(&GAM_a_stSolTableOfMoves[GAM_g_ucNbMovedOnes], _p_stMove);
        GAM_g_ucNbMovedOnes++;
    }
}

unsigned char GAM_fn_bIsMovedOne(struct HIE_tdstSuperObject_* _hSpo, struct MTH3D_tdstVector_* _p_stMove)
{
    unsigned char i;
    for (i = 0; i < GAM_g_ucNbMovedOnes; i++) {
        if (_hSpo == GAM_a_hSolTableOfMovedOnesInTrame[i]) {
            MTH3D_M_vCopyVector(_p_stMove, &GAM_a_stSolTableOfMoves[i]);
            return TRUE;
        }
    }
    return FALSE;
}

void GAM_fn_vReAllocSOL(struct tdstSuperObjectLinks_* _hSOL, unsigned int Increment)
{
    unsigned int ul;
    unsigned int ulNbLinks = _hSOL->ulNbLinksAllocated + Increment;
    void** NewLinkedObj = (void**)HMU_fn_p_vMalloc(ulNbLinks * sizeof(void*), E_ucHMUFixNormalMemoryBlock);
    enum tdeSOL_ObjType_* eTypeOfNewLinkedObj = (enum tdeSOL_ObjType_*)HMU_fn_p_vMalloc(ulNbLinks * sizeof(enum tdeSOL_ObjType_), E_ucHMUFixNormalMemoryBlock);
    enum tdeSOL_ObjPersistence_* ePersistenceOfNewLinkedObj = (enum tdeSOL_ObjPersistence_*)HMU_fn_p_vMalloc(ulNbLinks * sizeof(enum tdeSOL_ObjPersistence_), E_ucHMUFixNormalMemoryBlock);
    struct MAT_tdstTransformation_* POS_NewInitOfLinkedObj = (struct MAT_tdstTransformation_*)HMU_fn_p_vMalloc(ulNbLinks * sizeof(struct MAT_tdstTransformation_), E_ucHMUFixNormalMemoryBlock);

    for (ul = 0; ul < _hSOL->ulNbLinkedObjects; ul++) {
        NewLinkedObj[ul] = _hSOL->LinkedObj[ul];
        eTypeOfNewLinkedObj[ul] = _hSOL->eTypeOfLinkedObj[ul];
        ePersistenceOfNewLinkedObj[ul] = _hSOL->ePersistenceOfLinkedObj[ul];
        POS_NewInitOfLinkedObj[ul] = _hSOL->POS_InitOfLinkedObj[ul];
    }
    HMU_fn_vFree((void**)&_hSOL->LinkedObj, E_ucHMUFixNormalMemoryBlock);
    HMU_fn_vFree((void**)&_hSOL->eTypeOfLinkedObj, E_ucHMUFixNormalMemoryBlock);
    HMU_fn_vFree((void**)&_hSOL->ePersistenceOfLinkedObj, E_ucHMUFixNormalMemoryBlock);
    HMU_fn_vFree((void**)&_hSOL->POS_InitOfLinkedObj, E_ucHMUFixNormalMemoryBlock);
    _hSOL->LinkedObj = NewLinkedObj;
    _hSOL->eTypeOfLinkedObj = eTypeOfNewLinkedObj;
    _hSOL->ePersistenceOfLinkedObj = ePersistenceOfNewLinkedObj;
    _hSOL->POS_InitOfLinkedObj = POS_NewInitOfLinkedObj;
    _hSOL->ulNbLinkedObjects += Increment;
    _hSOL->ulNbLinksAllocated = ulNbLinks;
}

unsigned int GAM_AlreadyReferencedInSOLinks(struct tdstSuperObjectLinks_* _hSOL, void* _pLinkedObj)
{
    unsigned int ul;
    for (ul = 0; ul < _hSOL->ulNbLinkedObjects; ul++) {
        if (_hSOL->LinkedObj[ul] == _pLinkedObj)
            return ul + 1;
    }
    return 0;
}

void GAM_fn_vAddObjetToSOLinks(struct tdstSuperObjectLinks_* _hSOL, void* _pLinkedObj, enum tdeSOL_ObjType_ _eType, struct MAT_tdstTransformation_* p_MatrixInit, enum tdeSOL_ObjPersistence_ _ePersistence)
{
    unsigned int ulLast;

    if (GAM_AlreadyReferencedInSOLinks(_hSOL, _pLinkedObj))
        return;

    switch (_ePersistence)
    {
    case eSOL_Persistent:
        GAM_fn_vReAllocSOL(_hSOL, 1);
        break;
    case eSOL_NonPersistent:
        if (_hSOL->ulNbLinkedObjects < _hSOL->ulNbLinksAllocated) {
            _hSOL->ulNbLinkedObjects++;
            break;
        }
        return;
    default:
        return;
    }
    ulLast = _hSOL->ulNbLinkedObjects - 1;
    _hSOL->LinkedObj[ulLast] = _pLinkedObj;
    _hSOL->eTypeOfLinkedObj[ulLast] = _eType;
    _hSOL->ePersistenceOfLinkedObj[ulLast] = _ePersistence;
    _hSOL->POS_InitOfLinkedObj[ulLast] = *p_MatrixInit;
}

void GAM_fn_vDeleteObjetFromSOLinks(struct tdstSuperObjectLinks_* _hSOL, unsigned int ulPos)
{
    unsigned int ul;
    if (ulPos) {
        for (ul = ulPos; ul < _hSOL->ulNbLinkedObjects; ul++) {
            _hSOL->LinkedObj[ul - 1] = _hSOL->LinkedObj[ul];
            _hSOL->eTypeOfLinkedObj[ul - 1] = _hSOL->eTypeOfLinkedObj[ul];
            _hSOL->ePersistenceOfLinkedObj[ul - 1] = _hSOL->ePersistenceOfLinkedObj[ul];
            _hSOL->POS_InitOfLinkedObj[ul - 1] = _hSOL->POS_InitOfLinkedObj[ul];
        }
        _hSOL->ulNbLinkedObjects--;
    }
}

struct tdstSuperObjectLinks_* SOL_SearchSOLFromSPO(struct HIE_tdstSuperObject_* _hSPO)
{
    struct tdstSuperObjectLinks_* hSOL;
    unsigned int i;
    for (i = 0; i < g_stEngineStructure.ulNumberOfSOLLoaded; i++) {
        hSOL = g_stEngineStructure.p_hSOL[i];
        if (hSOL->h_SPORef == _hSPO)
            return hSOL;
    }
    return NULL;
}

int fn_b_ObjectAlreadyTreatedWithSPO(int _iNbOfTreatedObjects, void** _p_a_TreatedObjects, void* hObject)
{
    int n_obj;

    for (n_obj = 0; n_obj < _iNbOfTreatedObjects; n_obj++)
        if (hObject == _p_a_TreatedObjects[n_obj])
            return TRUE;
    return FALSE;
}

void fn_v_SetOneSpoImmediateTeleportation(struct HIE_tdstSuperObject_* _hLinkedSpo, struct MTH3D_tdstVector_* _p_stTranslation)
{
    POS_fn_vSetTranslationVectorInlined(_hLinkedSpo->hGlobalMatrix, _p_stTranslation);
    _hLinkedSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hLinkedSpo);
}

void fn_v_SetOneWaypointImmediateTeleportation(struct WP_tdstWayPoint_* _hWP, struct MTH3D_tdstVector_* _p_stPosition)
{
    if (_hWP->m_hSuperObject)
    {
        struct MAT_tdstTransformation_ stInverse;
        struct MTH3D_tdstVector_ stLocal;

        MAT_fn_vInvert(&stInverse, _hWP->m_hSuperObject->hGlobalMatrix);
        MAT_fn_vApplyOnVertex(&stLocal, &stInverse, _p_stPosition);
        _hWP->m_stVertex = stLocal;
    }
    else
        _hWP->m_stVertex = *_p_stPosition;
}

void fn_v_SetMechanicsImmediateTeleportation(struct DNM_stDynamics* _p_stDynamic, struct MTH3D_tdstVector_* _p_stTranslation)
{
    struct MTH3D_tdstVector_ stTranslation;

    MTH3D_M_vCopyVector(&stTranslation, (struct MTH3D_tdstVector_ *)&_p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix.stTransformMatrix.stCol_3);
    MTH3D_M_vSubVector(&stTranslation, _p_stTranslation, &stTranslation);
    fn_v_TranslateMechanicsImmediateTeleportation(_p_stDynamic, &stTranslation);
}

void fn_v_SetOneCharacterWithMechanicsImmediateTeleportation(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stTranslation)
{
    struct DNM_stDynamics* p_stDynamics;

    p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle(_hPerso, Dynam));
    POS_fn_vSetTranslationVectorInlined(_hPerso->hGlobalMatrix, _p_stTranslation);
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
    fn_v_SetMechanicsImmediateTeleportation(p_stDynamics, _p_stTranslation);
}

void fn_v_SetOneCharacterWithoutMechanicsImmediateTeleportation(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stTranslation)
{
    POS_fn_vSetTranslationVectorInlined(_hPerso->hGlobalMatrix, _p_stTranslation);
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
}

void fn_v_SetOneCharacterImmediateTeleportation(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stTranslation)
{
    if (_hPerso->hLinkedObject.p_stCharacter->h_Dynam)
        fn_v_SetOneCharacterWithMechanicsImmediateTeleportation(_hPerso, _p_stTranslation);
    else
        fn_v_SetOneCharacterWithoutMechanicsImmediateTeleportation(_hPerso, _p_stTranslation);
}

void fn_v_SetRotationOneSpoImmediateTeleportation(struct HIE_tdstSuperObject_* _hSpo, struct MTH3D_tdstVector_* _p_stI, struct MTH3D_tdstVector_* _p_stJ, struct MTH3D_tdstVector_* _p_stK)
{
    MAT_fn_vSetRotationVectors(_hSpo->hLocalMatrix, _p_stI, _p_stJ, _p_stK);
}

void fn_v_SetRotationMechanicsImmediateTeleportation(struct DNM_stDynamics* _p_stDynamic, struct HIE_tdstSuperObject_* _p_stSpo, struct MTH3D_tdstVector_* _p_stI, struct MTH3D_tdstVector_* _p_stJ, struct MTH3D_tdstVector_* _p_stK)
{
    if (!DNM_M_bDynamicsIsInit(_p_stDynamic)) {
        MAT_fn_vSetRotationVectors(&_p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix, _p_stI, _p_stJ, _p_stK);
        MAT_fn_vSetRotationVectors(&_p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix, _p_stI, _p_stJ, _p_stK);
        if (DNM_M_bDynamicsIsComplexSize(_p_stDynamic)) {
            MAT_fn_vSetRotationVectors(&_p_stDynamic->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix, _p_stI, _p_stJ, _p_stK);
            MAT_fn_vSetRotationVectors(&_p_stDynamic->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix, _p_stI, _p_stJ, _p_stK);
        }
    }
}

void fn_v_SetRotationOneCharacterWithMechanicsImmediateTeleportation(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stI, struct MTH3D_tdstVector_* _p_stJ, struct MTH3D_tdstVector_* _p_stK)
{
    struct DNM_stDynamics* p_stDynamics;

    p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle(_hPerso, Dynam));
    MAT_fn_vSetRotationVectors(_hPerso->hGlobalMatrix, _p_stI, _p_stJ, _p_stK);
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
    fn_v_SetRotationMechanicsImmediateTeleportation(p_stDynamics, _hPerso, _p_stI, _p_stJ, _p_stK);
}

void fn_v_SetRotationOneCharacterWithoutMechanicsImmediateTeleportation(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stI, struct MTH3D_tdstVector_* _p_stJ, struct MTH3D_tdstVector_* _p_stK)
{
    MAT_fn_vSetRotationVectors(_hPerso->hGlobalMatrix, _p_stI, _p_stJ, _p_stK);
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
}

void fn_v_SetRotationOneCharacterImmediateTeleportation(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stI, struct MTH3D_tdstVector_* _p_stJ, struct MTH3D_tdstVector_* _p_stK)
{
    if (_hPerso->hLinkedObject.p_stCharacter->h_Dynam)
        fn_v_SetRotationOneCharacterWithMechanicsImmediateTeleportation(_hPerso, _p_stI, _p_stJ, _p_stK);
    else
        fn_v_SetRotationOneCharacterWithoutMechanicsImmediateTeleportation(_hPerso, _p_stI, _p_stJ, _p_stK);
}

void fn_v_TranslateOneSpoImmediateTeleportation(struct HIE_tdstSuperObject_* _hLinkedSpo, struct MTH3D_tdstVector_* _p_stTranslation)
{
    struct MTH3D_tdstVector_ stV1;
    struct MTH3D_tdstVector_ stV2;
    struct MTH3D_tdstVector_ *p_stTrans;

    p_stTrans = (struct MTH3D_tdstVector_ *)&_hLinkedSpo->hGlobalMatrix->stTransformMatrix.stCol_3;
    stV1.xX = p_stTrans->xX;
    stV1.xY = p_stTrans->xY;
    stV1.xZ = p_stTrans->xZ;
    MTH3D_M_vAddVector(&stV2, &stV1, _p_stTranslation);
    fn_v_SetOneSpoImmediateTeleportation(_hLinkedSpo, &stV2);
}

void fn_v_TranslateOneWaypointImmediateTeleportation(struct WP_tdstWayPoint_* _hWP, struct MTH3D_tdstVector_* _p_stTranslation)
{
    struct MTH3D_tdstVector_ stV1;
    struct MTH3D_tdstVector_ stV2;

    WP_fnv_WayPoint_ComputeLocation(_hWP, &stV1);
    MTH3D_M_vAddVector(&stV2, &stV1, _p_stTranslation);
    fn_v_SetOneWaypointImmediateTeleportation(_hWP, &stV2);
}

void fn_v_RotateOneWayPointLinkedToOneSPO(struct WP_tdstWayPoint_* _hWP, struct MAT_tdstTransformation_* p_Transformation)
{
    struct MAT_tdstTransformation_ stTemp;
    struct MTH3D_tdstVector_ stV1;

    WP_fnv_WayPoint_ComputeLocation(_hWP, &stV1);
    MAT_fn_vSetIdentity(&stTemp);
    POS_fn_vSetTranslationVectorInlined(&stTemp, &stV1);
    MAT_fn_vCompose(&stTemp, p_Transformation, &stTemp);
    fn_v_SetOneWaypointImmediateTeleportation(_hWP, (struct MTH3D_tdstVector_ *)&stTemp.stTransformMatrix.stCol_3);
}

__inline void SOL_vTranslateMatrix(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_* _p_stVector)
{
    struct MTH3D_tdstVector_ stTranslation;

    MAT_M_vGetTranslation(_hMatrix, &stTranslation);
    MTH3D_M_vAddVector(&stTranslation, &stTranslation, _p_stVector);
    MAT_M_vSetTranslation(_hMatrix, &stTranslation);
}

__inline void SOL_vRotateMatrix(struct MAT_tdstTransformation_* _hMatrix, struct MAT_tdstTransformation_* _p_Transformation)
{
    MAT_fn_vCompose(_hMatrix, _p_Transformation, _hMatrix);
    MAT_fn_vNormalize(_hMatrix);
}

void fn_v_TranslateMechanicsImmediateTeleportation(struct DNM_stDynamics* _p_stDynamic, struct MTH3D_tdstVector_* _p_stVector)
{
    if (!DNM_M_bDynamicsIsInit(_p_stDynamic)) {
        SOL_vTranslateMatrix(&_p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix, _p_stVector);
        SOL_vTranslateMatrix(&_p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix, _p_stVector);
        if (DNM_M_bDynamicsIsComplexSize(_p_stDynamic)) {
            SOL_vTranslateMatrix(&_p_stDynamic->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix, _p_stVector);
            SOL_vTranslateMatrix(&_p_stDynamic->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix, _p_stVector);
        }
    }
}

void fn_v_RotateMechanicsLinkedToOneSPO(struct DNM_stDynamics* _p_stDynamic, struct MAT_tdstTransformation_* _p_Transformation)
{
    if (!DNM_M_bDynamicsIsInit(_p_stDynamic)) {
        SOL_vRotateMatrix(&_p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix, _p_Transformation);
        SOL_vRotateMatrix(&_p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix, _p_Transformation);
        if (DNM_M_bDynamicsIsComplexSize(_p_stDynamic)) {
            SOL_vRotateMatrix(&_p_stDynamic->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix, _p_Transformation);
            SOL_vRotateMatrix(&_p_stDynamic->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix, _p_Transformation);
        }
    }
}

void fn_v_TranslateOneCharacterWithMechanicsImmediateTeleportation(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stTranslation)
{
    struct DNM_stDynamics* p_stDynamics;
    struct MTH3D_tdstVector_ stCoordinatesBefore;
    struct MTH3D_tdstVector_ stCoordinatesAfter;
    struct MAT_tdstTransformation_* pGlobal;

    p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle(_hPerso, Dynam));
    pGlobal = _hPerso->hGlobalMatrix;
    MTH3D_M_vCopyVector(&stCoordinatesBefore, (struct MTH3D_tdstVector_ *)&pGlobal->stTransformMatrix.stCol_3);
    MTH3D_M_vAddVector(&stCoordinatesAfter, &stCoordinatesBefore, _p_stTranslation);
    POS_fn_vSetTranslationVectorInlined(pGlobal, &stCoordinatesAfter);
    _hPerso->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
    fn_v_TranslateMechanicsImmediateTeleportation(p_stDynamics, _p_stTranslation);
}

void fn_v_RotateOneCharacterWithMechanicsLinkedToOneSPO(struct HIE_tdstSuperObject_* _hPerso, struct MAT_tdstTransformation_* _p_Transformation)
{
    struct DNM_stDynamics* p_stDynamics;

    p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle(_hPerso, Dynam));
    SOL_vRotateMatrix(_hPerso->hGlobalMatrix, _p_Transformation);
    _hPerso->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
    fn_v_RotateMechanicsLinkedToOneSPO(p_stDynamics, _p_Transformation);
}

void fn_v_TranslateOneCharacterWithoutMechanicsImmediateTeleportation(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stTranslation)
{
    struct MTH3D_tdstVector_ stCoordinatesBefore;
    struct MTH3D_tdstVector_ stCoordinatesAfter;
    struct MAT_tdstTransformation_* pGlobal;

    pGlobal = _hPerso->hGlobalMatrix;
    MTH3D_M_vCopyVector(&stCoordinatesBefore, (struct MTH3D_tdstVector_ *)&pGlobal->stTransformMatrix.stCol_3);
    MTH3D_M_vAddVector(&stCoordinatesAfter, &stCoordinatesBefore, _p_stTranslation);
    POS_fn_vSetTranslationVectorInlined(pGlobal, &stCoordinatesAfter);
    _hPerso->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
}

void fn_v_RotateOneSpoLinkedToOneSPO(struct HIE_tdstSuperObject_* _hLinkedSpo, struct MAT_tdstTransformation_* p_Transformation)
{
    SOL_vRotateMatrix(_hLinkedSpo->hGlobalMatrix, p_Transformation);
    _hLinkedSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hLinkedSpo);
}

void fn_v_TranslateOneCharacterImmediateTeleportation(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stTranslation)
{
    if (_hPerso->hLinkedObject.p_stCharacter->h_Dynam)
        fn_v_TranslateOneCharacterWithMechanicsImmediateTeleportation(_hPerso, _p_stTranslation);
    else
        fn_v_TranslateOneCharacterWithoutMechanicsImmediateTeleportation(_hPerso, _p_stTranslation);
}

void fn_v_RotateOneCharacterLinkedToOneSPO(struct HIE_tdstSuperObject_* _hPerso, struct MAT_tdstTransformation_* _p_Transformation)
{
    if (_hPerso->hLinkedObject.p_stCharacter->h_Dynam)
        fn_v_RotateOneCharacterWithMechanicsLinkedToOneSPO(_hPerso, _p_Transformation);
    else
        fn_v_RotateOneSpoLinkedToOneSPO(_hPerso, _p_Transformation);
}

void fn_v_TranslateSOL(struct tdstSuperObjectLinks_* _hSOL, struct MTH3D_tdstVector_* _p_stTranslation)
{
    unsigned long ul;
    struct HIE_tdstSuperObject_* hCharacter;

    fn_v_TranslateOneSpoImmediateTeleportation(_hSOL->h_SPORef, _p_stTranslation);
    for (ul = 0; ul < _hSOL->ulNbLinkedObjects; ul++)
    {
        switch (_hSOL->eTypeOfLinkedObj[ul])
        {
        case eSOL_SPO:
            fn_v_TranslateOneSpoImmediateTeleportation((struct HIE_tdstSuperObject_*)_hSOL->LinkedObj[ul], _p_stTranslation);
            break;
        case eSOL_Character:
            hCharacter = fn_h_StandardGameGetSuperObject(((struct tdstEngineObject_*)_hSOL->LinkedObj[ul])->h_StandardGame);
            if (hCharacter)
                fn_v_TranslateOneCharacterImmediateTeleportation(hCharacter, _p_stTranslation);
            break;
        case eSOL_Waypoint:
            fn_v_TranslateOneWaypointImmediateTeleportation((struct WP_tdstWayPoint_*)_hSOL->LinkedObj[ul], _p_stTranslation);
            break;
        default:
            return;
        }
    }
}

void fn_vReinitSOLTranslation(struct tdstSuperObjectLinks_* _hSOL)
{
    unsigned long ul;
    struct HIE_tdstSuperObject_* hSuperObj;
    struct MTH3D_tdstVector_ stPosition;

    MAT_M_vGetTranslation(&_hSOL->POS_SPO_Init, &stPosition);
    fn_v_SetOneSpoImmediateTeleportation(_hSOL->h_SPORef, &stPosition);
    for (ul = 0; ul < _hSOL->ulNbLinkedObjects; ul++)
    {
        MAT_M_vGetTranslation(&_hSOL->POS_InitOfLinkedObj[ul], &stPosition);
        switch (_hSOL->eTypeOfLinkedObj[ul])
        {
        case eSOL_SPO:
            fn_v_SetOneSpoImmediateTeleportation((struct HIE_tdstSuperObject_*)_hSOL->LinkedObj[ul], &stPosition);
            break;
        case eSOL_Character:
            hSuperObj = fn_h_StandardGameGetSuperObject(((struct tdstEngineObject_*)_hSOL->LinkedObj[ul])->h_StandardGame);
            if (hSuperObj)
            {
                fn_v_SetOneCharacterImmediateTeleportation(hSuperObj, &stPosition);
            }
            break;
        case eSOL_Waypoint:
            fn_v_SetOneWaypointImmediateTeleportation((struct WP_tdstWayPoint_*)_hSOL->LinkedObj[ul], &stPosition);
            break;
        default:
            return;
        }
    }
}

void fn_vReinitSOLRotation(struct tdstSuperObjectLinks_* _hSOL)
{
    struct MTH3D_tdstVector_ stI;
    struct MTH3D_tdstVector_ stJ;
    struct MTH3D_tdstVector_ stK;
    unsigned long ul;
    struct HIE_tdstSuperObject_* hSuperObj;

    MAT_fn_vGetRotationVectors(&_hSOL->POS_SPO_Init, &stI, &stJ, &stK);
    fn_v_SetRotationOneSpoImmediateTeleportation(_hSOL->h_SPORef, &stI, &stJ, &stK);
    for (ul = 0; ul < _hSOL->ulNbLinkedObjects; ul++)
    {
        MAT_fn_vGetRotationVectors(&_hSOL->POS_InitOfLinkedObj[ul], &stI, &stJ, &stK);
        switch (_hSOL->eTypeOfLinkedObj[ul])
        {
        case eSOL_SPO:
            fn_v_SetRotationOneSpoImmediateTeleportation((struct HIE_tdstSuperObject_*)_hSOL->LinkedObj[ul], &stI, &stJ, &stK);
            break;
        case eSOL_Character:
            hSuperObj = fn_h_StandardGameGetSuperObject(((struct tdstEngineObject_*)_hSOL->LinkedObj[ul])->h_StandardGame);
            if (hSuperObj)
            {
                fn_v_SetRotationOneCharacterImmediateTeleportation(hSuperObj, &stI, &stJ, &stK);
            }
            break;
        }
    }
}

void fn_vReinitSOL(struct tdstSuperObjectLinks_* _hSOL)
{
    fn_vReinitSOLTranslation(_hSOL);
    fn_vReinitSOLRotation(_hSOL);
}
