#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "AI/AIBase/ActParam.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPT.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "MEC.h"
#include "PLD.h"
#include "ago.h"
#include "LDR/Specif/u_string.h"

struct LNK_NetEvent_ a_NetBuffer[LNK_C_uwNetBufferSize];

struct LinkActorType_ linkStructure[LNK_C_ucMaxLinks];

int bSendStatus;
int bSendData;
float agoXParam;
int agoType;
unsigned short ui_BCPindexWrite;
unsigned short ui_BCPindexRead;
struct GLI_tdstMaterial_* LNK_g_a3_hVisualMaterial[3];
struct MTH3D_tdstVector_ vNullVector;

/* the end of the link that hangs at an actor */
__inline void LNK_vSetEnd(struct LinkActorType_* p_link, int iCutPoint, struct HIE_tdstSuperObject_* hSPO, MTH_tdxReal xHeight)
{
    MTH3D_M_vCopyVector(&p_link->a_Cutpoint[iCutPoint].Position, &hSPO->hGlobalMatrix->stTransformMatrix.stCol_3);
    p_link->a_Cutpoint[iCutPoint].Position.xZ += xHeight;
}

struct tdstNodeInterpret_* LNK_fn_p_InitAll(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    int k;

    for (k = 0; k < LNK_C_ucMaxLinks; k++) {
        linkStructure[k].p_GhostLinkSPO = 0;
        linkStructure[k].p_LinkSPO = 0;
        linkStructure[k].iLinkID = -1;
    }
    ui_BCPindexWrite = 0;
    ui_BCPindexRead = 0;
    for (k = 0; k < LNK_C_uwNetBufferSize; k++) {
        a_NetBuffer[k].Time = LNK_C_lNoEvent;
    }
    agoType = LNK_C_ulLinkAgo;
    vNullVector.xX = 0; vNullVector.xY = 0; vNullVector.xZ = 0;
    return p_stTree;
}

struct tdstNodeInterpret_* LNK_fn_p_Init(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    unsigned short cp;
    struct HIE_tdstSuperObject_* pRemoteSPOLink;
    struct tdstGetSetParam_ stValue;
    unsigned char k;
    struct LinkActorType_* p_link;
    struct LinkActorType_* p_RemoteLink;

    p_link = fn_p_NewLink(p_SuperObjPerso);
    if (p_link)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        p_link->p_RefFisher = fn_h_StandardGameGetSuperObject(stValue.uDummy.uParam.p_stEngObjValue->h_StandardGame);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        p_link->p_RefFish = fn_h_StandardGameGetSuperObject(stValue.uDummy.uParam.p_stEngObjValue->h_StandardGame);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        pRemoteSPOLink = fn_h_StandardGameGetSuperObject(stValue.uDummy.uParam.p_stEngObjValue->h_StandardGame);
        if (pRemoteSPOLink && pRemoteSPOLink != p_SuperObjPerso)
        {
            p_link->bIsGhost = 1;
            p_RemoteLink = fn_p_SPO2Link(pRemoteSPOLink);
            if (p_RemoteLink)
            {
                p_link->iLinkID = p_RemoteLink->iLinkID;
                p_RemoteLink->p_GhostLinkSPO = p_SuperObjPerso;
            }
        }
        else
        {
            p_link->bIsGhost = 0;
        }
        for (k = 0; k < 3; k++)
        {
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
            LNK_g_a3_hVisualMaterial[k] = stValue.uDummy.uParam.hVisualMaterial;
        }
        p_link->xRay = 0.7f;
        p_link->ui_CutPointNb = cp = 2;
        LNK_vSetEnd(p_link, 0, p_link->p_RefFisher, LNK_C_xFisherHeight);
        LNK_vSetEnd(p_link, cp - 1, p_link->p_RefFish, LNK_C_xFishHeight);
        p_link->bStraightLink = 0;
        p_link->xEnergy = LNK_C_xStartEnergy;
        p_link->xLaunchSpeed = 100.0f;
        p_link->xGaugeSpeedFactor = 1.0f;
        p_link->ui_Material = 1;
        p_link->ulSendDataPeriod = LNK_C_ulSendDataPeriod;
        p_link->ulSendStatusPeriod = LNK_C_ulSendStatusPeriod;
        p_link->ulLastSendDataTime = 0;
        p_link->ulAvailableBand = 0;
        p_link->ulPrevFrameTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        p_link->ulInitTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        fn_SetState(p_link, LS_Launch, 0);
        for (k = 0; k < 50; k++)
            MTH3D_M_vNullVector(&p_link->a_Cutpoint[k].prevPosition);
        MTH3D_M_vCopyVector(&p_link->a_Cutpoint[0].prevPosition, &p_link->a_Cutpoint[0].Position);
        MTH3D_M_vCopyVector(&p_link->a_Cutpoint[cp - 1].prevPosition, &p_link->a_Cutpoint[cp - 1].Position);
        p_link->ui_BCPTimeWrite = 0;
        p_link->ui_BCPTimeRead = p_link->bIsGhost ? 1 : 0;
        p_link->uiLag = 0;
        p_link->bIsMessageSent = 1;
        p_stValue->uDummy.uParam.lValue = 1;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    }
    else
    {
        p_stValue->uDummy.uParam.lValue = 0;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    }
}

struct tdstNodeInterpret_* LNK_fn_p_SetAgo(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    agoType = stValue.uDummy.uParam.lValue;
    if (stValue.uDummy.uParam.lValue < 0) agoType = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    agoXParam = stValue.uDummy.uParam.xValue;

    return p_stTree;
}

