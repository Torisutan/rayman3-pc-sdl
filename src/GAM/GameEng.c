#include <stddef.h>
#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "FIL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "PLD.h"
#include "LST.h"
#include "SND.h"

#include "GLI.h"

static __inline HIE_tdxHandleToSuperObject fn_hGetFixedCamera(void);

#define HIE_fn_bIsSuperObjectValid(hSuperObject) ((hSuperObject)!=HIE_C_InvalidSuperObject)

void GAM_fn_vUpdateTooFarFlag(HIE_tdxHandleToSuperObject _hSO);
void GAM_fn_vUpdateDynamicHierarchy_New(void);
void GAM_fn_vDesactivateSectorAndNeighbours(HIE_tdxHandleToSuperObject hSectorSO);
void GAM_fn_vActivateSectorAndNeighbours(HIE_tdxHandleToSuperObject hSectorSO);
void GAM_fn_vResolveSectorsActivity(void);
void GAM_fn_vUpdateActorsOfSectors(ACP_tdxBool _bIsAnInit);
void GAM_fn_vRemoveActorsFromNewlyInactiveSectors(void);
void GAM_fn_vAddActorsFromNewlyActiveSectors(void);
void GAM_fn_vAddAlwaysActiveActors(ACP_tdxBool _bIsAnInit);

HIE_tdxHandleToSuperObject g_a_hSOCurrentMainSector[4];

static __inline int GAM_bCounterDiffers(HIE_tdxHandleToSuperObject hSector, signed char cCounter)
{
    return cCounter != hSector->hLinkedObject.p_stSector->cCounter;
}

static __inline void GAM_vSetSectorActivity(HIE_tdxHandleToSuperObject hSector, signed char cActivity)
{
    int i;
    SECT_tdxHandleOfElementLstActivityInteraction hActivityList;

    SECT_fn_cSetWantedActivity(hSector, cActivity);
    for (i = hSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.lNumberOfElementsSLk, hActivityList = hSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.hFirstElementSLk; i > 0; i--, hActivityList++)
        SECT_fn_cSetWantedActivity(hActivityList->hPointerOfSectorSO, cActivity);
}

static __inline int GAM_fn_lGetNbPersoActiveInSector(SECT_tdxHandleOfSectorObject hSector)
{
    SECT_tdxHandleOfElementLstCharacter hCharList;
    int lCount;

    lCount = 0;
    for (hCharList = hSector->stListOfCharacters.hFirstElementDyn; hCharList != NULL; hCharList = hCharList->hNextBrotherDyn)
    {
        if (((unsigned char)((hCharList->hPointerOfCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags & GAM_C_Activable) ? 1 : 0)) == 1)
            lCount++;
    }
    return lCount;
}

static __inline void fn_vDestructFatherSonLinksOfWorld(HIE_tdxHandleToSuperObject hWorld)
{
    HIE_tdxHandleToSuperObject hChild;
    HIE_tdxHandleToSuperObject hNextChild;
    HIE_tdxHandleToSuperObject hGrandChild;
    HIE_tdxHandleToSuperObject hNextGrandChild;

    for (hChild = hWorld->hFirstElementDyn, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild); hChild != NULL; hChild = hNextChild, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hNextChild))
    {
        if (hChild->ulTypeOfLinkedObject == HIE_C_ulActor)
        {
            if (!hChild->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType)
                break;
            for (hGrandChild = hChild->hFirstElementDyn, hNextGrandChild = HIE_fn_hForceGetSuperObjectNextBrother(hGrandChild); hGrandChild != NULL; hGrandChild = hNextGrandChild, hNextGrandChild = HIE_fn_hForceGetSuperObjectNextBrother(hNextGrandChild))
            {
                if (hGrandChild->ulTypeOfLinkedObject == HIE_C_ulActor)
                    HIE_fn_vChangeFather(hGrandChild, hWorld, 0);
            }
        }
    }
}

static __inline unsigned char GAM_ucTestMiscFlag(struct tdstStandardGame_* p_stGame, unsigned char ucMask)
{
    return (p_stGame->ucMiscFlags & ucMask) ? 1 : 0;
}

static __inline MTH_tdxReal GAM_xAbs(MTH_tdxReal x)
{
    float r;
    r = (float)fabs((double)(x));
    return r;
}

static __inline HIE_tdxHandleToSuperObject fn_hGetFixedCamera(void)
{
    HIE_tdxHandleToSuperObject hCamera;
    if (g_stEngineStructure.stCineManager == NULL)
        hCamera = NULL;
    else
        hCamera = g_stEngineStructure.stCineManager->gp_stSPOHandleCamera;
    return hCamera;
}

void fn_vToggleCinemascope(int bValue)
{
    if (bValue && (g_bCinemascopeOn != 1))
    {

        g_bCinemascopeOn = bValue;
        g_a2_ulSize[0] = 100;
        g_a2_ulSize[1] = 100;
        g_a2_ulPos[0] = 0;
        g_a2_ulPos[1] = 0;
    }

    else if (!bValue && (g_bCinemascopeOn == 1))
        g_bCinemascopeOn = -1;
}

#define C_ulTimeOfOnePercent 10        /* milliseconds */

