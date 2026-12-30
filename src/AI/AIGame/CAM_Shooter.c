#include <stddef.h>
#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "GAM.h"
#include "GEO.h"
#include "GMT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "AI/AIBase/ActParam.h"
#include "AI/AIGame/AICommonTools.h"
#include "AI/AIGame/CAM_Tool.h"
#include "MEC/dnmcame.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/VisuS_st.h"
#include "GLI/Specif/mater_st.h"
#include "SCT.h"
#include "GLD.h"
#include "GLI.h"
#include "TMR.h"
#include "PLD.h"
#include "ago.h"
#include "SPO/HieSpObj.h"

#define CSH_M_hCineInfo(hPerso)	((hPerso)->hLinkedObject.p_stCharacter->h_Cineinfo)

#define CSH_M_vChangeIAFlag(_lTypeOfChange, _lChangingMode, _uwFlag) \
    CAM_fn_vSetResetInternalFlag(CSH_g_hCineInfo, &CSH_g_hCineInfo->hCurrent->uwIAFlags, &CSH_g_hCineInfo->hVisibility->uwIAFlags, &CSH_g_hCineInfo->hWork->uwIAFlags, _lTypeOfChange, _lChangingMode, _uwFlag)
#define CSH_M_vChangeDNMFlag(_lTypeOfChange, _lChangingMode, _uwFlag) \
    CAM_fn_vSetResetInternalFlag(CSH_g_hCineInfo, &CSH_g_hCineInfo->hCurrent->uwDNMFlags, &CSH_g_hCineInfo->hVisibility->uwDNMFlags, &CSH_g_hCineInfo->hWork->uwDNMFlags, _lTypeOfChange, _lChangingMode, _uwFlag)

struct CAM_Shooter_CV_ {
    float xTheta_Init;
    float xDistMax_Init;
    float xTheta_Init_mario;
    float xDistMax_Init_mario;
    float xTheta_Init_Climb;
    float xDistMax_Init_Climb;
    float xTheta_Init_Swim;
    float xDistMax_Init_Swim;
    float xMouseFactorX;
    float xMouseFactorY;
    struct GLI_tdstMaterial_* hVMTViewFinder_white;
    struct GLI_tdstMaterial_* hVMTViewFinder_red;
    struct MTH3D_tdstVector_ vViewFinderWhiteIconUV1;
    struct MTH3D_tdstVector_ vViewFinderWhiteIconUV2;
    struct MTH3D_tdstVector_ vViewFinderRedIconUV1;
    struct MTH3D_tdstVector_ vViewFinderRedIconUV2;
    float xAngleRotationCollisionShift[4];
    int iMouseSensitivity;
};

struct CAM_Shooter_CV_ stCamShooter_CV;

struct CAM_Shooter_ a_stCamShooter[CSH_C_NbCameras];

union CSH_tduWordVector
{
    struct MTH3D_tdstVector_ v;
    int i[3];
};

union CSH_tduFloatBits
{
    float f;
    unsigned int u;
};

void CSH_fn_vForceRefAxis(struct tdstCineinfo_* hCineInfo, int lTypeOfChange, int lChangingMode, struct MTH3D_tdstVector_* p_stMin, struct MTH3D_tdstVector_* p_stMax);
void CSH_fn_vResetFlags(struct CAM_Shooter_* pcs);
int CSH_fn_bIsInComport(struct HIE_tdstSuperObject_* hPerso, struct tdstComport_* p_stComport);
void CSH_fn_vSetTarget(struct tdstCineinfo_* hCineInfo, struct HIE_tdstSuperObject_* hSuperObject);
void CSH_fn_vComputePosition(struct MTH3D_tdstVector_* p_vPos, struct CAM_Shooter_* pcs);
void CSH_fn_vComputeUserTheta(struct CAM_Shooter_* pcs);
void CSH_fn_vComputeUserAlpha(struct CAM_Shooter_* pcs);
void CSH_fn_vCheckFastAlign(struct CAM_Shooter_* pcs);
void CSH_fn_vFastAlign(struct CAM_Shooter_* pcs);
void CSH_fn_vCheckObstacles(struct CAM_Shooter_* pcs);
void CSH_fn_vShortenDistance(struct CAM_Shooter_* pcs);
void CSH_fn_vAimWithPad(struct CAM_Shooter_* pcs);
void CSH_fn_vAimWithMouse(struct CAM_Shooter_* pcs);
void CSH_fn_vRaiseNearCamera(struct CAM_Shooter_* pcs);
void CSH_fn_vComputeSpeeds(struct CAM_Shooter_* pcs);
void CSH_fn_vComputeUserThetaMario(struct CAM_Shooter_* pcs);
void CSH_fn_vComputeRefAxis(struct CAM_Shooter_* pcs);
void CSH_fn_vShiftTarget(struct CAM_Shooter_* pcs);
void CSH_fn_vCheckCollisions(struct CAM_Shooter_* pcs);
void CSH_fn_vAlignCamera(struct CAM_Shooter_* pcs);
void CSH_fn_vComputeCurrentTheta(struct CAM_Shooter_* pcs);
void CSH_fn_vSetCameraParameters(struct CAM_Shooter_* pcs);
void CSH_fn_vAimInMarioMode(struct CAM_Shooter_* pcs);

float xMouseSensitivityFactor[4] = { 160000.0f, 90000.0f, 50000.0f, 30000.0f };
float xCameraDelayAlign = 2000.0f;
int bGCubeVersion = 0;
struct tdstCineinfo_* CSH_g_hCineInfo;
int lInputAxisV;
int lInputAxisZ;
int lInputAxisY;
int lInputAxisX;
int bMovedCameraY;
int bMovedCameraX;
int bMovedY;
int bMovedX;
struct GMT_tdstCollideMaterial_* g_hColMatHit;

__inline float CSH_MTH_xSign(float _xValue)
{
    union CSH_tduFloatBits uValue;
    union CSH_tduFloatBits uSign;

    uValue.f = _xValue;
    if ((uValue.u & 0x7FFFFFFF) == 0)
        return 0.0f;
    uSign.u = uValue.u;
    uSign.u &= 0x80000000;
    uSign.u |= 0x3F800000;
    return uSign.f;
}

__inline void CSH_fn_vCheckRestart(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDist;

    if (*pcs->abExternDsgVarBoolean[CSH_C_BooleanRestart])
    {
        MTH3D_M_vSubVector(&vDist, pcs->pTargetActor_position, pcs->avExternDsgVarVector[CSH_C_VectorRestartPosition]);
        if (MTH3D_M_xNormVector(&vDist) < 1.0f)
        {
            CAM_fn_vInitCompleteCineinfo(CSH_g_hCineInfo);
            CSH_fn_vSetTarget(CSH_g_hCineInfo, pcs->pTargetActor);
            switch (pcs->iMode)
            {
            case CSH_C_ucBackMode:
                fn_InitBackMode(pcs);
                break;
            case CSH_C_ucMarioMode:
                fn_InitMarioMode(pcs);
                break;
            case CSH_C_ucStrafeLockMode:
                fn_InitStrafeLockMode(pcs);
                break;
            }
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
            CSH_fn_vForceRefAxis(CSH_g_hCineInfo, CAM_C_lChangeAll, CAM_C_lFlagSet, &pcs->vRefAxis, &vVectorZ);
            pcs->ulAlignDelayTime = 0;
            *pcs->abExternDsgVarBoolean[CSH_C_BooleanRestart] = 0;
        }
    }
}

__inline void CSH_fn_vReadInputs(struct CAM_Shooter_* pcs)
{
    lInputAxisX = *pcs->aiExternDsgVarInt[CSH_C_IntAxisX];
    lInputAxisY = *pcs->aiExternDsgVarInt[CSH_C_IntAxisY];
    lInputAxisV = pcs->bIsBot ? 0 : *pcs->aiExternDsgVarInt[CSH_C_IntAxisV];
    lInputAxisZ = *pcs->aiExternDsgVarInt[CSH_C_IntAxisZ];
    bMovedX = lInputAxisX < -CSH_C_lDeadZone || lInputAxisX > CSH_C_lDeadZone;
    bMovedY = lInputAxisY < -CSH_C_lDeadZone || lInputAxisY > CSH_C_lDeadZone;
    if (pcs->bMouseDriven)
    {
        bMovedCameraX = lInputAxisV != 0;
        bMovedCameraY = lInputAxisZ != 0;
    }
    else
    {
        bMovedCameraX = lInputAxisV < -CSH_C_lDeadZone || lInputAxisV > CSH_C_lDeadZone;
        bMovedCameraY = lInputAxisZ < -CSH_C_lDeadZone || lInputAxisZ > CSH_C_lDeadZone;
    }
}

__inline void CSH_fn_vComputeTargetAngle(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vSighting;

    fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
    pcs->xTargetAngle = fn_xAngleVectorXOY(&pcs->vCameraSighting, &vSighting);
}

__inline int CSH_fn_bIsHangingOrClimbing(struct CAM_Shooter_* pcs, struct HIE_tdstSuperObject_* pTargetActor)
{
    return CSH_fn_bIsInComport(pTargetActor, pcs->pMAComport_Hang) || CSH_fn_bIsInComport(pTargetActor, pcs->pMAComport_Climb);
}