struct tdstNodeInterpret_* LNK_fn_p_DoBehaviour(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct LinkActorType_* p_link;
    enum LinkState_ OldState;
    unsigned short cp;
    unsigned char k;

    p_link = fn_p_SPO2Link(p_SuperObjPerso);
    if (p_link)
    {
        OldState = p_link->State;
        p_link->ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        if (!p_link->bIsGhost)
        {
            if (p_link->ulCurrentTime - p_link->ulLastSendDataTime > p_link->ulSendDataPeriod)
            {
                p_link->ulLastSendDataTime = p_link->ulCurrentTime;
                p_link->bIsMessageSent = (rand() % 10) < 9;     /* a tenth gets lost, as in a network */
            }
            else
                p_link->bIsMessageSent = 0;
            if (p_link->ulCurrentTime - p_link->ulLastSendStatusTime > p_link->ulSendStatusPeriod)
            {
                p_link->ulLastSendStatusTime = p_link->ulCurrentTime;
                bSendStatus = (rand() % 10) < 9;     /* a tenth gets lost, as in a network */
            }
            else
                bSendStatus = 0;
        }
        else
        {
            p_link->bIsMessageSent = 0;
            bSendStatus = 0;
        }
        bSendData = p_link->bIsMessageSent;
        p_link->ui_BCPTimeWrite++;
        cp = p_link->ui_CutPointNb;
        switch (p_link->State)
        {
        case LS_CheckCollision:
            LNK_vSetEnd(p_link, 0, p_link->p_RefFisher, LNK_C_xFisherHeight);
            LNK_vSetEnd(p_link, cp - 1, p_link->p_RefFish, LNK_C_xFishHeight);
            if (!p_link->bIsGhost)
            {
                if (p_link->bStraightLink)
                    fn_CheckStraightCollision(p_link);
                else
                {
                    fn_DeleteLoops(p_link);
                    fn_CheckNewCutPoints(p_link);
                    fn_CheckDeletedCutPoints(p_link);
                    fn_Mechanics(p_link);
                }
            }
            else
                fn_NetReceiveEvents(p_link);
            fn_SavePrevPositions(p_link);
            fn_DisplayLink(p_link, DM_CheckCollision);
            break;
        case LS_Launch:
            LNK_vSetEnd(p_link, 0, p_link->p_RefFisher, LNK_C_xFisherHeight);
            LNK_vSetEnd(p_link, 1, p_link->p_RefFish, LNK_C_xFishHeight);
            switch (fn_Launch(p_link))
            {
            case LL_Arrived:
                if (!fn_IsInCircle(p_link))
                    fn_SetState(p_link, LS_CheckCollision, 1);
                else
                    fn_SetState(p_link, LS_Destroying, 1);
                break;
            case LL_Hit:
                fn_SetState(p_link, LS_Destroying, 1);
                break;
            }
            /* FIX(BUGS.md#87) */
            fn_DisplayLink(p_link, DM_Launch);
            break;
        case LS_Unlaunch:
            LNK_vSetEnd(p_link, 0, p_link->p_RefFisher, LNK_C_xFisherHeight);
            if (fn_CrunchLink(p_link))
            {
                p_link->ui_CutPointNb = 0;
                fn_SetState(p_link, LS_Sleep, 1);
            }
            else
                fn_DisplayLink(p_link, DM_Unlaunch);
            break;
        case LS_Destroying:
            LNK_vSetEnd(p_link, 0, p_link->p_RefFish, LNK_C_xFishHeight);
            if (fn_CrunchLink(p_link))
            {
                p_link->ui_CutPointNb = 0;
                fn_SetState(p_link, LS_Sleep, 1);
            }
            else
                fn_DisplayLink(p_link, DM_Destroying);
            break;
        }
        p_link->ulLastFrameDuration = p_link->ulCurrentTime - p_link->ulPrevFrameTime;
        p_link->ulPrevFrameTime = p_link->ulCurrentTime;
        switch (p_link->State)
        {
        case LS_Sleep:
            if (OldState == LS_Unlaunch)
                k = LR_Unlaunched;
            else if (OldState == LS_Destroying)
                k = LR_Destroyed;
            else
                k = LR_Sleep;
            break;
        case LS_Launch:
            k = LR_Launch;
            break;
        default:
            if (p_link->bStraightLink && p_link->xEnergy >= LNK_C_xFullEnergy)
            {
                p_link->xEnergy = 0;
                k = LR_FullEnergy;
            }
            else
                k = LR_Linked;
            break;
        }
        p_stValue->uDummy.uParam.lValue = k;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    }
    else
    {
        p_stValue->uDummy.uParam.lValue = 0;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    }
}

struct tdstNodeInterpret_* LNK_fn_p_Kill(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct LinkActorType_* p_link;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeFuncId_ eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    if (p_link) {
        fn_SetState(p_link, LS_Sleep, 1);
        p_stValue->uDummy.uParam.lValue = 1;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    } else {
        p_stValue->uDummy.uParam.lValue = 0;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    }
}

struct tdstNodeInterpret_* LNK_fn_p_GetNoCutPoints(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct LinkActorType_* p_link;
    unsigned short uwNb;
    enum tdeFuncId_ eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    uwNb = p_link ? p_link->ui_CutPointNb : 0;
    p_stValue->uDummy.uParam.ulValue = uwNb;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* LNK_fn_p_GetCutPoint(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct tdstGetSetParam_ stValue;
    unsigned short i;
    struct LinkActorType_* p_link;

    eFuncId = p_stTree[-1].uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    i = stValue.uDummy.uParam.uwValue;
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    if (p_link)
    {
        if (i < p_link->ui_CutPointNb)
        {
            MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &p_link->a_Cutpoint[i].Position);
            p_stValue->eType = E_vt_Vector;
        }
        else
        {
            MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &vNullVector);
        }
        p_stValue->eType = E_vt_Vector;
    }
    else
    {
        MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &vNullVector);
    }
    p_stValue->eType = E_vt_Vector;
    return p_stTree;
}

struct tdstNodeInterpret_* LNK_fn_p_SetGaugeSpeed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct LinkActorType_* p_link;
    struct tdstGetSetParam_ stValue;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    if (p_link) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        p_link->xGaugeSpeedFactor = (stValue.eType == E_vt_Float) ? stValue.uDummy.uParam.xValue : (float)stValue.uDummy.uParam.lValue;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* LNK_fn_SetLaunchSpeed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct LinkActorType_* p_link;
    struct tdstGetSetParam_ stValue;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    if (p_link) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        p_link->xLaunchSpeed = (float)stValue.uDummy.uParam.ulValue;
        if (p_link->xLaunchSpeed <= 0) p_link->xLaunchSpeed = 5.0f;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* LNK_fn_SetFlagStraight(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct LinkActorType_* p_link;
    struct tdstGetSetParam_ stValue;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    if (p_link) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        p_link->bStraightLink = stValue.uDummy.uParam.lValue;
        p_link->xEnergy = p_link->bStraightLink ? 0 : LNK_C_xStartEnergy;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* LNK_fn_SetUnlaunch(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct LinkActorType_* p_link;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    if (p_link) {
        fn_SetState(p_link, LS_Unlaunch, 1);
    }
    return p_stTree;
}

struct tdstNodeInterpret_* LNK_fn_p_FollowLinkDirection(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    unsigned char cp;
    struct MTH3D_tdstVector_ vDirection;
    MTH_tdxReal xNorm;
    MTH_tdxReal xSpeed;
    struct tdstGetSetParam_ stValue;
    struct LinkActorType_* p_link;

    eFuncId = p_stTree[-1].uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    MTH3D_M_vSetVectorElements(&vDirection, 0.0f, 0.0f, 0.0f);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);     /* FIX(BUGS.md#86) */
    if (p_link)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xSpeed = (stValue.eType == E_vt_Float) ? stValue.uDummy.uParam.xValue : (float)stValue.uDummy.uParam.lValue;
        if (xSpeed <= 0.0f)
            xSpeed = p_link->xLaunchSpeed;
        cp = p_link->ui_CutPointNb;
        if (cp > 1)
        {
            MTH3D_M_vSubVector(&vDirection, &p_link->a_Cutpoint[cp - 2].Position, &p_link->a_Cutpoint[cp - 1].Position);
            xNorm = MTH3D_M_xNormVector(&vDirection);
            xSpeed = p_link->ulLastFrameDuration > 0 ? xSpeed * p_link->ulLastFrameDuration * 0.001f : 1.0f;
            if (xNorm > 0.0f)
            {
                if (cp == 2)
                {
                    struct MTH3D_tdstVector_ vGap;

                    MTH3D_M_vSubVector(&vGap, &p_link->a_Cutpoint[0].Position, &p_link->a_Cutpoint[1].Position);
                    xNorm = MTH3D_M_xNormVector(&vGap);
                    if (xNorm < 5.0f)
                        xNorm = xNorm * (3.5f - xNorm * 0.5f);
                }
                xNorm = xSpeed / xNorm;
                MTH3D_M_vMulScalarVector(&vDirection, xNorm, &vDirection);
            }
            else
            {
                if (cp > 2)
                    fn_DeleteCutPoint(p_link, (unsigned char)(cp - 2), (unsigned char)(cp - 2));
                MTH3D_M_vSetVectorElements(&vDirection, 0.0f, 0.0f, 0.0f);
            }
        }
        else
        {
            fn_SetState(p_link, LS_Unlaunch, 1);
        }
    }
    MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &vDirection);
    p_stValue->eType = E_vt_Vector;
    return p_stTree;
}

