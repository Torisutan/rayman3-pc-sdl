#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "AI.h"
#include "GAM.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"
#include "SND.h"
#include "SND/Inc/sndspace.h"

#include "SPO.h"


int fn_bGetRollOffOfObject(SND_tdxObjectId s32_ObjectId, struct _RollOffParam* pst_RollOff);

int g_lSoundObjectTypeAnim = -1;
int g_lSoundObjectTypeVoice = -1;
int g_lSoundObjectTypeMenu = -1;
int g_lSoundObjectTypeMusic = -1;
int g_lSoundObjectTypeAmbiance = -1;
int g_lSoundVolumeLineVoices = -1;
int g_lSoundVolumeLineSound = -1;
int g_lSoundVolumeLineMusic = -1;
int g_lSoundVolumeLineAmbiance = -1;
int g_lSoundVolumeLineMenu = -1;
struct _SND_tdstBlockEvent *ga_pstBlockEventSlotMemory[10];

static __inline HIE_tdxHandleToSuperObject fn_hGetActorInline(SND_tdxObjectId s32_ObjectId)
{
    HIE_tdxHandleToSuperObject h_Object;
    HIE_tdxHandleToSuperObject h_Answer;

    h_Answer = NULL;
    if (s32_ObjectId != 0 && s32_ObjectId != -1)
    {
        for (h_Object = (struct HIE_tdstSuperObject_*)s32_ObjectId; h_Object != NULL; h_Object = h_Object->hFatherDyn)
        {
            if (h_Object->ulTypeOfLinkedObject == HIE_C_ulActor)
            {
                h_Answer = h_Object;
                break;
            }
        }
    }
    return h_Answer;
}

unsigned char fn_u8RetObjectReverbNull(SND_tdxObjectId s32_ObjectId)
{
    return 0;
}

long fn_s32RetObjectSwitchNull(SND_tdxObjectId s32_ObjectId, long s32_InfoId)
{
    return 0;
}

long fn_bRetObjectLinkNull(SND_tdxObjectId s32_ObjectId, long s32_MicroId)
{
    return 1;
}

void fn_s32ObjectTypeAnimationExtraCoef(SND_tdxObjectId s32_ObjectId, union _SND_tduRefEvt u_RefEvt, long* pr_Pitch, long* pr_Pan, long* pr_Vol)
{
    struct DNM_stDynamics *p_stDynamics;
    struct MTH3D_tdstVector_ stVertex;
    SndReal rTmpPitch, rTmpVol, rTmpPan;

    if (((struct HIE_tdstSuperObject_ *)s32_ObjectId)->ulTypeOfLinkedObject != HIE_C_ulActor)
    {
        HIE_tdxHandleToSuperObject hFather = ((struct HIE_tdstSuperObject_ *)s32_ObjectId)->hFatherDyn;

        while (hFather && hFather->ulTypeOfLinkedObject != HIE_C_ulActor)
            hFather = hFather->hFatherDyn;
        s32_ObjectId = (SND_tdxObjectId)hFather;
        if (!s32_ObjectId)
        {
            *pr_Pitch = 0;
            *pr_Pan = 0;
            *pr_Vol = 0;
            return;
        }
    }

    rTmpPitch = C_SNDREAL_0;
    for (; pr_Pitch && rTmpPitch == C_SNDREAL_0;)
    {
        if (!M_GetMSHandle((struct HIE_tdstSuperObject_ *)s32_ObjectId, Dynam))
        {
            *pr_Pitch = C_SNDREAL_0;
            break;
        }
        if ((p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle((struct HIE_tdstSuperObject_ *)s32_ObjectId, Dynam))) == NULL)
        {
            *pr_Pitch = C_SNDREAL_0;
            break;
        }

        MTH3D_M_vCopyVector(&stVertex, DNM_M_pDynamicsGetPreviousSpeed(p_stDynamics));

        rTmpPitch = M_Fixed1616ToRealSnd(MTH_M_xRealToFixed16_16(MTH3D_M_xNormVector(&stVertex)));

        if (rTmpPitch > M_DoubleToRealSnd(200.0))
            rTmpPitch = M_DoubleToRealSnd(200.0);
        else
            if (rTmpPitch < M_DoubleToRealSnd(0.1))
                rTmpPitch = M_DoubleToRealSnd(0.1);
        *pr_Pitch = rTmpPitch >> 7;
    }

    rTmpVol = C_SNDREAL_0;
    for (; pr_Vol && rTmpVol == C_SNDREAL_0;)
    {

        rTmpVol = C_SNDREAL_1;

        if (rTmpVol > M_DoubleToRealSnd(127.0))
            rTmpVol = M_DoubleToRealSnd(127.0);
        else
            if (rTmpVol < C_SNDREAL_0)
                break;
        *pr_Vol = rTmpVol;
    }

    rTmpPan = C_SNDREAL_0;
    for (; pr_Pan && rTmpPan == C_SNDREAL_0;)
    {

        rTmpPan = C_SNDREAL_1;

        if (rTmpPan > M_DoubleToRealSnd(127.0))
            rTmpPan = M_DoubleToRealSnd(127.0);
        else
            if (rTmpPan < C_SNDREAL_0)
                break;
        *pr_Pan = rTmpPan;
    }
}