struct tdstNodeInterpret_* fn_p_InitCamShooter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct DNM_stDynamics* p_stDynamic;
    struct HIE_tdstSuperObject_* hCamera;
    struct GLD_tdstViewportAttributes_* _p_stViewport;
    struct tdstDynam_* h_Dynam;
    struct tdstGetSetParam_ stValue;
    struct CAM_Shooter_* pcs;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    CSH_g_hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[CSH_g_hCineInfo->hCurrent->eTypeOfViewport];
    pcs->pCamera = hCamera;
    pcs->hCineInfo = CSH_g_hCineInfo;
    pcs->vCameraPosition = (struct MTH3D_tdstVector_*)&pcs->pCamera->hGlobalMatrix->stTransformMatrix.stCol_3;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pTargetActor = fn_h_StandardGameGetSuperObject(stValue.uDummy.uParam.p_stEngObjValue->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pTargetSkin = fn_h_StandardGameGetSuperObject(stValue.uDummy.uParam.p_stEngObjValue->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->iViewFinderIconId = stValue.uDummy.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->bMouseDriven = stValue.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->bAutoAim = stValue.uDummy.uParam.lValue;
    pcs->pTargetActor_position = (struct MTH3D_tdstVector_*)&pcs->pTargetActor->hGlobalMatrix->stTransformMatrix.stCol_3;
    h_Dynam = pcs->pTargetActor->hLinkedObject.p_stCharacter->h_Dynam;
    if (h_Dynam != NULL)
    {
        p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
        if (p_stDynamic != NULL)
            pcs->pTargetActor_speed = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed;
        else
        {
            pcs->pTargetActor_speed->xX = 0.0f;
            pcs->pTargetActor_speed->xY = 0.0f;
            pcs->pTargetActor_speed->xZ = 0.0f;
        }
    }
    else
    {
        pcs->pTargetActor_speed->xX = 0.0f;
        pcs->pTargetActor_speed->xY = 0.0f;
        pcs->pTargetActor_speed->xZ = 0.0f;
    }
    pcs->vStartProjectilePosition.xX = -0.5f;
    pcs->vStartProjectilePosition.xY = 0.0f;
    pcs->vStartProjectilePosition.xZ = 1.4f;
    pcs->iOldInputAxisZ = 0;
    pcs->m_ulButtons = 0;
    pcs->xAlpha_User = 0.0f;
    pcs->iNumberOfMainActors = 0;
    pcs->vCollisionDirectionV.xY = 0.0f;
    pcs->vCollisionDirectionV.xX = 0.0f;
    pcs->vCollisionDirectionH.xZ = 0.0f;
    _p_stViewport = &g_stEngineStructure.a_stViewportAttr[CSH_g_hCineInfo->hCurrent->eTypeOfViewport];
    pcs->p_stViewport = _p_stViewport;
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 1)
    {
        pcs->xViewFinderWidth_2 = 4.0f;
        pcs->xViewFinderHeight_2 = 1.3333334f * pcs->xViewFinderWidth_2;
        pcs->iViewportIndex = 0;
    }
    else
    {
        pcs->xViewFinderWidth_2 = 6.0f;
        pcs->xViewFinderHeight_2 = 1.3333334f * pcs->xViewFinderWidth_2;
        pcs->iViewportIndex = CSH_g_hCineInfo->hCurrent->eTypeOfViewport + 1;
    }
    fn_InitCSH_Common();
    CSH_fn_vResetFlags(pcs);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_InitBackMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree)
{
    struct CAM_Shooter_* pcs;

    CSH_g_hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[CSH_g_hCineInfo->hCurrent->eTypeOfViewport];
    fn_InitBackMode(pcs);
    pcs->iMode = CSH_C_ucBackMode;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_BackMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct CAM_Shooter_* pcs;

    CSH_g_hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[CSH_g_hCineInfo->hCurrent->eTypeOfViewport];
    p_stValue->uDummy.uParam.lValue = (long)fn_BackMode(pcs);
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_InitMarioMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree)
{
    struct CAM_Shooter_* pcs;

    CSH_g_hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[CSH_g_hCineInfo->hCurrent->eTypeOfViewport];
    fn_InitMarioMode(pcs);
    pcs->iMode = CSH_C_ucMarioMode;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_MarioMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct CAM_Shooter_* pcs;

    CSH_g_hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[CSH_g_hCineInfo->hCurrent->eTypeOfViewport];
    p_stValue->uDummy.uParam.lValue = fn_MarioMode(pcs);
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_InitStrafeLockMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree)
{
    struct CAM_Shooter_* pcs;

    CSH_g_hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[CSH_g_hCineInfo->hCurrent->eTypeOfViewport];
    fn_InitStrafeLockMode(pcs);
    pcs->iMode = CSH_C_ucStrafeLockMode;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_StrafeLockMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct CAM_Shooter_* pcs;

    CSH_g_hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[CSH_g_hCineInfo->hCurrent->eTypeOfViewport];
    p_stValue->uDummy.uParam.lValue = fn_StrafeLockMode(pcs);
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_GetMainActorComports(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hCamera;
    struct tdstGetSetParam_ stValue;
    struct CAM_Shooter_* pcs;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    CSH_g_hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[CSH_g_hCineInfo->hCurrent->eTypeOfViewport];
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Wait = stValue.uDummy.uParam.pComport;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Run = stValue.uDummy.uParam.pComport;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Hang = stValue.uDummy.uParam.pComport;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Climb = stValue.uDummy.uParam.pComport;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Reborn = stValue.uDummy.uParam.pComport;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Fall = stValue.uDummy.uParam.pComport;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_GetViewFinderDistance(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeProcedureId_ eProcedureId;
    struct HIE_tdstSuperObject_* hCamera;
    struct CAM_Shooter_* pcs;
    struct MTH3D_tdstVector_ vTemp;

    eProcedureId = M_GetSetParam_ulValue(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    CSH_g_hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[CSH_g_hCineInfo->hCurrent->eTypeOfViewport];
    MTH3D_M_vSubVector(&vTemp, &pcs->vViewFinderPosition, pcs->pTargetActor_position);
    M_GetSetParam_xValue(p_stValue) = MTH3D_M_xNormVector(&vTemp);
    M_GetSetParam_Type(p_stValue) = E_vt_Float;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_GetViewFinderVMT(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    stCamShooter_CV.hVMTViewFinder_white = (struct GLI_tdstMaterial_*)stValue.uDummy.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    stCamShooter_CV.hVMTViewFinder_red = (struct GLI_tdstMaterial_*)stValue.uDummy.uParam.ulValue;

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_RegisterDesignVar(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    unsigned char iCSVarId;
    struct CAM_Shooter_* pCamShooter;
    unsigned char ucVarId;
    struct AI_tdstMind_* p_stMind;
    enum tdeProcedureId_ eProcedureId;
    struct HIE_tdstSuperObject_* hCamera;
    struct HIE_tdstSuperObject_* p_stResultOwnerPerso;

    eProcedureId = M_GetSetParam_ulValue(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    CSH_g_hCineInfo = CSH_M_hCineInfo(hCamera);
    pCamShooter = &a_stCamShooter[CSH_g_hCineInfo->hCurrent->eTypeOfViewport];
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    iCSVarId = stValue.uDummy.uParam.ucValue;
    if (M_GetTypeInterpret(p_stTree) == E_ti_Operator)
    {
        p_stTree++;
        p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree, &p_stResultOwnerPerso);
    }
    else
        p_stResultOwnerPerso = p_SuperObjPerso;
    p_stMind = p_stResultOwnerPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
    ucVarId = p_stTree->uDummy.uParam.ucValue;
    p_stTree++;

    switch (eProcedureId)
    {
    case eProc_CSHRegisterIntegerVar:
        if (iCSVarId >= 0 && iCSVarId < CSH_C_NbDsgVars)
            pCamShooter->aiExternDsgVarInt[iCSVarId] = (int*)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_CSHRegisterVectorVar:
        if (iCSVarId >= 0 && iCSVarId < CSH_C_NbDsgVars)
            pCamShooter->avExternDsgVarVector[iCSVarId] = (struct MTH3D_tdstVector_*)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_CSHRegisterPersoVar:
        if (iCSVarId >= 0 && iCSVarId < CSH_C_NbDsgVars)
            pCamShooter->apExternDsgVarPerso[iCSVarId] = (struct HIE_tdstSuperObject_**)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_CSHRegisterBooleanVar:
        if (iCSVarId >= 0 && iCSVarId < CSH_C_NbDsgVars)
            pCamShooter->abExternDsgVarBoolean[iCSVarId] = (char*)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_CSHRegisterFloatVar:
        if (iCSVarId >= 0 && iCSVarId < CSH_C_NbDsgVars)
            pCamShooter->axExternDsgVarFloat[iCSVarId] = (float*)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_AddMainActor(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct CAM_Shooter_* pcs;
    struct HIE_tdstSuperObject_* pMainActor;
    struct tdstGetSetParam_ stValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pMainActor = fn_h_StandardGameGetSuperObject(stValue.uDummy.uParam.p_stEngObjValue->h_StandardGame);
    CSH_g_hCineInfo = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[CSH_g_hCineInfo->hCurrent->eTypeOfViewport];
    if (fn_bIsValidObject(pMainActor) && pcs->iNumberOfMainActors < CSH_C_NbMainActors)
    {
        pcs->apMainActors[pcs->iNumberOfMainActors++] = pMainActor;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_RemoveMainActor(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* pMainActor;
    int bFound;
    int k;
    struct CAM_Shooter_* pcs;
    struct tdstGetSetParam_ stValue;
    struct tdstEngineObject_* p_stEngObj;

    bFound = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    p_stEngObj = stValue.uDummy.uParam.p_stEngObjValue;
    pMainActor = fn_h_StandardGameGetSuperObject(p_stEngObj->h_StandardGame);
    CSH_g_hCineInfo = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[CSH_g_hCineInfo->hCurrent->eTypeOfViewport];
    for (k = 0; k < pcs->iNumberOfMainActors; k++)
    {
        if (pcs->apMainActors[k] == pMainActor)
            bFound = 1;
        if (bFound && k < CSH_C_NbMainActors - 1)
            pcs->apMainActors[k] = pcs->apMainActors[k + 1];
        pcs->apSkins[k] = pcs->apSkins[k + 1];
    }
    if (bFound)
        pcs->iNumberOfMainActors--;

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_SetSkin(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* pSkin;
    int iSkinIndex;
    struct CAM_Shooter_* pcs;
    struct tdstGetSetParam_ stValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pSkin = fn_h_StandardGameGetSuperObject(stValue.uDummy.uParam.p_stEngObjValue->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    iSkinIndex = stValue.uDummy.uParam.ulValue;
    CSH_g_hCineInfo = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[CSH_g_hCineInfo->hCurrent->eTypeOfViewport];
    if (fn_bIsValidObject(pSkin) && iSkinIndex < pcs->iNumberOfMainActors && iSkinIndex >= 0)
    {
        pcs->apSkins[iSkinIndex] = pSkin;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_SetGCubeVersion(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    bGCubeVersion = stValue.uDummy.uParam.ulValue;

    if (bGCubeVersion)
        xCameraDelayAlign = 500.0f;
    else
        xCameraDelayAlign = 2000.0f;

    return p_stTree;
}

void fn_InitCSH_Common(void)
{
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2)
    {
        stCamShooter_CV.xTheta_Init = 0.4f;
        stCamShooter_CV.xTheta_Init_mario = 0.4f;
        stCamShooter_CV.xTheta_Init_Climb = 0.6f;
        stCamShooter_CV.xDistMax_Init = 6.0f;
        stCamShooter_CV.xDistMax_Init_mario = 7.0f;
        stCamShooter_CV.xDistMax_Init_Climb = 8.0f;
        stCamShooter_CV.xDistMax_Init_Swim = 6.0f;
    }
    else
    {
        stCamShooter_CV.xTheta_Init = 0.2f;
        stCamShooter_CV.xTheta_Init_mario = 0.27f;
        stCamShooter_CV.xTheta_Init_Climb = 0.6f;
        stCamShooter_CV.xDistMax_Init = 8.3f;
        stCamShooter_CV.xDistMax_Init_mario = 9.0f;
        stCamShooter_CV.xDistMax_Init_Climb = 12.0f;
        stCamShooter_CV.xDistMax_Init_Swim = 8.3f;
    }
    stCamShooter_CV.xMouseFactorY = xMouseSensitivityFactor[1];
    stCamShooter_CV.xMouseFactorX = xMouseSensitivityFactor[1];
    stCamShooter_CV.vViewFinderRedIconUV1.xX = 0.627f; stCamShooter_CV.vViewFinderRedIconUV1.xY = 0.0f; stCamShooter_CV.vViewFinderRedIconUV1.xZ = 0.0f;
    stCamShooter_CV.vViewFinderRedIconUV2.xX = 0.75f; stCamShooter_CV.vViewFinderRedIconUV2.xY = 0.125f; stCamShooter_CV.vViewFinderRedIconUV2.xZ = 0.0f;
    stCamShooter_CV.vViewFinderWhiteIconUV1.xX = 0.502f; stCamShooter_CV.vViewFinderWhiteIconUV1.xY = 0.0f; stCamShooter_CV.vViewFinderWhiteIconUV1.xZ = 0.0f;
    stCamShooter_CV.vViewFinderWhiteIconUV2.xX = 0.625f; stCamShooter_CV.vViewFinderWhiteIconUV2.xY = 0.125f; stCamShooter_CV.vViewFinderWhiteIconUV2.xZ = 0.0f;
}

void fn_ChangeCameraVectorParameter(struct tdstCineinfo_* hCineInfo, enum tdeProcedureId_ eProcedureId, int lTypeOfChange, int lChangingMode, struct MTH3D_tdstVector_* p_stValue)
{
    struct MTH3D_tdstVector_* p_vWorkVectorValue;
    struct MTH3D_tdstVector_* p_vVisibilityVectorValue;
    struct MTH3D_tdstVector_* p_vCurrentVectorValue;
    struct MTH3D_tdstVector_* p_vInitialVectorValue;

    p_vInitialVectorValue = NULL;
    p_vCurrentVectorValue = NULL;
    p_vVisibilityVectorValue = NULL;
    p_vWorkVectorValue = NULL;

    switch (eProcedureId)
    {
    case eProc_Cam_ChangeShiftTarget:
        p_vInitialVectorValue = &hCineInfo->hInit->stShiftTarget;
        p_vCurrentVectorValue = &hCineInfo->hCurrent->stShiftTarget;
        p_vVisibilityVectorValue = &hCineInfo->hVisibility->stShiftTarget;
        p_vWorkVectorValue = &hCineInfo->hWork->stShiftTarget;
        break;
    case eProc_Cam_ChangeShiftPos:
        p_vInitialVectorValue = &hCineInfo->hInit->stShiftPos;
        p_vCurrentVectorValue = &hCineInfo->hCurrent->stShiftPos;
        p_vVisibilityVectorValue = &hCineInfo->hVisibility->stShiftPos;
        p_vWorkVectorValue = &hCineInfo->hWork->stShiftPos;
        break;
    }

    CAM_fn_vChangeAVectorParameter(hCineInfo, p_vInitialVectorValue, p_vCurrentVectorValue, p_vVisibilityVectorValue, p_vWorkVectorValue, lTypeOfChange, lChangingMode, p_stValue);
}

void fn_ChangeCameraRealParameter(struct tdstCineinfo_* hCineInfo, enum tdeProcedureId_ eProcedureId, int lTypeOfChange, int lChangingMode, float xValue)
{
    float* p_xWorkValue;
    float* p_xVisibilityValue;
    float* p_xCurrentValue;
    float* p_xInitialValue;

    p_xInitialValue = NULL;
    p_xCurrentValue = NULL;
    p_xVisibilityValue = NULL;
    p_xWorkValue = NULL;

    switch (eProcedureId)
    {
    case eProc_Cam_ChangeDistMin:
        p_xInitialValue = &hCineInfo->hInit->xDistMin;
        p_xCurrentValue = &hCineInfo->hCurrent->xDistMin;
        p_xVisibilityValue = &hCineInfo->hVisibility->xDistMin;
        p_xWorkValue = &hCineInfo->hWork->xDistMin;
        break;
    case eProc_Cam_ChangeDistMax:
        p_xInitialValue = &hCineInfo->hInit->xDistMax;
        p_xCurrentValue = &hCineInfo->hCurrent->xDistMax;
        p_xVisibilityValue = &hCineInfo->hVisibility->xDistMax;
        p_xWorkValue = &hCineInfo->hWork->xDistMax;
        break;
    case eProc_Cam_ChangeBoundDistMin:
        p_xInitialValue = &hCineInfo->hInit->xBoundDistMin;
        p_xCurrentValue = &hCineInfo->hCurrent->xBoundDistMin;
        p_xVisibilityValue = &hCineInfo->hVisibility->xBoundDistMin;
        p_xWorkValue = &hCineInfo->hWork->xBoundDistMin;
        break;
    case eProc_Cam_ChangeBoundDistMax:
        p_xInitialValue = &hCineInfo->hInit->xBoundDistMax;
        p_xCurrentValue = &hCineInfo->hCurrent->xBoundDistMax;
        p_xVisibilityValue = &hCineInfo->hVisibility->xBoundDistMax;
        p_xWorkValue = &hCineInfo->hWork->xBoundDistMax;
        break;
    case eProc_Cam_ChangeAngleAlpha:
        p_xInitialValue = &hCineInfo->hInit->xAngleAlpha;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleAlpha;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleAlpha;
        p_xWorkValue = &hCineInfo->hWork->xAngleAlpha;
        break;
    case eProc_Cam_ChangeAngleShiftAlpha:
        p_xInitialValue = &hCineInfo->hInit->xAngleShiftAlpha;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleShiftAlpha;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleShiftAlpha;
        p_xWorkValue = &hCineInfo->hWork->xAngleShiftAlpha;
        break;
    case eProc_Cam_ChangeAngleTheta:
        p_xInitialValue = &hCineInfo->hInit->xAngleTheta;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleTheta;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleTheta;
        p_xWorkValue = &hCineInfo->hWork->xAngleTheta;
        break;
    case eProc_Cam_ChangeAngleShiftTheta:
        p_xInitialValue = &hCineInfo->hInit->xAngleShiftTheta;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleShiftTheta;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleShiftTheta;
        p_xWorkValue = &hCineInfo->hWork->xAngleShiftTheta;
        break;
    case eProc_Cam_ChangeLinearSpeed:
        p_xInitialValue = &hCineInfo->hInit->xLinearSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xLinearSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xLinearSpeed;
        p_xWorkValue = &hCineInfo->hWork->xLinearSpeed;
        break;
    case eProc_Cam_ChangeLinearIncreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xLinearIncreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xLinearIncreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xLinearIncreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xLinearIncreaseSpeed;
        break;
    case eProc_Cam_ChangeLinearDecreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xLinearDecreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xLinearDecreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xLinearDecreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xLinearDecreaseSpeed;
        break;
    case eProc_Cam_ChangeAngularSpeed:
        p_xInitialValue = &hCineInfo->hInit->xAngularSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngularSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngularSpeed;
        p_xWorkValue = &hCineInfo->hWork->xAngularSpeed;
        break;
    case eProc_Cam_ChangeAngularIncreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xAngularIncreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngularIncreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngularIncreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xAngularIncreaseSpeed;
        break;
    case eProc_Cam_ChangeAngularDecreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xAngularDecreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngularDecreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngularDecreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xAngularDecreaseSpeed;
        break;
    case eProc_Cam_ChangeTargetSpeed:
        p_xInitialValue = &hCineInfo->hInit->xTargetSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xTargetSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xTargetSpeed;
        p_xWorkValue = &hCineInfo->hWork->xTargetSpeed;
        break;
    case eProc_Cam_ChangeTargetIncreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xTargetIncreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xTargetIncreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xTargetIncreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xTargetIncreaseSpeed;
        break;
    case eProc_Cam_ChangeTargetDecreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xTargetDecreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xTargetDecreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xTargetDecreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xTargetDecreaseSpeed;
        break;
    case eProc_Cam_ChangeFocal:
        p_xInitialValue = &hCineInfo->hInit->xFocal;
        p_xCurrentValue = &hCineInfo->hCurrent->xFocal;
        p_xVisibilityValue = &hCineInfo->hVisibility->xFocal;
        p_xWorkValue = &hCineInfo->hWork->xFocal;
        break;
    }

    CAM_fn_vChangeARealParameter(hCineInfo, p_xInitialValue, p_xCurrentValue, p_xVisibilityValue, p_xWorkValue, lTypeOfChange, lChangingMode, xValue);
}

void CSH_fn_vForceRefAxis(struct tdstCineinfo_* hCineInfo, int lTypeOfChange, int lChangingMode, struct MTH3D_tdstVector_* p_stMin, struct MTH3D_tdstVector_* p_stMax)
{
    if (lChangingMode == CAM_C_lFlagSet)
    {
        MTH3D_M_vCopyVector(&hCineInfo->stForceRefAxisY, p_stMin);
        MTH3D_M_vCopyVector(&hCineInfo->stForceRefAxisZ, p_stMax);
    }
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, lTypeOfChange, lChangingMode, C_IAFlags_RefAxisIsAlreadyComputed);
}

void CSH_fn_vResetFlags(struct CAM_Shooter_* pcs)
{
    pcs->bIsBot = pcs->bRaiseCamera = pcs->bSideCollision = pcs->bStartAlignCamera = pcs->bVerticalCollision = pcs->bWasClimbing = pcs->bFastAlign = pcs->bIsJumpFalling = pcs->bLowCeiling = pcs->bObstacleCollision = pcs->bAlignCamera = pcs->bAutoAlign = pcs->bCollision = pcs->bCollisionAlign = 0;
}

void CSH_fn_vForcePosition(struct CAM_Shooter_* pcs, int lTypeOfChange, int lChangingMode, struct MTH3D_tdstVector_* p_stVector)
{
    if (lChangingMode == CAM_C_lFlagSet)
    {
        MTH3D_M_vCopyVector(&pcs->hCineInfo->stForcePosition, p_stVector);
    }
    CAM_fn_vSetResetInternalFlag(pcs->hCineInfo, &pcs->hCineInfo->hCurrent->uwIAFlags, &pcs->hCineInfo->hVisibility->uwIAFlags, &pcs->hCineInfo->hWork->uwIAFlags, lTypeOfChange, lChangingMode, C_IAFlags_PositionIsAlreadyComputed);
}

int CSH_fn_bIsInComport(struct HIE_tdstSuperObject_* hPerso, struct tdstComport_* p_stComport)
{
    struct AI_tdstMind_* p_stMind = hPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;

    if (p_stMind->p_stIntelligence)
        return p_stMind->p_stIntelligence->p_stCurrentComport == p_stComport;
    return 0;
}

void CSH_fn_vSetTarget(struct tdstCineinfo_* hCineInfo, struct HIE_tdstSuperObject_* hSuperObject)
{
    hCineInfo->hCurrent->hSuperObjectTargeted = hSuperObject;
    hCineInfo->hVisibility->hSuperObjectTargeted = hSuperObject;
    hCineInfo->hWork->hSuperObjectTargeted = hSuperObject;
    CAM_fn_vUpdateTargetPosition(hCineInfo);
}

struct HIE_tdstSuperObject_* CSH_fn_hGetActorOfSkin(struct CAM_Shooter_* pcs, struct HIE_tdstSuperObject_* pSkin)
{
    int i;

    for (i = 0; i < pcs->iNumberOfMainActors; i++)
    {
        if (pSkin == pcs->apSkins[i])
            return pcs->apMainActors[i];
    }
    return NULL;
}

unsigned char fn_BackMode(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vPos;
    float xDelta;

    CSH_fn_vCheckRestart(pcs);
    fn_GetPersoSighting(&pcs->vCameraSighting, pcs->pCamera);
    CSH_fn_vReadInputs(pcs);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
    pcs->xTheta_Min = -0.8f;
    pcs->xTheta_Max = 1.2f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;
    if (CSH_fn_bIsInComport(pcs->pTargetActor, pcs->pMAComport_Climb))
    {
        pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_Climb;
        pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_Climb;
        if (!pcs->bWasClimbing)
        {
            pcs->bWasClimbing = 1;
            pcs->ulDelayTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
            pcs->bStartAlignCamera = 1;
        }
        else if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pcs->ulDelayTime < 1000)
        {
            if (MTH3D_M_xNormVector(pcs->pTargetActor_speed) < 0.1f)
            {
                fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeLinearSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, 8.0f);
                fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngularSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, 1.0f);
            }
            else
            {
                fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeLinearSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, 16.0f);
                fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngularSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, 2.0f);
            }
        }
    }
    else if (pcs->bWasClimbing)
    {
        pcs->bWasClimbing = 0;
        pcs->ulDelayTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_Climb;
        pcs->xDistMax_Default = pcs->xDistMax = stCamShooter_CV.xDistMax_Init_Climb;
    }
    else if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pcs->ulDelayTime < 1000 && fn_bCollideWithGround(pcs->pTargetSkin))
    {
        pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_Climb;
        pcs->xDistMax_Default = pcs->xDistMax = stCamShooter_CV.xDistMax_Init_Climb;
    }
    else if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pcs->ulDelayTime < 2000 && CSH_fn_bIsInComport(pcs->pTargetActor, pcs->pMAComport_Wait))
    {
        fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeLinearSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, 16.0f);
        fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngularSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, 1.0f);
    }

    fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
    CSH_fn_vForceRefAxis(CSH_g_hCineInfo, CAM_C_lChangeAll, CAM_C_lFlagSet, &pcs->vRefAxis, &vVectorZ);
    fn_CollisionRayCast(pcs->pCamera, pcs->vCameraPosition, &vVectorZ, AI_C_ulRayCastSectors);
    MTH3D_M_vCopyVector(&pcs->vCeilingCollisionPoint, &g_stCollideResultPoint);
    CSH_fn_vComputeUserTheta(pcs);

    if (!CSH_fn_bIsHangingOrClimbing(pcs, pcs->pTargetActor))
        pcs->xAlpha_User = 0.0f;
    else if (pcs->bMouseDriven)
    {
        if (bMovedCameraX)
        {
            if (lInputAxisV < 0)
                xDelta = (float)lInputAxisV / stCamShooter_CV.xMouseFactorX * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
            else
                xDelta = (float)lInputAxisV / stCamShooter_CV.xMouseFactorX * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
            pcs->xAlpha_User -= xDelta;
            if (pcs->xAlpha_User > 1.0f)
                pcs->xAlpha_User = 1.0f;
            else if (pcs->xAlpha_User < -1.0f)
                pcs->xAlpha_User = -1.0f;
        }
    }
    else
        CSH_fn_vComputeUserAlpha(pcs);

    if (pcs->bMouseDriven)
        CSH_fn_vAimWithMouse(pcs);
    else
        CSH_fn_vAimWithPad(pcs);
    pcs->xTheta_Current = pcs->xTheta_User;
    if (!pcs->bMouseDriven)
    {
        CSH_fn_vCheckFastAlign(pcs);
        CSH_fn_vFastAlign(pcs);
    }
    CSH_fn_vCheckObstacles(pcs);
    CSH_fn_vShortenDistance(pcs);
    CSH_fn_vRaiseNearCamera(pcs);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeDistMin, CAM_C_lChangeAll, CAM_C_lModeSet, pcs->xDistMax);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeDistMax, CAM_C_lChangeAll, CAM_C_lModeSet, pcs->xDistMax);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngleTheta, CAM_C_lChangeAll, CAM_C_lModeSet, pcs->xTheta_Current);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngleAlpha, CAM_C_lChangeAll, CAM_C_lModeSet, pcs->xAlpha_User);
    if (pcs->bMouseDriven && MTH_M_xAbs((float)lInputAxisV) > 400.0f)
    {
        fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngularSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, 290.0f);
        fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeLinearSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, 290.0f);
        CSH_fn_vComputePosition(&vPos, pcs);
        CSH_fn_vForcePosition(pcs, CAM_C_lChangeWork, CAM_C_lFlagSet, &vPos);
    }
    return CSH_C_ucSameMode;
}