void fn_vUpdateCinemascope(void)
{
    static unsigned int s_ulTime;

    if (g_bCinemascopeOn)
    {
        s_ulTime += g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
        if (s_ulTime >= C_ulTimeOfOnePercent)       /* FIX(BUGS.md#124): less changes nothing, the size is a whole number */
        {
            g_a2_ulSize[1] = (unsigned int)(MTH_tdllInteger)((float)g_a2_ulSize[1] - (float)((float)s_ulTime * g_bCinemascopeOn * 0.1));
            s_ulTime = 0;
        }
        if (g_a2_ulSize[1] < g_ulMinSize)
            g_a2_ulSize[1] = g_ulMinSize;
        if (g_a2_ulSize[1] > 100)
            g_a2_ulSize[1] = 100;
        g_a2_ulPos[1] = (100 - g_a2_ulSize[1]) / 2;
        if (g_a2_ulPos[1] > (100 - g_ulMinSize) / 2)
            g_a2_ulPos[1] = (100 - g_ulMinSize) / 2;
        GAM_MultiVP_fn_vChangeOneVPSizeAndPositionPercent(0, g_a2_ulSize, g_a2_ulPos);
        if ((g_bCinemascopeOn == -1) && (g_a2_ulSize[1] == 100))
            g_bCinemascopeOn = 0;
    }
}

void fn_vTreatCharactersInSector(HIE_tdxHandleToSuperObject hCharacter)
{
    ACP_tdxBool bSectorChange = TRUE;
    MS_tdxHandleTo3dData h_Current3dData;
    unsigned int ulCurrentBits;
    ACP_tdxBool bNoDisplay;
    struct tdstAnim3d_ *p_stCurrentAnim;
    struct tdstState_ *p_stCurrentState;
    ACP_tdxBool bSkip;
    struct DNM_stDynamics *p_stDynamic;
    MS_tdxHandleToDynam h_Dynam;

    M_GetMSHandle(hCharacter, StandardGame)->ulLastTrame = g_stEngineStructure.stEngineTimer.ulTrameNumber;

    if (MC_fn_ucIsCharacterInMainCharacterList(hCharacter) && g_ucIsEdInGhostMode)
        return;

    if (g_DEMO_KeybTest != 2)
    {
        h_Current3dData = M_GetMSHandle(hCharacter, 3dData);
        if (h_Current3dData != NULL)
        {
            ulCurrentBits = M_GetMSHandle(hCharacter, StandardGame)->ulCustomBits;
            p_stCurrentState = h_Current3dData->h_CurrentState;
            p_stCurrentAnim = p_stCurrentState ? fn_p_stGetAnimInState(p_stCurrentState) : NULL;
            bNoDisplay = (unsigned char)((p_stCurrentAnim == NULL)
                || ((ulCurrentBits & GAM_C_CustBitNoAnimPlayer) && (hCharacter->lNumberOfElementsDyn > 0))
                || ((ulCurrentBits & GAM_C_CustBitOutOfVisibility) && (ulCurrentBits & (GAM_C_CustBitUnseenFrozen | 0x1)))
                || ((ulCurrentBits & GAM_C_CustBitNoAnimPlayerWhenTooFar) && fn_bStandardGameIsTooFar(M_GetMSHandle(hCharacter, StandardGame))));
            if (h_Current3dData->h_CurrentCineActor != NULL)
                bNoDisplay = FALSE;

            if (!bNoDisplay || (ulCurrentBits & GAM_C_CustBitSoundWhenInvisible))
            {
                bSkip = PLA_fn_bSkipCurrentFrame(hCharacter);
                bSkip &= !h_Current3dData->bAnimMatrixChanged;
                bSkip |= h_Current3dData->ucFlagEndState;
                if (h_Current3dData->h_CurrentCineActor != NULL && h_Current3dData->h_CurrentCineActor->bPlayingAnim)
                    CINE_CheckEndCineActor(h_Current3dData->h_CurrentCineActor);
                bSkip &= !fn_bSubAnimRunning(hCharacter);
                if (!bSkip && h_Current3dData->ucFlagEndState)
                    h_Current3dData->xCurrentFrame = (unsigned short)(h_Current3dData->h_CurrentState->p_stAnim->uwNumberOfFrames - 1);
                if (!bSkip)
                    PLA_fn_bDoAnimPlayerForCharacter(hCharacter, bNoDisplay, FALSE);
                else
                    PLA_fn_vRefreshFrameNumber(hCharacter);
            }
            fn_vMakeCharacterReact(hCharacter);
            if (M_GetMSHandle(hCharacter, StandardGame) == NULL)
                return;
        }
    }
    else
        DEMO_fn_vGetACompleteCharacterPosition(hCharacter);

    fn_vUpdateLight(hCharacter);

    if (g_ucIsEdInGhostMode && CAM_fn_bSuperObjectIsACamera(hCharacter))
    {
        fn_vSectInfoSetCurrentSector(M_GetMSHandle(hCharacter, SectInfo), fn_h_SectInfoGetCurrentSector(M_GetMSHandle(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()), SectInfo)));
        fn_vInsertObjectInSectorList(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hCharacter, SectInfo)), hCharacter);
    }
    else if (!((hCharacter->ulFlags & HIE_C_Flag_ulSuperimposed)
        || (CAM_fn_bSuperObjectIsACamera(hCharacter) && g_stEngineStructure.cCameraMode == C_CamModeLook
            && (M_GetMSHandle(hCharacter, Cineinfo)->hWork->uwDNMFlags & DNM_CAM_C_NoObstacle))))
    {
        h_Dynam = M_GetMSHandle(hCharacter, Dynam);
        if (h_Dynam != NULL)
        {
            p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
            if (p_stDynamic != NULL)
            {
                if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic) && DNM_M_bDynamicsIsCollide(p_stDynamic))
                    bSectorChange = (unsigned char)(p_stDynamic->m_tdstDynamicsAdvancedBlock.m_cCollideCounter == 0);
                else
                    bSectorChange = TRUE;
            }
        }
        if (bSectorChange)
            GAM_fn_vSectInfoTestChangeSectorForCharacter(hCharacter);
    }
}