long fn_s32ObjectTypeAnimationSwitch(SND_tdxObjectId s32_ObjectId, long s32_InfoId)
{
    int s32_Answer;
    HIE_tdxHandleToSuperObject h_Micro;
    struct DNM_stDynamics *pst_Dynamics;
    struct DNM_stReport *pst_Report;
    struct DNM_stObstacle *pst_Obstacle;
    unsigned long u32_State;
    MS_tdxHandleToMSSound h_Sound;
    MS_tdxHandleToDynam h_Dynam;

    s32_Answer = 0;

    if (s32_InfoId != -1 && fn_hGetSuperObjectActorHandle(s32_ObjectId))
    {
        if ((h_Sound = M_GetMSHandle(((struct HIE_tdstSuperObject_ *)s32_ObjectId), MSSound)) != NULL)
        {
            h_Micro = fn_hMSSoundGetMechaCharacter(h_Sound);
            if (h_Micro)
                s32_ObjectId = (SND_tdxObjectId)h_Micro;
        }
        if ((h_Dynam = M_GetMSHandle(((struct HIE_tdstSuperObject_ *)s32_ObjectId), Dynam)) != NULL)
        {
            pst_Dynamics = fn_p_stDynamGetDynamics(h_Dynam);
            if (pst_Dynamics)
            {
                switch (s32_InfoId)
                {
                case 1:
                    pst_Report = pst_Dynamics->m_tdstDynamicsBaseBlock.m_pstReport;
                    if (pst_Report)
                    {
                        u32_State = pst_Report->m_ulCurrSurfaceState;
                        if (u32_State & C_WOT_ulGround)
                            pst_Obstacle = &pst_Report->m_stGround;
                        else if (u32_State & C_WOT_ulCeiling)
                            pst_Obstacle = &pst_Report->m_stCeil;
                        else if (u32_State & C_WOT_ulWall)
                            pst_Obstacle = &pst_Report->m_stWall;
                        else
                            pst_Obstacle = NULL;
                        if (pst_Obstacle && pst_Obstacle->hCollidedMaterial)
                        {
                            int s32_Mat = GMT_fn_hGetSoundMaterial(pst_Obstacle->hCollidedMaterial);
                            if (s32_Mat >= 0)
                                s32_Answer = s32_Mat;
                        }
                    }
                    break;
                }
            }
        }
    }
    return s32_Answer;
}

HIE_tdxHandleToSuperObject fn_hGetSuperObjectActorHandle(SND_tdxObjectId s32_ObjectId)
{
    HIE_tdxHandleToSuperObject h_Object;
    HIE_tdxHandleToSuperObject h_Answer;

    h_Answer = NULL;
    if (s32_ObjectId != 0 && s32_ObjectId != -1)
    {
        for (h_Object = (struct HIE_tdstSuperObject_*)s32_ObjectId; h_Object != NULL; h_Object = h_Object->hFatherDyn)
        {
            if (h_Object->ulTypeOfLinkedObject == HIE_C_ulActor)
            {
                h_Answer = h_Object;
                break;
            }
        }
    }
    return h_Answer;
}