void CSH_fn_vComputePosition(struct MTH3D_tdstVector_* p_vPos, struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDir;
    struct MTH3D_tdstVector_ vHorizon;

    MTH3D_M_vAddVector(p_vPos, pcs->pTargetActor_position, &CSH_g_hCineInfo->hWork->stShiftPos);
    fn_GetPersoNegativeSighting(&vDir, pcs->pTargetActor);
    fn_GetPersoHorizon(&vHorizon, pcs->pTargetActor);
    MTH3D_M_vMulScalarVector(&vDir, pcs->xDistMax, &vDir);
    fn_RotateVectorByAngle(&vDir, pcs->xTheta_Current, &vHorizon);
    fn_RotateVectorByAngle(&vDir, pcs->xAlpha_User, &vVectorZ);
    MTH3D_M_vAddVector(p_vPos, p_vPos, &vDir);
}

__inline void fn_InitBackMode(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vShiftPos;

    CSH_fn_vResetFlags(pcs);
    vShiftPos.xX = 0.0f;
    vShiftPos.xY = 0.0f;
    vShiftPos.xZ = 2.5f;
    CSH_M_vChangeIAFlag(CAM_C_lChangeAll, CAM_C_lFlagSet, C_IAFlags_NoDynSpeed);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagReset, DNM_CAM_C_NoAngularParsing);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngularSpeed, CAM_C_lChangeAll, CAM_C_lModeSet, 35.7f);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagReset, DNM_CAM_C_NoLinearParsing);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagSet, DNM_CAM_C_NoTargetParsing);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagReset, DNM_CAM_C_NoAngularInertia);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagSet, DNM_CAM_C_NoLinearInertia);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagSet, DNM_CAM_C_NoTargetInertia);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagSet, DNM_CAM_C_NoObstacle);
    CSH_M_vChangeIAFlag(CAM_C_lChangeAll, CAM_C_lFlagSet, C_IAFlags_NoVisibility);
    fn_ChangeCameraVectorParameter(CSH_g_hCineInfo, eProc_Cam_ChangeShiftPos, CAM_C_lChangeAll, CAM_C_lModeSet, &vShiftPos);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngleAlpha, CAM_C_lChangeAll, CAM_C_lModeSet, 0.0f);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeLinearSpeed, CAM_C_lChangeAll, CAM_C_lModeSet, 56.0f);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
    pcs->xTheta_Min = -0.8f;
    pcs->xTheta_Max = 1.2f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;
    pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;
    pcs->xDeltaTheta_User = 0.0f;
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngleTheta, CAM_C_lChangeAll, CAM_C_lModeSet, pcs->xTheta_Current);
    pcs->hWaterGMT = (struct GMT_tdstGameMaterial_*)stCamShooter_CV.hVMTViewFinder_white;
}

