#ifndef __SCT_SECTOR_H__
#define __SCT_SECTOR_H__

#include "AI/AIBase/AI_Struc.h"
#include "AI/AIBase/DsgMem.h"
#include "AI/AIBase/StrIntel.h"
#include "AI/AIBase/WPWayPt.h"
#include "AI/AIBase/WParc.h"
#include "AI/AIBase/WPgraphe.h"
#include "COL/CollGO.h"
#include "COL/CollObj.h"
#include "COL/OctreeGO.h"
#include "GAM/Actions/CollSet.h"
#include "GAM/Actions/Dynam.h"
#include "GAM/Actions/MSSound.h"
#include "GAM/Actions/MSWay.h"
#include "GAM/Actions/MS_Micro.h"
#include "GAM/Actions/MSlight.h"
#include "GAM/Actions/SectInfo.h"
#include "GAM/Actions/cineinfo.h"
#include "GAM/Family.h"
#include "GAM/Micros.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "GAM/SOL.h"
#include "GAM/STRUCTUR/Anim_s.h"
#include "GAM/STRUCTUR/Objects.h"
#include "GAM/STRUCTUR/ObjsTbls.h"
#include "GAM/STRUCTUR/Specif/Elem_3d.h"
#include "GAM/STRUCTUR/State.h"
#include "GEO/Element.h"
#include "GEO/GEO_Ed/GeoObjEd.h"
#include "GEO/GeoObj.h"
#include "GMT/GmtProto.h"
#include "IPO/IPO_RLI.h"
#include "IPT/IPT_Str.h"
#include "LST/LstDef2.h"
#include "MEC/DNMRepor.h"
#include "MEC/ParsData.h"
#include "MEC/dnmdynam.h"
#include "MOR/specif/morph.h"
#include "PCS/PCS_Str.h"
#include "PO/POStruc.h"
#include "SPO/HieDef.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/VisuS_st.h"
#include "GLI/Specif/light_st.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/textu_st.h"

struct AI_tdstMind_;
struct CINE_tdstChannelLink_;
struct COL_tdstBoundingSphere_;
struct COL_tdstCollideObject_;
struct GEO_tdstGeometricObject_;
struct GLI_tdstLight_;
struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;
struct GMT_tdstGameMaterial_;
struct IPO_tdstInstanciatedPhysicalObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;
struct PO_tdstPhysicalObject_;
struct tdstAnim3d_;
struct tdstComport_;
struct tdstCouple_;
struct tdstEngineObject_;
struct tdstFamilyList_;
struct tdstObjectsTablesList_;
struct tdstState_;

typedef union {
    struct MTH3D_tdstVector_ v;
    unsigned int i[3];
} SECT_tduVectorWords_;