struct LinkActorType_* fn_p_NewLink(struct HIE_tdstSuperObject_* hSPO)
{
    unsigned char k;

    for (k = 0; k < LNK_C_ucMaxLinks; k++)
    {
        if (linkStructure[k].p_LinkSPO == NULL)
        {
            linkStructure[k].iLinkID = k;
            linkStructure[k].p_LinkSPO = hSPO;
            return &linkStructure[k];
        }
    }
    return NULL;
}

struct LinkActorType_* fn_p_SPO2Link(struct HIE_tdstSuperObject_* hSPO)
{
    unsigned char k;

    for (k = 0; k < LNK_C_ucMaxLinks; k++)
    {
        if (linkStructure[k].p_LinkSPO == hSPO)
            return &linkStructure[k];
    }
    return NULL;
}

void fn_StateDestructor(struct LinkActorType_* p_link)
{
    switch (p_link->State)
    {
    case LS_CheckCollision:
        break;
    case LS_Launch:
        break;
    case LS_Unlaunch:
        break;
    case LS_Destroying:
        break;
    case LS_Sleep:
        break;
    }
}

void fn_StateConstructor(struct LinkActorType_* p_link)
{
    MTH_tdxReal xTemp;
    struct MTH3D_tdstVector_* vPointCP_K;
    struct MTH3D_tdstVector_* vPointK;
    unsigned char cp_2;
    unsigned char k;

    switch (p_link->State) {
    case LS_CheckCollision:
        MTH3D_M_vCopyVector(&p_link->a_Cutpoint[1].Position, &p_link->a_Cutpoint[2].Position);
        vPointK = &p_link->a_Cutpoint[1].Position;
        AGO_vAddParticle(LNK_C_ulImpactAgo, vPointK, vPointK, LNK_g_a3_hVisualMaterial[p_link->ui_Material], 4.0f);
        break;
    case LS_Launch:
        p_link->ulInitTime = p_link->ulPrevFrameTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        MTH3D_M_vCopyVector(&p_link->a_Cutpoint[2].Position, &p_link->a_Cutpoint[0].Position);
        break;
    case LS_Unlaunch:
        p_link->ulInitTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        break;
    case LS_Destroying:
        p_link->ulInitTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        cp_2 = p_link->ui_CutPointNb / 2;
        for (k = 0; k < cp_2; k++) {
            vPointK = &p_link->a_Cutpoint[k].Position;
            vPointCP_K = &p_link->a_Cutpoint[p_link->ui_CutPointNb - 1 - k].Position;
            xTemp = vPointK->xX;
            vPointK->xX = vPointCP_K->xX;
            vPointCP_K->xX = xTemp;
            xTemp = vPointK->xY;
            vPointK->xY = vPointCP_K->xY;
            vPointCP_K->xY = xTemp;
            xTemp = vPointK->xZ;
            vPointK->xZ = vPointCP_K->xZ;
            vPointCP_K->xZ = xTemp;
        }
        break;
    case LS_Sleep:
        fn_NetSendEvent(p_link, LNE_Kill, 0, &vNullVector, 0.0f);
        p_link->iLinkID = -1;
        p_link->p_GhostLinkSPO = 0;
        p_link->p_LinkSPO = 0;
        break;
    }
}

void fn_SetState(struct LinkActorType_* p_link, enum LinkState_ eState, int bInit)
{
    if (bInit)
        fn_StateDestructor(p_link);
    p_link->State = eState;
    fn_StateConstructor(p_link);
}

void fn_CollisionRayCastLnKProc(struct LinkActorType_* p_link, struct MTH3D_tdstVector_* p_vPoint, struct MTH3D_tdstVector_* p_vDirection, unsigned long ulMode)
{
    MTH3D_M_vCopyVector(&g_stCollideParameterPoint, p_vPoint);
    MTH3D_M_vCopyVector(&g_stCollideParameterVector, p_vDirection);
    g_ulMode = ulMode;
    g_ulCollideTimeCounter = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    g_hSuperObjectHit = 0;
    fn_vComputeCollideResult(p_link->p_LinkSPO);
}

MTH_tdxReal fn_xGetLinkLength(struct LinkActorType_* p_link, unsigned char ucFirst, unsigned char ucLast)
{
    struct MTH3D_tdstVector_ vGap;
    MTH_tdxReal xLength;
    unsigned char k;

    xLength = 0.0f;
    for (k = ucFirst; k < ucLast; k++)
    {
        MTH3D_M_vSubVector(&vGap, &p_link->a_Cutpoint[k + 1].Position, &p_link->a_Cutpoint[k].Position);
        xLength += MTH3D_M_xNormVector(&vGap);
    }
    return xLength;
}

void fn_CheckStraightCollision(struct LinkActorType_* p_link)
{
    struct MTH3D_tdstVector_ vDirection;

    MTH3D_M_vSubVector(&vDirection, &p_link->a_Cutpoint[1].Position, &p_link->a_Cutpoint[0].Position);
    fn_CollisionRayCastLnKProc(p_link, &p_link->a_Cutpoint[0].Position, &vDirection, AI_C_ulRayCastSectors);
    if (!MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
    {
        AGO_vAddParticle(LNK_C_ulImpactAgo, &g_stCollideResultPoint, &g_stCollideResultPoint, LNK_g_a3_hVisualMaterial[p_link->ui_Material], 4.0f);
        fn_SetState(p_link, LS_Destroying, 1);
    }
}

void fn_InsertCutPoint(struct LinkActorType_* p_link, struct MTH3D_tdstVector_* p_vPosition, struct MTH3D_tdstVector_* p_vNormal, struct MTH3D_tdstVector_* p_vSpeed, int uc_index)
{
    unsigned char k;
    struct MTH3D_tdstVector_ vGap;

    if (p_link->ui_CutPointNb < LNK_C_ucMaxCutPoints)
    {
        if (uc_index == p_link->ui_CutPointNb)
        {
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[uc_index].Position, p_vPosition);
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[uc_index].Normal, p_vNormal);
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[uc_index].Speed, p_vSpeed);
            p_link->ui_CutPointNb++;
        }
        else
        {
            if (uc_index > 0)
            {
                MTH3D_M_vSubVector(&vGap, p_vPosition, &p_link->a_Cutpoint[uc_index - 1].Position);
                if (!(MTH3D_M_xNormVector(&vGap) > 0.001))
                    return;
            }
            MTH3D_M_vSubVector(&vGap, p_vPosition, &p_link->a_Cutpoint[uc_index].Position);
            if (!(MTH3D_M_xNormVector(&vGap) > 0.001))
                return;
            for (k = p_link->ui_CutPointNb - 1; k >= uc_index; k--)
                p_link->a_Cutpoint[k + 1] = p_link->a_Cutpoint[k];
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[uc_index].Position, p_vPosition);
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[uc_index].Normal, p_vNormal);
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[uc_index].Speed, p_vSpeed);
            p_link->ui_CutPointNb++;
        }
    }
    fn_NetSendEvent(p_link, LNE_CreateCP, uc_index, p_vPosition, 0);
    fn_NetSendEvent(p_link, LNE_SetCPNormal, uc_index, p_vNormal, 0);
    fn_NetSendEvent(p_link, LNE_SetCPSpeed, uc_index, p_vSpeed, 0);
}