void fn_vTreatDynamicHierarchy(HIE_tdxHandleToSuperObject hSuperObj, HIE_tdxHandleToSuperObject hMainChar, struct MTH3D_tdstVector_* p_stMainCharTranslation)
{
    MS_tdxHandleToStandardGame hStdGame;
    struct tdstEngineObject_* p_stObj;
    HIE_tdxHandleToSuperObject hPrevChild;
    HIE_tdxHandleToSuperObject hNextChild;
    HIE_tdxHandleToSuperObject hChild;

    if (hSuperObj->ulTypeOfLinkedObject == HIE_C_ulActor)
    {
        p_stObj = hSuperObj->hLinkedObject.p_stCharacter;
        hStdGame = hSuperObj->hLinkedObject.p_stCharacter->h_StandardGame;
        if (hStdGame == NULL
            || (!hSuperObj->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType
                && ((p_stObj->h_StandardGame->ucMiscFlags & GAM_C_Active) != GAM_C_Active
                    || p_stObj->h_StandardGame->ulLastTrame == g_stEngineStructure.stEngineTimer.ulTrameNumber)))
        {
            return;
        }
        HIE_fn_vPushMatrix(hSuperObj);
        if (!hStdGame->ucPlatFormType)
        {
            if (!g_stEngineStructure.bEngineFrozen || (hStdGame->ulCustomBits & GAM_C_CustBitUnfreezable))
            {
                if (hSuperObj == hMainChar)
                    hStdGame->ucMiscFlags &= ~GAM_C_TooFar;
                else if (hStdGame->ulCustomBits & (GAM_C_CustBitNoAnimPlayerWhenTooFar | GAM_C_CustBitNoAIWhenTooFar | GAM_C_CustBitNoMecaWhenTooFar))
                    GAM_fn_vUpdateTooFarFlag(hSuperObj);
                fn_vTreatCharactersInSector(hSuperObj);
            }
            HIE_fn_bPopMatrix();
            HIE_fn_vPushMatrix(hSuperObj);
            if (hSuperObj == MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()))
            {
                for (hChild = hSuperObj->hFirstElementDyn, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild); hChild != NULL; hChild = hNextChild, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hNextChild))
                {
                    if (hChild->ulTypeOfLinkedObject == HIE_C_ulActor)
                    {
                        if (!CAM_fn_bSuperObjectIsACamera(hChild))
                            fn_vTreatDynamicHierarchy(hChild, hMainChar, p_stMainCharTranslation);
                    }
                }
            }
        }
        else
        {
            for (hChild = hSuperObj->hLastElementDyn, hPrevChild = HIE_fn_hForceGetSuperObjectPrevBrother(hChild); hChild != NULL; hChild = hPrevChild, hPrevChild = HIE_fn_hForceGetSuperObjectPrevBrother(hPrevChild))
            {
                if (hChild->ulTypeOfLinkedObject == HIE_C_ulActor)
                {
                    if (!CAM_fn_bSuperObjectIsACamera(hSuperObj))
                        fn_vTreatDynamicHierarchy(hChild, hMainChar, p_stMainCharTranslation);
                }
            }
        }
    }
    else
    {
        HIE_fn_vPushMatrix(hSuperObj);
        for (hChild = hSuperObj->hFirstElementDyn, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild); hChild != NULL; hChild = hNextChild, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hNextChild))
        {
            if (hChild->ulTypeOfLinkedObject == HIE_C_ulActor)
            {
                if (!CAM_fn_bSuperObjectIsACamera(hChild))
                    fn_vTreatDynamicHierarchy(hChild, hMainChar, p_stMainCharTranslation);
            }
        }
    }
    HIE_fn_bPopMatrix();
}

void GAM_fn_vUpdateTooFarFlag(HIE_tdxHandleToSuperObject _hSO)
{
	MS_tdxHandleToStandardGame hStdGame;
	MC_tdxHandleToMainCharacterNode hMCN;
	HIE_tdxHandleToSuperObject hMainActor;
	struct MTH3D_tdstVector_ stDiff;

	hStdGame = M_GetMSHandle(_hSO, StandardGame);
	if (hStdGame != NULL)
	{
		fn_vStandardGameSetTooFar(hStdGame, TRUE);
		hMCN = MC_fn_hGetFirstMainCharNode();
		while (hMCN != NULL)
		{
			hMainActor = MC_fn_hGetCharacterInMainCharacterNode(hMCN);
			if (fn_bf1StandardGameGetIsDesactivateAtAll(M_GetMSHandle(hMainActor, StandardGame)))
			{
				hMCN = MC_fn_hGetNextMainCharNode(hMCN);
				continue;
			}
			{
				if (_hSO == hMainActor)
				{
					fn_vStandardGameSetTooFar(hStdGame, FALSE);
					return;
				}
				MTH3D_M_vSubVector(&stDiff, POS_fn_p_stGetTranslationVector(_hSO->hGlobalMatrix), POS_fn_p_stGetTranslationVector(hMainActor->hGlobalMatrix));
				if (MTH_M_xAbs(stDiff.xX) + MTH_M_xAbs(stDiff.xY) + MTH_M_xAbs(stDiff.xZ) < (float)hStdGame->ucTooFarLimit)
				{
					fn_vStandardGameSetTooFar(hStdGame, FALSE);
					return;
				}
			}
			hMCN = MC_fn_hGetNextMainCharNode(hMCN);
		}
	}
}