long fn_bObjectTypeAnimationLink(SND_tdxObjectId objet, long micro)
{
    HIE_tdxHandleToSuperObject hMicroSector;
    HIE_tdxHandleToSuperObject hMainActor;
    HIE_tdxHandleToSuperObject hObjectSector;
    MC_tdxHandleToMainCharacterNode hMCN;
    SECT_tdxHandleOfElementLstSoundInteraction hSoundList;
    unsigned long ulI;

    if (((struct HIE_tdstSuperObject_ *)objet)->ulTypeOfLinkedObject != HIE_C_ulActor)
    {
        HIE_tdxHandleToSuperObject hFather = ((struct HIE_tdstSuperObject_ *)objet)->hFatherDyn;

        while (hFather && hFather->ulTypeOfLinkedObject != HIE_C_ulActor)
            hFather = hFather->hFatherDyn;
        objet = (SND_tdxObjectId)hFather;
        if (!objet)
            return 1;
    }
    if (M_GetMSHandle(((struct HIE_tdstSuperObject_ *)objet), SectInfo))
    {
        hMicroSector = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(((struct HIE_tdstSuperObject_ *)objet), SectInfo));
        hMainActor = fn_h_StandardGameGetSuperObject(fn_hReturnHandleMicroFromIndex(micro)->h_StandardGame);
        hMCN = MC_fn_hGetFirstMainCharNode();
        while (hMCN)
        {
            if (((struct HIE_tdstSuperObject_ *)objet) == MC_fn_hGetCharacterInMainCharacterNode(hMCN))
                return 1;
            hMCN = MC_fn_hGetNextMainCharNode(hMCN);
        }
        hObjectSector = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hMainActor, SectInfo));
        if (hMicroSector == hObjectSector)
            return 1;
        SECT_M_ForEachSoundNodeInSoundInteractionList(hObjectSector, hSoundList, ulI)
        {
            if (hSoundList->hPointerOfSectorSO == hMicroSector)
                return hSoundList->lVolume != 0;
        }
    }
    return 1;
}

int fn_bObjectTypeVoiceInfo(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, char* pch_String, int s32_Size)
{
    HIE_tdxHandleToSuperObject h_Actor;
    struct tdstEngineObject_* pst_Character;
    char* pch_StringToCat;
    int b_Answer;

    b_Answer = 0;
    if (s32_ObjectId != -1)
    {
        h_Actor = fn_hGetSuperObjectActorHandle(s32_ObjectId);
        if (h_Actor != NULL)
        {
            pst_Character = h_Actor->hLinkedObject.p_stCharacter;
            if (strncpy(pch_String, "Lips:", s32_Size) != 0)
            {
                if (((struct HIE_tdstSuperObject_*)s32_ObjectId)->ulTypeOfLinkedObject == HIE_C_ulActor)
                {
                    pch_StringToCat = "Always";
                    if (!fn_ucIsAnAlwaysObject(pst_Character))
                        pch_StringToCat = "";
                    b_Answer = strncat(pch_String, pch_StringToCat, s32_Size - strlen(pch_String)) != 0;
                }
            }
        }
    }
    else
        b_Answer = strncpy(pch_String, "Ghost Object", s32_Size) != 0;
    return b_Answer;
}