void fn_DeleteCutPoint(struct LinkActorType_* p_link, unsigned char uiStart, unsigned char uiEnd)
{
    unsigned char* p_uiCutPointNb;
    int k;
    int nDeletedCutPoints;

    nDeletedCutPoints = uiEnd - uiStart + 1;

    if (uiStart <= uiEnd)
    {
        p_uiCutPointNb = &p_link->ui_CutPointNb;
        if (*p_uiCutPointNb > 0)
        {
            *p_uiCutPointNb -= nDeletedCutPoints;

            for (k = uiStart; k <= uiEnd; k++)
                fn_NetSendEvent(p_link, LNE_DeleteCP, k, &vNullVector, 0);

            if (uiStart != *p_uiCutPointNb)
            {
                for (k = uiStart; k < *p_uiCutPointNb; k++)
                    memcpy(&p_link->a_Cutpoint[k], &p_link->a_Cutpoint[nDeletedCutPoints + k], sizeof(struct LNK_CutPoint_));

                p_link->a_Cutpoint[*p_uiCutPointNb].Position.xX = 0; p_link->a_Cutpoint[*p_uiCutPointNb].Position.xY = 0; p_link->a_Cutpoint[*p_uiCutPointNb].Position.xZ = 0;
            }
        }
    }
}

void fn_CheckNewCutPoint(struct LinkActorType_* p_link, unsigned short k)
{
    struct MTH3D_tdstVector_* p_stPoint1;
    struct MTH3D_tdstVector_ p_Direction;
    struct MTH3D_tdstVector_ p_stCollidedPoint1;
    struct MTH3D_tdstVector_ p_stCollidedPoint2;
    struct MTH3D_tdstVector_ p_stNormal1;
    struct MTH3D_tdstVector_ p_stNormal2;
    struct MTH3D_tdstVector_ p_stPointMid;
    struct MTH3D_tdstVector_ p_stNormalMid;
    struct MTH3D_tdstVector_ p_stMovePoint;

    p_stPoint1 = &p_link->a_Cutpoint[k].Position;
    MTH3D_M_vSubVector(&p_Direction, &p_link->a_Cutpoint[k + 1].Position, p_stPoint1);
    fn_CollisionRayCastLnKProc(p_link, p_stPoint1, &p_Direction, AI_C_ulRayCastAll);
    if (!MTH3D_M_bIsNullVector(&g_stCollideResultPoint) && g_hSuperObjectHit != p_link->p_RefFish && g_hSuperObjectHit != p_link->p_RefFisher)
    {
        if (p_link->bStraightLink)
        {
            AGO_vAddParticle(LNK_C_ulImpactAgo, &g_stCollideResultPoint, &g_stCollideResultPoint, LNK_g_a3_hVisualMaterial[p_link->ui_Material], 4.0f);
            fn_SetState(p_link, LS_Destroying, 1);
            return;
        }
        MTH3D_M_vCopyVector(&p_stCollidedPoint1, &g_stCollideResultPoint);
        MTH3D_M_vCopyVector(&p_stNormal1, &g_stCollideResultVector);
        p_stPoint1 = &p_link->a_Cutpoint[k + 1].Position;
        MTH3D_M_vSubVector(&p_Direction, &p_link->a_Cutpoint[k].Position, p_stPoint1);
        fn_CollisionRayCastLnKProc(p_link, p_stPoint1, &p_Direction, AI_C_ulRayCastAll);
        if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
        {
            MTH3D_M_vMulScalarVector(&p_stNormal1, p_link->xRay, &p_stNormal1);
            MTH3D_M_vAddVector(&p_stCollidedPoint1, &p_stCollidedPoint1, &p_stNormal1);
            fn_InsertCutPoint(p_link, &p_stCollidedPoint1, &p_stNormal1, &vNullVector, k + 1);
        }
        else
        {
            MTH3D_M_vCopyVector(&p_stCollidedPoint2, &g_stCollideResultPoint);
            MTH3D_M_vCopyVector(&p_stNormal2, &g_stCollideResultVector);
            MTH3D_M_vCrossProductVector(&p_stMovePoint, &p_stNormal1, &p_stNormal2);
            if (!MTH3D_M_bIsNullVector(&p_stMovePoint))
                MTH3D_M_vNormalizeVector(&p_stMovePoint, &p_stMovePoint);
            MTH3D_M_vAddVector(&p_stPointMid, &p_stCollidedPoint1, &p_stCollidedPoint2);
            MTH3D_M_vMulScalarVector(&p_stPointMid, 0.5f, &p_stPointMid);
            MTH3D_M_vAddVector(&p_stNormalMid, &p_stNormal1, &p_stNormal2);
            MTH3D_M_vMulScalarVector(&p_stNormalMid, 0.5f, &p_stNormalMid);
            if (MTH3D_M_bIsNullVector(&p_stNormalMid))
            {
                MTH3D_M_vSubVector(&p_stMovePoint, &p_link->a_Cutpoint[k + 1].prevPosition, &p_link->a_Cutpoint[k].Position);
                MTH3D_M_vAddVector(&p_stMovePoint, &p_stMovePoint, &p_link->a_Cutpoint[k].prevPosition);
                MTH3D_M_vSubVector(&p_stMovePoint, &p_stMovePoint, &p_link->a_Cutpoint[k].Position);
                MTH3D_M_vAddVector(&p_stPointMid, &p_stPointMid, &p_stMovePoint);
                MTH3D_M_vMulScalarVector(&p_Direction, -2.0f, &p_stMovePoint);
                fn_CollisionRayCastLnKProc(p_link, &p_stPointMid, &p_Direction, AI_C_ulRayCastAll);
                if (!MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
                {
                    MTH3D_M_vCopyVector(&p_stPointMid, &g_stCollideResultPoint);
                    MTH3D_M_vCopyVector(&p_stNormalMid, &g_stCollideResultVector);
                }
                else
                {
                    MTH3D_M_vNegVector(&p_Direction, &p_Direction);
                    MTH3D_M_vNormalizeVector(&p_stNormalMid, &p_Direction);
                }
                MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k].Position, &p_link->a_Cutpoint[k].prevPosition);
                MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k + 1].Position, &p_link->a_Cutpoint[k + 1].prevPosition);
                MTH3D_M_vNullVector(&p_stMovePoint);
            }
            MTH3D_M_vMulScalarVector(&p_stNormalMid, p_link->xRay, &p_stNormalMid);
            MTH3D_M_vAddVector(&p_stPointMid, &p_stPointMid, &p_stNormalMid);
            fn_InsertCutPoint(p_link, &p_stPointMid, &p_stNormalMid, &p_stMovePoint, k + 1);
        }
    }
}