void fn_vTreatDynamicHierarchyOfPlatForms(HIE_tdxHandleToSuperObject hSuperObj)
{
    HIE_tdxHandleToSuperObject hSprObjCamera;
    HIE_tdxHandleToSuperObject hNextChild;
    HIE_tdxHandleToSuperObject hMainChar;
    struct tdstEngineObject_* p_stObj;
    MS_tdxHandleToStandardGame hStdGame;
    HIE_tdxHandleToSuperObject hChild;

    hMainChar = NULL;
    hSprObjCamera = CAM_fn_hGetActiveCamera(0);
    if (hSprObjCamera != NULL)
        hMainChar = CAM_fn_hCineInfoGetSuperObjectTargeted(M_GetMSHandle(hSprObjCamera, Cineinfo)->hCurrent);
    HIE_fn_vPushMatrix(hSuperObj);
    for (hChild = hSuperObj->hFirstElementDyn, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild); hChild != NULL; hChild = hNextChild, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hNextChild))
    {
        if (HIE_fn_ulGetSuperObjectType(hChild) == HIE_C_ulActor)
        {
            hStdGame = M_GetMSHandle(hChild, StandardGame);
            p_stObj = (struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hChild);
            if (hStdGame && M_ObjectIsActive(p_stObj)
                && (!g_stEngineStructure.bEngineFrozen || !(fn_ulStandardGameGetCustomBits(hStdGame) ^ GAM_C_CustBitUnfreezable)))
            {
                if (!hStdGame->ucPlatFormType)
                    break;
                if (!M_ObjectIsAlreadyTreated(p_stObj))
                {
                    if (hChild == hMainChar)
                        fn_vStandardGameSetTooFar(hStdGame, FALSE);
                    else if (fn_ulStandardGameGetCustomBits(hStdGame) & (GAM_C_CustBitNoAnimPlayerWhenTooFar | GAM_C_CustBitNoAIWhenTooFar | GAM_C_CustBitNoMecaWhenTooFar))
                        GAM_fn_vUpdateTooFarFlag(hChild);
                    HIE_fn_vPushMatrix(hChild);
                    fn_vTreatCharactersInSector(hChild);
                    HIE_fn_bPopMatrix();
                }
            }
        }
    }
    HIE_fn_bPopMatrix();
}

void fn_vTreatCameraHierarchy(HIE_tdxHandleToSuperObject hSuperObj, ACP_tdxBool bForcedActivity)
{
    HIE_tdxHandleToSuperObject hSprObjCamera;
    MS_tdxHandleToStandardGame hStdGame;
    ACP_tdxBool bTmp = FALSE;
    struct tdstEngineObject_* p_stObj;
    HIE_tdxHandleToSuperObject hChild;
    int i;

    HIE_fn_vPushMatrix(hSuperObj);
    if ((HIE_fn_ulGetSuperObjectType(hSuperObj) == HIE_C_ulActor)
        &&
        (
          !g_stEngineStructure.bEngineFrozen
          || (fn_ulStandardGameGetCustomBits(M_GetMSHandle(hSuperObj, StandardGame)) & GAM_C_CustBitUnfreezable)
        ))
    {
        p_stObj = (struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hSuperObj);
        if (bForcedActivity)
            bTmp = TRUE;
        if (M_ObjectIsActivable(p_stObj) && (!M_ObjectIsAlreadyTreated(p_stObj)))
        {
            hSprObjCamera = CAM_fn_hGetActiveCamera(0);
            if (hSprObjCamera != NULL)
                CAM_fn_hCineInfoGetSuperObjectTargeted(M_GetMSHandle(hSprObjCamera, Cineinfo)->hCurrent);

            hStdGame = M_GetMSHandle(hSuperObj, StandardGame);
            if (hStdGame)
            {
                if (fn_ulStandardGameGetCustomBits(hStdGame) & (GAM_C_CustBitNoAnimPlayerWhenTooFar | GAM_C_CustBitNoAIWhenTooFar | GAM_C_CustBitNoMecaWhenTooFar))
                    GAM_fn_vUpdateTooFarFlag(hSuperObj);
            }
            fn_vTreatCharactersInSector(hSuperObj);
            bTmp = TRUE;
        }
        HIE_fn_bPopMatrix();
        HIE_fn_vPushMatrix(hSuperObj);
    }
    HIE_M_ForEachChildOf(hSuperObj, hChild, i)
    {
        fn_vTreatCameraHierarchy(hChild, bTmp);
    }
    HIE_fn_bPopMatrix();
}