int GAM_fn_bInitSoundTypes(void)
{
    struct _tdstAllRetObjectSound st_IObjectTypeAnimation = {
        fn_s32ObjectTypeAnimationX,
        fn_s32ObjectTypeAnimationY,
        fn_s32ObjectTypeAnimationZ,
        fn_s32ObjectTypeAnimationVX,
        fn_s32ObjectTypeAnimationVY,
        fn_s32ObjectTypeAnimationVZ,
        fn_u8RetObjectReverbNull,
        fn_s32ObjectTypeAnimationExtraCoef,
        fn_s32ObjectTypeAnimationSwitch,
        fn_bObjectTypeAnimationLink,
        fn_bObjectTypeAnimationPosition,
        fn_bObjectTypeAnimationVelocity,
        fn_bObjectTypeAnimationLinkBis,
        fn_bObjectTypeAnimationRollOff,
        fn_bObjectTypeAnimationInfo
    };
    struct _tdstAllRetObjectSound st_IObjectTypeVoice = {
        fn_s32ObjectTypeAnimationX,
        fn_s32ObjectTypeAnimationY,
        fn_s32ObjectTypeAnimationZ,
        fn_s32ObjectTypeAnimationVX,
        fn_s32ObjectTypeAnimationVY,
        fn_s32ObjectTypeAnimationVZ,
        fn_u8RetObjectReverbNull,
        fn_s32ObjectTypeAnimationExtraCoef,
        fn_s32ObjectTypeAnimationSwitch,
        fn_bObjectTypeAnimationLink,
        fn_bObjectTypeAnimationPosition,
        fn_bObjectTypeAnimationVelocity,
        fn_bObjectTypeAnimationLinkBis,
        fn_bObjectTypeAnimationRollOff,
        fn_bObjectTypeVoiceInfo
    };
    struct _tdstAllRetObjectSound st_IObjectTypeMusic = {
        fn_s32RetObjectCoordinateNull,
        fn_s32RetObjectCoordinateNull,
        fn_s32RetObjectCoordinateNull,
        fn_s32RetObjectCoordinateNull,
        fn_s32RetObjectCoordinateNull,
        fn_s32RetObjectCoordinateNull,
        fn_u8RetObjectReverbNull,
        fn_vRetObjectExtraCoefNull,
        fn_s32RetObjectSwitchNull,
        fn_bRetObjectLinkNull,
        fn_bObjectPositionNull,
        fn_bObjectPositionNull,
        fn_bRetObjectLinkBisNull,
        fn_bRetObjectRollOffNull,
        fn_bObjectTypeMusicInfo
    };
    struct _tdstAllRetObjectSound st_IObjectTypeAmbiance = {
        fn_s32RetObjectCoordinateNull,
        fn_s32RetObjectCoordinateNull,
        fn_s32RetObjectCoordinateNull,
        fn_s32RetObjectCoordinateNull,
        fn_s32RetObjectCoordinateNull,
        fn_s32RetObjectCoordinateNull,
        fn_u8RetObjectReverbNull,
        fn_vRetObjectExtraCoefNull,
        fn_s32RetObjectSwitchNull,
        fn_bRetObjectLinkNull,
        fn_bObjectPositionNull,
        fn_bObjectPositionNull,
        fn_bRetObjectLinkBisNull,
        fn_bRetObjectRollOffNull,
        fn_bObjectTypeAmbianceInfo
    };

    g_lSoundVolumeLineSound = SND_fn_s32AddVolumeLineSound();
    g_lSoundObjectTypeAnim = SND_fn_lAddObjectTypeSound2(&st_IObjectTypeAnimation, g_lSoundVolumeLineSound);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineSound, 0x7F);

    g_lSoundVolumeLineVoices = SND_fn_s32AddVolumeLineSound();
    g_lSoundObjectTypeVoice = SND_fn_lAddObjectTypeSound2(&st_IObjectTypeVoice, g_lSoundVolumeLineVoices);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineVoices, 0x7F);

    g_lSoundVolumeLineMusic = SND_fn_s32AddVolumeLineSound();
    g_lSoundObjectTypeMusic = SND_fn_lAddObjectTypeSound2(&st_IObjectTypeMusic, g_lSoundVolumeLineMusic);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineMusic, 0x7F);

    g_lSoundVolumeLineMenu = SND_fn_s32AddVolumeLineSound();
    g_lSoundObjectTypeMenu = SND_fn_lAddObjectTypeSound2(&st_IObjectTypeMusic, g_lSoundVolumeLineMenu);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineMenu, 0x7F);

    g_lSoundVolumeLineAmbiance = SND_fn_s32AddVolumeLineSound();
    g_lSoundObjectTypeAmbiance = SND_fn_lAddObjectTypeSound2(&st_IObjectTypeAmbiance, g_lSoundVolumeLineAmbiance);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineAmbiance, 0x7F);

    memset(ga_pstBlockEventSlotMemory, 0, sizeof(ga_pstBlockEventSlotMemory));
    return 1;
}

void fn_vRetObjectExtraCoefNull(SND_tdxObjectId s32_ObjectId, union _SND_tduRefEvt u_Unused, long* pr_Pitch, long* pr_Pan, long* pr_Vol)
{
    if (pr_Pitch != NULL)
        *pr_Pitch = 0x10000;
    if (pr_Pan != NULL)
        *pr_Pan = 0x400000;
    if (pr_Vol != NULL)
        *pr_Vol = 0x400000;
}

int fn_bRetObjectRollOffNull(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, struct _RollOffParam* pst_RollOff)
{
    int b_Answer = 0;
    if (pst_RollOff != NULL)
    {
        pst_RollOff->rDistBackGround = 0;
        pst_RollOff->rDistSatur = 0;
        b_Answer = 1;
    }
    return b_Answer;
}