int fn_CheckDeletedCutPoint(struct LinkActorType_* p_link, int k)
{
    struct MTH3D_tdstVector_* p_stPointA;
    struct MTH3D_tdstVector_* p_stPointB;
    struct MTH3D_tdstVector_* p_stPointC;
    struct MTH3D_tdstVector_* p_stNormalB;
    struct MTH3D_tdstVector_ p_tempVector;
    MTH_tdxReal xNorm;
    MTH_tdxReal xAngle;
    int bRemoved;

    p_stPointA = &p_link->a_Cutpoint[k].Position;
    p_stPointB = &p_link->a_Cutpoint[k + 1].Position;
    p_stPointC = &p_link->a_Cutpoint[k + 2].Position;
    p_stNormalB = &p_link->a_Cutpoint[k + 1].Normal;
    MTH3D_M_vSubVector(&p_tempVector, p_stPointA, p_stPointB);
    xNorm = MTH3D_M_xNormVector(&p_tempVector);
    if (xNorm < 0.1)
        bRemoved = 1;
    else
    {
        xNorm = 1.0f / xNorm;
        MTH3D_M_vMulScalarVector(&p_tempVector, xNorm, &p_tempVector);
        xAngle = MTH3D_M_xDotProductVector(&p_tempVector, p_stNormalB);
        MTH3D_M_vSubVector(&p_tempVector, p_stPointC, p_stPointB);
        xNorm = MTH3D_M_xNormVector(&p_tempVector);
        if (xNorm < 0.1)
            bRemoved = 1;
        else
        {
            xNorm = 1.0f / xNorm;
            MTH3D_M_vMulScalarVector(&p_tempVector, xNorm, &p_tempVector);
            if (MTH3D_M_xDotProductVector(&p_tempVector, p_stNormalB) + xAngle >= 0.0f)
                bRemoved = 1;
            else
                bRemoved = 0;
        }
    }
    if (!bRemoved)
        return 0;
    MTH3D_M_vAddVector(p_stPointA, p_stPointA, p_stPointB);
    MTH3D_M_vMulScalarVector(p_stPointA, 0.5f, p_stPointA);
    MTH3D_M_vAddVector(&p_link->a_Cutpoint[k].Normal, &p_link->a_Cutpoint[k].Normal, &p_link->a_Cutpoint[k + 1].Normal);
    MTH3D_M_vMulScalarVector(&p_link->a_Cutpoint[k].Normal, 0.5f, &p_link->a_Cutpoint[k].Normal);
    fn_DeleteCutPoint(p_link, k + 1, k + 1);
    return 1;
}

void fn_CheckNewCutPoints(struct LinkActorType_* p_link)
{
    unsigned short n;
    unsigned short k;

    n = p_link->ui_CutPointNb;
    for (k = 0; k < n - 1; k++)
        fn_CheckNewCutPoint(p_link, k);
}

void fn_CheckDeletedCutPoints(struct LinkActorType_* p_link)
{
    unsigned short k;

    for (k = 0; k < p_link->ui_CutPointNb - 2; )
    {
        if (!fn_CheckDeletedCutPoint(p_link, k))
            k++;
    }
}

void fn_MoveCutPoint(struct LinkActorType_* p_link, unsigned short k)
{
    struct MTH3D_tdstVector_* p_stPointA;
    struct MTH3D_tdstVector_* p_stPointB;
    struct MTH3D_tdstVector_* p_stPointC;
    struct MTH3D_tdstVector_* p_stSpeedB;
    struct MTH3D_tdstVector_* p_stNormalB;
    struct MTH3D_tdstVector_ p_tempVector;
    struct MTH3D_tdstVector_ p_NewPointB;
    struct MTH3D_tdstVector_ p_stPointD;
    struct MTH3D_tdstVector_ p_stPointE;
    struct MTH3D_tdstVector_ stHalfSpeed;
    float sumAngle;
    int bMovePoint;

    p_stPointA = &p_link->a_Cutpoint[k].Position;
    p_stPointB = &p_link->a_Cutpoint[k + 1].Position;
    p_stPointC = &p_link->a_Cutpoint[k + 2].Position;
    p_stSpeedB = &p_link->a_Cutpoint[k + 1].Speed;
    p_stNormalB = &p_link->a_Cutpoint[k + 1].Normal;
    if (!MTH3D_M_bIsNullVector(p_stSpeedB))
    {
        bMovePoint = 0;
        MTH3D_M_vSubVector(&p_tempVector, p_stPointA, p_stPointB);
        MTH3D_M_vNormalizeVector(&p_tempVector, &p_tempVector);
        sumAngle = MTH3D_M_xDotProductVector(&p_tempVector, p_stSpeedB);
        MTH3D_M_vSubVector(&p_tempVector, p_stPointC, p_stPointB);
        MTH3D_M_vNormalizeVector(&p_tempVector, &p_tempVector);
        sumAngle += MTH3D_M_xDotProductVector(&p_tempVector, p_stSpeedB);
        if (sumAngle > 0.125)
        {
            MTH3D_M_vMulScalarVector(&stHalfSpeed, 0.5f, p_stSpeedB);
            MTH3D_M_vAddVector(&p_NewPointB, p_stPointB, &stHalfSpeed);
            bMovePoint = 1;
        }
        else if (sumAngle < -0.125)
        {
            MTH3D_M_vMulScalarVector(&stHalfSpeed, 0.5f, p_stSpeedB);
            MTH3D_M_vSubVector(&p_NewPointB, p_stPointB, &stHalfSpeed);
            bMovePoint = 1;
        }
        if (bMovePoint)
        {
            MTH3D_M_vSubVector(&p_tempVector, &p_NewPointB, p_stPointB);
            fn_CollisionRayCastLnKProc(p_link, p_stPointB, &p_tempVector, AI_C_ulRayCastSectors);
            if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
                MTH3D_M_vCopyVector(p_stPointB, &p_NewPointB);
        }
    }
    MTH3D_M_vSubVector(&p_tempVector, p_stPointA, p_stPointC);
    fn_CollisionRayCastLnKProc(p_link, p_stPointC, &p_tempVector, AI_C_ulRayCastSectors);
    if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
    {
        MTH3D_M_vSubVector(&p_tempVector, p_stPointA, p_stPointB);
        MTH3D_M_vAddVector(&p_tempVector, &p_tempVector, p_stPointC);
        MTH3D_M_vSubVector(&p_tempVector, &p_tempVector, p_stPointB);
        MTH3D_M_vMulScalarVector(&p_tempVector, 0.3333f, &p_tempVector);
        MTH3D_M_vAddVector(&p_NewPointB, p_stPointB, &p_tempVector);
        MTH3D_M_vCopyVector(&p_tempVector, p_stNormalB);
        MTH3D_M_vAddVector(&p_stPointD, p_stPointB, &p_tempVector);
        MTH3D_M_vSubVector(&p_stPointE, p_stPointB, &p_tempVector);
        MTH3D_M_vSubVector(&p_tempVector, &p_stPointE, &p_stPointD);
        fn_CollisionRayCastLnKProc(p_link, &p_stPointD, &p_tempVector, AI_C_ulRayCastSectors);
        if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
            MTH3D_M_vCopyVector(p_stPointB, &p_NewPointB);
    }
}