void fn_vEngine(int lUnused)
{
    ACP_tdxBool bSectorChange = TRUE;
    MTH_tdxReal xScale;
    MS_tdxHandleToCineinfo hCineInfo;
    HIE_tdxHandleToSuperObject hSprObjCamera;
    HIE_tdxHandleToSuperObject hMainChar;
    struct DNM_stDynamics *p_stDynamic;
    MS_tdxHandleToDynam h_Dynam;

    GAM_fn_vInitTableOfMovedOnes();
    SND_fn_vSynchroSound();
    if (!fn_bIsEngineInPause())
    {
        HIE_fn_vInvalidateAllGlobalMatrices();
        if (MC_fn_hGetNewMainCharacter(MC_fn_hGetFirstMainCharNode()) != NULL)
        {
            MC_fn_vSetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode(), MC_fn_hGetNewMainCharacter(MC_fn_hGetFirstMainCharNode()));
            MC_fn_vSetNewMainCharacter(MC_fn_hGetFirstMainCharNode(), NULL);
        }
        GAM_fn_vUpdateDynamicHierarchy_New();
        if (g_DEMO_KeybTest != 2)
        {
            fn_vKillAllAlwaysInNonActiveSectors();
        }
        else
            fn_vClearUnusedAlwaysInDemoMode();
        HIE_fn_vInitMatrixStack();
        if (g_DEMO_KeybTest == 2)
        {
            if (!DEMO_fn_bUpdateDynamicHierarchy())
                return;
        }
        else
        {
            hSprObjCamera = CAM_fn_hGetActiveCamera(0);
            hMainChar = CAM_fn_hCineInfoGetSuperObjectTargeted(M_GetMSHandle(hSprObjCamera, Cineinfo)->hCurrent);
            fn_vTreatDynamicHierarchyOfPlatForms(gp_stDynamicWorld);
            fn_vTreatDynamicHierarchy(gp_stDynamicWorld, hMainChar, (struct MTH3D_tdstVector_ *)&hMainChar->hGlobalMatrix->stTransformMatrix.stCol_3);
            if (hSprObjCamera != NULL)
            {
                if (fn_hGetFixedCamera() != NULL)
                {
                    struct MAT_tdstTransformation_ stTransform = { MAT_eTransform_Rotation, { { -1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 1.0f } }, { 1.0f, 1.0f, 1.0f, 0.0f } };

                    hCineInfo = M_GetMSHandle(hSprObjCamera, Cineinfo);
                    if (g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stScaleVector.xX < 0.0f)
                    {
                        xScale = -g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stScaleVector.xX;
                        hCineInfo->hCurrent->xFocal = xScale;
                        hCineInfo->hWork->xFocal = hCineInfo->hCurrent->xFocal;
                        g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stScaleVector.xX = 1.0f;
                    }
                    MAT_fn_vCompose(hSprObjCamera->hGlobalMatrix, &g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix, &stTransform);
                    if (g_ucIsEdInGhostMode && CAM_fn_bSuperObjectIsACamera(hSprObjCamera))
                    {
                        fn_vSectInfoSetCurrentSector(M_GetMSHandle(hSprObjCamera, SectInfo), fn_h_SectInfoGetCurrentSector(M_GetMSHandle(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()), SectInfo)));
                        fn_vInsertObjectInSectorList(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hSprObjCamera, SectInfo)), hSprObjCamera);
                    }
                    else if (!((hSprObjCamera->ulFlags & HIE_C_Flag_ulSuperimposed)
                        || (CAM_fn_bSuperObjectIsACamera(hSprObjCamera) && g_stEngineStructure.cCameraMode == C_CamModeLook
                            && (M_GetMSHandle(hSprObjCamera, Cineinfo)->hWork->uwDNMFlags & DNM_CAM_C_NoObstacle))))
                    {
                        h_Dynam = M_GetMSHandle(hSprObjCamera, Dynam);
                        if (h_Dynam != NULL)
                        {
                            p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
                            if (p_stDynamic != NULL)
                            {
                                if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic) && DNM_M_bDynamicsIsCollide(p_stDynamic))
                                    bSectorChange = (unsigned char)(DNM_M_cDynamicsGetCollideCounter(p_stDynamic) == 0);
                                else
                                    bSectorChange = TRUE;
                            }
                        }
                        if (bSectorChange)
                            GAM_fn_vSectInfoTestChangeSectorForCharacter(hSprObjCamera);
                    }
                }
            }
        }
        if (fn_hGetFixedCamera() == NULL)
            CAM_fn_vCameraManagement();
        GLI_vRefreshAllCyclingTextures((float)g_stEngineStructure.stEngineTimer.ulDeltaTimerCount);
    }
    else
    {
        hSprObjCamera = CAM_fn_hGetActiveCamera(0);
        if (hSprObjCamera != NULL)
        {
            if (fn_hGetFixedCamera() != NULL)
            {
                struct MAT_tdstTransformation_ stTransform = { MAT_eTransform_Rotation, { { -1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 1.0f } }, { 1.0f, 1.0f, 1.0f, 0.0f } };

                hCineInfo = M_GetMSHandle(hSprObjCamera, Cineinfo);
                if (g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stScaleVector.xX < 0.0f)
                {
                    xScale = -g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stScaleVector.xX;
                    hCineInfo->hCurrent->xFocal = xScale;
                    hCineInfo->hWork->xFocal = hCineInfo->hCurrent->xFocal;
                    g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stScaleVector.xX = 1.0f;
                }
                MAT_fn_vCompose(hSprObjCamera->hGlobalMatrix, &g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix, &stTransform);
            }
        }
    }
}

void fn_vReputCharacterSuperObjectAtTheWorld(HIE_tdxHandleToSuperObject h_SupObject)
{
    HIE_fn_vChangeFather(h_SupObject,
                         gp_stDynamicWorld,
                         h_SupObject->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType);
}

void fn_vRecurseDestructChildLink(HIE_tdxHandleToSuperObject _hSuperObjRoot)
{
    HIE_tdxHandleToSuperObject hChild, hNextChild, hPlatformChild, hPlatformNextChild;

    for (hChild = _hSuperObjRoot->hFirstElementDyn,
         hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild);
         hChild != (struct HIE_tdstSuperObject_ *)0;
         hChild = hNextChild,
         hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild))
    {
        if (hChild->ulTypeOfLinkedObject == HIE_C_ulActor  )
        {
            if (fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hChild, StandardGame)) == 0)
                break;

            for (hPlatformChild = hChild->hFirstElementDyn,
                 hPlatformNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hPlatformChild);
                 hPlatformChild != (struct HIE_tdstSuperObject_ *)0;
                 hPlatformChild = hPlatformNextChild,
                 hPlatformNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hPlatformChild))
            {
                if (hPlatformChild->ulTypeOfLinkedObject == HIE_C_ulActor  )
                    HIE_fn_vChangeFather(hPlatformChild, _hSuperObjRoot, 0  );
            }
        }
    }
}