int fn_bObjectTypeAnimationPosition(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, struct _stVector* pst_Vector)
{
    struct MTH3D_tdstVector_ st_Vertex;
    HIE_tdxHandleToSuperObject h_Object;
    HIE_tdxHandleToSuperObject h_Channel;
    int b_Answer = 0;

    if (pst_Vector != NULL)
    {
        h_Object = fn_hGetSuperObjectActorHandle(s32_ObjectId);
        if (h_Object != NULL)
        {
            h_Channel = fn_hGetSuperObjectActorHandle(s32_ChannelId);
            if (h_Channel != NULL)
                h_Object = h_Channel;
            if (h_Object->hGlobalMatrix != NULL)
            {
                MTH3D_M_vCopyVector(&st_Vertex, (struct MTH3D_tdstVector_ *)&h_Object->hGlobalMatrix->stTransformMatrix.stCol_3);
                pst_Vector->f32x = st_Vertex.xX;
                pst_Vector->f32y = st_Vertex.xY;
                pst_Vector->f32z = st_Vertex.xZ;
                b_Answer = 1;
            }
        }
    }
    return b_Answer;
}

int fn_bObjectTypeAnimationVelocity(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, struct _stVector* pst_Vector)
{
    struct MTH3D_tdstVector_ st_Vertex;
    HIE_tdxHandleToSuperObject h_Object;
    HIE_tdxHandleToSuperObject h_Channel;
    struct DNM_stDynamics* pst_Dynamics;
    MS_tdxHandleToDynam h_Dynamic;
    int b_Answer = 0;

    if (pst_Vector != NULL)
    {
        h_Object = fn_hGetSuperObjectActorHandle(s32_ObjectId);
        if (h_Object != NULL)
        {
            h_Channel = fn_hGetSuperObjectActorHandle(s32_ChannelId);
            if (h_Channel != NULL)
                h_Object = h_Channel;
            h_Dynamic = M_GetMSHandle(h_Object, Dynam);
            if (h_Dynamic != NULL)
            {
                pst_Dynamics = fn_p_stDynamGetDynamics(h_Dynamic);
                if (pst_Dynamics != NULL)
                {
                    MTH3D_M_vCopyVector(&st_Vertex, &pst_Dynamics->m_tdstDynamicsBaseBlock.m_stPreviousSpeed);
                    pst_Vector->f32x = st_Vertex.xX;
                    pst_Vector->f32y = st_Vertex.xY;
                    pst_Vector->f32z = st_Vertex.xZ;
                    b_Answer = 1;
                }
            }
        }
    }
    return b_Answer;
}