void fn_Mechanics(struct LinkActorType_ * p_link)
{
    unsigned short k;
    unsigned short n;

    n = (unsigned short)(p_link->ui_CutPointNb - 2);
    if (n > 0)
    {
        for (k = 0; k < n; k++)
        {
            fn_MoveCutPoint(p_link, k);
        }
        if (bSendStatus)
        {
            fn_NetSendEvent(p_link, LNE_CPsStatus, 0, &vNullVector, 0.0f);
        }
    }
}

struct IntersectionPoint_* fn_stSegmentDistance(struct LinkActorType_* p_link, unsigned short k, unsigned short i)
{
    static struct IntersectionPoint_ DP;
    struct MTH3D_tdstVector_* p0;
    struct MTH3D_tdstVector_* p1;
    struct MTH3D_tdstVector_* p2;
    struct MTH3D_tdstVector_* p3;
    struct MTH3D_tdstVector_ u, v, w;
    float a, b, c, d, e, f;
    float s, t, det;

    p0 = &p_link->a_Cutpoint[k].Position;
    p1 = &p_link->a_Cutpoint[k + 1].Position;
    p2 = &p_link->a_Cutpoint[i].Position;
    p3 = &p_link->a_Cutpoint[i + 1].Position;
    MTH3D_M_vSubVector(&u, p1, p0);
    MTH3D_M_vSubVector(&v, p3, p2);
    MTH3D_M_vSubVector(&w, p0, p2);
    a = MTH3D_M_xDotProductVector(&u, &u);
    b = -MTH3D_M_xDotProductVector(&u, &v);
    c = MTH3D_M_xDotProductVector(&v, &v);
    d = MTH3D_M_xDotProductVector(&u, &w);
    e = -MTH3D_M_xDotProductVector(&v, &w);
    f = MTH3D_M_xDotProductVector(&w, &w);
    det = a * c - b * b;
    if (det > 0.0f)
    {
        det = 1.0f / det;
        s = (b * e - c * d) * det;
        t = (b * d - a * e) * det;
        if (s >= 0.0f && s <= 1.0f && t >= 0.0f && t <= 1.0f)
        {
            DP.xDist = f + 2.0f * ((s * b + e) * t + s * d) + t * t * c + s * s * a;
            MTH3D_M_vMulScalarVector(&u, s, &u);
            MTH3D_M_vMulScalarVector(&v, t, &v);
            MTH3D_M_vAddVector(&u, p0, &u);
            MTH3D_M_vAddVector(&v, p2, &v);
            MTH3D_M_vAddVector(&DP.Point, &u, &v);
            MTH3D_M_vMulScalarVector(&DP.Point, 0.5f, &DP.Point);
        }
        else
            DP.xDist = -1.0f;
    }
    else
        DP.xDist = -1.0f;
    return &DP;
}

int fn_DeleteLoops(struct LinkActorType_* p_link)
{
    static struct MTH3D_tdstVector_ stLastSegment;
    static struct MTH3D_tdstVector_ stFirstSegment;
    unsigned short nb;
    int bLoop;
    unsigned short i;
    short temp16;
    short k;
    struct IntersectionPoint_* Ipoint;

    i = 0;
    bLoop = 0;
    Ipoint = NULL;
    nb = p_link->ui_CutPointNb;
    if (nb > 3)
    {
        k = -1;
        while (!bLoop && k < nb - 2)
        {
            k++;
            for (i = 0; i < nb - 2; i++)
            {
                if (k != i && k != i - 1 && k != i + 1)
                {
                    Ipoint = fn_stSegmentDistance(p_link, k, i);
                    if (Ipoint->xDist >= 0.0f && Ipoint->xDist < p_link->xRay)
                    {
                        bLoop = 1;
                        break;
                    }
                }
            }
        }
        if (bLoop)
        {
            if (i < k)
            {
                temp16 = i;
                i = k;
                k = temp16;
            }
            MTH3D_M_vSubVector(&stFirstSegment, &p_link->a_Cutpoint[k + 1].Position, &p_link->a_Cutpoint[k].Position);
            MTH3D_M_vSubVector(&stLastSegment, &p_link->a_Cutpoint[i].Position, &p_link->a_Cutpoint[i + 1].Position);
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k + 1].Position, &Ipoint->Point);
            MTH3D_M_vAddVector(&p_link->a_Cutpoint[k + 1].Normal, &p_link->a_Cutpoint[k + 1].Normal, &p_link->a_Cutpoint[i].Normal);
            MTH3D_M_vMulScalarVector(&p_link->a_Cutpoint[k + 1].Normal, 0.5f, &p_link->a_Cutpoint[k + 1].Normal);
            MTH3D_M_vMulScalarVector(&p_link->a_Cutpoint[k + 1].Speed, 0.3f, &p_link->a_Cutpoint[k + 1].Normal);
            fn_DeleteCutPoint(p_link, k + 2, i);
            AGO_vAddParticle(LNK_C_ulImpactAgo, &Ipoint->Point, &Ipoint->Point, LNK_g_a3_hVisualMaterial[p_link->ui_Material], 4.0f);
        }
    }
    return bLoop;
}

void fn_SavePrevPositions(struct LinkActorType_* p_link)
{
    unsigned short n;
    unsigned short k;

    n = p_link->ui_CutPointNb;
    for (k = 0; k < n; k++)     /* FIX(BUGS.md#88) */
        MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k].prevPosition, &p_link->a_Cutpoint[k].Position);
}