struct LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn {
    CINE_tdxHandleToChannelLink hFirstElementDyn;
    CINE_tdxHandleToChannelLink hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct tdstSubAnim_ {
    tdxHandleToSubAnim hNextBrotherSLk;
    struct tdstAnim3d_* p_stSubAnim;
};

struct CINE_tdstCineActor_ {
    struct tdstSubAnim_ stSubAnim;
    tdxHandleToSubAnimInUse hSubAnimInUse;
    char szAnimation[255];
    struct tdstEngineObject_* p_stActor;
    struct tdstState_* p_stStateAfterCine;
    struct tdstState_* p_stStateDuringCine;
    struct tdstState_* p_stTmpStateForActor;
    ACP_tdxBool bSkipIA;
    ACP_tdxBool bSkipMeca;
    ACP_tdxBool bPreviousIAState;
    ACP_tdxBool bPreviousMecaState;
    unsigned char ucRepeatAnimation;
    signed char scSpeedAnim;
    ACP_tdxBool bMoveActorAtTheBegin;
    HIE_tdxHandleToSuperObject hSPORef;
    ACP_tdxBool bMoveActorAtTheEnd;
    unsigned short usChannel;
    ACP_tdxBool bPlayingAnim;
    ACP_tdxBool bIsASubAnim;
    ACP_tdxBool bChangeComportBegin;
    struct tdstComport_* p_stIntelBegin;
    ACP_tdxBool bChangeReflexBegin;
    struct tdstComport_* p_stReflexBegin;
    ACP_tdxBool bChangeComportEnd;
    struct tdstComport_* p_stIntelEnd;
    ACP_tdxBool bChangeReflexEnd;
    struct tdstComport_* p_stReflexEnd;
    ACP_tdxBool bUseSoundRequestBegin;
    ACP_tdxBool bUseVoiceRequestBegin;
    ACP_tdxBool bUseMusicRequestBegin;
    ACP_tdxBool bUseAmbianceRequestBegin;
    struct _SND_tdstBlockEvent* pSoundRequestBegin;
    struct _SND_tdstBlockEvent* pVoiceRequestBegin;
    struct _SND_tdstBlockEvent* pMusicRequestBegin;
    struct _SND_tdstBlockEvent* pAmbianceRequestBegin;
    ACP_tdxBool bUseSoundRequestEnd;
    ACP_tdxBool bUseVoiceRequestEnd;
    ACP_tdxBool bUseMusicRequestEnd;
    ACP_tdxBool bUseAmbianceRequestEnd;
    struct _SND_tdstBlockEvent* pSoundRequestEnd;
    struct _SND_tdstBlockEvent* pVoiceRequestEnd;
    struct _SND_tdstBlockEvent* pMusicRequestEnd;
    struct _SND_tdstBlockEvent* pAmbianceRequestEnd;
    struct CINE_tdstCine_* pCine;
    struct LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn hChannelLink;
    CINE_tdxHandleToCineActor hNextBrotherDyn;
    CINE_tdxHandleToCineActor hPrevBrotherDyn;
    struct LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn* hFatherDyn;
};

struct LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn {
    CINE_tdxHandleToCineActor hFirstElementDyn;
    CINE_tdxHandleToCineActor hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct CINE_tdstCine_ {
    struct LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn hActorList;
    CINE_tdxHandleToCine hNextBrotherDyn;
    CINE_tdxHandleToCine hPrevBrotherDyn;
    struct LST2_tdstAnchorToCINE_tdxHandleToCineDyn* hFatherDyn;
    ACP_tdxBool bPlaying;
    int lGenerateEvent;
    char szName[255];
};

struct HIE_tdstModifierObject_ {
    struct GEO_tdstGeometricObject_* p_stGeometricObject;
    int lMulIntensity;
    int lAddIntensity;
};

union HIE_tduLinkedObject_ {
    MTH_tdxReal xFloat;
    struct HIE_tdstSuperObject_* p_stSuperObject;
    struct GEO_tdstGeometricObject_* p_stGeometricObject;
    struct PO_tdstPhysicalObject_* p_stPhysicalObject;
    struct IPO_tdstInstanciatedPhysicalObject_* p_stInstanciatedPhysicalObject;
    struct SECT_tdstSector_* p_stSector;
    struct tdstEngineObject_* p_stCharacter;
    struct GLI_tdstLight_* p_stLight;
    struct HIE_tdstModifierObject_* p_stModifierObject;
    void* p_Void;
};

struct HIE_tdstSuperObject_ {
    unsigned int ulTypeOfLinkedObject;
    union HIE_tduLinkedObject_ hLinkedObject;
    HIE_tdxHandleToSuperObject hFirstElementDyn;
    HIE_tdxHandleToSuperObject hLastElementDyn;
    int lNumberOfElementsDyn;
    HIE_tdxHandleToSuperObject hNextBrotherDyn;
    HIE_tdxHandleToSuperObject hPrevBrotherDyn;
    HIE_tdxHandleToSuperObject hFatherDyn;
    POS_tdxHandleToPosition hLocalMatrix;
    POS_tdxHandleToPosition hGlobalMatrix;
    int lLastComputeFrame;
    int lDrawModeMask;
    unsigned int ulFlags;
    struct COL_tdstBoundingSphere_* hVisualBoundingVolume;
    struct COL_tdstBoundingSphere_* hCollideBoundingVolume;
    struct MTH3D_tdstVector_ stSemiLookAtVector;
    float fTransparenceLevel;
    unsigned int ulOutlineColor;
    int lDisplayPrioriry;
    int lIL_Status;     /* HIE_tdeInternalLight_ */
    struct MTH3D_tdstVector_ stIL_AmbientColor;
    struct MTH3D_tdstVector_ stIL_ParallelDirection;
    struct MTH3D_tdstVector_ stIL_ParallelColor;
    unsigned char ucSuperImposedOnWhichViewport;
    ACP_tdxBool bIsSPO;
    unsigned char xTransition;
};

struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn {
    CHN_tdxHandleToMorphElement hFirstElementDyn;
    CHN_tdxHandleToMorphElement hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct LST2_tdstAnchorToCINE_tdxHandleToCineDyn {
    CINE_tdxHandleToCine hFirstElementDyn;
    CINE_tdxHandleToCine hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct LST2_tdstAnchorToSCT_tdxHandleOfLstSoundEventOpt {
    SCT_tdxHandleOfLstSoundEvent hFirstElementSLk;
    SCT_tdxHandleOfLstSoundEvent hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstActivityInteractionOpt {
    SECT_tdxHandleOfElementLstActivityInteraction hFirstElementSLk;
    SECT_tdxHandleOfElementLstActivityInteraction hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstCharacterDyn {
    SECT_tdxHandleOfElementLstCharacter hFirstElementDyn;
    SECT_tdxHandleOfElementLstCharacter hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstCollisionInteractionOpt {
    SECT_tdxHandleOfElementLstCollisionInteraction hFirstElementSLk;
    SECT_tdxHandleOfElementLstCollisionInteraction hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstDNMLightsDyn {
    SECT_tdxHandleOfElementLstDNMLights hFirstElementDyn;
    SECT_tdxHandleOfElementLstDNMLights hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstGraphicInteractionOpt {
    SECT_tdxHandleOfElementLstGraphicInteraction hFirstElementSLk;
    SECT_tdxHandleOfElementLstGraphicInteraction hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstStaticLightsOpt {
    SECT_tdxHandleOfElementLstStaticLights hFirstElementSLk;
    SECT_tdxHandleOfElementLstStaticLights hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorToZDX_tdxHandleToGeoZdxListOpt {
    struct tdstCollideZdxList_* hFirstElementSLk;
    struct tdstCollideZdxList_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorToZDX_tdxHandleToZdxIndexListOpt {
    ZDX_tdxHandleToZdxIndexList hFirstElementSLk;
    ZDX_tdxHandleToZdxIndexList hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorToZDX_tdxHandleToZoneSetEncapsulationOpt {
    ZDX_tdxHandleToZoneSetEncapsulation hFirstElementSLk;
    ZDX_tdxHandleToZoneSetEncapsulation hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorTotdxHandleToSubAnimInUseDyn {
    tdxHandleToSubAnimInUse hFirstElementDyn;
    tdxHandleToSubAnimInUse hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct SCT_tdstListOfSoundEvent_ {
    HIE_tdxHandleToSuperObject hPointerOfSectorSO;
    union _SND_tduRefEvt uSoundEvent;
    SCT_tdxHandleOfLstSoundEvent hNextBrotherSLk;
};

struct SECT_tdstListOfDNMLights_ {
    GLI_tdxHandleToLight hDNMLights;
    SECT_tdxHandleOfElementLstDNMLights hNextBrotherDyn;
    SECT_tdxHandleOfElementLstDNMLights hPrevBrotherDyn;
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstDNMLightsDyn* hFatherDyn;
};

struct SECT_tdstListOfSOCharacters_ {
    HIE_tdxHandleToSuperObject hPointerOfCharacter;
    SECT_tdxHandleOfElementLstCharacter hNextBrotherDyn;
    SECT_tdxHandleOfElementLstCharacter hPrevBrotherDyn;
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstCharacterDyn* hFatherDyn;
};

struct SECT_tdstListOfSOSectorsInActivityInteraction_ {
    HIE_tdxHandleToSuperObject hPointerOfSectorSO;
    SECT_tdxHandleOfElementLstActivityInteraction hNextBrotherSLk;
};

struct SECT_tdstListOfSOSectorsInCollisionInteraction_ {
    HIE_tdxHandleToSuperObject hPointerOfSectorSO;
    SECT_tdxHandleOfElementLstCollisionInteraction hNextBrotherSLk;
};

struct SECT_tdstListOfSOSectorsInGraphicInteraction_ {
    short wLevelOfDetail;
    signed char cDisplayMode;
    HIE_tdxHandleToSuperObject hPointerOfSectorSO;
    SECT_tdxHandleOfElementLstGraphicInteraction hNextBrotherSLk;
};

struct SECT_tdstListOfSOSectorsInSoundInteraction_ {
    HIE_tdxHandleToSuperObject hPointerOfSectorSO;
    int lVolume;
    SECT_tdxHandleOfElementLstSoundInteraction hNextBrotherSLk;
};

struct SECT_tdstListOfStaticLights_ {
    GLI_tdxHandleToLight hStaticLights;
    SECT_tdxHandleOfElementLstStaticLights hNextBrotherSLk;
};

struct SECT_tdstSector_ {
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstCharacterDyn stListOfCharacters;
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstStaticLightsOpt stListOfStaticLights;
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstDNMLightsDyn stListOfDNMLights;
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstGraphicInteractionOpt stListOfSectorsInGraphicInteraction;
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstCollisionInteractionOpt stListOfSectorsInCollisionInteraction;
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstActivityInteractionOpt stListOfSectorsInActivityInteraction;
    struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstSoundInteractionOpt stListOfSectorsInSoundInteraction;
    struct LST2_tdstAnchorToSCT_tdxHandleOfLstSoundEventOpt stListOfSoundEvent;
    struct MTH3D_tdstVector_ stMinMaxPoints[2];
    MTH_tdxReal xZFar;
    unsigned char xVirtual;
    signed char cCameraType;
    signed char cCounter;
    signed char cPriority;
    void* pSkyVisualMaterial;
    unsigned char FogIntensity;
    HIE_tdxHandleToSuperObject h_PreviousSectorInList;
    HIE_tdxHandleToSuperObject h_NextSectorInList;
    int lModifierMulIntensity;
    int lModifierAddIntensity;
    signed char cCurrentActivity;
    signed char cWantedActivity;
    unsigned char ucInList;
    int xTransition;
    union _SND_tduRefEvt hTransitionSoundEvent;
};

struct tdst3dData_ {
    tdxHandleToState h_InitialState;
    tdxHandleToState h_CurrentState;
    tdxHandleToState h_FirstStateOfAction;
    tdxHandleToObjectsTablesList h_InitialObjectsTable;
    tdxHandleToObjectsTablesList h_CurrentObjectsTable;
    tdxHandleToFamilyList h_Family;
    struct MAT_tdstTransformation_ stGLIObjectMatrix;
    struct MAT_tdstTransformation_* p_stGLIObjectAbsoluteMatrix;
    MTH_tdxReal xCurrentFrame;
    unsigned char ucRepeatAnimation;
    unsigned char ucNextEvent;
    unsigned char* d_ucEventActivation;
    struct tdstCouple_* p_stCurrentHieCouples;
    unsigned short wCurrentHieNbCouples;
    unsigned short wSizeOfArrayOfElts3d;
    tdxHandleToState h_StateInLastFrame;
    tdxHandleToState h_WantedState;
    MTH_tdxReal xForcedFrame;
    unsigned char ucFlagEndState;
    unsigned char ucFlagEndOfAnim;
    CHN_tdxHandleToChannel hArrayOfChannels;
    unsigned int ulNumberOfChannels;
    CHN_tdxHandleToChannel hFirstActiveChannel;
    struct tdstFrame3d_ stFrame3d;
    struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn* hMorphChannelList;
    unsigned int ulStartTime;
    unsigned int ulTimeDelay;
    unsigned int ulTimePreviousFrame;
    MTH_tdxReal xLastFrame;
    ACP_tdxBool bStateJustModified;
    ACP_tdxBool bSkipCurrentFrame;
    struct GLI_tdstMaterial_* p_stShadowVisualMaterial;
    struct GLI_tdstTexture_* p_stShadowTexture;
    MTH_tdxReal xShadowScaleX;
    MTH_tdxReal xShadowScaleY;
    short xShadowQuality;   /* SHW_C_x... */
    unsigned short uwNbEngineFrameSinceLastMechEvent;
    unsigned char ucFrameRate;
    unsigned char ucFlagModifState;
    int lDrawMaskInit;
    int lDrawMask;
    int lLastComputeFrame;
    struct MAT_tdstTransformation_ stLastEventGlobalPosition;
    ACP_tdxBool bAnimMatrixChanged;
    unsigned char ucUserEventFlags;
    unsigned char ucBrainComputationFrequency;
    signed char cBrainCounter;
    unsigned short uwBrainMainCounter;
    unsigned char ucTransparency;
    ACP_tdxBool bDiscreetSpeed;
    struct MTH3D_tdstVector_ stLightDirForDynamicShadow;
    unsigned char ucIsShadowClosed;
    unsigned char ucShadowRecLevel;
    unsigned char ucLightComputationFrequency;
    signed char cLightCounter;
    struct MTH3D_tdstVector_ stSHWDeformationVector;
    MTH_tdxReal xSHWHeight;
    MTH_tdxReal xDistNoInterpol;
    MTH_tdxReal xDistNoMorphing;
    MTH_tdxReal xDistNoDEnv;
    struct LST2_tdstAnchorTotdxHandleToSubAnimInUseDyn hForSubAnimInUseArray;
    CINE_tdxHandleToCineActor h_CurrentCineActor;
    ACP_tdxHandleOfMaterial hSkinMaterial[4];
    unsigned int NbSkinMaterials;
    ACP_tdxIndex xSkinIndex[4];
};

struct tdstAChannel_ {
    HIE_tdxHandleToSuperObject hSupObject;
    HIE_tdxHandleToSuperObject hZoomSupObject;
    struct tdstAChannel_* p_stNextActiveChannel;
    struct tdstAChannel_* p_stFatherChannel;
    struct stInterpolatedPosition ax_InterpolatedPositions[2];
    unsigned char ucNbInterpolatedPositions;
    ACP_tdxBool bControlledChannel;
    ACP_tdxBool bLipsChannel;
    ACP_tdxBool bActiveChannel;
};

struct tdstBrain_ {
    struct AI_tdstMind_* p_stMind;
    GMT_tdxHandleToGameMaterial hLastCollidedGoThroughMaterial;
    ACP_tdxBool bWarnMechanicsFlag;
    ACP_tdxBool bActiveDuringTransition;
};

struct tdstCollideZdxList_ {
    struct tdstCollideZdxList_* hNextBrotherSLk;
    struct COL_tdstCollideObject_* hGeoObj;
};

struct tdstCsaList_ {
    struct LST2_tdstAnchorToZDX_tdxHandleToZoneSetEncapsulationOpt hZoneSetEncapsulationList;
};

struct tdstMorphChannelList_ {
    CHN_tdxHandleToMorphElement hNextBrotherDyn;
    CHN_tdxHandleToMorphElement hPrevBrotherDyn;
    struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn* hFatherDyn;
    unsigned short uwChannelNumber;
    short MorphListIndex;
};

/* ucOptional: the sounds of the actor */
#define GAM_C_ucLoadActorBank   1
#define GAM_C_ucUnloadActorBank 2

struct tdstStandardGame_ {
    int otObjectFamilyType;
    int otObjectModelType;
    int otObjectPersonalType;
    HIE_tdxHandleToSuperObject h_SuperObject;
    unsigned char eInitFlagWhenOutOfZone;
    unsigned char eInitFlagWhenDeadOrTaken;
    unsigned int ulLastTrame;
    unsigned int ubf32Capabilities;
    unsigned char ucTractionFactor;
    unsigned char ucHitPoints;
    unsigned char ucHitPointsMax;
    unsigned char ucHitPointsMaxMax;
    unsigned int ulCustomBits;
    unsigned int ulAICustomBits;
    unsigned char ucPlatFormType;
    unsigned char ucMiscFlags;
    unsigned char ucTransparencyZoneMin;
    unsigned char ucTransparencyZoneMax;
    unsigned int ulSaveCustomBits;
    unsigned int ulSaveAICustomBits;
    unsigned char ucSaveHitPoints;
    unsigned char ucSaveHitPointsMax;
    unsigned char ucSaveMiscFlags;
    unsigned char ucTooFarLimit;
    unsigned char ucImportance;
    unsigned char ucOptional;
    MTH_tdxReal a_xCustomFloats[2];
    int a_lCustomLongs[2];
    struct MTH3D_tdstVector_ a_stCustomVectors[2];
};

struct tdstSubAnimInUse_ {
    tdxHandleToSubAnimInUse hNextBrotherDyn;
    tdxHandleToSubAnimInUse hPrevBrotherDyn;
    struct LST2_tdstAnchorTotdxHandleToSubAnimInUseDyn* hFatherDyn;
    struct tdstSubAnim_* p_stTheSubAnim;
    unsigned char* d_ucEventActivation;
    unsigned int ulStartFrame;
    unsigned int ulCustombit;
    unsigned int ulLoop;
    MTH_tdxReal xFrameNumber;
    unsigned char ucNextEvent;
    ACP_tdxBool bStop;
    ACP_tdxBool bMerge;
};

struct tdstZdxIndexList_ {
    ZDX_tdxHandleToZdxIndexList hNextBrotherSLk;
    unsigned short uwZdxIndex;
};

struct tdstZdxList_ {
    struct LST2_tdstAnchorToZDX_tdxHandleToGeoZdxListOpt hGeoZdxList;
    unsigned short uwNumberOfZdx;
};

struct tdstZoneSetEncapsulation_ {
    ZDX_tdxHandleToZoneSetEncapsulation hNextBrotherSLk;
    struct tdstZoneSetList_* p_stZoneSetList;
    unsigned short uwIndex;
};

struct tdstZoneSetList_ {
    struct LST2_tdstAnchorToZDX_tdxHandleToZdxIndexListOpt hZdxIndexList;
};

void SCT_fn_vGetSymMatrixOfCameraInMirror(POS_tdxHandleToPosition hMatrixOfCamera, POS_tdxHandleToPosition hMatrixOfSymCamera, struct MTH3D_tdstVector_* pstGlobalPositionOfSymCamera, struct MTH3D_tdstVector_* pstGlobalNormalOfMirror, struct MTH3D_tdstVector_* pstGlobalPointOfMirror);
int SECT_fn_bIsSectorNewlyActive(HIE_tdxHandleToSuperObject _hSectorObject);
int SECT_fn_bIsSectorNewlyInactive(HIE_tdxHandleToSuperObject _hSectorObject);
/* cCurrentActivity, cWantedActivity */
#define SECT_C_cActivityNotSet -1
#define SECT_C_cInactive         0
#define SECT_C_cActive           1

int SECT_fn_cSetWantedActivity(HIE_tdxHandleToSuperObject _hSectorObject, signed char _cWantedActivity);
SECT_tdxHandleOfElementLstCharacter SECT_fn_hCreateElementLstCharacter(void);
HIE_tdxHandleToSuperObject SECT_fn_hResolveSectorNextActivity(HIE_tdxHandleToSuperObject _hSectorObject);
void SECT_fn_vAddHeadCharListNode(HIE_tdxHandleToSuperObject hSector, SECT_tdxHandleOfElementLstCharacter hNode);
void SECT_fn_vAddTailCharListNode(HIE_tdxHandleToSuperObject hSector, SECT_tdxHandleOfElementLstCharacter hNode);
void SECT_fn_vAddTailDNMLightsListNode(HIE_tdxHandleToSuperObject hSector, SECT_tdxHandleOfElementLstDNMLights hNode);
void SECT_fn_vInitActivationSector(HIE_tdxHandleToSuperObject hSectorRoot);
void SECT_fn_vIsolateDNMLightsListNode(SECT_tdxHandleOfElementLstDNMLights hNode);

#define C_SECT_ModeLookOnly	2
#define C_SectorMinPriority 0

static __inline HIE_tdxHandleToVoid HIE_fn_hGetSuperObjectObject(HIE_tdxHandleToSuperObject _hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj,hLinkedObject.p_Void);
}

static
__inline SCT_tdxHandleOfLstSoundEvent SCT_fn_hGetFirstSoundEventNodeInSoundEventList(HIE_tdxHandleToSuperObject _hSector)
    { return(LST2_M_StaticGetFirstElement( &((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSector))->stListOfSoundEvent)); }

static
__inline SCT_tdxHandleOfLstSoundEvent SCT_fn_hGetNextSoundEventNodeInSoundEventList(SCT_tdxHandleOfLstSoundEvent _hSoundEventNode)
    { return(LST2_M_StaticGetNextElement( _hSoundEventNode)); }

static
__inline HIE_tdxHandleToSuperObject SCT_fn_hGetSectorInSoundEventList(SCT_tdxHandleOfLstSoundEvent hSoundEventList)
    { return(hSoundEventList->hPointerOfSectorSO); }

static
__inline struct _SND_tdstBlockEvent* SCT_fn_uGetSoundEventInSoundEventList(SCT_tdxHandleOfLstSoundEvent hSoundEventList)
    { return(hSoundEventList->uSoundEvent.pstPtr); }

static
__inline struct HIE_tdstSuperObject_ *SECT_GetCharacterInList(SECT_tdxHandleOfElementLstCharacter hCharacterList)
    { return(hCharacterList->hPointerOfCharacter); }

static
__inline struct HIE_tdstSuperObject_ *SECT_GetSectorInActivityList(SECT_tdxHandleOfElementLstActivityInteraction hActivityList)
    { return(hActivityList->hPointerOfSectorSO); }

static
__inline struct HIE_tdstSuperObject_* SECT_GetSectorInCollisionList(SECT_tdxHandleOfElementLstCollisionInteraction hCollisionList)
    { return(hCollisionList->hPointerOfSectorSO); }

static
__inline SECT_tdxHandleOfElementLstActivityInteraction SECT_fn_hGetFirstActivityNodeInActivityList(HIE_tdxHandleToSuperObject _hSector)
    { return(LST2_M_StaticGetFirstElement( &((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSector))->stListOfSectorsInActivityInteraction)); }

static
__inline SECT_tdxHandleOfElementLstCharacter SECT_fn_hGetFirstCharListInSector(HIE_tdxHandleToSuperObject _hSector)
    { return(LST2_M_DynamicGetFirstElement( &((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSector))->stListOfCharacters)); }

static
__inline SECT_tdxHandleOfElementLstCollisionInteraction SECT_fn_hGetFirstCollisionNodeInCollisionList(HIE_tdxHandleToSuperObject _hSector)
    { return(LST2_M_StaticGetFirstElement( &((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSector))->stListOfSectorsInCollisionInteraction)); }

static __inline SECT_tdxHandleOfElementLstSoundInteraction SECT_fn_hGetFirstSoundNodeInSoundList(HIE_tdxHandleToSuperObject _hSector)
{
  return(LST2_M_StaticGetFirstElement( &((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSector))->stListOfSectorsInSoundInteraction));
}

static
__inline SECT_tdxHandleOfElementLstActivityInteraction SECT_fn_hGetNextActivityNodeInActivityList(SECT_tdxHandleOfElementLstActivityInteraction _hActNode)
    { return(LST2_M_StaticGetNextElement( _hActNode)); }

static
__inline SECT_tdxHandleOfElementLstCharacter SECT_fn_hGetNextCharListInSector(SECT_tdxHandleOfElementLstCharacter _hCharList)
    { return(LST2_M_DynamicGetNextElement( _hCharList)); }

static
__inline SECT_tdxHandleOfElementLstCollisionInteraction SECT_fn_hGetNextCollisionNodeInCollisionList(SECT_tdxHandleOfElementLstCollisionInteraction _hCollNode)
    { return(LST2_M_StaticGetNextElement( _hCollNode)); }

static __inline SECT_tdxHandleOfElementLstSoundInteraction SECT_fn_hGetNextSoundNodeInSoundList(SECT_tdxHandleOfElementLstSoundInteraction _hSoundNode)
{
  return(LST2_M_StaticGetNextElement( _hSoundNode));
}

void SCT_fn_vFirstInit(void);

#endif