void CSH_fn_vComputeUserTheta(struct CAM_Shooter_* pcs)
{
    float xDelta;
    int bReset = *pcs->abExternDsgVarBoolean[CSH_C_BooleanAlignCamera];

    if (bMovedCameraY && (lInputAxisZ <= 0 || MTH3D_M_bIsNullVector(&pcs->vCeilingCollisionPoint)) && !bReset)
    {
        if (pcs->bMouseDriven)
            xDelta = -((float)lInputAxisZ / stCamShooter_CV.xMouseFactorY * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime);
        else if (lInputAxisZ < 0)
        {
            xDelta = (float)(lInputAxisZ + 12) * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime * (1.0 / 11000.0);
            xDelta = -(xDelta * xDelta);
        }
        else
        {
            xDelta = (float)(lInputAxisZ - 12) * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime * (1.0 / 11000.0);
            xDelta = xDelta * xDelta;
        }
        pcs->xDeltaTheta_User -= xDelta;
        pcs->xTheta_User = pcs->xDeltaTheta_User + pcs->xTheta_Default;
        if (pcs->xTheta_User > pcs->xTheta_Max)
        {
            pcs->xTheta_User = pcs->xTheta_Max;
            pcs->xDeltaTheta_User = pcs->xTheta_Max - pcs->xTheta_Default;
        }
        else if (pcs->xTheta_User < pcs->xTheta_Min)
        {
            pcs->xTheta_User = pcs->xTheta_Min;
            pcs->xDeltaTheta_User = pcs->xTheta_Min - pcs->xTheta_Default;
        }
    }
    else if (bReset)
    {
        pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;
        pcs->xDeltaTheta_User = 0.0f;
    }
    pcs->iOldInputAxisZ = lInputAxisZ;
}

void CSH_fn_vComputeUserAlpha(struct CAM_Shooter_* pcs)
{
    float xDelta;

    if (!bMovedCameraX)
        pcs->xAlpha_User = 0.0f;
    else
    {
        if (lInputAxisV < 0)
        {
            xDelta = (float)(lInputAxisV + 12) * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime * (1.0 / 13000.0);
            xDelta = -(xDelta * xDelta);
        }
        else
        {
            xDelta = (float)(lInputAxisV - 12) * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime * (1.0 / 13000.0);
            xDelta = xDelta * xDelta;
        }
        pcs->xAlpha_User -= xDelta;
        if (pcs->xAlpha_User > 1.0f)
            pcs->xAlpha_User = 1.0f;
        else if (pcs->xAlpha_User < -1.0f)
            pcs->xAlpha_User = -1.0f;
    }
}

void CSH_fn_vCheckFastAlign(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vSighting;
    struct HIE_tdstSuperObject_* pTargetActor;

    fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
    pcs->xTargetAngle = fn_xAngleVectorXOY(&pcs->vCameraSighting, &vSighting);
    if (MTH_M_xAbs(pcs->xTargetAngle) > 0.2)
    {
        pTargetActor = pcs->pTargetActor;
        if (!CSH_fn_bIsInComport(pTargetActor, pcs->pMAComport_Hang) && !CSH_fn_bIsInComport(pTargetActor, pcs->pMAComport_Climb))
        {
            pcs->bFastAlign = 1;
            pcs->xFastAlign_StartDistance = pcs->xDistMax;
        }
    }
}

void CSH_fn_vFastAlign(struct CAM_Shooter_* pcs)
{
    float xAngle;
    float xDist;

    if (!pcs->bFastAlign)
        return;

    fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
    xAngle = MTH_M_xAbs(pcs->xTargetAngle);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngularSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, 180.0f);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeLinearSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, 180.0f);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeTargetSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, 180.0f);
    CSH_M_vChangeIAFlag(CAM_C_lChangeWork, CAM_C_lFlagSet, C_IAFlags_NoDynSpeed);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagSet, DNM_CAM_C_NoAngularInertia);
    if (xAngle > 1.5707964f)
    {
        xDist = ((xAngle - 1.5707964f) * (1.0f / 1.5707964f)) * (pcs->xFastAlign_StartDistance - 6.0f) + 6.0f;
        if (pcs->xDistMax > xDist)
            pcs->xDistMax = xDist;
    }
    else if (xAngle > 0.2)
    {
        xDist = ((xAngle - 1.5707964f) * (1.0f / 1.5707964f)) * (pcs->xDistMax_Default - 6.0f) + 6.0f;
        if (pcs->xDistMax > xDist)
            pcs->xDistMax = xDist;
    }
    else
        pcs->bFastAlign = 0;
}

void CSH_fn_vCheckObstacles(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDir;
    struct MTH3D_tdstVector_ vCameraDistance;
    struct MTH3D_tdstVector_ vOrigin;
    struct MTH3D_tdstVector_ vHorizon;
    struct MTH3D_tdstVector_ vCollidePoint;
    struct MTH3D_tdstVector_ vTemp;
    float xNorm;
    float xDist;

    xNorm = pcs->xDistMax;
    MTH3D_M_vMulScalarVector(&vCameraDistance, xNorm, &pcs->vCameraSighting);
    vOrigin.xX = pcs->pTargetActor_position->xX;
    vOrigin.xY = pcs->pTargetActor_position->xY;
    vOrigin.xZ = pcs->pTargetActor_position->xZ + 1.5;
    vCollidePoint.xX = 0.0f;
    vCollidePoint.xY = 0.0f;
    vCollidePoint.xZ = 0.0f;
    fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
    MTH3D_M_vMulScalarVector(&vHorizon, 0.7f, &vHorizon);
    MTH3D_M_vSubVector(&vDir, &vHorizon, &vCameraDistance);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, AI_C_ulRayCastSectors);
    if (!MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
    {
        if (pcs->hWaterGMT)
        {
            if (g_hColMatHit != pcs->hWaterGMT->hCollideMaterial)
            {
                MTH3D_M_vSubVector(&vTemp, &g_stCollideResultPoint, &vHorizon);
                MTH3D_M_vSubVector(&vTemp, &vTemp, &vOrigin);
                xDist = MTH3D_M_xNormVector(&vTemp);
                if (xDist < xNorm)
                {
                    xNorm = xDist;
                    MTH3D_M_vCopyVector(&vCollidePoint, &g_stCollideResultPoint);
                }
            }
        }
        else
        {
            MTH3D_M_vSubVector(&vTemp, &g_stCollideResultPoint, &vHorizon);
            MTH3D_M_vSubVector(&vTemp, &vTemp, &vOrigin);
            xDist = MTH3D_M_xNormVector(&vTemp);
            if (xDist < xNorm)
            {
                xNorm = xDist;
                MTH3D_M_vCopyVector(&vCollidePoint, &g_stCollideResultPoint);
            }
        }
    }
    MTH3D_M_vNegVector(&vHorizon, &vHorizon);
    MTH3D_M_vSubVector(&vDir, &vHorizon, &vCameraDistance);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, AI_C_ulRayCastSectors);
    if (!MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
    {
        if (pcs->hWaterGMT)
        {
            if (g_hColMatHit != pcs->hWaterGMT->hCollideMaterial)
            {
                MTH3D_M_vSubVector(&vTemp, &g_stCollideResultPoint, &vHorizon);
                MTH3D_M_vSubVector(&vTemp, &vTemp, &vOrigin);
                xDist = MTH3D_M_xNormVector(&vTemp);
                if (xDist < xNorm)
                {
                    xNorm = xDist;
                    MTH3D_M_vCopyVector(&vCollidePoint, &g_stCollideResultPoint);
                }
            }
        }
        else
        {
            MTH3D_M_vSubVector(&vTemp, &g_stCollideResultPoint, &vHorizon);
            MTH3D_M_vSubVector(&vTemp, &vTemp, &vOrigin);
            xDist = MTH3D_M_xNormVector(&vTemp);
            if (xDist < xNorm)
            {
                xNorm = xDist;
                MTH3D_M_vCopyVector(&vCollidePoint, &g_stCollideResultPoint);
            }
        }
    }
    if (!MTH3D_M_bIsNullVector(&vCollidePoint))
    {
        xNorm -= 0.6f;
        if (xNorm < 1.3f)
            xNorm = 1.3f;
        MTH3D_M_vSubVector(&vCollidePoint, &vCollidePoint, &vHorizon);
        pcs->xDistMax = xNorm;
        if (xNorm < 2.0f)
        {
            CSH_M_vChangeDNMFlag(CAM_C_lChangeWork, CAM_C_lFlagSet, DNM_CAM_C_NoAngularParsing);
            CSH_M_vChangeDNMFlag(CAM_C_lChangeWork, CAM_C_lFlagSet, DNM_CAM_C_NoTargetInertia);
        }
    }
}

void CSH_fn_vShortenDistance(struct CAM_Shooter_* pcs)
{
    struct HIE_tdstSuperObject_* pTargetActor = pcs->pTargetActor;
    float xDist;

    if (!CSH_fn_bIsInComport(pTargetActor, pcs->pMAComport_Climb) && !CSH_fn_bIsInComport(pTargetActor, pcs->pMAComport_Hang))
    {
        if (pcs->xTheta_Current < pcs->xTheta_Default)
        {
            xDist = (pcs->xTheta_Current - pcs->xTheta_Min) / (pcs->xTheta_Default - pcs->xTheta_Min) * (pcs->xDistMax_Default - 3.0f) + 3.0f;
            if (xDist < pcs->xDistMax)
                pcs->xDistMax = xDist;
        }
    }
}

void CSH_fn_vAimWithPad(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDir;
    struct MTH3D_tdstVector_ vIcon1;
    struct MTH3D_tdstVector_ vIcon2;
    struct MTH3D_tdstVector_ vOrigin;
    float xNorm;
    int bFound = 0;

    fn_GetPersoSighting(&vDir, pcs->pTargetActor);
    vDir.xZ = pcs->xTheta_Default - pcs->xTheta_User;
    MTH3D_M_vAddVector(&vOrigin, pcs->pTargetActor_position, &vVectorZ);
    xNorm = 200.0f / MTH3D_M_xNormVector(&vDir);
    MTH3D_M_vMulScalarVector(&vDir, xNorm, &vDir);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, AI_C_ulRayCastAll);
    if (g_hSuperObjectHit)
    {
        if (g_hSuperObjectHit->ulTypeOfLinkedObject == HIE_C_ulActor && g_hSuperObjectHit != pcs->pTargetSkin)
        {
            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_hSuperObjectHit->hGlobalMatrix->stTransformMatrix.stCol_3);
            pcs->vViewFinderPosition.xZ += 1.0f;
            *pcs->apExternDsgVarPerso[CSH_C_PersoAimedAt] = CSH_fn_hGetActorOfSkin(pcs, g_hSuperObjectHit);
            bFound = 1;
        }
        else
        {
            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_stCollideResultPoint);
            *pcs->apExternDsgVarPerso[CSH_C_PersoAimedAt] = NULL;
        }
    }
    else
    {
        MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vOrigin, &vDir);
        fn_GetPersoSighting(pcs->avExternDsgVarVector[CSH_C_VectorShotDirection], pcs->pTargetActor);
        *pcs->apExternDsgVarPerso[CSH_C_PersoAimedAt] = NULL;
    }
    fn_vGetViewportCoordinates(&vIcon1, &pcs->vViewFinderPosition, pcs->p_stViewport);
    MTH3D_M_vCopyVector(&vIcon2, &vIcon1);
    vIcon1.xX -= pcs->xViewFinderWidth_2;
    vIcon1.xY -= pcs->xViewFinderHeight_2;
    vIcon2.xX += pcs->xViewFinderWidth_2;
    vIcon2.xY += pcs->xViewFinderHeight_2;
    MTH3D_M_vSubVector(&vDir, &pcs->vViewFinderPosition, &vOrigin);
    MTH3D_M_vNormalizeVector(pcs->avExternDsgVarVector[CSH_C_VectorShotDirection], &vDir);
    if (bFound)
    {
        AGO_vAddParticle(AGO_C_ulExtraParameters, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon1.xX, &vIcon2.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
    }
    else
    {
        AGO_vAddParticle(AGO_C_ulExtraParameters, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon1.xX, &vIcon2.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_white);
    }
}