void fn_vDestructAllFatherSonLinks(void)
{
	HIE_tdxHandleToSuperObject hChild, hNextChild, hMainCharacter;
	int xI;

	hMainCharacter = MC_fn_hGetCharacterInMainCharacterNode( MC_fn_hGetFirstMainCharNode());
	HIE_M_ForEachMovingChildOf(hMainCharacter,hChild,hNextChild,xI)
	{
		if( HIE_fn_ulGetSuperObjectType(hChild)==HIE_C_ulActor )
		{
			HIE_fn_vChangeFather(hChild,gp_stDynamicWorld, fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hChild,StandardGame)));
		}
	}

	fn_vRecurseDestructChildLink(gp_stDynamicWorld);

	fn_vRecurseDestructChildLink(gp_stInactiveDynamicWorld);
}

int GAM_fn_lGetNbPersoActivableInSector(HIE_tdxHandleToSuperObject hSector)
{
	int lNbPerso=0;
	SECT_tdxHandleOfElementLstCharacter hCharacterList;
	int i;

	SECT_M_ForEachCharListInSector(hSector,hCharacterList,i) {
		if( M_ObjectIsActivable((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(SECT_GetCharacterInList(hCharacterList))) )
			lNbPerso++;
	}

	return lNbPerso;
}

int GAM_fn_lGetNbPersoActive()
{
    HIE_tdxHandleToSuperObject hActiveSector;
    SECT_tdxHandleOfElementLstActivityInteraction hActivityList;
    int lNbPerso;
    int i;

    hActiveSector = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()), SectInfo));
    lNbPerso = GAM_fn_lGetNbPersoActivableInSector(hActiveSector);
    for (i = hActiveSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.lNumberOfElementsSLk, hActivityList = hActiveSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.hFirstElementSLk; i > 0; i--, hActivityList = hActivityList->hNextBrotherSLk)
    {
        lNbPerso += GAM_fn_lGetNbPersoActivableInSector(hActivityList->hPointerOfSectorSO);
    }
    return lNbPerso;
}

ACP_tdxBool GAM_fn_bIsCharacterActive(HIE_tdxHandleToSuperObject hSuperObj)
{
    return (unsigned char)((hSuperObj->hFatherDyn == gp_stDynamicWorld || hSuperObj->hFatherDyn->hFatherDyn == gp_stDynamicWorld) && ((unsigned char)((((hSuperObj->ulTypeOfLinkedObject != HIE_C_ulActor) ? NULL : hSuperObj->hLinkedObject.p_stCharacter)->h_StandardGame->ucMiscFlags & GAM_C_Active) ? 1 : 0) == 1));
}

void fn_vClearDynamicHierarchy(HIE_tdxHandleToSuperObject _hSOCurrentSector)
{
    signed char cCounter;
    HIE_tdxHandleToSuperObject hNextCharacter;
    int i;
    struct SECT_tdstListOfSOSectorsInActivityInteraction_* param0;
    HIE_tdxHandleToSuperObject hCharacter;

    i = 0;
    for (hCharacter = gp_stDynamicWorld->hFirstElementDyn, hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hCharacter); hCharacter != NULL; i++, hCharacter = hNextCharacter, hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hNextCharacter))
    {
        if (hCharacter->ulTypeOfLinkedObject == HIE_C_ulActor && !CAM_fn_bSuperObjectIsACamera(hCharacter))
        {
            HIE_fn_vIsolate(hCharacter);
            if (hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType)
            {
                HIE_tdxHandleToSuperObject hWorld = gp_stInactiveDynamicWorld;
                LST2_M_DynamicAddHead(hWorld, hCharacter);
            }
            else
            {
                HIE_tdxHandleToSuperObject hWorld = gp_stInactiveDynamicWorld;
                LST2_M_DynamicAddTail(hWorld, hCharacter);
            }
        }
    }
    if (_hSOCurrentSector != NULL)
    {
        cCounter = (char)g_stEngineStructure.stEngineTimer.ulTrameNumber;
        _hSOCurrentSector->hLinkedObject.p_stSector->cCounter = cCounter;
        for (i = _hSOCurrentSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.lNumberOfElementsSLk, param0 = _hSOCurrentSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.hFirstElementSLk; i > 0; i--, param0 = param0->hNextBrotherSLk)
            param0->hPointerOfSectorSO->hLinkedObject.p_stSector->cCounter = cCounter;
    }
}