unsigned char fn_Launch(struct LinkActorType_* p_link)
{
    MTH_tdxReal xNorm;
    struct MTH3D_tdstVector_ stDiff;
    MTH_tdxReal xScale;

    xScale = (float)(p_link->ulCurrentTime - p_link->ulPrevFrameTime);
    if (xScale > 0.0f)
        xScale = xScale * p_link->xLaunchSpeed * 0.001f;
    else
        xScale = 1.0f;
    MTH3D_M_vSubVector(&stDiff, &p_link->a_Cutpoint[1].Position, &p_link->a_Cutpoint[2].Position);
    fn_CollisionRayCastLnKProc(p_link, &p_link->a_Cutpoint[0].Position, &stDiff, AI_C_ulRayCastSectors);
    if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
    {
        if (!MTH3D_M_bIsNullVector(&stDiff))
        {
            MTH3D_M_vNormalizeVector(&stDiff, &stDiff);
            MTH3D_M_vMulScalarVector(&stDiff, xScale, &stDiff);
            MTH3D_M_vAddVector(&p_link->a_Cutpoint[2].Position, &p_link->a_Cutpoint[2].Position, &stDiff);
            MTH3D_M_vSubVector(&stDiff, &p_link->a_Cutpoint[1].Position, &p_link->a_Cutpoint[2].Position);
            xNorm = MTH3D_M_xNormVector(&stDiff);
            return (xNorm < xScale) ? LL_Arrived : LL_OnItsWay;
        }
        return LL_Arrived;
    }
    else
    {
        AGO_vAddParticle(LNK_C_ulImpactAgo, &g_stCollideResultPoint, &g_stCollideResultPoint, LNK_g_a3_hVisualMaterial[p_link->ui_Material], 8.0f);
        return LL_Hit;
    }
}

int fn_CrunchLink(struct LinkActorType_* p_link)
{
    MTH_tdxReal xScale;
    unsigned char cp;
    unsigned char k;
    MTH_tdxReal xTempLength;
    MTH_tdxReal xCurrentLength = 0.0f;
    struct MTH3D_tdstVector_ stSegment;

    cp = p_link->ui_CutPointNb;
    xScale = (float)(p_link->ulCurrentTime - p_link->ulPrevFrameTime);
    if (xScale > 0.0f)
        xScale = xScale * p_link->xLaunchSpeed * 0.001f;
    else
        xScale = 1.0f;
    MTH3D_M_vNullVector(&stSegment);
    if (cp > 1)
    {
        xTempLength = fn_xGetLinkLength(p_link, 0, (unsigned char)(cp - 1)) - xScale;
        for (k = 0; k < cp - 1 && xCurrentLength < xTempLength; k++)
        {
            MTH3D_M_vSubVector(&stSegment, &p_link->a_Cutpoint[k + 1].Position, &p_link->a_Cutpoint[k].Position);
            xCurrentLength += MTH3D_M_xNormVector(&stSegment);
        }
        cp = k + 1;
        p_link->ui_CutPointNb = cp;
        xScale = MTH3D_M_xNormVector(&stSegment);
        if (xScale > 0.0f)
        {
            xScale = (xTempLength - (xCurrentLength - MTH3D_M_xNormVector(&stSegment))) / xScale;
            MTH3D_M_vMulScalarVector(&stSegment, xScale, &stSegment);
            MTH3D_M_vAddVector(&p_link->a_Cutpoint[cp - 1].Position, &stSegment, &p_link->a_Cutpoint[cp - 2].Position);
        }
        return 0;
    }
    return 1;
}

struct tdstNodeInterpret_* LNK_fn_p_SetLag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    return p_stTree;
}

struct tdstNodeInterpret_* LNK_fn_SetSendDataRate(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct LinkActorType_* p_link;
    struct tdstGetSetParam_ stValue;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    if (p_link) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        if (stValue.uDummy.uParam.ucValue > 0) {
            p_link->ulSendDataPeriod = 1000 / stValue.uDummy.uParam.ucValue;
        } else {
            p_link->ulSendDataPeriod = LNK_C_ulSendDataPeriod;
        }
    }
    return p_stTree;
}

struct tdstNodeInterpret_* LNK_fn_SetSendStatusPeriod(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct LinkActorType_* p_link;
    struct tdstGetSetParam_ stValue;
    unsigned int k;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    if (p_link) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        k = stValue.uDummy.uParam.ulValue;
        if (k > 0) {
            p_link->ulSendStatusPeriod = k;
        } else {
            p_link->ulSendStatusPeriod = LNK_C_ulSendStatusPeriod;
        }
    }
    return p_stTree;
}

void fn_NetMechanics(struct LinkActorType_ * p_link)
{
    fn_Mechanics(p_link);
}

void fn_NetReceiveEvents(struct LinkActorType_* p_link)
{
    int i;
    int k;
    unsigned short cp;
    unsigned short iAnotherLinkEventIndex;

    iAnotherLinkEventIndex = LNK_C_uwNetBufferSize;
    p_link->ui_BCPTimeRead++;
    fn_NetMechanics(p_link);
    if (!p_link->uiLag)
    {
        p_link->ulLastSendDataTime = p_link->ulCurrentTime;
        while (p_link->ui_BCPTimeRead >= a_NetBuffer[ui_BCPindexRead].Time)
        {
            if (p_link->iLinkID == a_NetBuffer[ui_BCPindexRead].iLinkID)
            {
                switch (a_NetBuffer[ui_BCPindexRead].Event)
                {
                case LNE_CreateCP:
                    k = a_NetBuffer[ui_BCPindexRead].iValue;
                    cp = p_link->ui_CutPointNb;
                    if (cp > 0)
                    {
                        for (i = cp - 1; i >= k; i--)
                            p_link->a_Cutpoint[i + 1] = p_link->a_Cutpoint[i];
                    }
                    MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k].Position, &a_NetBuffer[ui_BCPindexRead].vValue);
                    MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k].prevPosition, &p_link->a_Cutpoint[k].Position);
                    p_link->ui_CutPointNb++;
                    break;
                case LNE_SetCPNormal:
                    k = a_NetBuffer[ui_BCPindexRead].iValue;
                    MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k].Normal, &a_NetBuffer[ui_BCPindexRead].vValue);
                    break;
                case LNE_CPsStatus:
                    p_link->ui_CutPointNb = a_NetBuffer[ui_BCPindexRead].iValue;
                    p_link->xEnergy = a_NetBuffer[ui_BCPindexRead].fValue;
                    break;
                case LNE_SetCPSpeed:
                    k = a_NetBuffer[ui_BCPindexRead].iValue;
                    MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k].Speed, &a_NetBuffer[ui_BCPindexRead].vValue);
                    break;
                case LNE_DeleteCP:
                    k = a_NetBuffer[ui_BCPindexRead].iValue;
                    p_link->ui_CutPointNb--;
                    cp = p_link->ui_CutPointNb;
                    for (; k < cp; k++)
                        p_link->a_Cutpoint[k] = p_link->a_Cutpoint[k + 1];
                    break;
                case LNE_MoveCP:
                    k = a_NetBuffer[ui_BCPindexRead].iValue;
                    MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k].Position, &a_NetBuffer[ui_BCPindexRead].vValue);
                    break;
                case LNE_SetEnergy:
                    p_link->xEnergy = a_NetBuffer[ui_BCPindexRead].fValue;
                    break;
                case LNE_Kill:
                    fn_SetState(p_link, LS_Sleep, 1);
                    break;
                }
                a_NetBuffer[ui_BCPindexRead].iLinkID = -1;
            }
            else
            {
                if (iAnotherLinkEventIndex == LNK_C_uwNetBufferSize && a_NetBuffer[ui_BCPindexRead].iLinkID >= 0)
                    iAnotherLinkEventIndex = ui_BCPindexRead;
            }
            ui_BCPindexRead = (ui_BCPindexRead + 1) % LNK_C_uwNetBufferSize;
        }
        if (iAnotherLinkEventIndex != LNK_C_uwNetBufferSize)
            ui_BCPindexRead = iAnotherLinkEventIndex;
    }
}