void CSH_fn_vAimWithMouse(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDiff;
    struct MTH3D_tdstVector_ vDir;
    struct MTH3D_tdstVector_ vIcon1;
    struct MTH3D_tdstVector_ vIcon2;
    struct MTH3D_tdstVector_ vOrigin;
    struct MTH3D_tdstVector_ vIntersect;
    struct MTH3D_tdstVector_ vCenter;
    struct MTH3D_tdstVector_ vNormal;
    float xNorm;
    float xDist;
    float xT;
    unsigned char bBack;
    int i;
    int bFound = 0;

    vDir.xX = pcs->vCameraSighting.xX;
    vDir.xY = pcs->vCameraSighting.xY;
    vDir.xZ = 0.0f;
    vDir.xZ = fn_xAngleVectorVertical(&pcs->vCameraSighting, &vDir) + pcs->xTheta_Default;
    MTH3D_M_vAddVector(&vOrigin, pcs->pTargetActor_position, &vVectorZ);
    xNorm = 200.0f / MTH3D_M_xNormVector(&vDir);
    MTH3D_M_vMulScalarVector(&vDir, xNorm, &vDir);
    *pcs->apExternDsgVarPerso[CSH_C_PersoAimedAt] = NULL;
    fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, pcs->bAutoAim ? AI_C_ulRayCastAll : AI_C_ulRayCastSectors);
    if (g_hSuperObjectHit)
    {
        if (g_hSuperObjectHit->ulTypeOfLinkedObject == HIE_C_ulActor && g_hSuperObjectHit != pcs->pTargetSkin)
        {
            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_hSuperObjectHit->hGlobalMatrix->stTransformMatrix.stCol_3);
            pcs->vViewFinderPosition.xZ += 1.0f;
            *pcs->apExternDsgVarPerso[CSH_C_PersoAimedAt] = CSH_fn_hGetActorOfSkin(pcs, g_hSuperObjectHit);
            bFound = 1;
        }
        else
        {
            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_stCollideResultPoint);
            if (!pcs->bAutoAim)
            {
                MTH3D_M_vSubVector(&vDiff, &vOrigin, &g_stCollideResultPoint);
                xDist = MTH3D_M_xNormVector(&vDiff);
                for (i = 0; i < pcs->iNumberOfMainActors; i++)
                {
                    MTH3D_M_vAddVector(&vCenter, (struct MTH3D_tdstVector_ *)&pcs->apMainActors[i]->hGlobalMatrix->stTransformMatrix.stCol_3, &vVectorZ);
                    if (INT_fn_bIntersectSemiAxeWithSphere(&vOrigin, &vDir, &vCenter, 2.0f, &bBack, &xT, &vIntersect, &vNormal))
                    {
                        MTH3D_M_vSubVector(&vDiff, &vOrigin, &vIntersect);
                        xNorm = MTH3D_M_xNormVector(&vDiff);
                        if (xNorm < xDist)
                        {
                            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &vIntersect);
                            xDist = xNorm;
                            bFound = 1;
                            *pcs->apExternDsgVarPerso[CSH_C_PersoAimedAt] = pcs->apMainActors[i];
                        }
                    }
                }
            }
        }
    }
    else
    {
        MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vOrigin, &vDir);
        fn_GetPersoSighting(pcs->avExternDsgVarVector[CSH_C_VectorShotDirection], pcs->pTargetActor);
    }
    fn_vGetViewportCoordinates(&vIcon1, &pcs->vViewFinderPosition, pcs->p_stViewport);
    MTH3D_M_vSubVector(&vDiff, &vIcon1, &pcs->v2DViewFinderPosition);
    if (MTH3D_M_xNormVector(&vDiff) > 3.0f)
    {
        MTH3D_M_vCopyVector(&pcs->v2DViewFinderPosition, &vIcon1);
    }
    else
    {
        MTH3D_M_vMulScalarVector(&vDiff, 0.5f, &vDiff);
        if (MTH3D_M_xNormVector(&vDiff) < 0.5)
        {
            MTH3D_M_vCopyVector(&pcs->v2DViewFinderPosition, &vIcon1);
        }
        else
        {
            MTH3D_M_vAddVector(&pcs->v2DViewFinderPosition, &pcs->v2DViewFinderPosition, &vDiff);
        }
    }
    MTH3D_M_vCopyVector(&vIcon2, &pcs->v2DViewFinderPosition);
    vIcon1.xX -= pcs->xViewFinderWidth_2;
    vIcon1.xY -= pcs->xViewFinderHeight_2;
    vIcon2.xX += pcs->xViewFinderWidth_2;
    vIcon2.xY += pcs->xViewFinderHeight_2;
    MTH3D_M_vSubVector(&vDir, &pcs->vViewFinderPosition, &vOrigin);
    MTH3D_M_vNormalizeVector(pcs->avExternDsgVarVector[CSH_C_VectorShotDirection], &vDir);
    if (bFound)
    {
        AGO_vAddParticle(AGO_C_ulExtraParameters, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon1.xX, &vIcon2.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
    }
    else
    {
        AGO_vAddParticle(AGO_C_ulExtraParameters, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon1.xX, &vIcon2.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_white);
    }
}

void CSH_fn_vRaiseNearCamera(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vShiftPos;

    if (pcs->xDistMax < 4.0f && pcs->vNormalCollision.xZ > 0.0f)
    {
        vShiftPos.xX = CSH_g_hCineInfo->hCurrent->stShiftPos.xX;
        vShiftPos.xY = CSH_g_hCineInfo->hCurrent->stShiftPos.xY;
        vShiftPos.xZ = CSH_g_hCineInfo->hCurrent->stShiftPos.xZ + (4.0f - pcs->xDistMax) * (1.0f / 3.0f);
        fn_ChangeCameraVectorParameter(CSH_g_hCineInfo, eProc_Cam_ChangeShiftPos, CAM_C_lChangeWork, CAM_C_lModeSet, &vShiftPos);
    }
}

__inline void fn_InitMarioMode(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vShiftPos;

    CSH_fn_vResetFlags(pcs);
    CSH_M_vChangeIAFlag(CAM_C_lChangeAll, CAM_C_lFlagReset, C_IAFlags_NoDynSpeed);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagReset, DNM_CAM_C_NoAngularParsing);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagReset, DNM_CAM_C_NoLinearParsing);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagReset, DNM_CAM_C_NoTargetParsing);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagReset, DNM_CAM_C_NoAngularInertia);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagReset, DNM_CAM_C_NoLinearInertia);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagReset, DNM_CAM_C_NoTargetInertia);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngularIncreaseSpeed, CAM_C_lChangeAll, CAM_C_lModeSet, 0.5f);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngularDecreaseSpeed, CAM_C_lChangeAll, CAM_C_lModeSet, 0.5f);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeLinearIncreaseSpeed, CAM_C_lChangeAll, CAM_C_lModeSet, 5.0f);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeLinearDecreaseSpeed, CAM_C_lChangeAll, CAM_C_lModeSet, 0.0f);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeLinearSpeed, CAM_C_lChangeAll, CAM_C_lModeSet, 24.0f);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeTargetSpeed, CAM_C_lChangeAll, CAM_C_lModeSet, 24.0f);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagSet, DNM_CAM_C_NoObstacle);
    CSH_M_vChangeIAFlag(CAM_C_lChangeAll, CAM_C_lFlagSet, C_IAFlags_NoVisibility);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngleAlpha, CAM_C_lChangeAll, CAM_C_lModeSet, 0.0f);
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2)
    {
        vShiftPos.xX = 0.0f;
        vShiftPos.xY = 0.0f;
        vShiftPos.xZ = 4.5f;
    }
    else
    {
        vShiftPos.xX = 0.0f;
        vShiftPos.xY = 0.0f;
        vShiftPos.xZ = 3.0f;
    }
    fn_ChangeCameraVectorParameter(CSH_g_hCineInfo, eProc_Cam_ChangeShiftPos, CAM_C_lChangeAll, CAM_C_lModeSet, &vShiftPos);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_mario;
    pcs->xTheta_Min = -0.6f;
    pcs->xTheta_Max = 1.3f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_mario;
    pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngleTheta, CAM_C_lChangeAll, CAM_C_lModeSet, pcs->xTheta_Current);
    pcs->bIsBot = *pcs->abExternDsgVarBoolean[CSH_C_BooleanIsBot];
}

void fn_GetTheoreticalPosition_UsingRealPosition(struct MTH3D_tdstVector_* vTPosition, struct CAM_Shooter_* pcs, unsigned int iMode)
{
    struct MTH3D_tdstVector_ vHorizon;
    struct MTH3D_tdstVector_ vDiff;
    struct MTH3D_tdstVector_ vCenter;
    struct MTH3D_tdstVector_* p_vShift;
    float xNorm;

    if (iMode == 0)
        p_vShift = &CSH_g_hCineInfo->hCurrent->stShiftPos;
    else
        p_vShift = &CSH_g_hCineInfo->hWork->stShiftPos;
    MTH3D_M_vAddVector(&vCenter, pcs->pTargetActor_position, p_vShift);
    MTH3D_M_vSubVector(&vDiff, pcs->vCameraPosition, &vCenter);
    vDiff.xZ = 0.0f;
    xNorm = MTH3D_M_xNormVector(&vDiff);
    if (xNorm == 0.0f)
    {
        MTH3D_M_vCopyVector(vTPosition, pcs->vCameraPosition);
        return;
    }
    xNorm = pcs->xDistMax / xNorm;
    MTH3D_M_vMulScalarVector(&vDiff, xNorm, &vDiff);
    fn_GetPersoNegativeSighting(&vHorizon, pcs->pCamera);
    vHorizon.xZ = 0.0f;
    fn_RotateVectorByAngle(&vHorizon, -1.5707964f, &vVectorZ);
    MTH3D_M_vQuickNormalizeVector(&vHorizon, &vHorizon);
    fn_RotateVectorByAngle(&vDiff, pcs->bObstacleCollision ? pcs->xTheta_Imposed : pcs->xTheta_User, &vHorizon);
    MTH3D_M_vAddVector(vTPosition, &vCenter, &vDiff);
}

void CSH_fn_vGetTheoreticalPosition(struct MTH3D_tdstVector_* vTPosition, struct CAM_Shooter_* pcs, unsigned int iMode)
{
    struct MTH3D_tdstVector_* p_vShift;
    struct MTH3D_tdstVector_ vCenter;
    struct MTH3D_tdstVector_ vDiff;
    struct MTH3D_tdstVector_ vHorizon;

    if (iMode == 0)
        p_vShift = &CSH_g_hCineInfo->hCurrent->stShiftPos;
    else
        p_vShift = &CSH_g_hCineInfo->hWork->stShiftPos;
    MTH3D_M_vAddVector(&vCenter, pcs->pTargetActor_position, p_vShift);
    MTH3D_M_vMulScalarVector(&vDiff, pcs->xDistMax, &pcs->vRefAxis);
    MTH3D_M_vCopyVector(&vHorizon, &pcs->vRefAxis);
    fn_RotateVectorByAngle(&vHorizon, -1.5707964f, &vVectorZ);
    fn_RotateVectorByAngle(&vDiff, pcs->xTheta_User, &vHorizon);
    MTH3D_M_vAddVector(vTPosition, &vCenter, &vDiff);
}

float CSH_fn_xGetDistanceForTheta(struct CAM_Shooter_* pcs)
{
    float xDist;

    if (pcs->xTheta_User < pcs->xTheta_Default)
        xDist = (pcs->xTheta_User - pcs->xTheta_Min) * (pcs->xDistMax_Default - 4.5f) / (pcs->xTheta_Default - pcs->xTheta_Min) + 4.5f;
    else
        xDist = (pcs->xTheta_User - pcs->xTheta_Max) * (pcs->xDistMax_Default - 2.0f) / (pcs->xTheta_Default - pcs->xTheta_Max) + 2.0f;
    if (xDist > pcs->xDistMax_Default)
        xDist = pcs->xDistMax_Default;
    return xDist;
}

void fn_PutCameraAgainstWall(struct CAM_Shooter_* pcs, struct MTH3D_tdstVector_* p_vOrigin, float xDistanceToTarget)
{
    struct MTH3D_tdstVector_ vRayCast;
    struct MTH3D_tdstVector_ vTemp;
    struct MTH3D_tdstVector_ vHorizon;
    float xFactor;
    float xAngle;
    float xTheoreticalDistance;
    float xNewTheta;
    static float xMultiplier = 1.0f;

    xAngle = MTH_M_xAbs(fn_xAngleVectorVertical(&pcs->vNormalCollision, &vVectorZ));
    if (xAngle < 0.7853982f || xAngle > 2.3561945f)
    {
        pcs->xDistMax = xDistanceToTarget;
        pcs->xTheta_Imposed = pcs->xTheta_User;
    }
    else
    {
        xTheoreticalDistance = pcs->xDistMax_Default + 0.6f;
        xFactor = (xTheoreticalDistance - xDistanceToTarget) / xTheoreticalDistance;
        if (xFactor < 0.0f)
            xFactor = 0.0f;
        else
            xFactor *= xMultiplier;
        xNewTheta = (1.0f - pcs->xTheta_Default) * xFactor + pcs->xTheta_Default;
        if (xNewTheta > 1.0f)
            xNewTheta = 1.0f;
        pcs->xTheta_Imposed = xNewTheta;
        MTH3D_M_vCopyVector(&vRayCast, &pcs->vRayCastDirection);
        vRayCast.xZ = 0.0f;
        if (MTH3D_M_bIsNullVector(&vRayCast))
            fn_GetPersoNegativeSighting(&vRayCast, pcs->pTargetActor);
        MTH3D_M_vMulScalarVector(&vRayCast, xTheoreticalDistance / MTH3D_M_xNormVector(&vRayCast), &vRayCast);
        MTH3D_M_vCopyVector(&vHorizon, &pcs->vRefAxis);
        fn_RotateVectorByAngle(&vHorizon, -1.5707964f, &vVectorZ);
        fn_RotateVectorByAngle(&vRayCast, xNewTheta, &vHorizon);
        fn_CollisionRayCast(pcs->pCamera, &pcs->vRayCastOrigin, &vRayCast, AI_C_ulRayCastSectors);
        if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
            pcs->xDistMax = pcs->xDistMax_Default;
        else
        {
            MTH3D_M_vSubVector(&vTemp, &g_stCollideResultPoint, &pcs->vRayCastOrigin);
            pcs->xDistMax = MTH3D_M_xNormVector(&vTemp) - 0.6f;
            if (pcs->xDistMax < pcs->xDistMax_Default)
            {
                pcs->bObstacleCollision = 1;
                if (pcs->xDistMax < 1.0f)
                    pcs->xDistMax = 1.0f;
            }
            else
                pcs->xDistMax = pcs->xDistMax_Default;
        }
    }
}

void fn_CreateRaycastDirection(struct CAM_Shooter_* pcs, struct MTH3D_tdstVector_* vRayCastDirection, struct MTH3D_tdstVector_* vCentralSegment, struct MTH3D_tdstVector_* p_vShift)
{
    struct MTH3D_tdstVector_ vTemp;
    float xNorm;

    MTH3D_M_vCopyVector(vRayCastDirection, vCentralSegment);
    if ((xNorm = MTH3D_M_xNormVector(vRayCastDirection)) != 0.0f)
    {
        MTH3D_M_vMulScalarVector(vRayCastDirection, pcs->xDistMax_Default / xNorm + 0.6f, vRayCastDirection);
    }
    else
    {
        fn_GetPersoNegativeSighting(&vTemp, pcs->pCamera);
        MTH3D_M_vMulScalarVector(vRayCastDirection, pcs->xDistMax_Default + 0.6f, &vTemp);
    }
}