void fn_vDesinitInactivePerso(void)
{
    HIE_tdxHandleToSuperObject hCharacter;
    HIE_tdxHandleToSuperObject hChild;

    for (hCharacter = gp_stInactiveDynamicWorld->hFirstElementDyn; hCharacter != NULL; hCharacter = hCharacter->hNextBrotherDyn)
    {
        if (((unsigned char)((hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags & GAM_C_Active) ? 1 : 0)) == 1)
        {
            if (hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType)
            {
                for (hChild = hCharacter->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
                {
                    if (hChild->ulTypeOfLinkedObject == HIE_C_ulActor)
                    {
                        PLA_fn_vDesInitAllChildOfCharacter(hChild, hChild->hLinkedObject.p_stCharacter);
                        hChild->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags &= ~GAM_C_Active;
                        SND_fn_vKillObjectSound2(hChild, g_lSoundObjectTypeAnim);
                    }
                }
            }
            PLA_fn_vDesInitAllChildOfCharacter(hCharacter, hCharacter->hLinkedObject.p_stCharacter);
            hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags &= ~GAM_C_Active;
            SND_fn_vKillObjectSound2(hCharacter, g_lSoundObjectTypeAnim);
        }
    }
}

void GAM_vActivateActor(HIE_tdxHandleToSuperObject hActor, ACP_tdxBool _bIsAnInit)
{
    struct tdstEngineObject_* p_stCharacter;
    struct tdstStandardGame_* p_stStandardGame;

    p_stCharacter = hActor->hLinkedObject.p_stCharacter;
    p_stStandardGame = p_stCharacter->h_StandardGame;
    if (fn_bf1StandardGameGetIsActivable(p_stStandardGame) == TRUE
        && p_stStandardGame->ucImportance <= g_stEngineStructure.ucCurrentImportance
        && !((!_bIsAnInit || (fn_bf1StandardGameGetIsDesactivateAtAll(p_stStandardGame) && p_stStandardGame->eInitFlagWhenDeadOrTaken >= 2)) && fn_bf1StandardGameGetIsDesactivateAtAll(p_stStandardGame))
        && hActor->hFatherDyn == gp_stInactiveDynamicWorld)
    {
        if (fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hActor, StandardGame)))
        {
            HIE_tdxHandleToSuperObject hWorld = gp_stDynamicWorld;
            HIE_M_vIsolate(hActor);
            HIE_M_vAddHead(hWorld, hActor);
        }
        else
        {
            HIE_tdxHandleToSuperObject hWorld = gp_stDynamicWorld;
            HIE_M_vIsolate(hActor);
            HIE_M_vAddTail(hWorld, hActor);
        }
        p_stCharacter->h_StandardGame->ucMiscFlags |= GAM_C_Active;
    }
}

void GAM_fn_vUpdateDynamicHierarchy_New(void)
{
    MC_tdxHandleToMainCharacterNode hMCN;
    ACP_tdxBool bIsAnInit;
    ACP_tdxBool bMustRebuildSectorList;
    HIE_tdxHandleToSuperObject hMainActor;
    HIE_tdxHandleToSuperObject hCurrentSector;
    unsigned char ucIndex;

    bMustRebuildSectorList = FALSE;
    bIsAnInit = FALSE;
    hMCN = MC_fn_hGetFirstMainCharNode();
    for (ucIndex = 0; hMCN != NULL; ucIndex++)
    {
        hMainActor = MC_fn_hGetCharacterInMainCharacterNode(hMCN);
        hCurrentSector = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hMainActor, SectInfo));
        if (hCurrentSector != g_a_hSOCurrentMainSector[ucIndex])
            bMustRebuildSectorList = TRUE;
        if (g_a_hSOCurrentMainSector[ucIndex] == NULL)
            bIsAnInit = TRUE;
        hMCN = MC_fn_hGetNextMainCharNode(hMCN);
    }
    if (bIsAnInit)
        fn_vClearDynamicHierarchy(NULL);
    if (bIsAnInit || bMustRebuildSectorList)
    {
        hMCN = MC_fn_hGetFirstMainCharNode();
        for (ucIndex = 0; hMCN != NULL; ucIndex++)
        {
            hMainActor = MC_fn_hGetCharacterInMainCharacterNode(hMCN);
            hCurrentSector = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hMainActor, SectInfo));
            if (hCurrentSector != g_a_hSOCurrentMainSector[ucIndex])
            {
                if (g_a_hSOCurrentMainSector[ucIndex] != NULL)
                    GAM_fn_vDesactivateSectorAndNeighbours(g_a_hSOCurrentMainSector[ucIndex]);
                g_a_hSOCurrentMainSector[ucIndex] = hCurrentSector;
            }
            hMCN = MC_fn_hGetNextMainCharNode(hMCN);
        }
        hMCN = MC_fn_hGetFirstMainCharNode();
        for (ucIndex = 0; hMCN != NULL; )
        {
            hMainActor = MC_fn_hGetCharacterInMainCharacterNode(hMCN);
            if (M_GetMSHandle(hMainActor, StandardGame)->ucMiscFlags & GAM_C_DesactivateAtAll)
            {
                hMCN = MC_fn_hGetNextMainCharNode(hMCN);
                ucIndex++;
                continue;
            }
            GAM_fn_vActivateSectorAndNeighbours(g_a_hSOCurrentMainSector[ucIndex]);
            hMCN = MC_fn_hGetNextMainCharNode(hMCN);
            ucIndex++;
        }
        GAM_fn_vUpdateActorsOfSectors(bIsAnInit);
        GAM_fn_vResolveSectorsActivity();
    }
}

void GAM_fn_vDesactivateSectorAndNeighbours(HIE_tdxHandleToSuperObject hSectorSO)
{
    SECT_tdxHandleOfElementLstActivityInteraction hNode;
    int i;

    SECT_fn_cSetWantedActivity(hSectorSO, SECT_C_cInactive);
    SECT_M_ForEachActivityNodeInActivityInteractionList(hSectorSO, hNode, i)
        SECT_fn_cSetWantedActivity(hNode->hPointerOfSectorSO, SECT_C_cInactive);
}