long fn_s32ObjectTypeAnimationX(SND_tdxObjectId s32_ObjectId)
{
    struct _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32x = 0.0f;
    fn_bObjectTypeAnimationPosition(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32x * 65536.0f;
    return s32_Answer;
}

long fn_s32ObjectTypeAnimationY(SND_tdxObjectId s32_ObjectId)
{
    struct _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32y = 0.0f;
    fn_bObjectTypeAnimationPosition(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32y * 65536.0f;
    return s32_Answer;
}

long fn_s32ObjectTypeAnimationZ(SND_tdxObjectId s32_ObjectId)
{
    struct _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32z = 0.0f;
    fn_bObjectTypeAnimationPosition(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32z * 65536.0f;
    return s32_Answer;
}

long fn_s32ObjectTypeAnimationVX(SND_tdxObjectId s32_ObjectId)
{
    struct _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32x = 0.0f;
    fn_bObjectTypeAnimationVelocity(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32x * 65536.0f;
    return s32_Answer;
}

long fn_s32ObjectTypeAnimationVY(SND_tdxObjectId s32_ObjectId)
{
    struct _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32y = 0.0f;
    fn_bObjectTypeAnimationVelocity(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32y * 65536.0f;
    return s32_Answer;
}

long fn_s32ObjectTypeAnimationVZ(SND_tdxObjectId s32_ObjectId)
{
    struct _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32z = 0.0f;
    fn_bObjectTypeAnimationVelocity(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32z * 65536.0f;
    return s32_Answer;
}

int fn_bObjectTypeAnimationLinkBis(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, int s32_MicroId)
{
    return fn_bObjectTypeAnimationLink(s32_ObjectId, s32_MicroId);
}

int fn_bObjectTypeAnimationRollOff(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, struct _RollOffParam* pst_RollOff)
{
    return fn_bGetRollOffOfObject(s32_ObjectId, pst_RollOff);
}

int fn_bGetRollOffOfObject(SND_tdxObjectId s32_ObjectId, struct _RollOffParam* pst_RollOff)
{
    HIE_tdxHandleToSuperObject h_Object;
    MS_tdxHandleToMSSound h_MSSound;
    int b_Answer = 0;

    h_Object = fn_hGetSuperObjectActorHandle(s32_ObjectId);
    if (h_Object != NULL)
    {
        h_MSSound = h_Object->hLinkedObject.p_stCharacter->h_MSSound;
        if (h_MSSound != NULL)
        {
            pst_RollOff->rDistSatur = h_MSSound->stRollOff.rDistSatur;
            pst_RollOff->rDistBackGround = h_MSSound->stRollOff.rDistBackGround;
            pst_RollOff->ucBackgroundVol = h_MSSound->stRollOff.ucBackgroundVol;
        }
        else
        {
            SND_fn_vGetDefaultRollOff(pst_RollOff);
        }
        b_Answer = 1;
    }
    return b_Answer;
}

int fn_bObjectTypeAnimationInfo(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, char* pch_String, int s32_Size)
{
    struct tdstEngineObject_* pst_Character;
    int b_Answer;
    HIE_tdxHandleToSuperObject h_Link;
    char* pch_PersoName;

    b_Answer = 0;
    h_Link = fn_hGetSuperObjectActorHandle(s32_ObjectId);
    if (h_Link != NULL)
    {
        if (h_Link->hLinkedObject.p_stCharacter->h_3dData != NULL)
        {
            pst_Character = h_Link->hLinkedObject.p_stCharacter;
            if (pst_Character != NULL)
            {
                if (strncpy(pch_String, "Perso:", s32_Size) != 0)
                {
                    pch_PersoName = "Always";
                    if (!fn_ucIsAnAlwaysObject(pst_Character))
                    {
                        if (pst_Character->h_Brain != NULL)
                            pch_PersoName = "";
                        else
                            pch_PersoName = "No intelligence";
                    }
                    if (strncat(pch_String, pch_PersoName, s32_Size - strlen(pch_String)) != 0)
                        b_Answer = 1;
                }
            }
        }
    }
    else if (s32_ObjectId == -1)
    {
        b_Answer = (strncpy(pch_String, "Ghost Object", s32_Size) != 0);
    }
    return b_Answer;
}

int fn_bObjectTypeMusicInfo(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, char* pch_String, int s32_Size)
{
    sprintf(pch_String, "Object type music n\xb0 %d\n", (int)s32_ObjectId);
    return 1;
}

int fn_bObjectTypeAmbianceInfo(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, char* pch_Buffer, int s32_Size)
{
    sprintf(pch_Buffer, "Object type ambiance n\xb0 %d\n", (int)s32_ObjectId);
    return 1;
}

void GAM_fn_vSaveBlockEventSlotMemory(struct _SND_tdstBlockEvent* pst_BlockEvent, int s32_Index)
{
    ga_pstBlockEventSlotMemory[s32_Index] = pst_BlockEvent;
}

struct _SND_tdstBlockEvent* GAM_p_stGetBlockEventSlotMemory(int s32_Index)
{
    return ga_pstBlockEventSlotMemory[s32_Index];
}

unsigned char MC_fn_ucIsCharacterInMainCharacterList(HIE_tdxHandleToSuperObject hCharacter)
{
    MC_tdxHandleToMainCharacterNode hMainCharNode;

    for (hMainCharNode = LST2_M_DynamicGetFirstElement(&g_stEngineStructure.hMainCharacterList); hMainCharNode != NULL; hMainCharNode = LST2_M_DynamicGetNextElement(hMainCharNode))
    {
        if (MC_fn_hGetCharacterInMainCharacterNode(hMainCharNode) == hCharacter)
            return TRUE;
    }
    return FALSE;
}

int fn_bRetObjectLinkBisNull(SND_tdxObjectId s32_ObjectId, SND_tdxObjectId s32_ChannelId, int s32_MicroId)
{
    return 1;
}