unsigned char fn_MarioMode(struct CAM_Shooter_* pcs)
{
    float xSpeed;

    CSH_fn_vCheckRestart(pcs);
    if (*pcs->abExternDsgVarBoolean[CSH_C_BooleanStrafeLock] && !pcs->bIsBot)
        return CSH_C_ucStrafeLockMode;
    CSH_fn_vReadInputs(pcs);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_mario;
    pcs->xTheta_Min = -0.6f;
    pcs->xTheta_Max = 1.3f;
    pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_mario;
    pcs->xDistMax = stCamShooter_CV.xDistMax_Init_mario;
    fn_GetPersoSighting(&pcs->vCameraSighting, pcs->pCamera);
    CSH_fn_vComputeSpeeds(pcs);

    if (CSH_fn_bIsInComport(pcs->pTargetActor, pcs->pMAComport_Climb))
    {
        pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_Climb;
        pcs->xDistMax = stCamShooter_CV.xDistMax_Init_Climb;
        if (!pcs->bWasClimbing)
        {
            pcs->bWasClimbing = 1;
            pcs->bStartAlignCamera = 1;
        }
    }
    else
    {
        pcs->bWasClimbing = 0;
        if (pcs->bLowCeiling)
        {
            CSH_M_vChangeIAFlag(CAM_C_lChangeWork, CAM_C_lFlagSet, C_IAFlags_NoDynSpeed);
            pcs->xTheta_Default = 0.1f;
            bMovedCameraY = 0;
        }
        else if (!fn_bCollideWithGround(pcs->pTargetSkin) && pcs->pTargetActor_speed->xZ < -0.2 && !CSH_fn_bIsInComport(pcs->pTargetActor, pcs->pMAComport_Climb))
        {
            CSH_M_vChangeIAFlag(CAM_C_lChangeWork, CAM_C_lFlagSet, C_IAFlags_NoDynSpeed);
            CSH_M_vChangeDNMFlag(CAM_C_lChangeWork, CAM_C_lFlagSet, DNM_CAM_C_NoTargetInertia);
            CSH_M_vChangeDNMFlag(CAM_C_lChangeWork, CAM_C_lFlagSet, DNM_CAM_C_NoLinearInertia);
            xSpeed = MTH3D_M_xNormVector(pcs->pTargetActor_speed) * 1.1;
            fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeLinearSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, xSpeed);
            fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeTargetSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, xSpeed);
        }
        else
            pcs->bRaiseCamera = 0;
    }

    CSH_fn_vComputeTargetAngle(pcs);
    CSH_fn_vShiftTarget(pcs);
    if (!bGCubeVersion)
        CSH_fn_vComputeUserThetaMario(pcs);
    if (!pcs->bAlignCamera)
        CSH_fn_vComputeRefAxis(pcs);
    if (fn_bCollideWithGround(pcs->pTargetSkin) && MTH_M_xAbs(pcs->xTargetAngle) > 1.9634954f)
        CSH_M_vChangeIAFlag(CAM_C_lChangeWork, CAM_C_lFlagSet, C_IAFlags_NoDynSpeed);
    CSH_fn_vGetTheoreticalPosition(&pcs->vTheoreticalPosition, pcs, 0);
    CSH_fn_vCheckCollisions(pcs);
    CSH_fn_vAlignCamera(pcs);
    CSH_fn_vComputeCurrentTheta(pcs);
    xSpeed = CSH_fn_xGetDistanceForTheta(pcs);
    if (xSpeed < pcs->xDistMax)
        pcs->xDistMax = xSpeed;
    CSH_fn_vSetCameraParameters(pcs);
    if (!pcs->bFastAlign)
    {
        xSpeed = MTH_M_xSqrt(pcs->xDistMax * (1.0f / 10.0f)) * 3.5;
        if (xSpeed > 3.5 || bMovedCameraX || bMovedCameraY)
            xSpeed = 3.5f;
        else if (xSpeed < 1.0f)
            xSpeed = 1.0f;
        fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngularSpeed, CAM_C_lChangeAll, CAM_C_lModeSet, xSpeed);
    }
    CSH_fn_vAimInMarioMode(pcs);
    MTH3D_M_vCopyVector(&pcs->vOldPosition, pcs->vCameraPosition);
    MTH3D_M_vCopyVector(&pcs->vOldSighting, &pcs->vCameraSighting);
    return CSH_C_ucSameMode;
}

__inline float CSH_fn_xGetAngleTheta(struct tdstCineinfo_* hCineInfo)
{
    return hCineInfo->hCurrent->xAngleTheta;
}

__inline void CSH_fn_vUpdateViewFinder(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDir;
    struct MTH3D_tdstVector_ vPos;
    struct MTH3D_tdstVector_ vLocked;
    struct MTH3D_tdstVector_ vIcon2;
    struct MTH3D_tdstVector_ vIcon1;
    struct MTH3D_tdstVector_ vSighting;
    struct MTH3D_tdstVector_ vHorizon;
    struct MTH3D_tdstVector_ vTemp;
    float xNorm;

    MTH3D_M_vCopyVector(&vPos, pcs->pTargetActor_position);
    vPos.xZ += 1.0f;
    if (*pcs->abExternDsgVarBoolean[CSH_C_BooleanActorIsLocked])
    {
        pcs->pLockedActor = *pcs->apExternDsgVarPerso[CSH_C_PersoLocked];
        if (fn_bIsValidObject(pcs->pLockedActor))
        {
            AGO_vAddParticle(AGO_C_ulExtraParameters, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
            MTH3D_M_vCopyVector(&vLocked, &pcs->pLockedActor->hGlobalMatrix->stTransformMatrix.stCol_3);
            vLocked.xZ += 1.0f;
            MTH3D_M_vSubVector(&vDir, &vLocked, &vPos);
            vTemp.xX = vDir.xX;
            vTemp.xY = vDir.xY;
            vTemp.xZ = 0.0f;
            fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
            xNorm = MTH3D_M_xNormVector(&vTemp);
            MTH3D_M_vMulScalarVector(&vDir, xNorm, &vSighting);
            vDir.xZ = vLocked.xZ - vPos.xZ;
            if (pcs->xAlphaLock != 0.0f)
                fn_RotateVectorByAngle(&vDir, pcs->xAlphaLock, &vVectorZ);
            if (pcs->xThetaLock != 0.0f)
            {
                fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
                fn_RotateVectorByAngle(&vDir, pcs->xThetaLock, &vHorizon);
            }
            MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vPos, &vDir);
        }
        else
            AGO_vAddParticle(AGO_C_ulExtraParameters, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
    }
    else
    {
        AGO_vAddParticle(AGO_C_ulExtraParameters, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        fn_GetPersoSighting(&vDir, pcs->pTargetActor);
        if (pcs->xAlphaLock != 0.0f)
            fn_RotateVectorByAngle(&vDir, pcs->xAlphaLock, &vVectorZ);
        if (pcs->xThetaLock != 0.0f)
        {
            fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
            fn_RotateVectorByAngle(&vDir, pcs->xThetaLock, &vHorizon);
        }
        MTH3D_M_vMulScalarVector(&vDir, 5.0f, &vDir);
        MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vPos, &vDir);
    }
    fn_vGetViewportCoordinates(&pcs->v2DViewFinderPosition, &pcs->vViewFinderPosition, pcs->p_stViewport);
    if (pcs->v2DViewFinderPosition.xX < -5.0f || pcs->v2DViewFinderPosition.xX > 105.0f || pcs->v2DViewFinderPosition.xY < 0.0f)
    {
        pcs->v2DViewFinderPosition.xX = -300.0f;
        pcs->v2DViewFinderPosition.xY = -300.0f;
        pcs->v2DViewFinderPosition.xZ = 0.0f;
        fn_GetPersoSighting(pcs->avExternDsgVarVector[CSH_C_VectorShotDirection], pcs->pTargetActor);
    }
    else
    {
        MTH3D_M_vSubVector(&vDir, &pcs->vViewFinderPosition, &vPos);
        MTH3D_M_vNormalizeVector(pcs->avExternDsgVarVector[CSH_C_VectorShotDirection], &vDir);
    }
    MTH3D_M_vCopyVector(&vIcon1, &pcs->v2DViewFinderPosition);
    vIcon2.xX = pcs->v2DViewFinderPosition.xX - pcs->xViewFinderWidth_2;
    vIcon2.xY = pcs->v2DViewFinderPosition.xY - pcs->xViewFinderHeight_2;
    vIcon1.xX += pcs->xViewFinderWidth_2;
    vIcon1.xY += pcs->xViewFinderHeight_2;
    AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon2.xX, &vIcon1.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
}

void CSH_fn_vComputeSpeeds(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vTemp1;
    struct MTH3D_tdstVector_ vTemp2;
    float xSpeedX;
    float xSpeedY;

    if (bMovedCameraX)
    {
        if (lInputAxisV < 0)
            xSpeedX = (float)(lInputAxisV + CSH_C_lDeadZone);
        else
            xSpeedX = (float)(lInputAxisV - CSH_C_lDeadZone);
    }
    else
        xSpeedX = 0.0f;
    if (bMovedCameraY)
    {
        if (lInputAxisZ < 0)
            xSpeedY = (float)(CSH_C_lDeadZone - lInputAxisZ);
        else
            xSpeedY = (float)(-CSH_C_lDeadZone - lInputAxisZ);
    }
    else
        xSpeedY = 0.0f;
    fn_GetPersoHorizon(&vTemp1, pcs->pCamera);
    MTH3D_M_vMulScalarVector(&vTemp1, xSpeedX, &vTemp1);
    fn_GetPersoBanking(&vTemp2, pcs->pCamera);
    MTH3D_M_vMulScalarVector(&vTemp2, xSpeedY, &vTemp2);
    MTH3D_M_vAddVector(&pcs->vProposedSpeed, &vTemp1, &vTemp2);
    if (!MTH3D_M_bIsNullVector(&pcs->vProposedSpeed))
        MTH3D_M_vNormalizeVector(&pcs->vProposedSpeed, &pcs->vProposedSpeed);
    if (pcs->bAlignCamera)
    {
        fn_GetPersoHorizon(&pcs->vActualSpeed, pcs->pCamera);
        if (pcs->xTargetAngle > 0.0f)
        {
            MTH3D_M_vNegVector(&pcs->vActualSpeed, &pcs->vActualSpeed);
        }
    }
    else
    {
        MTH3D_M_vSubVector(&pcs->vActualSpeed, &pcs->vOldSighting, &pcs->vCameraSighting);
        if (MTH3D_M_xNormVector(&pcs->vActualSpeed) > 0.01)
        {
            MTH3D_M_vNormalizeVector(&pcs->vActualSpeed, &pcs->vActualSpeed);
        }
        else
        {
            MTH3D_M_vNullVector(&pcs->vActualSpeed);
        }
    }
}

void CSH_fn_vComputeUserThetaMario(struct CAM_Shooter_* pcs)
{
    float xDelta;
    float xDefault;

    if (!pcs->bIsDigitalInput)
    {
        xDefault = pcs->xTheta_Default;
        if (!bMovedCameraY)
        {
            pcs->xDeltaTheta_User *= 0.5f;
            xDelta = pcs->xDeltaTheta_User;
            if (MTH_M_xAbs(xDelta) < 0.05)
            {
                pcs->xDeltaTheta_User = 0.0f;
                pcs->xTheta_User = xDefault;
            }
            else
                pcs->xTheta_User = xDelta + xDefault;
        }
        else
        {
            xDelta = (float)lInputAxisZ;
            if (xDelta < 0.0f)
                xDelta += 12.0f;
            else
                xDelta -= 12.0f;
            xDelta = xDelta * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime * (1.0 / 13000.0);
            pcs->xDeltaTheta_User -= xDelta * MTH_M_xAbs(xDelta);
            pcs->xTheta_User = pcs->xDeltaTheta_User + xDefault;
        }
    }
    if (pcs->xTheta_User > pcs->xTheta_Max)
    {
        pcs->xTheta_User = pcs->xTheta_Max;
        pcs->xDeltaTheta_User = pcs->xTheta_Max - pcs->xTheta_Default;
    }
    else if (pcs->xTheta_User < pcs->xTheta_Min)
    {
        pcs->xTheta_User = pcs->xTheta_Min;
        pcs->xDeltaTheta_User = pcs->xTheta_Min - pcs->xTheta_Default;
    }
}

void CSH_fn_vComputeRefAxis(struct CAM_Shooter_* pcs)
{
    if (bMovedCameraX)
    {
        CSH_M_vChangeIAFlag(CAM_C_lChangeWork, CAM_C_lFlagSet, C_IAFlags_NoDynSpeed);
        CSH_M_vChangeDNMFlag(CAM_C_lChangeWork, CAM_C_lFlagReset, DNM_CAM_C_NoAngularParsing);
        fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngularSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, 6.0f);
        fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeLinearSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, 67.0f);
        pcs->ulAlignDelayTime = 0;
        fn_RotateVectorByAngle(&pcs->vRefAxis, (float)(lInputAxisV > 0 ? lInputAxisV - 12 : lInputAxisV + 12) * (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime * -0.000025, &vVectorZ);
    }
    else if (!pcs->bSideCollision)
    {
        fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pCamera);
        pcs->vRefAxis.xZ = 0.0f;
        if (MTH3D_M_bIsNullVector(&pcs->vRefAxis))
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
        else
            MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &pcs->vRefAxis);
    }
}