void GAM_fn_vActivateSectorAndNeighbours(HIE_tdxHandleToSuperObject hSectorSO)
{
    SECT_tdxHandleOfElementLstActivityInteraction hNode;
    int i;

    SECT_fn_cSetWantedActivity(hSectorSO, SECT_C_cActive);
    SECT_M_ForEachActivityNodeInActivityInteractionList(hSectorSO, hNode, i)
        SECT_fn_cSetWantedActivity(hNode->hPointerOfSectorSO, SECT_C_cActive);
}

void GAM_fn_vResolveSectorsActivity(void)
{
    struct HIE_tdstSuperObject_ *p_stNode;

    for (p_stNode = SECT_fn_hGetActiveSectorListHead(); p_stNode; p_stNode = SECT_fn_hResolveSectorNextActivity(p_stNode))
        ;
}

void GAM_fn_vUpdateActorsOfSectors(ACP_tdxBool _bIsAnInit)
{
    GAM_fn_vRemoveActorsFromNewlyInactiveSectors();
    GAM_fn_vAddActorsFromNewlyActiveSectors();
    GAM_fn_vAddAlwaysActiveActors(_bIsAnInit);
    fn_vDesinitInactivePerso();
}

void GAM_fn_vRemoveActorsFromNewlyInactiveSectors(void)
{
    HIE_tdxHandleToSuperObject hNextCharacter;
    HIE_tdxHandleToSuperObject hCharacter;

    for (hCharacter = gp_stDynamicWorld->hFirstElementDyn, hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hCharacter); hCharacter != NULL; hCharacter = hNextCharacter, hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hNextCharacter))
    {
        if (hCharacter->ulTypeOfLinkedObject == HIE_C_ulActor && !CAM_fn_bSuperObjectIsACamera(hCharacter))
        {
            if (SECT_fn_bIsSectorNewlyInactive(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hCharacter,SectInfo))))
            {
                HIE_fn_vIsolate(hCharacter);
                if (hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType)
                {
                    HIE_tdxHandleToSuperObject hWorld = gp_stInactiveDynamicWorld;
                    HIE_M_vIsolate(hCharacter);
                    HIE_M_vAddHead(hWorld, hCharacter);
                }
                else
                {
                    HIE_tdxHandleToSuperObject hWorld = gp_stInactiveDynamicWorld;
                    HIE_M_vIsolate(hCharacter);
                    HIE_M_vAddTail(hWorld, hCharacter);
                }
                hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags &= ~GAM_C_Active;
            }
        }
    }
}

void GAM_fn_vAddActorsFromNewlyActiveSectors(void)
{
    SECT_tdxHandleOfElementLstCharacter hCharacterList;
    HIE_tdxHandleToSuperObject hSectorSO;

    for (hSectorSO = SECT_fn_hGetActiveSectorListHead(); hSectorSO != NULL; hSectorSO = SECT_fn_hGetActiveSectorListNext(hSectorSO))
    {
        if (SECT_fn_bIsSectorNewlyActive(hSectorSO))
        {
            for (hCharacterList = hSectorSO->hLinkedObject.p_stSector->stListOfCharacters.hFirstElementDyn; hCharacterList != NULL; hCharacterList = hCharacterList->hNextBrotherDyn)
                GAM_vActivateActor(hCharacterList->hPointerOfCharacter, 1);
        }
    }
}

void GAM_fn_vAddAlwaysActiveActors(ACP_tdxBool _bIsAnInit)
{
    HIE_tdxHandleToSuperObject hFixSPO;
    signed char cCounter;
    ACP_tdxBool bNewSector;
    ACP_tdxIndex xIndex;
    ACP_tdxIndex xFixIndex;
    tdxHandleToAlwaysActiveCharacterNode hCharAlwaysActiveNode;
    HIE_tdxHandleToSuperObject *p_hGenerator;
    HIE_tdxHandleToSuperObject *p_hLastGenerator;
    HIE_tdxHandleToSuperObject hCharacter;

    cCounter = (char)g_stEngineStructure.stEngineTimer.ulTrameNumber;
    for (hCharAlwaysActiveNode = fn_hGetFirstAlwaysActiveCharNode(); hCharAlwaysActiveNode != NULL; hCharAlwaysActiveNode = fn_hGetNextAlwaysActiveCharNode(hCharAlwaysActiveNode, 1))
    {
        hCharacter = fn_hGetCharacterInAlwaysActiveCharacterNode(hCharAlwaysActiveNode);
        GAM_vActivateActor(hCharacter, _bIsAnInit);
    }
    hCharacter = g_stAlways.d_stAlwaysSuperObject;
    p_hGenerator = g_stAlways.d_hAlwaysGenerator;
    p_hLastGenerator = p_hGenerator + g_stAlways.ulMaxNumberOfAlways;
    for (; p_hGenerator < p_hLastGenerator; p_hGenerator++, hCharacter++)
    {
        if (M_GetMSHandle(hCharacter, StandardGame) != NULL)
        {
            bNewSector = _bIsAnInit
                || (M_GetMSHandle(hCharacter, SectInfo) != NULL
                    && fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hCharacter, SectInfo)) != NULL
                    && fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hCharacter, SectInfo))->hLinkedObject.p_stSector->cCounter != cCounter);
            GAM_vActivateActor(hCharacter, bNewSector);
        }
    }
    xFixIndex = g_xFixIndex;
    for (xIndex = 0; xIndex < xFixIndex; xIndex++)
    {
        hFixSPO = HIE_fn_hGetElementFormFixViewport(xIndex);
        GAM_vActivateActor(hFixSPO, _bIsAnInit);
    }
}
