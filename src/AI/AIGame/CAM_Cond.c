#include <stddef.h>
#include "AI.h"
#include "GAM.h"
#include "SCT.h"
#include "AI/AIBase/AIMacros.h"
#include "MEC/dnmcame.h"

struct tdstNodeInterpret_* CAM_fn_p_stIs(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, long * p_lValue)
{
    struct HIE_tdstSuperObject_* hCamera;
    struct tdstCineinfo_* hCineInfo;
    struct tdstInternalStructurCineinfo_* hIntCineInfo;
    struct tdstGetSetParam_ stValue;
    int lCurrentValue;
    enum tdeCondId_ eCondId;

    eCondId = (p_stTree - 1)->uDummy.uId.eCondId;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hCamera);
    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lCurrentValue = stValue.uDummy.uParam.lValue;
    if (lCurrentValue == 1)
    {
        if (hCineInfo->ucVolIAFlags & C_VolIAFlags_CurrentAlreadyCopiedInWork)
            hIntCineInfo = hCineInfo->hWork;
        else
            hIntCineInfo = hCineInfo->hCurrent;
    }
    else if (lCurrentValue == -1)
    {
        hIntCineInfo = hCineInfo->hInit;
    }
    else
    {
        if (hCineInfo->ucPerIAFlags & C_PerIAFlags_VisibilityCopied)
            hIntCineInfo = hCineInfo->hVisibility;
        else
            hIntCineInfo = hCineInfo->hCurrent;
    }

    switch (eCondId)
    {
    case eCond_Cam_IsActive:
        *p_lValue = hIntCineInfo->bIsActive;
        return p_stTree;
    case eCond_Cam_IsViewportOwner:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        *p_lValue = (stValue.uDummy.uParam.lValue == (long)hIntCineInfo->eTypeOfViewport);
        return p_stTree;
    case eCond_Cam_IsFlagNoDynamicTarget:
        *p_lValue = hIntCineInfo->uwIAFlags & C_IAFlags_NoDynamicTarget;
        return p_stTree;
    case eCond_Cam_IsFlagNoAverageMoveTgtPerso:
        *p_lValue = hIntCineInfo->uwIAFlags & C_IAFlags_NoAverageMoveTgtPerso;
        return p_stTree;
    case eCond_Cam_IsFlagNoParseCutAngle:
        *p_lValue = hIntCineInfo->uwIAFlags & C_IAFlags_NoParseCutAngle;
        return p_stTree;
    case eCond_Cam_IsFlagNoVisibility:
        *p_lValue = hIntCineInfo->uwIAFlags & C_IAFlags_NoVisibility;
        return p_stTree;
    case eCond_Cam_IsFlagNoVisibilityWithDynHie:
        *p_lValue = hIntCineInfo->uwIAFlags & C_IAFlags_NoVisibilityWithDynHie;
        return p_stTree;
    case eCond_Cam_IsFlagNoDynChangeTheta:
        *p_lValue = hIntCineInfo->uwIAFlags & C_IAFlags_NoDynChangeTheta;
        return p_stTree;
    case eCond_Cam_IsFlagNoShiftUntilPosReached:
        *p_lValue = hIntCineInfo->uwIAFlags & C_IAFlags_NoShiftUntilPosReached;
        return p_stTree;
    case eCond_Cam_IsFlagNoDynSpeed:
        *p_lValue = hIntCineInfo->uwIAFlags & C_IAFlags_NoDynSpeed;
        return p_stTree;
    case eCond_Cam_IsFlagNoLinearParsing:
        *p_lValue = hIntCineInfo->uwDNMFlags & DNM_CAM_C_NoLinearParsing;
        return p_stTree;
    case eCond_Cam_IsFlagNoLinearInertia:
        *p_lValue = hIntCineInfo->uwDNMFlags & DNM_CAM_C_NoLinearInertia;
        return p_stTree;
    case eCond_Cam_IsFlagNoAngularParsing:
        *p_lValue = hIntCineInfo->uwDNMFlags & DNM_CAM_C_NoAngularParsing;
        return p_stTree;
    case eCond_Cam_IsFlagNoAngularInertia:
        *p_lValue = hIntCineInfo->uwDNMFlags & DNM_CAM_C_NoAngularInertia;
        return p_stTree;
    case eCond_Cam_IsFlagNoTargetParsing:
        *p_lValue = hIntCineInfo->uwDNMFlags & DNM_CAM_C_NoTargetParsing;
        return p_stTree;
    case eCond_Cam_IsFlagNoTargetInertia:
        *p_lValue = hIntCineInfo->uwDNMFlags & DNM_CAM_C_NoTargetInertia;
        return p_stTree;
    case eCond_Cam_IsFlagNoObstacle:
        *p_lValue = hIntCineInfo->uwDNMFlags & DNM_CAM_C_NoObstacle;
        return p_stTree;
    case eCond_Cam_IsFlagFixedOrientation:
        *p_lValue = hIntCineInfo->uwDNMFlags & DNM_CAM_C_FixedOrientation;
        return p_stTree;

    case eCond_Cam_IsFlagForcedTarget:
        *p_lValue = hIntCineInfo->uwIAFlags & C_IAFlags_TargetIsAlreadyComputed;
        return p_stTree;
    case eCond_Cam_IsFlagForcedAxis:
        *p_lValue = hIntCineInfo->uwIAFlags & C_IAFlags_RefAxisIsAlreadyComputed;
        return p_stTree;
    case eCond_Cam_IsFlagForcedPosition:
        *p_lValue = hIntCineInfo->uwIAFlags & C_IAFlags_PositionIsAlreadyComputed;
        return p_stTree;
    }
    fn_vOnAIErm_M_UpdateLastError(43, NULL);
    return p_stTree;
}