void CSH_fn_vShiftTarget(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vShift;
    struct MTH3D_tdstVector_ vDir;
    struct MTH3D_tdstVector_ vSighting;
    float xAngle;
    float xNorm;

    xAngle = MTH_M_xAbs(pcs->xTargetAngle);
    if (bGCubeVersion)
    {
        MTH3D_M_vSubVector(&vDir, pcs->vCameraPosition, pcs->pTargetActor_position);
        fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
        xAngle = MTH_M_xAbs(fn_xAngleVectorXOY(&vSighting, &vDir));
        if (xAngle >= 0.17453292f && xAngle <= 2.9670596f)
        {
            xNorm = MTH3D_M_xNormVector(pcs->pTargetActor_speed);
            vShift.xX = 0.0f;
            vShift.xZ = -0.5f;
            vShift.xY = (xAngle < 1.5707964f ? xAngle - 0.7853982f : 2.6179938f - xAngle) * xNorm * (1.0f / -1.5707964f);
            fn_ChangeCameraVectorParameter(CSH_g_hCineInfo, eProc_Cam_ChangeShiftTarget, CAM_C_lChangeWork, CAM_C_lModeSet, &vShift);
        }
        else if (xAngle < 0.7853982f)
        {
            vShift.xY = 0.0f;
            vShift.xX = 0.0f;
            vShift.xZ = -2.0f;
            fn_ChangeCameraVectorParameter(CSH_g_hCineInfo, eProc_Cam_ChangeShiftTarget, CAM_C_lChangeWork, CAM_C_lModeSet, &vShift);
        }
    }
    else if (xAngle > 0.7853982f && xAngle < 2.3561945f)
    {
        xAngle = 0.7853982f - MTH_M_xAbs(xAngle - 1.5707964f);
        vShift.xZ = 0.0f;
        vShift.xX = 0.0f;
        xNorm = MTH3D_M_xNormVector(pcs->pTargetActor_speed);
        vShift.xY = -(xNorm * xAngle) * (1.0 / 1.7);
        fn_ChangeCameraVectorParameter(CSH_g_hCineInfo, eProc_Cam_ChangeShiftTarget, CAM_C_lChangeWork, CAM_C_lModeSet, &vShift);
    }
}

void CSH_fn_vCheckCollisions(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vCentralSegment;
    struct MTH3D_tdstVector_ vRayCastDirection1;
    struct MTH3D_tdstVector_ vRayCastDirection2;
    struct MTH3D_tdstVector_ vOrigin;
    struct MTH3D_tdstVector_ vTemp;
    struct MTH3D_tdstVector_ vDir;
    struct MTH3D_tdstVector_ vHorizon;
    struct MTH3D_tdstVector_ vOrigin1;
    struct MTH3D_tdstVector_ vOrigin2;
    struct MTH3D_tdstVector_ vShift;
    float xAngle;
    float xAngleXOY;
    float xDist1;
    float xDist2;
    float xDistance;
    int bOk;
    unsigned char bOtherWall;
    int bWall;
    int bHit1;
    int bHit2;

    MTH3D_M_vCopyVector(&vOrigin, pcs->pTargetActor_position);
    MTH3D_M_vMulScalarVector(&vShift, -CSH_g_hCineInfo->hWork->stShiftTarget.xY, &pcs->vCameraSighting);
    MTH3D_M_vAddVector(&vOrigin, &vShift, &vOrigin);
    vOrigin.xZ += (CSH_fn_bIsInComport(pcs->pTargetActor, pcs->pMAComport_Hang) || CSH_fn_bIsInComport(pcs->pTargetActor, pcs->pMAComport_Climb)) ? 3.5 : 1.5;
    if (pcs->bAlignCamera && !pcs->bObstacleCollision)
    {
        fn_GetTheoreticalPosition_UsingRealPosition(&vTemp, pcs, 0);
        MTH3D_M_vSubVector(&vCentralSegment, &vTemp, &vOrigin);
    }
    else
    {
        MTH3D_M_vSubVector(&vCentralSegment, &pcs->vTheoreticalPosition, &vOrigin);
    }

    if (!MTH3D_M_bIsNullVector(&pcs->vProposedSpeed))
    {
        MTH3D_M_vNormalizeVector(&vDir, &pcs->vProposedSpeed);
        bOk = 1;
    }
    else if (!MTH3D_M_bIsNullVector(&pcs->vActualSpeed))
    {
        MTH3D_M_vNormalizeVector(&vDir, &pcs->vActualSpeed);
        bOk = 1;
    }
    else
    {
        MTH3D_M_vNullVector(&vDir);
        bOk = 0;
    }
    if (bOk)
        bOk = MTH_M_xAbs(MTH3D_M_xDotProductVector(&pcs->vCameraSighting, &vDir)) < 0.95;
    fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
    if (!pcs->bObstacleCollision && bOk)
    {
        pcs->iIndexSector = (long)(fn_xAngleVectorVertical(&vDir, &vHorizon) * 0.63661975f);
        xAngle = pcs->iIndexSector * 1.5707964f;
        MTH3D_M_vCopyVector(&pcs->vCheckCollisionShift, &vHorizon);
        MTH3D_M_vCopyVector(&pcs->vCheckCollisionShift1, &vHorizon);
        if (xAngle >= 0.0f)
        {
            fn_RotateVectorByAngle(&pcs->vCheckCollisionShift, xAngle + 0.643501f, &pcs->vCameraSighting);
            fn_RotateVectorByAngle(&pcs->vCheckCollisionShift1, xAngle - 0.643501f, &pcs->vCameraSighting);
        }
        else
        {
            fn_RotateVectorByAngle(&pcs->vCheckCollisionShift, xAngle - 0.643501f, &pcs->vCameraSighting);
            fn_RotateVectorByAngle(&pcs->vCheckCollisionShift1, xAngle + 0.643501f, &pcs->vCameraSighting);
        }
        if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2)
        {
            pcs->vCheckCollisionShift1.xZ *= 2.0f;
            pcs->vCheckCollisionShift.xZ *= 2.0f;
        }
    }
    fn_CreateRaycastDirection(pcs, &vRayCastDirection1, &vCentralSegment, &pcs->vCheckCollisionShift);
    fn_CreateRaycastDirection(pcs, &vRayCastDirection2, &vCentralSegment, &pcs->vCheckCollisionShift1);

    MTH3D_M_vCopyVector(&vOrigin1, &vOrigin);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin1, &vRayCastDirection1, AI_C_ulRayCastSectors);
    bHit1 = !MTH3D_M_bIsNullVector(&g_stCollideResultPoint);
    MTH3D_M_vSubVector(&vTemp, &vOrigin1, &g_stCollideResultPoint);
    xDist1 = MTH3D_M_xNormVector(&vTemp);
    MTH3D_M_vCopyVector(&pcs->vNormalCollision, &g_stCollideResultVector);
    MTH3D_M_vCopyVector(&pcs->vCollisionPoint, &g_stCollideResultPoint);

    MTH3D_M_vCopyVector(&vOrigin2, &vOrigin);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin2, &vRayCastDirection2, AI_C_ulRayCastSectors);
    MTH3D_M_vSubVector(&vTemp, &vOrigin2, &g_stCollideResultPoint);
    xDist2 = MTH3D_M_xNormVector(&vTemp);
    bHit2 = !MTH3D_M_bIsNullVector(&g_stCollideResultPoint);
    pcs->bCollision = bHit1 || bHit2;
    if ((xDist1 > xDist2 || !bHit1) && bHit2)
    {
        MTH3D_M_vCopyVector(&pcs->vNormalCollision, &g_stCollideResultVector);
        MTH3D_M_vCopyVector(&pcs->vCollisionPoint, &g_stCollideResultPoint);
        MTH3D_M_vCopyVector(&pcs->vRayCastDirection, &vRayCastDirection2);
        MTH3D_M_vCopyVector(&pcs->vRayCastOrigin, &vOrigin2);
    }
    else
    {
        MTH3D_M_vCopyVector(&pcs->vRayCastOrigin, &vOrigin1);
        MTH3D_M_vCopyVector(&pcs->vRayCastDirection, &vRayCastDirection1);
    }

    if (pcs->bCollision)
    {
        MTH3D_M_vSubVector(&vTemp, &vOrigin, &pcs->vCollisionPoint);
        xAngle = MTH_M_xAbs(3.1415927f - fn_xAngleVectorVertical(&pcs->vRayCastDirection, &pcs->vCameraSighting));
        xDistance = MTH3D_M_xNormVector(&vTemp) * MTH_M_xCos(xAngle);
        MTH3D_M_vAddVector(&vTemp, &pcs->vRayCastOrigin, &pcs->vRayCastDirection);
        MTH3D_M_vNegVector(&vRayCastDirection1, &pcs->vRayCastDirection);
        fn_CollisionRayCast(pcs->pCamera, &vTemp, &vRayCastDirection1, AI_C_ulRayCastSectors);
        bOtherWall = !MTH3D_M_bIsNullVector(&g_stCollideResultVector) && !MTH3D_M_bEqualVector(&pcs->vNormalCollision, &g_stCollideResultVector);
        if (bOtherWall)
        {
            if (!bMovedCameraX)
            {
                xAngle = MTH_M_xAbs(fn_xAngleVectorVertical(&pcs->vNormalCollision, &g_stCollideResultVector));
                xAngleXOY = MTH_M_xAbs(fn_xAngleVectorXOY(&pcs->vNormalCollision, &g_stCollideResultVector));
                bWall = (xAngle < 0.7853982f || xAngle > 2.3561945f) && xAngleXOY < 2.3561945f;
                if (bWall)
                {
                    if (MTH3D_M_xNormVector(pcs->pTargetActor_speed) > 0.1)
                    {
                        if (!pcs->bAlignCamera)
                            pcs->bStartAlignCamera = 1;
                        pcs->bObstacleCollision = 0;
                    }
                    else
                        fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
                }
                else
                {
                    fn_xAngleVectorVertical(&g_stCollideResultVector, &vVectorZ);
                    MTH3D_M_vSubVector(&vTemp, &g_stCollideResultPoint, pcs->vCameraPosition);
                    if (lInputAxisZ > CSH_C_lDeadZone || pcs->bObstacleCollision)
                        fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
                    else
                    {
                        fn_GetPersoNegativeSighting(&vRayCastDirection1, pcs->pTargetActor);
                        MTH3D_M_vMulScalarVector(&vRayCastDirection1, pcs->xDistMax_Default, &vRayCastDirection1);
                        fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vRayCastDirection1, AI_C_ulRayCastSectors);
                        if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
                        {
                            if (!pcs->bAlignCamera)
                                pcs->bStartAlignCamera = 1;
                            pcs->bObstacleCollision = 0;
                        }
                        else
                            fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
                    }
                }
            }
            else
                fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
        }
        else
            fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
    }
    else
        pcs->bObstacleCollision = 0;
}

void CSH_fn_vAlignCamera(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDir;

    if (!bMovedX && !bMovedY && !bMovedCameraX && !bMovedCameraY)
    {
        if ((float)(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pcs->ulAlignDelayTime) > xCameraDelayAlign || *pcs->abExternDsgVarBoolean[CSH_C_BooleanAlignCamera])
        {
            pcs->ulAlignDelayTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
            pcs->bAutoAlign = 1;
            pcs->bStartAlignCamera = 1;
        }
        else if (CSH_fn_bIsInComport(pcs->pTargetActor, pcs->pMAComport_Climb))
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
    }
    else
        pcs->ulAlignDelayTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;

    if (pcs->bStartAlignCamera)
    {
        if (!pcs->bAlignCamera)
        {
            pcs->bAlignCamera = 1;
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
        }
        fn_GetPersoNegativeSighting(&vDir, pcs->pCamera);
        if (MTH_M_xAbs(fn_xAngleVectorXOY(&vDir, &pcs->vRefAxis)) > 0.1 && !pcs->bSideCollision)
        {
            CSH_M_vChangeIAFlag(CAM_C_lChangeWork, CAM_C_lFlagSet, C_IAFlags_NoDynSpeed);
            CSH_M_vChangeDNMFlag(CAM_C_lChangeWork, CAM_C_lFlagSet, DNM_CAM_C_NoAngularInertia);
        }
        else
        {
            pcs->bAutoAlign = 0;
            pcs->bAlignCamera = 0;
            pcs->bStartAlignCamera = 0;
        }
    }
    else if (!bMovedCameraX && !pcs->bAlignCamera && !pcs->bFastAlign)
        fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngleShiftAlpha, CAM_C_lChangeWork, CAM_C_lModeSet, 3.2f);
}

void CSH_fn_vComputeCurrentTheta(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDiff;
    struct MTH3D_tdstVector_ vFlat;

    if (!pcs->bVerticalCollision && !pcs->bObstacleCollision)
        pcs->xTheta_Current = pcs->xTheta_User;
    else
    {
        if (pcs->xTheta_User < pcs->xTheta_Default)
        {
            MTH3D_M_vAddVector(&vDiff, pcs->pTargetActor_position, &CSH_g_hCineInfo->hCurrent->stShiftPos);
            MTH3D_M_vSubVector(&vDiff, &pcs->vTheoreticalPosition, &vDiff);
            if (MTH3D_M_xNormVector(&vDiff) < 0.5)
            {
                MTH3D_M_vCopyVector(&vFlat, &vDiff);
                vFlat.xZ = 0.0f;
                pcs->xTheta_Current = fn_xAngleVectorVertical(&vDiff, &vFlat);
            }
            else
                pcs->xTheta_Current = pcs->xTheta_Imposed + pcs->xTheta_User - pcs->xTheta_Default;
            if (pcs->xTheta_Current < 0.2f)
                pcs->xTheta_Current = 0.2f;
        }
        else if (pcs->xTheta_User > pcs->xTheta_Imposed)
            pcs->xTheta_Current = pcs->xTheta_User;
        else
            pcs->xTheta_Current = pcs->xTheta_Imposed;
        pcs->xTheta_Imposed = pcs->xTheta_Current;
    }
}