void fn_NetSendEvent(struct LinkActorType_* p_link, enum LinkNetEventType_ LNEvent, unsigned char iV, struct MTH3D_tdstVector_* vV, float fV)
{
    unsigned char k;

    if (p_link->bIsGhost) {
        return;
    }
    if (!bSendData) {
        if (!bSendStatus && LNEvent != LNE_Kill && LNEvent != LNE_CreateCP && LNEvent != LNE_DeleteCP) {
            return;
        }
    }
    bSendData = 1;
    if (LNEvent != LNE_CPsStatus) {
        a_NetBuffer[ui_BCPindexWrite].iLinkID = p_link->iLinkID;
        a_NetBuffer[ui_BCPindexWrite].Event = LNEvent;
        a_NetBuffer[ui_BCPindexWrite].Time = p_link->ui_BCPTimeWrite;
        a_NetBuffer[ui_BCPindexWrite].iValue = iV;
        if (LNEvent == LNE_SetEnergy) {
            a_NetBuffer[ui_BCPindexWrite].fValue = fV;
        } else {
            MTH3D_M_vCopyVector(&a_NetBuffer[ui_BCPindexWrite].vValue, vV);
        }
        ui_BCPindexWrite = (ui_BCPindexWrite + 1) % LNK_C_uwNetBufferSize;
        a_NetBuffer[ui_BCPindexWrite].Time = LNK_C_lNoEvent;
    } else {
        a_NetBuffer[ui_BCPindexWrite].iLinkID = p_link->iLinkID;
        a_NetBuffer[ui_BCPindexWrite].Event = LNEvent;
        a_NetBuffer[ui_BCPindexWrite].Time = p_link->ui_BCPTimeWrite;
        a_NetBuffer[ui_BCPindexWrite].iValue = p_link->ui_CutPointNb;
        a_NetBuffer[ui_BCPindexWrite].fValue = p_link->xEnergy;
        ui_BCPindexWrite = (ui_BCPindexWrite + 1) % LNK_C_uwNetBufferSize;
        for (k = (unsigned char)bSendData; k < p_link->ui_CutPointNb - 1; k++) {
            a_NetBuffer[ui_BCPindexWrite].iLinkID = p_link->iLinkID;
            a_NetBuffer[ui_BCPindexWrite].Event = LNE_MoveCP;
            a_NetBuffer[ui_BCPindexWrite].Time = p_link->ui_BCPTimeWrite;
            a_NetBuffer[ui_BCPindexWrite].iValue = k;
            MTH3D_M_vCopyVector(&a_NetBuffer[ui_BCPindexWrite].vValue, &p_link->a_Cutpoint[k].Position);
            ui_BCPindexWrite = (ui_BCPindexWrite + 1) % LNK_C_uwNetBufferSize;
            a_NetBuffer[ui_BCPindexWrite].iLinkID = p_link->iLinkID;
            a_NetBuffer[ui_BCPindexWrite].Event = LNE_SetCPNormal;
            a_NetBuffer[ui_BCPindexWrite].Time = p_link->ui_BCPTimeWrite;
            a_NetBuffer[ui_BCPindexWrite].iValue = k;
            MTH3D_M_vCopyVector(&a_NetBuffer[ui_BCPindexWrite].vValue, &p_link->a_Cutpoint[k].Normal);
            ui_BCPindexWrite = (ui_BCPindexWrite + 1) % LNK_C_uwNetBufferSize;
            a_NetBuffer[ui_BCPindexWrite].iLinkID = p_link->iLinkID;
            a_NetBuffer[ui_BCPindexWrite].Event = LNE_SetCPSpeed;
            a_NetBuffer[ui_BCPindexWrite].Time = p_link->ui_BCPTimeWrite;
            a_NetBuffer[ui_BCPindexWrite].iValue = k;
            MTH3D_M_vCopyVector(&a_NetBuffer[ui_BCPindexWrite].vValue, &p_link->a_Cutpoint[k].Speed);
            ui_BCPindexWrite = (ui_BCPindexWrite + 1) % LNK_C_uwNetBufferSize;
        }
        a_NetBuffer[ui_BCPindexWrite].Time = LNK_C_lNoEvent;
    }
}

struct HIE_tdstSuperObject_* fn_p_Fisher2Fish(struct HIE_tdstSuperObject_* p_Fisher)
{
    unsigned char k;

    if (p_Fisher) {
        for (k = 0; k < LNK_C_ucMaxLinks; k++) {
            if (linkStructure[k].p_RefFisher == p_Fisher && linkStructure[k].iLinkID >= 0) {
                return linkStructure[k].p_RefFish;
            }
        }
    }
    return 0;
}

int fn_IsInCircle(struct LinkActorType_* p_link)
{
    struct HIE_tdstSuperObject_* p_Fisher;
    struct HIE_tdstSuperObject_* p_Fish;

    p_Fisher = p_link->p_RefFisher;
    p_Fish = fn_p_Fisher2Fish(p_Fisher);
    while (p_Fish && p_Fish != p_Fisher)
        p_Fish = fn_p_Fisher2Fish(p_Fish);
    return p_Fish != NULL;
}

void fn_DisplaySegment(struct LinkActorType_* p_link, unsigned short a, unsigned short b)
{
    MTH_tdxReal xParam;

    if (agoType == LNK_C_ulLinkAgo)
    {
        struct MTH3D_tdstVector_ vGap;

        MTH3D_M_vSubVector(&vGap, &p_link->a_Cutpoint[b].Position, &p_link->a_Cutpoint[a].Position);
        xParam = (float)floor((float)((float)(MTH3D_M_xNormVector(&vGap) * (1.0 / 1.5)) + 0.1));
    }
    else
        xParam = agoXParam;
    if (!p_link->bIsGhost && p_link->p_GhostLinkSPO)
        AGO_vAddParticle(LNK_C_ulOwnLinkAgo, &p_link->a_Cutpoint[a].Position, &p_link->a_Cutpoint[b].Position, LNK_g_a3_hVisualMaterial[p_link->bIsGhost ? 0 : 1], xParam);
    else
        AGO_vAddParticle(agoType, &p_link->a_Cutpoint[a].Position, &p_link->a_Cutpoint[b].Position, LNK_g_a3_hVisualMaterial[p_link->bIsGhost ? 0 : 1], xParam);
}

void fn_DisplayLink(struct LinkActorType_* p_link, int displayMode)
{
    unsigned short k;
    unsigned short cp;

    cp = p_link->ui_CutPointNb;
    if (displayMode == DM_Launch)
        fn_DisplaySegment(p_link, 0, 2);     /* its point on the way is the third */
    else
        for (k = 0; k < cp - 1; k++)
            fn_DisplaySegment(p_link, k, k + 1);
}