void CSH_fn_vSetCameraParameters(struct CAM_Shooter_* pcs)
{
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngleTheta, CAM_C_lChangeAll, CAM_C_lModeSet, pcs->xTheta_Current);
    CSH_fn_vForceRefAxis(CSH_g_hCineInfo, CAM_C_lChangeAll, CAM_C_lFlagSet, &pcs->vRefAxis, &vVectorZ);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeDistMin, CAM_C_lChangeAll, CAM_C_lModeSet, pcs->xDistMax);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeDistMax, CAM_C_lChangeAll, CAM_C_lModeSet, pcs->xDistMax);
    if (MTH_M_xAbs(pcs->xDistMax - pcs->xOldDistMax) > 0.2 || pcs->bObstacleCollision)
    {
        CSH_M_vChangeIAFlag(CAM_C_lChangeWork, CAM_C_lFlagSet, C_IAFlags_NoDynSpeed);
        fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeLinearSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, 180.0f);
        fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeTargetSpeed, CAM_C_lChangeWork, CAM_C_lModeSet, 180.0f);
    }
    pcs->xOldDistMax = pcs->xDistMax;
}

void CSH_fn_vAimInMarioMode(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDir;
    struct MTH3D_tdstVector_ vIcon1;
    struct MTH3D_tdstVector_ vIcon2;
    struct MTH3D_tdstVector_ vOrigin;
    int bFound = 0;

    if (pcs->xTargetAngle < -1.5707964f || pcs->xTargetAngle > 1.5707964f)
    {
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vVectorZ.xX, &vVectorZ.xX, 0.0f, stCamShooter_CV.hVMTViewFinder_red);
        fn_GetPersoSighting(pcs->avExternDsgVarVector[CSH_C_VectorShotDirection], pcs->pTargetActor);
    }
    else
    {
        fn_GetPersoSighting(&vDir, pcs->pTargetActor);
        vDir.xZ = pcs->xTheta_Default - pcs->xTheta_User;
        MTH3D_M_vCopyVector(&vOrigin, pcs->pTargetActor_position);
        vOrigin.xZ += 1.0f;
        MTH3D_M_vMulScalarVector(&vDir, 200.0f, &vDir);
        fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, bGCubeVersion ? AI_C_ulRayCastActors : AI_C_ulRayCastAll);
        if (g_hSuperObjectHit)
        {
            if (g_hSuperObjectHit->ulTypeOfLinkedObject == HIE_C_ulActor && g_hSuperObjectHit != pcs->pTargetSkin)
            {
                MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_hSuperObjectHit->hGlobalMatrix->stTransformMatrix.stCol_3);
                pcs->vViewFinderPosition.xZ += 1.0f;
                *pcs->apExternDsgVarPerso[CSH_C_PersoAimedAt] = CSH_fn_hGetActorOfSkin(pcs, g_hSuperObjectHit);
                bFound = 1;
            }
            else
            {
                MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_stCollideResultPoint);
                *pcs->apExternDsgVarPerso[CSH_C_PersoAimedAt] = NULL;
            }
        }
        else
        {
            MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vOrigin, &vDir);
            *pcs->apExternDsgVarPerso[CSH_C_PersoAimedAt] = NULL;
        }
        fn_vGetViewportCoordinates(&vIcon1, &pcs->vViewFinderPosition, pcs->p_stViewport);
        if (vIcon1.xX < -5.0f || vIcon1.xX > 105.0f || vIcon1.xY < 0.0f)
        {
            vIcon1.xX = -300.0f;
            vIcon1.xY = -300.0f;
            vIcon1.xZ = 0.0f;
            fn_GetPersoSighting(pcs->avExternDsgVarVector[CSH_C_VectorShotDirection], pcs->pTargetActor);
        }
        else
        {
            MTH3D_M_vSubVector(&vDir, &pcs->vViewFinderPosition, &vOrigin);
            MTH3D_M_vNormalizeVector(pcs->avExternDsgVarVector[CSH_C_VectorShotDirection], &vDir);
        }
        MTH3D_M_vCopyVector(&vIcon2, &vIcon1);
        vIcon1.xX -= pcs->xViewFinderWidth_2;
        vIcon1.xY -= pcs->xViewFinderHeight_2;
        vIcon2.xX += pcs->xViewFinderWidth_2;
        vIcon2.xY += pcs->xViewFinderHeight_2;
        if (bFound)
        {
            AGO_vAddParticle(AGO_C_ulExtraParameters, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
            AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon1.xX, &vIcon2.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
        }
        else
        {
            AGO_vAddParticle(AGO_C_ulExtraParameters, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
            AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon1.xX, &vIcon2.xX, 140.0f, stCamShooter_CV.hVMTViewFinder_white);
        }
    }
}

__inline void fn_InitStrafeLockMode(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vShiftPos;
    struct MTH3D_tdstVector_ vTemp1;

    vShiftPos.xX = 0.0f;
    vShiftPos.xY = 0.0f;
    vShiftPos.xZ = 2.5f;
    CSH_M_vChangeIAFlag(CAM_C_lChangeAll, CAM_C_lFlagSet, C_IAFlags_NoDynSpeed);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagReset, DNM_CAM_C_NoAngularParsing);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngularSpeed, CAM_C_lChangeAll, CAM_C_lModeSet, bGCubeVersion ? 60.0 : 5.7);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagReset, DNM_CAM_C_NoLinearParsing);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagSet, DNM_CAM_C_NoTargetParsing);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagReset, DNM_CAM_C_NoAngularInertia);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagSet, DNM_CAM_C_NoLinearInertia);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagSet, DNM_CAM_C_NoTargetInertia);
    CSH_M_vChangeDNMFlag(CAM_C_lChangeAll, CAM_C_lFlagSet, DNM_CAM_C_NoObstacle);
    CSH_M_vChangeIAFlag(CAM_C_lChangeAll, CAM_C_lFlagSet, C_IAFlags_NoVisibility);
    fn_ChangeCameraVectorParameter(CSH_g_hCineInfo, eProc_Cam_ChangeShiftPos, CAM_C_lChangeAll, CAM_C_lModeSet, &vShiftPos);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngleAlpha, CAM_C_lChangeAll, CAM_C_lModeSet, 0.0f);
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2)
    {
        vShiftPos.xX = 0.0f;
        vShiftPos.xY = 0.0f;
        vShiftPos.xZ = 2.5f;
        fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeLinearSpeed, CAM_C_lChangeAll, CAM_C_lModeSet, bGCubeVersion ? 60.0 : 26.0);
    }
    else
        fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeLinearSpeed, CAM_C_lChangeAll, CAM_C_lModeSet, bGCubeVersion ? 60.0 : 36.0);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
    pcs->xTheta_Min = -0.8f;
    pcs->xTheta_Max = 1.2f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;
    pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;

    if (*pcs->abExternDsgVarBoolean[CSH_C_BooleanActorIsLocked])
    {
        pcs->pLockedActor = *pcs->apExternDsgVarPerso[CSH_C_PersoLocked];
        if (fn_bIsValidObject(pcs->pLockedActor))
        {
            MTH3D_M_vSubVector(&vTemp1, pcs->pTargetActor_position, (struct MTH3D_tdstVector_ *)&pcs->pLockedActor->hGlobalMatrix->stTransformMatrix.stCol_3);
            vTemp1.xZ = 0.0f;
            if (MTH3D_M_bIsNullVector(&vTemp1))
                fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
            else
                MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &vTemp1);
        }
        else
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
    }
    else
        fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);

    pcs->xFastAlign_StartDistance = pcs->xDistMax;
    pcs->bFastAlign = 1;
}

unsigned char fn_StrafeLockMode(struct CAM_Shooter_* pcs)
{
    float xD2r;
    float xTheta;
    float xAlpha;
    struct MTH3D_tdstVector_ vTemp2;
    struct MTH3D_tdstVector_ vTemp1;

    fn_GetPersoSighting(&pcs->vCameraSighting, pcs->pCamera);
    if (*pcs->abExternDsgVarBoolean[CSH_C_BooleanStrafeLock])
    {
    CSH_fn_vCheckRestart(pcs);
    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
    pcs->xTheta_Min = -0.8f;
    pcs->xTheta_Max = 1.2f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;
    CSH_fn_vReadInputs(pcs);

    if (*pcs->abExternDsgVarBoolean[CSH_C_BooleanActorIsLocked])
    {
        pcs->pLockedActor = *pcs->apExternDsgVarPerso[CSH_C_PersoLocked];
        if (fn_bIsValidObject(pcs->pLockedActor))
        {
            MTH3D_M_vSubVector(&vTemp1, pcs->pTargetActor_position, (struct MTH3D_tdstVector_ *)&pcs->pLockedActor->hGlobalMatrix->stTransformMatrix.stCol_3);
            vTemp2.xX = vTemp1.xX;
            vTemp2.xY = vTemp1.xY;
            vTemp2.xZ = 0.0f;
            xD2r = fn_xAngleVectorVertical(&vTemp1, &vTemp2);
            fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngleTheta, CAM_C_lChangeAll, CAM_C_lModeSet, CSH_MTH_xSign(vTemp1.xZ) * MTH_M_xAbs(xD2r) + 0.15f);
            fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
            vTemp2.xZ = 0.0f;
            if (MTH3D_M_bIsNullVector(&vTemp2))
                fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
            else
                MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &vTemp2);
        }
        else
        {
            fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
            vTemp2.xZ = 0.0f;
            if (MTH3D_M_bIsNullVector(&vTemp2))
                fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
            else
                MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &vTemp2);
            fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngleTheta, CAM_C_lChangeAll, CAM_C_lModeSet, 0.15f);
        }
    }
    else
    {
        pcs->pLockedActor = NULL;
        fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
        vTemp2.xZ = 0.0f;
        if (MTH3D_M_bIsNullVector(&vTemp2))
            fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
        else
            MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &vTemp2);
        fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeAngleTheta, CAM_C_lChangeAll, CAM_C_lModeSet, 0.15f);
    }
    CSH_fn_vForceRefAxis(CSH_g_hCineInfo, CAM_C_lChangeAll, CAM_C_lFlagSet, &pcs->vRefAxis, &vVectorZ);

    if (!bGCubeVersion)
    {
        float xStep;

        if (pcs->axExternDsgVarFloat[CSH_C_FloatViewFinderSpeed])
        {
            xD2r = *pcs->axExternDsgVarFloat[CSH_C_FloatViewFinderSpeed] * (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
            if (xD2r == 0.0f)
                xD2r = 0.001 * (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
        }
        else
            xD2r = 0.001 * (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
        if (lInputAxisZ < -CSH_C_lDeadZone)
        {
            xStep = (float)(lInputAxisZ + CSH_C_lDeadZone) * (1.0f / 75.0f);
            xTheta = xStep * xStep * 0.45;
        }
        else if (lInputAxisZ > CSH_C_lDeadZone)
        {
            xStep = (float)(lInputAxisZ - CSH_C_lDeadZone) * (1.0f / 75.0f);
            xTheta = -(xStep * xStep) * 0.45;
        }
        else
            xTheta = 0.0f;
        if (lInputAxisV < -CSH_C_lDeadZone)
        {
            xStep = (float)(lInputAxisV + CSH_C_lDeadZone) * (1.0f / 75.0f);
            xAlpha = xStep * xStep * 0.45;
        }
        else if (lInputAxisV > CSH_C_lDeadZone)
        {
            xStep = (float)(lInputAxisV - CSH_C_lDeadZone) * (1.0f / 75.0f);
            xAlpha = -(xStep * xStep) * 0.45;
        }
        else
            xAlpha = 0.0f;
        xStep = (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime / 8.0f;
        if (MTH_M_bEqualZero(xStep))
            xStep = 1.0f;
        if (MTH_M_xAbs(pcs->xAlphaLock - xAlpha) >= xD2r)
            pcs->xAlphaLock += pcs->xAlphaLock < xAlpha ? xD2r : -xD2r;
        else
            pcs->xAlphaLock = xAlpha;
        if (MTH_M_xAbs(pcs->xThetaLock - xTheta) >= xD2r)
            pcs->xThetaLock += pcs->xThetaLock < xTheta ? xD2r : -xD2r;
        else
            pcs->xThetaLock = xTheta;
    }

    CSH_fn_vUpdateViewFinder(pcs);

    pcs->xTheta_Current = CSH_fn_xGetAngleTheta(CSH_g_hCineInfo);
    CSH_fn_vShortenDistance(pcs);
    CSH_fn_vComputeTargetAngle(pcs);
    CSH_fn_vCheckObstacles(pcs);
    CSH_fn_vCheckFastAlign(pcs);
    CSH_fn_vFastAlign(pcs);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeDistMin, CAM_C_lChangeAll, CAM_C_lModeSet, pcs->xDistMax);
    fn_ChangeCameraRealParameter(CSH_g_hCineInfo, eProc_Cam_ChangeDistMax, CAM_C_lChangeAll, CAM_C_lModeSet, pcs->xDistMax);
    return CSH_C_ucSameMode;
    }
    return CSH_C_ucMarioMode;
}
