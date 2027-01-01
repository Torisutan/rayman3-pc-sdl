/* written by tools/wide_gen.py: do not change by hand */
#include <stddef.h>
#include "AI.h"
#include "COL.h"
#include "GAM.h"
#include "GEO.h"
#include "GLI.h"
#include "IPO.h"
#include "IPT.h"
#include "MNC.h"
#include "SCT.h"
#include "SND.h"
#include "AI/AIBase/AI_Struc.h"
#include "AI/AIBase/ActParam.h"
#include "AI/AIBase/DsgMem.h"
#include "AI/AIBase/List.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "AI/AIBase/StrIntel.h"
#include "AI/AIBase/WPWayPt.h"
#include "AI/AIBase/WParc.h"
#include "AI/AIBase/WPgraphe.h"
#include "COL/CollObj.h"
#include "COL/IntersGO.h"
#include "COL/OctreeGO.h"
#include "GAM/Actions/CollSet.h"
#include "GAM/Actions/Dynam.h"
#include "GAM/Actions/MSSound.h"
#include "GAM/Actions/MSWay.h"
#include "GAM/Actions/MS_Micro.h"
#include "GAM/Actions/MSlight.h"
#include "GAM/Actions/SectInfo.h"
#include "GAM/Actions/cineinfo.h"
#include "GAM/AlwAct.h"
#include "GAM/Always.h"
#include "GAM/CineDef.h"
#include "GAM/Family.h"
#include "GAM/MainChar.h"
#include "GAM/Micros.h"
#include "GAM/ObjType.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "GAM/SOL.h"
#include "GAM/STRUCTUR/Anim_s.h"
#include "GAM/STRUCTUR/Input_s.h"
#include "GAM/STRUCTUR/Objects.h"
#include "GAM/STRUCTUR/ObjsTbls.h"
#include "GAM/STRUCTUR/State.h"
#include "GAM/ToolCam.h"
#include "GAM/locale/fonfont.h"
#include "GAM/specif/PC/DspFix.h"
#include "GEO/Element.h"
#include "GEO/Fmd.h"
#include "GEO/GeoObj.h"
#include "GEO/GeoSprit.h"
#include "GLI/Specif/VisuS_st.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/textu_st.h"
#include "GMT/GmtProto.h"
#include "INO/inomain.h"
#include "IPO/IPO_RLI.h"
#include "IPT/IPT_Main.h"
#include "IPT/IPT_Str.h"
#include "ISI/ISI.h"
#include "MEC/DNMObsta.h"
#include "MEC/DNMRepor.h"
#include "MEC/dnmdynam.h"
#include "MOR/specif/morph.h"
#include "PCS/PCS_Str.h"
#include "PLD/pld_call.h"
#include "PO/POStruc.h"
#include "RND/RND_Str.h"
#include "SAI/Sai_str.h"
#include "SCT/Sector.h"
#include "SND/sndtype.h"
#include "VID/VID_Pub.h"

/* a 32-bit program has the structures of the files: there the compiler compares every offset */
#define CHECK(Type, Member, Offset)     (sizeof(char[sizeof(void *) != 4 || offsetof(struct Type, Member) == (Offset) ? 1 : -1]) * 0)
/* members without pointers between First and Last are as far apart as in the files */
#define RUN(Type, First, Last, Size)    (sizeof(char[offsetof(struct Type, Last) + sizeof(((struct Type *)0)->Last) - offsetof(struct Type, First) <= (Size) + 3 \
                                            && offsetof(struct Type, Last) + sizeof(((struct Type *)0)->Last) - offsetof(struct Type, First) + 3 >= (Size) ? 1 : -1]) * 0)
#define D(Type, First, Offset, Last, Size)              { MNC_E_WideData, 0, 0, Offset, Size, 0, offsetof(struct Type, First) + CHECK(Type, First, Offset) + RUN(Type, First, Last, Size) },
#define P(Type, Member, Offset, Nb, To, Count, Width)   { MNC_E_WidePointer, Width, Count, Offset, Nb, To, offsetof(struct Type, Member) + CHECK(Type, Member, Offset) },
#define U(Type, Member, Offset, Size, To)               { MNC_E_WideUnion, 0, 1, Offset, Size, To, offsetof(struct Type, Member) + CHECK(Type, Member, Offset) },
/* element n of an array of them */
#define UN(Type, Member, n, Offset, Size, To)           { MNC_E_WideUnion, 0, 1, Offset, Size, To, offsetof(struct Type, Member) + (n) * sizeof(((struct Type *)0)->Member[0]) + CHECK(Type, Member, (Offset) - (n) * (Size)) },
#define E(Type, Member, Offset, Nb, Of)                 { MNC_E_WideStruct, 0, 0, Offset, Nb, Of, offsetof(struct Type, Member) + CHECK(Type, Member, Offset) },

static const struct MNC_tdstWideField_ gs_a_st_AI_tdstAIModel_[] = {
    P(AI_tdstAIModel_, p_stScriptAIIntell, 0, 1, MNC_E_Wide_tdstScriptAI_, 1, 0)
    P(AI_tdstAIModel_, p_stScriptAIReflex, 4, 1, MNC_E_Wide_tdstScriptAI_, 1, 0)
    P(AI_tdstAIModel_, p_stDsgVar, 8, 1, MNC_E_Wide_tdstDsgVar_, 1, 0)
    P(AI_tdstAIModel_, p_stListOfMacro, 12, 1, MNC_E_Wide_tdstListOfMacro_, 1, 0)
    D(AI_tdstAIModel_, ucSecondPassDone, 16, ucSecondPassDone, 1)
};
static const struct MNC_tdstWideField_ gs_a_st_AI_tdstMind_[] = {
    P(AI_tdstMind_, p_stAIModel, 0, 1, MNC_E_Wide_AI_tdstAIModel_, 1, 0)
    P(AI_tdstMind_, p_stIntelligence, 4, 1, MNC_E_Wide_tdstIntelligence_, 1, 0)
    P(AI_tdstMind_, p_stReflex, 8, 1, MNC_E_Wide_tdstIntelligence_, 1, 0)
    P(AI_tdstMind_, p_stDsgMem, 12, 1, MNC_E_Wide_tdstDsgMem_, 1, 0)
    D(AI_tdstMind_, bDoingIntel, 16, bDoingIntel, 1)
};
static const struct MNC_tdstWideField_ gs_a_st_CINE_Manager_[] = {
    E(CINE_Manager_, hCineList, 0, 1, MNC_E_Wide_LST2_tdstAnchorToCINE_tdxHandleToCineDyn)
    D(CINE_Manager_, gp_stFixedCameraMatrix, 12, gp_stFixedCameraMatrix, 84)
    P(CINE_Manager_, gp_stSPOHandleCamera, 96, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_CINE_tdstChannelLink_[] = {
    P(CINE_tdstChannelLink_, hSPOLinked, 0, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    D(CINE_tdstChannelLink_, lIndexOfChannel, 4, lIndexOfChannel, 4)
    P(CINE_tdstChannelLink_, hNextBrotherDyn, 8, 1, MNC_E_Wide_CINE_tdstChannelLink_, 1, 0)
    P(CINE_tdstChannelLink_, hPrevBrotherDyn, 12, 1, MNC_E_Wide_CINE_tdstChannelLink_, 1, 0)
    P(CINE_tdstChannelLink_, hFatherDyn, 16, 1, MNC_E_Wide_LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_CINE_tdstCine_[] = {
    E(CINE_tdstCine_, hActorList, 0, 1, MNC_E_Wide_LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn)
    P(CINE_tdstCine_, hNextBrotherDyn, 12, 1, MNC_E_Wide_CINE_tdstCine_, 1, 0)
    P(CINE_tdstCine_, hPrevBrotherDyn, 16, 1, MNC_E_Wide_CINE_tdstCine_, 1, 0)
    P(CINE_tdstCine_, hFatherDyn, 20, 1, MNC_E_Wide_LST2_tdstAnchorToCINE_tdxHandleToCineDyn, 1, 0)
    D(CINE_tdstCine_, bPlaying, 24, szName, 263)
};
static const struct MNC_tdstWideField_ gs_a_st_CINE_tdstCineActor_[] = {
    E(CINE_tdstCineActor_, stSubAnim, 0, 1, MNC_E_Wide_tdstSubAnim_)
    P(CINE_tdstCineActor_, hSubAnimInUse, 8, 1, MNC_E_Wide_tdstSubAnimInUse_, 1, 0)
    D(CINE_tdstCineActor_, szAnimation, 12, szAnimation, 255)
    P(CINE_tdstCineActor_, p_stActor, 268, 1, MNC_E_Wide_tdstEngineObject_, 1, 0)
    P(CINE_tdstCineActor_, p_stStateAfterCine, 272, 1, MNC_E_Wide_tdstState_, 1, 0)
    P(CINE_tdstCineActor_, p_stStateDuringCine, 276, 1, MNC_E_Wide_tdstState_, 1, 0)
    P(CINE_tdstCineActor_, p_stTmpStateForActor, 280, 1, MNC_E_Wide_tdstState_, 1, 0)
    D(CINE_tdstCineActor_, bSkipIA, 284, bMoveActorAtTheBegin, 7)
    P(CINE_tdstCineActor_, hSPORef, 292, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    D(CINE_tdstCineActor_, bMoveActorAtTheEnd, 296, bChangeComportBegin, 7)
    P(CINE_tdstCineActor_, p_stIntelBegin, 304, 1, MNC_E_Wide_tdstComport_, 1, 0)
    D(CINE_tdstCineActor_, bChangeReflexBegin, 308, bChangeReflexBegin, 1)
    P(CINE_tdstCineActor_, p_stReflexBegin, 312, 1, MNC_E_Wide_tdstComport_, 1, 0)
    D(CINE_tdstCineActor_, bChangeComportEnd, 316, bChangeComportEnd, 1)
    P(CINE_tdstCineActor_, p_stIntelEnd, 320, 1, MNC_E_Wide_tdstComport_, 1, 0)
    D(CINE_tdstCineActor_, bChangeReflexEnd, 324, bChangeReflexEnd, 1)
    P(CINE_tdstCineActor_, p_stReflexEnd, 328, 1, MNC_E_Wide_tdstComport_, 1, 0)
    D(CINE_tdstCineActor_, bUseSoundRequestBegin, 332, bUseAmbianceRequestBegin, 4)
    P(CINE_tdstCineActor_, pSoundRequestBegin, 336, 1, 0, 1, 0)
    P(CINE_tdstCineActor_, pVoiceRequestBegin, 340, 1, 0, 1, 0)
    P(CINE_tdstCineActor_, pMusicRequestBegin, 344, 1, 0, 1, 0)
    P(CINE_tdstCineActor_, pAmbianceRequestBegin, 348, 1, 0, 1, 0)
    D(CINE_tdstCineActor_, bUseSoundRequestEnd, 352, bUseAmbianceRequestEnd, 4)
    P(CINE_tdstCineActor_, pSoundRequestEnd, 356, 1, 0, 1, 0)
    P(CINE_tdstCineActor_, pVoiceRequestEnd, 360, 1, 0, 1, 0)
    P(CINE_tdstCineActor_, pMusicRequestEnd, 364, 1, 0, 1, 0)
    P(CINE_tdstCineActor_, pAmbianceRequestEnd, 368, 1, 0, 1, 0)
    P(CINE_tdstCineActor_, pCine, 372, 1, MNC_E_Wide_CINE_tdstCine_, 1, 0)
    E(CINE_tdstCineActor_, hChannelLink, 376, 1, MNC_E_Wide_LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn)
    P(CINE_tdstCineActor_, hNextBrotherDyn, 388, 1, MNC_E_Wide_CINE_tdstCineActor_, 1, 0)
    P(CINE_tdstCineActor_, hPrevBrotherDyn, 392, 1, MNC_E_Wide_CINE_tdstCineActor_, 1, 0)
    P(CINE_tdstCineActor_, hFatherDyn, 396, 1, MNC_E_Wide_LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_COL_tdstCollideObject_[] = {
    D(COL_tdstCollideObject_, xNbPoints, 0, xNbParallelBoxes, 6)
    P(COL_tdstCollideObject_, d_stListOfPoints, 8, 1, 0, 1, 0)
    P(COL_tdstCollideObject_, d_xListOfElementsTypes, 12, 1, 0, 1, 0)
    P(COL_tdstCollideObject_, d_stListOfElements, 16, 1, MNC_M_PointerTo(0, 1), 1, 0)
    P(COL_tdstCollideObject_, p_stOctree, 20, 1, MNC_E_Wide_COL_tdstOctree_, 1, 0)
    P(COL_tdstCollideObject_, d_stListOfParallelBoxes, 24, 1, 0, 1, 0)
    D(COL_tdstCollideObject_, xBoudingSphereRadius, 28, xBoudingSphereCenter, 16)
};
static const struct MNC_tdstWideField_ gs_a_st_COL_tdstElementAlignedBoxes_[] = {
    P(COL_tdstElementAlignedBoxes_, d_stListOfAlignedBoxes, 0, 1, MNC_E_Wide_COL_tdstIndexedAlignedBox_, 4, 2)
    D(COL_tdstElementAlignedBoxes_, xNbAlignedBoxes, 4, xIndexOfParallelBox, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_COL_tdstElementIndexedTriangles_[] = {
    P(COL_tdstElementIndexedTriangles_, hMaterial, 0, 1, MNC_E_Wide_GMT_tdstGameMaterial_, 1, 0)
    P(COL_tdstElementIndexedTriangles_, d_stListOfFacesTripled, 4, 1, 0, 1, 0)
    P(COL_tdstElementIndexedTriangles_, d_stListOfFacesNormals, 8, 1, 0, 1, 0)
    D(COL_tdstElementIndexedTriangles_, xNbFaces, 12, xIndexOfParallelBox, 4)
    P(COL_tdstElementIndexedTriangles_, p_stGeometricElementForVisualisation, 16, 1, MNC_E_Wide_GEO_tdstElementIndexedTriangles_, 1, 0)
    P(COL_tdstElementIndexedTriangles_, d_stListOfFacesEdges, 20, 1, 0, 1, 0)
    P(COL_tdstElementIndexedTriangles_, d_stListOfEdgesNormals, 24, 1, 0, 1, 0)
    P(COL_tdstElementIndexedTriangles_, d_xListOfEdgesCoeff, 28, 1, 0, 1, 0)
    D(COL_tdstElementIndexedTriangles_, xNbEdges, 32, xNbEdges, 2)
};
static const struct MNC_tdstWideField_ gs_a_st_COL_tdstElementSpheres_[] = {
    P(COL_tdstElementSpheres_, d_stListOfSpheres, 0, 1, MNC_E_Wide_COL_tdstIndexedSphere_, 4, 2)
    D(COL_tdstElementSpheres_, xNbSpheres, 4, xIndexOfParallelBox, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_COL_tdstIndexedAlignedBox_[] = {
    D(COL_tdstIndexedAlignedBox_, xMinPoint, 0, xMaxPoint, 4)
    P(COL_tdstIndexedAlignedBox_, hMaterial, 4, 1, MNC_E_Wide_GMT_tdstGameMaterial_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_COL_tdstIndexedSphere_[] = {
    D(COL_tdstIndexedSphere_, xRadius, 0, xRadius, 4)
    P(COL_tdstIndexedSphere_, hMaterial, 4, 1, MNC_E_Wide_GMT_tdstGameMaterial_, 1, 0)
    D(COL_tdstIndexedSphere_, xCenterPoint, 8, xCenterPoint, 2)
};
static const struct MNC_tdstWideField_ gs_a_st_COL_tdstOctree_[] = {
    P(COL_tdstOctree_, p_stOctreeRoot, 0, 1, MNC_E_Wide_COL_tdstOctreeNode_, 1, 0)
    D(COL_tdstOctree_, xNbFaces, 4, xNbFaces, 2)
    P(COL_tdstOctree_, d_xElementBasesTable, 8, 1, 0, 1, 0)
    D(COL_tdstOctree_, stMinBoundingBox, 12, stMaxBoundingBox, 24)
};
static const struct MNC_tdstWideField_ gs_a_st_COL_tdstOctreeNode_[] = {
    D(COL_tdstOctreeNode_, stMinPart, 0, stMaxPart, 24)
    P(COL_tdstOctreeNode_, p_pstChildList, 24, 1, MNC_M_PointerTo(MNC_E_Wide_COL_tdstOctreeNode_, 1), 8, 0)
    P(COL_tdstOctreeNode_, d_xFaceIndexList, 28, 1, 0, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_DNM_stDynamics[] = {
    E(DNM_stDynamics, m_tdstDynamicsBaseBlock, 0, 1, MNC_E_Wide_DNM_stDynamicsBaseBlock)
    D(DNM_stDynamics, m_tdstDynamicsAdvancedBlock, 332, m_tdstDynamicsAdvancedBlock, 136)
    E(DNM_stDynamics, m_tdstDynamicsComplexBlock, 468, 1, MNC_E_Wide_DNM_stDynamicsComplexBlock)
};
static const struct MNC_tdstWideField_ gs_a_st_DNM_stDynamicsBaseBlock[] = {
    D(DNM_stDynamicsBaseBlock, m_lObjectType, 0, m_lObjectType, 4)
    P(DNM_stDynamicsBaseBlock, m_pCurrentIdCard, 4, 1, 0, 1, 0)
    D(DNM_stDynamicsBaseBlock, ulFlags, 8, m_ucNbFrame, 317)
    P(DNM_stDynamicsBaseBlock, m_pstReport, 328, 1, MNC_E_Wide_DNM_stReport, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_DNM_stDynamicsComplexBlock[] = {
    D(DNM_stDynamicsComplexBlock, m_xTiltIntensity, 0, m_stExternalDatas, 168)
    P(DNM_stDynamicsComplexBlock, m_hPlatform, 168, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    D(DNM_stDynamicsComplexBlock, m_stAbsolutePreviousMatrix, 172, m_stPrevPreviousMatrix, 168)
};
static const struct MNC_tdstWideField_ gs_a_st_DNM_stObstacle[] = {
    D(DNM_stObstacle, m_xRate, 0, m_stContact, 28)
    P(DNM_stObstacle, hMyMaterial, 28, 1, MNC_E_Wide_GMT_tdstGameMaterial_, 1, 0)
    P(DNM_stObstacle, hCollidedMaterial, 32, 1, MNC_E_Wide_GMT_tdstGameMaterial_, 1, 0)
    P(DNM_stObstacle, mp_stSupObj, 36, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_DNM_stReport[] = {
    D(DNM_stReport, m_ulPrevSurfaceState, 0, m_ulCurrSurfaceState, 8)
    E(DNM_stReport, m_stObstacle, 8, 1, MNC_E_Wide_DNM_stObstacle)
    E(DNM_stReport, m_stGround, 48, 1, MNC_E_Wide_DNM_stObstacle)
    E(DNM_stReport, m_stWall, 88, 1, MNC_E_Wide_DNM_stObstacle)
    E(DNM_stReport, m_stCharacter, 128, 1, MNC_E_Wide_DNM_stObstacle)
    E(DNM_stReport, m_stWater, 168, 1, MNC_E_Wide_DNM_stObstacle)
    E(DNM_stReport, m_stCeil, 208, 1, MNC_E_Wide_DNM_stObstacle)
    D(DNM_stReport, m_stAbsolutePrevSpeed, 248, m_cBitField, 113)
};
static const struct MNC_tdstWideField_ gs_a_st_FON_tdstGeneral_[] = {
    D(FON_tdstGeneral_, ulElapsedTime, 0, uwNumberOfLanguages, 10)
    P(FON_tdstGeneral_, d_sLanguageArray, 12, 1, MNC_E_Wide_stLanguage_, 8, 2)
    P(FON_tdstGeneral_, p_stCommonLanguage, 16, 1, MNC_E_Wide_stLanguage_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstDeformationBorder_[] = {
    D(GEO_tdstDeformationBorder_, stLinkNeutralPosition, 0, stLinkNeutralOrientation, 48)
    P(GEO_tdstDeformationBorder_, p_xVertexTable, 48, 1, 0, 1, 0)
    D(GEO_tdstDeformationBorder_, uwNumberOfVertices, 52, Align, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstDeformationVertex_[] = {
    P(GEO_tdstDeformationVertex_, p_stInfluenceTable, 0, 1, 0, 1, 0)
    D(GEO_tdstDeformationVertex_, xVertexIndex, 4, Align, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstElementAlignedBoxes_[] = {
    P(GEO_tdstElementAlignedBoxes_, d_stListOfAlignedBoxes, 0, 1, MNC_E_Wide_GEO_tdstIndexedAlignedBox_, 4, 2)
    D(GEO_tdstElementAlignedBoxes_, xNbAlignedBoxes, 4, xIndexOfParallelBox, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstElementCones_[] = {
    P(GEO_tdstElementCones_, d_stListOfCones, 0, 1, MNC_E_Wide_GEO_tdstIndexedCone_, 4, 2)
    D(GEO_tdstElementCones_, xNbCones, 4, xIndexOfParallelBox, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstElementDeformationSetInfo_[] = {
    P(GEO_tdstElementDeformationSetInfo_, p_stDeformationVertexTable, 0, 1, MNC_E_Wide_GEO_tdstDeformationVertex_, 8, 2)
    P(GEO_tdstElementDeformationSetInfo_, p_stBorderTable, 4, 1, MNC_E_Wide_GEO_tdstDeformationBorder_, 10, 1)
    D(GEO_tdstElementDeformationSetInfo_, xNumberOfDeformationVertex, 8, Align, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstElementFaceMapDescriptors_[] = {
    D(GEO_tdstElementFaceMapDescriptors_, xNbFaces, 0, xNbFaces, 2)
    P(GEO_tdstElementFaceMapDescriptors_, d_stListOfFacesQuadrupled, 4, 1, MNC_E_Wide_GEO_tdstFaceMapTriangle_, 1, 0)
    P(GEO_tdstElementFaceMapDescriptors_, d_stListOfFacesNormals, 8, 1, 0, 1, 0)
    D(GEO_tdstElementFaceMapDescriptors_, xIndexOfParallelBox, 12, xIndexOfParallelBox, 2)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstElementIndexedTriangles_[] = {
    P(GEO_tdstElementIndexedTriangles_, hVisualMaterial, 0, 1, MNC_E_Wide_GLI_tdstMaterial_, 1, 0)
    D(GEO_tdstElementIndexedTriangles_, xNbFaces, 4, xNbUVStages, 6)
    P(GEO_tdstElementIndexedTriangles_, d_stListOfFacesTripled, 12, 1, 0, 1, 0)
    P(GEO_tdstElementIndexedTriangles_, d_stListOfFacesTripledIndexUV, 16, 1, 0, 1, 0)
    P(GEO_tdstElementIndexedTriangles_, d_stListOfFacesNormals, 20, 1, 0, 1, 0)
    P(GEO_tdstElementIndexedTriangles_, d_stListOfElementUV, 24, 1, 0, 1, 0)
    P(GEO_tdstElementIndexedTriangles_, d_stListOfFacesEdges, 28, 1, 0, 1, 0)
    P(GEO_tdstElementIndexedTriangles_, d_stListOfFacesAdjacent, 32, 1, 0, 1, 0)
    P(GEO_tdstElementIndexedTriangles_, d_stListOfIndexUsedByThisElement, 36, 1, 0, 1, 0)
    D(GEO_tdstElementIndexedTriangles_, xNumberOfIndexsUsed, 40, xIndexOfParallelBox, 4)
    P(GEO_tdstElementIndexedTriangles_, p_xSpecialValue, 44, 1, 0, 1, 0)
    D(GEO_tdstElementIndexedTriangles_, bVisibleInPortal, 48, xNbOptimizedVertices, 4)
    P(GEO_tdstElementIndexedTriangles_, a2_d_xOptimizedVertices, 52, 2, 0, 1, 0)
    D(GEO_tdstElementIndexedTriangles_, xNbStripIndices, 60, xNbListTriangles, 4)
    P(GEO_tdstElementIndexedTriangles_, a2_d_xOptimizedIndices, 64, 2, 0, 1, 0)
    D(GEO_tdstElementIndexedTriangles_, ulMultiTextureFunction, 72, lOnlyTextureStage, 8)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstElementLines_[] = {
    D(GEO_tdstElementLines_, xThickness, 0, xThickness, 4)
    P(GEO_tdstElementLines_, d_stListOfLineIndex, 4, 1, 0, 1, 0)
    P(GEO_tdstElementLines_, d_hListOfLinesVisualMaterial, 8, 1, MNC_M_PointerTo(MNC_E_Wide_GLI_tdstMaterial_, 1), 16, 2)
    P(GEO_tdstElementLines_, d_stListOfLinesReceivedLightIntensity, 12, 1, 0, 1, 0)
    D(GEO_tdstElementLines_, xNbLines, 16, xIndexOfParallelBox, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstElementPoints_[] = {
    D(GEO_tdstElementPoints_, xFatness, 0, xFatness, 4)
    P(GEO_tdstElementPoints_, d_xListOfPointIndex, 4, 1, 0, 1, 0)
    P(GEO_tdstElementPoints_, hVisualMaterial, 8, 1, MNC_E_Wide_GLI_tdstMaterial_, 1, 0)
    D(GEO_tdstElementPoints_, xNbPoints, 12, xIndexOfParallelBox, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstElementSpheres_[] = {
    P(GEO_tdstElementSpheres_, d_stListOfSpheres, 0, 1, MNC_E_Wide_GEO_tdstIndexedSphere_, 4, 2)
    D(GEO_tdstElementSpheres_, xNbSpheres, 4, xIndexOfParallelBox, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstElementSprite_[] = {
    P(GEO_tdstElementSprite_, d_stListOfSprites, 0, 1, MNC_E_Wide_GEO_tdstIndexedSprite_, 4, 2)
    D(GEO_tdstElementSprite_, xNbSprites, 4, cFastDraw, 5)
    P(GEO_tdstElementSprite_, p_stOwnerObject, 12, 1, 0, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstElementTMeshes_[] = {
    P(GEO_tdstElementTMeshes_, hVisualMaterial, 0, 1, MNC_E_Wide_GLI_tdstMaterial_, 1, 0)
    D(GEO_tdstElementTMeshes_, xNbMeshAtoms, 4, xNbUV, 6)
    P(GEO_tdstElementTMeshes_, d_stListOfMeshAtoms, 12, 1, 0, 1, 0)
    P(GEO_tdstElementTMeshes_, d_stListOfFacesNormals, 16, 1, 0, 1, 0)
    P(GEO_tdstElementTMeshes_, d_stListOfElementUV, 20, 1, 0, 1, 0)
    D(GEO_tdstElementTMeshes_, xIndexOfParallelBox, 24, xIndexOfParallelBox, 2)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstFaceMapDescriptor_[] = {
    D(GEO_tdstFaceMapDescriptor_, stUVValues, 0, stUVValues, 24)
    P(GEO_tdstFaceMapDescriptor_, hVisualMaterial, 24, 1, MNC_E_Wide_GLI_tdstMaterial_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstFaceMapTriangle_[] = {
    D(GEO_tdstFaceMapTriangle_, stFaceTripled, 0, stFaceTripled, 6)
    P(GEO_tdstFaceMapTriangle_, hFaceMapDescriptor, 8, 1, MNC_E_Wide_GEO_tdstFaceMapDescriptor_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstGeometricObject_[] = {
    P(GEO_tdstGeometricObject_, d_stListOfPoints, 0, 1, 0, 1, 0)
    P(GEO_tdstGeometricObject_, d_stListOfPointsNormals, 4, 1, 0, 1, 0)
    P(GEO_tdstGeometricObject_, d_dfVertexTransparency, 8, 1, MNC_M_PointerTo(0, 1), 8, 0)
    D(GEO_tdstGeometricObject_, ucTransparencyIsDeformed, 12, ucIsDeformed, 2)
    P(GEO_tdstGeometricObject_, d_xListOfElementsTypes, 16, 1, 0, 1, 0)
    P(GEO_tdstGeometricObject_, d_stListOfElements, 20, 1, MNC_M_PointerTo(0, 1), 1, 0)
    P(GEO_tdstGeometricObject_, d_stListOfEdges, 24, 1, 0, 1, 0)
    P(GEO_tdstGeometricObject_, d_stListOfParallelBoxes, 28, 1, 0, 1, 0)
    D(GEO_tdstGeometricObject_, ulType, 32, xBoudingSphereCenter, 28)
    P(GEO_tdstGeometricObject_, d_stListOfEdgesDI, 60, 1, 0, 1, 0)
    D(GEO_tdstGeometricObject_, xNbEdgesDI, 64, ulSpecialDrawFlags, 28)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstIndexedAlignedBox_[] = {
    D(GEO_tdstIndexedAlignedBox_, xMinPoint, 0, xMaxPoint, 4)
    P(GEO_tdstIndexedAlignedBox_, hVisualMaterial, 4, 1, MNC_E_Wide_GLI_tdstMaterial_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstIndexedCone_[] = {
    D(GEO_tdstIndexedCone_, xTopPoint, 0, xBaseRadius, 8)
    P(GEO_tdstIndexedCone_, hVisualMaterial, 8, 1, MNC_E_Wide_GLI_tdstMaterial_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstIndexedSphere_[] = {
    D(GEO_tdstIndexedSphere_, xRadius, 0, xRadius, 4)
    P(GEO_tdstIndexedSphere_, hVisualMaterial, 4, 1, MNC_E_Wide_GLI_tdstMaterial_, 1, 0)
    D(GEO_tdstIndexedSphere_, xCenterPoint, 8, xCenterPoint, 2)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstIndexedSprite_[] = {
    P(GEO_tdstIndexedSprite_, hSprite, 0, 1, MNC_E_Wide_GEO_tdstSprite_, 1, 0)
    D(GEO_tdstIndexedSprite_, stSize, 4, xCenterPoint, 38)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstSprite_[] = {
    D(GEO_tdstSprite_, xNbSprites, 0, xNbSprites, 2)
    P(GEO_tdstSprite_, d_xSpriteDrawMode, 4, 1, 0, 1, 0)
    P(GEO_tdstSprite_, d_xThresholds, 8, 1, 0, 1, 0)
    P(GEO_tdstSprite_, d_xSizeOfSprite, 12, 1, 0, 1, 0)
    P(GEO_tdstSprite_, d_xDisplacementOfSprite, 16, 1, 0, 1, 0)
    P(GEO_tdstSprite_, d_hVisualMaterial, 20, 1, MNC_M_PointerTo(MNC_E_Wide_GLI_tdstMaterial_, 1), 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_GEO_tdstVisualSet_[] = {
    D(GEO_tdstVisualSet_, xLastDistance, 0, xType, 8)
    P(GEO_tdstVisualSet_, d_xThresholdsTable, 8, 1, 0, 1, 0)
    P(GEO_tdstVisualSet_, d_p_stLodDefinitions, 12, 1, MNC_M_PointerTo(0, 1), 4, 2)
    P(GEO_tdstVisualSet_, d_hRLI, 16, 1, MNC_M_PointerTo(0, 1), 1, 0)
    D(GEO_tdstVisualSet_, lNumberOfRLI, 20, lNumberOfRLI, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_GLI_tdstAnimatedTextureNode_[] = {
    P(GLI_tdstAnimatedTextureNode_, p_stTexture, 0, 1, MNC_E_Wide_GLI_tdstTexture_, 1, 0)
    D(GLI_tdstAnimatedTextureNode_, xDisplayTime, 4, xDisplayTime, 4)
    P(GLI_tdstAnimatedTextureNode_, p_stNextDisplayNode, 8, 1, MNC_E_Wide_GLI_tdstAnimatedTextureNode_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_GLI_tdstMaterial_[] = {
    D(GLI_tdstMaterial_, ulMaterialType, 0, dwActualRefreshNumber, 72)
    P(GLI_tdstMaterial_, p_stFistAnimatedTExtureNode, 72, 1, MNC_E_Wide_GLI_tdstAnimatedTextureNode_, 1, 0)
    P(GLI_tdstMaterial_, p_stActualAnimatedTExtureNode, 76, 1, MNC_E_Wide_GLI_tdstAnimatedTextureNode_, 1, 0)
    D(GLI_tdstMaterial_, uwNumberOfDisplayNode, 80, ulNbTextureStages, 24)
    E(GLI_tdstMaterial_, a_stMultiMaterial, 104, 4, MNC_E_Wide_GLI_tdstMultiMaterial_)
};
static const struct MNC_tdstWideField_ gs_a_st_GLI_tdstMultiMaterial_[] = {
    P(GLI_tdstMultiMaterial_, pst_Texture, 0, 1, MNC_E_Wide_GLI_tdstTexture_, 1, 0)
    D(GLI_tdstMultiMaterial_, c_Operator, 4, ulSetMaterialFunction, 68)
};
static const struct MNC_tdstWideField_ gs_a_st_GLI_tdstTexture_[] = {
    D(GLI_tdstTexture_, bIsAvailable, 0, ucQualityLevel, 6)
    P(GLI_tdstTexture_, p_vBitMap, 8, 1, 0, 1, 0)
    P(GLI_tdstTexture_, p_vColorTable, 12, 1, 0, 1, 0)
    P(GLI_tdstTexture_, p_stSpecParam, 16, 1, 0, 1, 0)
    D(GLI_tdstTexture_, ulTextureCaps, 20, ulTypeOfMipMapping, 48)
    P(GLI_tdstTexture_, p_TextureOfSubstitution, 68, 1, MNC_E_Wide_GLI_tdstTexture_, 1, 0)
    D(GLI_tdstTexture_, ucBilinearMode, 72, szFileName, 130)
};
static const struct MNC_tdstWideField_ gs_a_st_GMT_tdstGameMaterial_[] = {
    D(GMT_tdstGameMaterial_, hSoundMaterial, 0, hSoundMaterial, 4)
    P(GMT_tdstGameMaterial_, hCollideMaterial, 4, 1, 0, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_HIE_tdstModifierObject_[] = {
    P(HIE_tdstModifierObject_, p_stGeometricObject, 0, 1, MNC_E_Wide_GEO_tdstGeometricObject_, 1, 0)
    D(HIE_tdstModifierObject_, lMulIntensity, 4, lAddIntensity, 8)
};
static const struct MNC_tdstWideField_ gs_a_st_HIE_tdstSuperObject_[] = {
    D(HIE_tdstSuperObject_, ulTypeOfLinkedObject, 0, ulTypeOfLinkedObject, 4)
    U(HIE_tdstSuperObject_, hLinkedObject, 4, 4, 0)
    P(HIE_tdstSuperObject_, hFirstElementDyn, 8, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(HIE_tdstSuperObject_, hLastElementDyn, 12, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    D(HIE_tdstSuperObject_, lNumberOfElementsDyn, 16, lNumberOfElementsDyn, 4)
    P(HIE_tdstSuperObject_, hNextBrotherDyn, 20, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(HIE_tdstSuperObject_, hPrevBrotherDyn, 24, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(HIE_tdstSuperObject_, hFatherDyn, 28, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(HIE_tdstSuperObject_, hLocalMatrix, 32, 1, 0, 1, 0)
    P(HIE_tdstSuperObject_, hGlobalMatrix, 36, 1, 0, 1, 0)
    D(HIE_tdstSuperObject_, lLastComputeFrame, 40, ulFlags, 12)
    P(HIE_tdstSuperObject_, hVisualBoundingVolume, 52, 1, 0, 1, 0)
    P(HIE_tdstSuperObject_, hCollideBoundingVolume, 56, 1, 0, 1, 0)
    D(HIE_tdstSuperObject_, stSemiLookAtVector, 60, xTransition, 67)
};
static const struct MNC_tdstWideField_ gs_a_st_IPO_tdstInstanciatedPhysicalObject_[] = {
    P(IPO_tdstInstanciatedPhysicalObject_, _hPhysicalObject, 0, 1, MNC_E_Wide_PO_tdstPhysicalObject_, 1, 0)
    P(IPO_tdstInstanciatedPhysicalObject_, _hCurrentRadiosity, 4, 1, MNC_E_Wide_ISI_tdstISI_, 1, 0)
    P(IPO_tdstInstanciatedPhysicalObject_, a_hRadiosity, 8, 1, MNC_M_PointerTo(MNC_E_Wide_ISI_tdstISI_, 1), 0, 255)
    P(IPO_tdstInstanciatedPhysicalObject_, hPortalCamera, 12, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    D(IPO_tdstInstanciatedPhysicalObject_, ulLastTransitionID, 16, fLastRatioUsed, 8)
};
static const struct MNC_tdstWideField_ gs_a_st_IPT_tdstCommandElement_[] = {
    P(IPT_tdstCommandElement_, p_szCommandName, 0, 1, 0, 1, 0)
    P(IPT_tdstCommandElement_, p_szCommand, 4, 1, 0, 1, 0)
    P(IPT_tdstCommandElement_, p_szHelpLine, 8, 1, 0, 1, 0)
    D(IPT_tdstCommandElement_, ucNumberOfParamMin, 12, ucState, 3)
};
static const struct MNC_tdstWideField_ gs_a_st_IPT_tdstDevice_[] = {
    D(IPT_tdstDevice_, ucValideAndActiveDevice, 0, _unknown_00, 4)
    P(IPT_tdstDevice_, hDeviceHandle, 4, 1, MNC_E_Wide_stDevice, 1, 0)
    D(IPT_tdstDevice_, ucPadAndJoyCounter, 8, cJoystickYcenter, 82)
    P(IPT_tdstDevice_, hJoystickAxeX, 92, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(IPT_tdstDevice_, hJoystickAxeY, 96, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(IPT_tdstDevice_, hJoystickAxeZ, 100, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(IPT_tdstDevice_, hJoystickAxeR, 104, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(IPT_tdstDevice_, hKeyUp, 108, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(IPT_tdstDevice_, hKeyDown, 112, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(IPT_tdstDevice_, hKeyLeft, 116, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(IPT_tdstDevice_, hKeyRight, 120, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(IPT_tdstDevice_, hKeySpeedUp, 124, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    D(IPT_tdstDevice_, bCancelKeyboardInertia, 128, _unknown_01, 4)
    P(IPT_tdstDevice_, hJoystickButtons, 132, 16, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(IPT_tdstDevice_, hKeyButtons, 196, 16, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    D(IPT_tdstDevice_, stPadReadingOutput, 260, stPadReadingOutput, 32)
};
static const struct MNC_tdstWideField_ gs_a_st_IPT_tdstEntryElement_[] = {
    D(IPT_tdstEntryElement_, ulNumberOfKeyWordElement, 0, ulNumberOfKeyWordElement, 4)
    P(IPT_tdstEntryElement_, d_stKeyWordElementArray, 4, 1, MNC_E_Wide_IPT_tdstKeyWordElement_, 0, 4)
    P(IPT_tdstEntryElement_, p_szActionName, 8, 1, 0, 1, 0)
    P(IPT_tdstEntryElement_, p_szEntryName, 12, 1, 0, 1, 0)
    D(IPT_tdstEntryElement_, lState, 16, bIsActivate, 9)
};
static const struct MNC_tdstWideField_ gs_a_st_IPT_tdstInput_[] = {
    D(IPT_tdstInput_, ucOnePadActivate, 0, ucOnePadActivate, 1)
    E(IPT_tdstInput_, a_stDevice, 4, 19, MNC_E_Wide_IPT_tdstDevice_)
    D(IPT_tdstInput_, p_ucKeyboardCounter, 5552, ulNumberOfEntryElement, 272)
    P(IPT_tdstInput_, d_stEntryElementArray, 5824, 1, MNC_E_Wide_IPT_tdstEntryElement_, 5820, 4)
    D(IPT_tdstInput_, ulNumberOfCommandElement, 5828, ulNumberOfCommandElement, 4)
    P(IPT_tdstInput_, d_stCommandElementArray, 5832, 1, MNC_E_Wide_IPT_tdstCommandElement_, 5828, 4)
    D(IPT_tdstInput_, sEventHistoricSize, 5836, sEventHistoricSize, 2)
    P(IPT_tdstInput_, hEventHistoric, 5840, 1, 0, 1, 0)
    D(IPT_tdstInput_, bAtLeastOneActionIsValidated, 5844, lIndexInHistoricCommand, 1020)
    P(IPT_tdstInput_, hSearchedCommand, 6864, 1, MNC_E_Wide_IPT_tdstCommandElement_, 1, 0)
    P(IPT_tdstInput_, hSwapCommandMode, 6868, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(IPT_tdstInput_, hClearCommandMode, 6872, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_IPT_tdstKeyAndPadDefine_[] = {
    D(IPT_tdstKeyAndPadDefine_, uwBasedKey, 0, uwBasedKey, 2)
    P(IPT_tdstKeyAndPadDefine_, p_szFrenchKey, 4, 1, 0, 1, 0)
    P(IPT_tdstKeyAndPadDefine_, p_szAmericanKey, 8, 1, 0, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_IPT_tdstKeyWordElement_[] = {
    U(IPT_tdstKeyWordElement_, u_ElementUnion, 0, 4, MNC_E_Wide_IPT_tdstEntryElement_)
    U(IPT_tdstKeyWordElement_, u_ElementUnionDefault, 4, 4, MNC_E_Wide_IPT_tdstEntryElement_)
    D(IPT_tdstKeyWordElement_, ucResult, 8, ucMaxCounterInput, 3)
};
static const struct MNC_tdstWideField_ gs_a_st_ISI_tdstISI_[] = {
    D(ISI_tdstISI_, xNbISILOD, 0, xNbISILOD, 2)
    P(ISI_tdstISI_, d_stISILOD, 4, 1, MNC_E_Wide_ISI_tdstISILOD_, 0, 2)
};
static const struct MNC_tdstWideField_ gs_a_st_ISI_tdstISILOD_[] = {
    D(ISI_tdstISILOD_, xNbVertexRLI, 0, xNbVertexRLI, 2)
    P(ISI_tdstISILOD_, d_stVertexRLI, 4, 1, 0, 1, 0)
    P(ISI_tdstISILOD_, d_fLightMapU, 8, 1, 0, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToALW_tdxHandleToModelListDyn[] = {
    P(LST2_tdstAnchorToALW_tdxHandleToModelListDyn, hFirstElementDyn, 0, 1, MNC_E_Wide_tdstAlwaysModelList_, 1, 0)
    P(LST2_tdstAnchorToALW_tdxHandleToModelListDyn, hLastElementDyn, 4, 1, MNC_E_Wide_tdstAlwaysModelList_, 1, 0)
    D(LST2_tdstAnchorToALW_tdxHandleToModelListDyn, lNumberOfElementsDyn, 8, lNumberOfElementsDyn, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn[] = {
    P(LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn, hFirstElementDyn, 0, 1, MNC_E_Wide_tdstMorphChannelList_, 1, 0)
    P(LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn, hLastElementDyn, 4, 1, MNC_E_Wide_tdstMorphChannelList_, 1, 0)
    D(LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn, lNumberOfElementsDyn, 8, lNumberOfElementsDyn, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn[] = {
    P(LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn, hFirstElementDyn, 0, 1, MNC_E_Wide_CINE_tdstChannelLink_, 1, 0)
    P(LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn, hLastElementDyn, 4, 1, MNC_E_Wide_CINE_tdstChannelLink_, 1, 0)
    D(LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn, lNumberOfElementsDyn, 8, lNumberOfElementsDyn, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn[] = {
    P(LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn, hFirstElementDyn, 0, 1, MNC_E_Wide_CINE_tdstCineActor_, 1, 0)
    P(LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn, hLastElementDyn, 4, 1, MNC_E_Wide_CINE_tdstCineActor_, 1, 0)
    D(LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn, lNumberOfElementsDyn, 8, lNumberOfElementsDyn, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToCINE_tdxHandleToCineDyn[] = {
    P(LST2_tdstAnchorToCINE_tdxHandleToCineDyn, hFirstElementDyn, 0, 1, MNC_E_Wide_CINE_tdstCine_, 1, 0)
    P(LST2_tdstAnchorToCINE_tdxHandleToCineDyn, hLastElementDyn, 4, 1, MNC_E_Wide_CINE_tdstCine_, 1, 0)
    D(LST2_tdstAnchorToCINE_tdxHandleToCineDyn, lNumberOfElementsDyn, 8, lNumberOfElementsDyn, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementOpt[] = {
    P(LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementOpt, hFirstElementSLk, 0, 1, MNC_E_Wide_tdstDemoSOList_, 1, 0)
    P(LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementOpt, hLastElementSLk, 4, 1, MNC_E_Wide_tdstDemoSOList_, 1, 0)
    D(LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementOpt, lNumberOfElementsSLk, 8, lNumberOfElementsSLk, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn[] = {
    P(LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn, hFirstElementDyn, 0, 1, MNC_E_Wide_tdstNodeMainCharacter_, 1, 0)
    P(LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn, hLastElementDyn, 4, 1, MNC_E_Wide_tdstNodeMainCharacter_, 1, 0)
    D(LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn, lNumberOfElementsDyn, 8, lNumberOfElementsDyn, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToSCT_tdxHandleOfLstSoundEventOpt[] = {
    P(LST2_tdstAnchorToSCT_tdxHandleOfLstSoundEventOpt, hFirstElementSLk, 0, 1, MNC_E_Wide_SCT_tdstListOfSoundEvent_, 1, 0)
    P(LST2_tdstAnchorToSCT_tdxHandleOfLstSoundEventOpt, hLastElementSLk, 4, 1, MNC_E_Wide_SCT_tdstListOfSoundEvent_, 1, 0)
    D(LST2_tdstAnchorToSCT_tdxHandleOfLstSoundEventOpt, lNumberOfElementsSLk, 8, lNumberOfElementsSLk, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToSECT_tdxHandleOfElementLstActivityInteractionOpt[] = {
    P(LST2_tdstAnchorToSECT_tdxHandleOfElementLstActivityInteractionOpt, hFirstElementSLk, 0, 1, MNC_E_Wide_SECT_tdstListOfSOSectorsInActivityInteraction_, 1, 0)
    P(LST2_tdstAnchorToSECT_tdxHandleOfElementLstActivityInteractionOpt, hLastElementSLk, 4, 1, MNC_E_Wide_SECT_tdstListOfSOSectorsInActivityInteraction_, 1, 0)
    D(LST2_tdstAnchorToSECT_tdxHandleOfElementLstActivityInteractionOpt, lNumberOfElementsSLk, 8, lNumberOfElementsSLk, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToSECT_tdxHandleOfElementLstCharacterDyn[] = {
    P(LST2_tdstAnchorToSECT_tdxHandleOfElementLstCharacterDyn, hFirstElementDyn, 0, 1, MNC_E_Wide_SECT_tdstListOfSOCharacters_, 1, 0)
    P(LST2_tdstAnchorToSECT_tdxHandleOfElementLstCharacterDyn, hLastElementDyn, 4, 1, MNC_E_Wide_SECT_tdstListOfSOCharacters_, 1, 0)
    D(LST2_tdstAnchorToSECT_tdxHandleOfElementLstCharacterDyn, lNumberOfElementsDyn, 8, lNumberOfElementsDyn, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToSECT_tdxHandleOfElementLstCollisionInteractionOpt[] = {
    P(LST2_tdstAnchorToSECT_tdxHandleOfElementLstCollisionInteractionOpt, hFirstElementSLk, 0, 1, MNC_E_Wide_SECT_tdstListOfSOSectorsInCollisionInteraction_, 1, 0)
    P(LST2_tdstAnchorToSECT_tdxHandleOfElementLstCollisionInteractionOpt, hLastElementSLk, 4, 1, MNC_E_Wide_SECT_tdstListOfSOSectorsInCollisionInteraction_, 1, 0)
    D(LST2_tdstAnchorToSECT_tdxHandleOfElementLstCollisionInteractionOpt, lNumberOfElementsSLk, 8, lNumberOfElementsSLk, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToSECT_tdxHandleOfElementLstDNMLightsDyn[] = {
    P(LST2_tdstAnchorToSECT_tdxHandleOfElementLstDNMLightsDyn, hFirstElementDyn, 0, 1, MNC_E_Wide_SECT_tdstListOfDNMLights_, 1, 0)
    P(LST2_tdstAnchorToSECT_tdxHandleOfElementLstDNMLightsDyn, hLastElementDyn, 4, 1, MNC_E_Wide_SECT_tdstListOfDNMLights_, 1, 0)
    D(LST2_tdstAnchorToSECT_tdxHandleOfElementLstDNMLightsDyn, lNumberOfElementsDyn, 8, lNumberOfElementsDyn, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToSECT_tdxHandleOfElementLstGraphicInteractionOpt[] = {
    P(LST2_tdstAnchorToSECT_tdxHandleOfElementLstGraphicInteractionOpt, hFirstElementSLk, 0, 1, MNC_E_Wide_SECT_tdstListOfSOSectorsInGraphicInteraction_, 1, 0)
    P(LST2_tdstAnchorToSECT_tdxHandleOfElementLstGraphicInteractionOpt, hLastElementSLk, 4, 1, MNC_E_Wide_SECT_tdstListOfSOSectorsInGraphicInteraction_, 1, 0)
    D(LST2_tdstAnchorToSECT_tdxHandleOfElementLstGraphicInteractionOpt, lNumberOfElementsSLk, 8, lNumberOfElementsSLk, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToSECT_tdxHandleOfElementLstSoundInteractionOpt[] = {
    P(LST2_tdstAnchorToSECT_tdxHandleOfElementLstSoundInteractionOpt, hFirstElementSLk, 0, 1, MNC_E_Wide_SECT_tdstListOfSOSectorsInSoundInteraction_, 1, 0)
    P(LST2_tdstAnchorToSECT_tdxHandleOfElementLstSoundInteractionOpt, hLastElementSLk, 4, 1, MNC_E_Wide_SECT_tdstListOfSOSectorsInSoundInteraction_, 1, 0)
    D(LST2_tdstAnchorToSECT_tdxHandleOfElementLstSoundInteractionOpt, lNumberOfElementsSLk, 8, lNumberOfElementsSLk, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToSECT_tdxHandleOfElementLstStaticLightsOpt[] = {
    P(LST2_tdstAnchorToSECT_tdxHandleOfElementLstStaticLightsOpt, hFirstElementSLk, 0, 1, MNC_E_Wide_SECT_tdstListOfStaticLights_, 1, 0)
    P(LST2_tdstAnchorToSECT_tdxHandleOfElementLstStaticLightsOpt, hLastElementSLk, 4, 1, MNC_E_Wide_SECT_tdstListOfStaticLights_, 1, 0)
    D(LST2_tdstAnchorToSECT_tdxHandleOfElementLstStaticLightsOpt, lNumberOfElementsSLk, 8, lNumberOfElementsSLk, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToWP_tdHandleOfArcDyn[] = {
    P(LST2_tdstAnchorToWP_tdHandleOfArcDyn, hFirstElementDyn, 0, 1, MNC_E_Wide_WP_tdstArc_, 1, 0)
    P(LST2_tdstAnchorToWP_tdHandleOfArcDyn, hLastElementDyn, 4, 1, MNC_E_Wide_WP_tdstArc_, 1, 0)
    D(LST2_tdstAnchorToWP_tdHandleOfArcDyn, lNumberOfElementsDyn, 8, lNumberOfElementsDyn, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToWP_tdhGraphNodeDyn[] = {
    P(LST2_tdstAnchorToWP_tdhGraphNodeDyn, hFirstElementDyn, 0, 1, MNC_E_Wide_WP_tdstGraphNode_, 1, 0)
    P(LST2_tdstAnchorToWP_tdhGraphNodeDyn, hLastElementDyn, 4, 1, MNC_E_Wide_WP_tdstGraphNode_, 1, 0)
    D(LST2_tdstAnchorToWP_tdhGraphNodeDyn, lNumberOfElementsDyn, 8, lNumberOfElementsDyn, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToZDX_tdxHandleToGeoZdxListOpt[] = {
    P(LST2_tdstAnchorToZDX_tdxHandleToGeoZdxListOpt, hFirstElementSLk, 0, 1, MNC_E_Wide_tdstCollideZdxList_, 1, 0)
    P(LST2_tdstAnchorToZDX_tdxHandleToGeoZdxListOpt, hLastElementSLk, 4, 1, MNC_E_Wide_tdstCollideZdxList_, 1, 0)
    D(LST2_tdstAnchorToZDX_tdxHandleToGeoZdxListOpt, lNumberOfElementsSLk, 8, lNumberOfElementsSLk, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToZDX_tdxHandleToZdxIndexListOpt[] = {
    P(LST2_tdstAnchorToZDX_tdxHandleToZdxIndexListOpt, hFirstElementSLk, 0, 1, MNC_E_Wide_tdstZdxIndexList_, 1, 0)
    P(LST2_tdstAnchorToZDX_tdxHandleToZdxIndexListOpt, hLastElementSLk, 4, 1, MNC_E_Wide_tdstZdxIndexList_, 1, 0)
    D(LST2_tdstAnchorToZDX_tdxHandleToZdxIndexListOpt, lNumberOfElementsSLk, 8, lNumberOfElementsSLk, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorToZDX_tdxHandleToZoneSetEncapsulationOpt[] = {
    P(LST2_tdstAnchorToZDX_tdxHandleToZoneSetEncapsulationOpt, hFirstElementSLk, 0, 1, MNC_E_Wide_tdstZoneSetEncapsulation_, 1, 0)
    P(LST2_tdstAnchorToZDX_tdxHandleToZoneSetEncapsulationOpt, hLastElementSLk, 4, 1, MNC_E_Wide_tdstZoneSetEncapsulation_, 1, 0)
    D(LST2_tdstAnchorToZDX_tdxHandleToZoneSetEncapsulationOpt, lNumberOfElementsSLk, 8, lNumberOfElementsSLk, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn[] = {
    P(LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn, hFirstElementDyn, 0, 1, MNC_E_Wide_tdstObjectTypeElement_, 1, 0)
    P(LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn, hLastElementDyn, 4, 1, MNC_E_Wide_tdstObjectTypeElement_, 1, 0)
    D(LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn, lNumberOfElementsDyn, 8, lNumberOfElementsDyn, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn[] = {
    P(LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn, hFirstElementDyn, 0, 1, MNC_E_Wide_tdstAlwaysActiveCharacter_, 1, 0)
    P(LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn, hLastElementDyn, 4, 1, MNC_E_Wide_tdstAlwaysActiveCharacter_, 1, 0)
    D(LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn, lNumberOfElementsDyn, 8, lNumberOfElementsDyn, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorTotdxHandleToFamilyListDyn[] = {
    P(LST2_tdstAnchorTotdxHandleToFamilyListDyn, hFirstElementDyn, 0, 1, MNC_E_Wide_tdstFamilyList_, 1, 0)
    P(LST2_tdstAnchorTotdxHandleToFamilyListDyn, hLastElementDyn, 4, 1, MNC_E_Wide_tdstFamilyList_, 1, 0)
    D(LST2_tdstAnchorTotdxHandleToFamilyListDyn, lNumberOfElementsDyn, 8, lNumberOfElementsDyn, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorTotdxHandleToObjectsTablesListOpt[] = {
    P(LST2_tdstAnchorTotdxHandleToObjectsTablesListOpt, hFirstElementSLk, 0, 1, MNC_E_Wide_tdstObjectsTablesList_, 1, 0)
    P(LST2_tdstAnchorTotdxHandleToObjectsTablesListOpt, hLastElementSLk, 4, 1, MNC_E_Wide_tdstObjectsTablesList_, 1, 0)
    D(LST2_tdstAnchorTotdxHandleToObjectsTablesListOpt, lNumberOfElementsSLk, 8, lNumberOfElementsSLk, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorTotdxHandleToProhibitOpt[] = {
    P(LST2_tdstAnchorTotdxHandleToProhibitOpt, hFirstElementSLk, 0, 1, MNC_E_Wide_tdstProhibit_, 1, 0)
    P(LST2_tdstAnchorTotdxHandleToProhibitOpt, hLastElementSLk, 4, 1, MNC_E_Wide_tdstProhibit_, 1, 0)
    D(LST2_tdstAnchorTotdxHandleToProhibitOpt, lNumberOfElementsSLk, 8, lNumberOfElementsSLk, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorTotdxHandleToStateOpt[] = {
    P(LST2_tdstAnchorTotdxHandleToStateOpt, hFirstElementSLk, 0, 1, MNC_E_Wide_tdstState_, 1, 0)
    P(LST2_tdstAnchorTotdxHandleToStateOpt, hLastElementSLk, 4, 1, MNC_E_Wide_tdstState_, 1, 0)
    D(LST2_tdstAnchorTotdxHandleToStateOpt, lNumberOfElementsSLk, 8, lNumberOfElementsSLk, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorTotdxHandleToSubAnimInUseDyn[] = {
    P(LST2_tdstAnchorTotdxHandleToSubAnimInUseDyn, hFirstElementDyn, 0, 1, MNC_E_Wide_tdstSubAnimInUse_, 1, 0)
    P(LST2_tdstAnchorTotdxHandleToSubAnimInUseDyn, hLastElementDyn, 4, 1, MNC_E_Wide_tdstSubAnimInUse_, 1, 0)
    D(LST2_tdstAnchorTotdxHandleToSubAnimInUseDyn, lNumberOfElementsDyn, 8, lNumberOfElementsDyn, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorTotdxHandleToSubAnimOpt[] = {
    P(LST2_tdstAnchorTotdxHandleToSubAnimOpt, hFirstElementSLk, 0, 1, MNC_E_Wide_tdstSubAnim_, 1, 0)
    P(LST2_tdstAnchorTotdxHandleToSubAnimOpt, hLastElementSLk, 4, 1, MNC_E_Wide_tdstSubAnim_, 1, 0)
    D(LST2_tdstAnchorTotdxHandleToSubAnimOpt, lNumberOfElementsSLk, 8, lNumberOfElementsSLk, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_LST2_tdstAnchorTotdxHandleToTransitionOpt[] = {
    P(LST2_tdstAnchorTotdxHandleToTransitionOpt, hFirstElementSLk, 0, 1, MNC_E_Wide_tdstTransition_, 1, 0)
    P(LST2_tdstAnchorTotdxHandleToTransitionOpt, hLastElementSLk, 4, 1, MNC_E_Wide_tdstTransition_, 1, 0)
    D(LST2_tdstAnchorTotdxHandleToTransitionOpt, lNumberOfElementsSLk, 8, lNumberOfElementsSLk, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_MOR_stMorphObject_[] = {
    P(MOR_stMorphObject_, hBaseObject, 0, 1, MNC_E_Wide_GEO_tdstGeometricObject_, 1, 0)
    D(MOR_stMorphObject_, ulNbVectors, 4, ulNbVectors, 4)
    P(MOR_stMorphObject_, d_stMorphVector, 8, 1, 0, 4, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_PO_tdstPhysicalObject_[] = {
    P(PO_tdstPhysicalObject_, _hVisualSet, 0, 1, MNC_E_Wide_GEO_tdstVisualSet_, 1, 0)
    P(PO_tdstPhysicalObject_, _hCollideSet, 4, 1, MNC_E_Wide_tdstPhysicalCollSet_, 1, 0)
    P(PO_tdstPhysicalObject_, _hVisualBoundingVolume, 8, 1, 0, 1, 0)
    P(PO_tdstPhysicalObject_, _hCollideBoundingVolume, 12, 1, 0, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_RND_tdstRandom_[] = {
    D(RND_tdstRandom_, ulSizeOfTable, 0, xInverseMaxValueInTable, 216)
    P(RND_tdstRandom_, p_ulTable, 216, 1, 0, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_SAI_tdstInternalStructure_[] = {
    P(SAI_tdstInternalStructure_, p_stFirstEntry, 0, 1, MNC_E_Wide_SAI_tdstListEntry_, 1, 0)
    P(SAI_tdstInternalStructure_, p_stLastEntry, 4, 1, MNC_E_Wide_SAI_tdstListEntry_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_SAI_tdstListEntry_[] = {
    P(SAI_tdstListEntry_, p_stNextEntry, 0, 1, MNC_E_Wide_SAI_tdstListEntry_, 1, 0)
    P(SAI_tdstListEntry_, p_vDataPointer, 4, 1, 0, 1, 0)
    U(SAI_tdstListEntry_, uData, 8, 8, 0)
    D(SAI_tdstListEntry_, eFlags, 16, ucDummy, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_SCT_tdstListOfSoundEvent_[] = {
    P(SCT_tdstListOfSoundEvent_, hPointerOfSectorSO, 0, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    U(SCT_tdstListOfSoundEvent_, uSoundEvent, 4, 4, 0)
    P(SCT_tdstListOfSoundEvent_, hNextBrotherSLk, 8, 1, MNC_E_Wide_SCT_tdstListOfSoundEvent_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_SECT_tdstListOfDNMLights_[] = {
    P(SECT_tdstListOfDNMLights_, hDNMLights, 0, 1, 0, 1, 0)
    P(SECT_tdstListOfDNMLights_, hNextBrotherDyn, 4, 1, MNC_E_Wide_SECT_tdstListOfDNMLights_, 1, 0)
    P(SECT_tdstListOfDNMLights_, hPrevBrotherDyn, 8, 1, MNC_E_Wide_SECT_tdstListOfDNMLights_, 1, 0)
    P(SECT_tdstListOfDNMLights_, hFatherDyn, 12, 1, MNC_E_Wide_LST2_tdstAnchorToSECT_tdxHandleOfElementLstDNMLightsDyn, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_SECT_tdstListOfSOCharacters_[] = {
    P(SECT_tdstListOfSOCharacters_, hPointerOfCharacter, 0, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(SECT_tdstListOfSOCharacters_, hNextBrotherDyn, 4, 1, MNC_E_Wide_SECT_tdstListOfSOCharacters_, 1, 0)
    P(SECT_tdstListOfSOCharacters_, hPrevBrotherDyn, 8, 1, MNC_E_Wide_SECT_tdstListOfSOCharacters_, 1, 0)
    P(SECT_tdstListOfSOCharacters_, hFatherDyn, 12, 1, MNC_E_Wide_LST2_tdstAnchorToSECT_tdxHandleOfElementLstCharacterDyn, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_SECT_tdstListOfSOSectorsInActivityInteraction_[] = {
    P(SECT_tdstListOfSOSectorsInActivityInteraction_, hPointerOfSectorSO, 0, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(SECT_tdstListOfSOSectorsInActivityInteraction_, hNextBrotherSLk, 4, 1, MNC_E_Wide_SECT_tdstListOfSOSectorsInActivityInteraction_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_SECT_tdstListOfSOSectorsInCollisionInteraction_[] = {
    P(SECT_tdstListOfSOSectorsInCollisionInteraction_, hPointerOfSectorSO, 0, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(SECT_tdstListOfSOSectorsInCollisionInteraction_, hNextBrotherSLk, 4, 1, MNC_E_Wide_SECT_tdstListOfSOSectorsInCollisionInteraction_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_SECT_tdstListOfSOSectorsInGraphicInteraction_[] = {
    D(SECT_tdstListOfSOSectorsInGraphicInteraction_, wLevelOfDetail, 0, cDisplayMode, 3)
    P(SECT_tdstListOfSOSectorsInGraphicInteraction_, hPointerOfSectorSO, 4, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(SECT_tdstListOfSOSectorsInGraphicInteraction_, hNextBrotherSLk, 8, 1, MNC_E_Wide_SECT_tdstListOfSOSectorsInGraphicInteraction_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_SECT_tdstListOfSOSectorsInSoundInteraction_[] = {
    P(SECT_tdstListOfSOSectorsInSoundInteraction_, hPointerOfSectorSO, 0, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    D(SECT_tdstListOfSOSectorsInSoundInteraction_, lVolume, 4, lVolume, 4)
    P(SECT_tdstListOfSOSectorsInSoundInteraction_, hNextBrotherSLk, 8, 1, MNC_E_Wide_SECT_tdstListOfSOSectorsInSoundInteraction_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_SECT_tdstListOfStaticLights_[] = {
    P(SECT_tdstListOfStaticLights_, hStaticLights, 0, 1, 0, 1, 0)
    P(SECT_tdstListOfStaticLights_, hNextBrotherSLk, 4, 1, MNC_E_Wide_SECT_tdstListOfStaticLights_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_SECT_tdstSector_[] = {
    E(SECT_tdstSector_, stListOfCharacters, 0, 1, MNC_E_Wide_LST2_tdstAnchorToSECT_tdxHandleOfElementLstCharacterDyn)
    E(SECT_tdstSector_, stListOfStaticLights, 12, 1, MNC_E_Wide_LST2_tdstAnchorToSECT_tdxHandleOfElementLstStaticLightsOpt)
    E(SECT_tdstSector_, stListOfDNMLights, 24, 1, MNC_E_Wide_LST2_tdstAnchorToSECT_tdxHandleOfElementLstDNMLightsDyn)
    E(SECT_tdstSector_, stListOfSectorsInGraphicInteraction, 36, 1, MNC_E_Wide_LST2_tdstAnchorToSECT_tdxHandleOfElementLstGraphicInteractionOpt)
    E(SECT_tdstSector_, stListOfSectorsInCollisionInteraction, 48, 1, MNC_E_Wide_LST2_tdstAnchorToSECT_tdxHandleOfElementLstCollisionInteractionOpt)
    E(SECT_tdstSector_, stListOfSectorsInActivityInteraction, 60, 1, MNC_E_Wide_LST2_tdstAnchorToSECT_tdxHandleOfElementLstActivityInteractionOpt)
    E(SECT_tdstSector_, stListOfSectorsInSoundInteraction, 72, 1, MNC_E_Wide_LST2_tdstAnchorToSECT_tdxHandleOfElementLstSoundInteractionOpt)
    E(SECT_tdstSector_, stListOfSoundEvent, 84, 1, MNC_E_Wide_LST2_tdstAnchorToSCT_tdxHandleOfLstSoundEventOpt)
    D(SECT_tdstSector_, stMinMaxPoints, 96, cPriority, 32)
    P(SECT_tdstSector_, pSkyVisualMaterial, 128, 1, 0, 1, 0)
    D(SECT_tdstSector_, FogIntensity, 132, FogIntensity, 1)
    P(SECT_tdstSector_, h_PreviousSectorInList, 136, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(SECT_tdstSector_, h_NextSectorInList, 140, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    D(SECT_tdstSector_, lModifierMulIntensity, 144, xTransition, 16)
    U(SECT_tdstSector_, hTransitionSoundEvent, 160, 4, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_VID_tdstGeneral_[] = {
    D(VID_tdstGeneral_, ulTrueNumberOfVideos, 0, ulNumberOfLanguages, 12)
    P(VID_tdstGeneral_, p_stVideos, 12, 1, MNC_E_Wide_VID_tdstVideoDescription_, 4, 4)
    P(VID_tdstGeneral_, a_stVideoLanguages, 16, 1, 0, 8, 4)
    D(VID_tdstGeneral_, stNextVideoToPlay, 20, stNextVideoToPlay, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_VID_tdstVideoDescription_[] = {
    P(VID_tdstVideoDescription_, p_szVideoName, 0, 1, 0, 1, 0)
    P(VID_tdstVideoDescription_, p_szVideoFileName, 4, 1, 0, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_WP_tdstArc_[] = {
    P(WP_tdstArc_, hNextBrotherDyn, 0, 1, MNC_E_Wide_WP_tdstArc_, 1, 0)
    P(WP_tdstArc_, hPrevBrotherDyn, 4, 1, MNC_E_Wide_WP_tdstArc_, 1, 0)
    P(WP_tdstArc_, hFatherDyn, 8, 1, MNC_E_Wide_LST2_tdstAnchorToWP_tdHandleOfArcDyn, 1, 0)
    P(WP_tdstArc_, m_hNode, 12, 1, MNC_E_Wide_WP_tdstGraphNode_, 1, 0)
    D(WP_tdstArc_, m_ulCapability, 16, m_lWeightInit, 16)
};
static const struct MNC_tdstWideField_ gs_a_st_WP_tdstGraph_[] = {
    E(WP_tdstGraph_, m_hListOfNode, 0, 1, MNC_E_Wide_LST2_tdstAnchorToWP_tdhGraphNodeDyn)
};
static const struct MNC_tdstWideField_ gs_a_st_WP_tdstGraphNode_[] = {
    P(WP_tdstGraphNode_, hNextBrotherDyn, 0, 1, MNC_E_Wide_WP_tdstGraphNode_, 1, 0)
    P(WP_tdstGraphNode_, hPrevBrotherDyn, 4, 1, MNC_E_Wide_WP_tdstGraphNode_, 1, 0)
    P(WP_tdstGraphNode_, hFatherDyn, 8, 1, MNC_E_Wide_LST2_tdstAnchorToWP_tdhGraphNodeDyn, 1, 0)
    P(WP_tdstGraphNode_, m_hWayPoint, 12, 1, MNC_E_Wide_WP_tdstWayPoint_, 1, 0)
    D(WP_tdstGraphNode_, m_lTypeOfWP, 16, m_lTypeOfWPInit, 8)
    P(WP_tdstGraphNode_, m_hListOfArc, 24, 1, MNC_E_Wide_WP_tdstListOfArc_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_WP_tdstListOfArc_[] = {
    E(WP_tdstListOfArc_, m_hArc, 0, 1, MNC_E_Wide_LST2_tdstAnchorToWP_tdHandleOfArcDyn)
};
static const struct MNC_tdstWideField_ gs_a_st_WP_tdstWayPoint_[] = {
    D(WP_tdstWayPoint_, m_stVertex, 0, m_xRadius, 16)
    P(WP_tdstWayPoint_, m_hSuperObject, 16, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_stColliderInfo_[] = {
    P(stColliderInfo_, a_stColliderActors, 0, 2, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    D(stColliderInfo_, a_stColliderVectors, 8, a2_ucUnused, 36)
};
static const struct MNC_tdstWideField_ gs_a_st_stDevice[] = {
    D(stDevice, m_uwType, 0, m_uwType, 2)
    P(stDevice, m_p_stCaps, 4, 1, 0, 1, 0)
    P(stDevice, m_p_stState, 8, 1, 0, 1, 0)
    D(stDevice, m_ulLastTimeCount, 12, m_wRecordNumber, 10)
    P(stDevice, m_pvHistoric, 24, 1, 0, 1, 0)
    P(stDevice, m_pfnRead, 28, 1, 0, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_stLanguage_[] = {
    P(stLanguage_, d_pTextsArray, 0, 1, MNC_M_PointerTo(0, 1), 6, 2)
    D(stLanguage_, uwMaxNumberOfTexts, 4, uwNumberOfTexts, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_stMusicMarkerSlot[] = {
    D(stMusicMarkerSlot, szName, 0, szName, 32)
    P(stMusicMarkerSlot, szBuffer, 32, 1, 0, 1, 0)
    D(stMusicMarkerSlot, iBufferSize, 36, iBufferSize, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_tdst3dData_[] = {
    P(tdst3dData_, h_InitialState, 0, 1, MNC_E_Wide_tdstState_, 1, 0)
    P(tdst3dData_, h_CurrentState, 4, 1, MNC_E_Wide_tdstState_, 1, 0)
    P(tdst3dData_, h_FirstStateOfAction, 8, 1, MNC_E_Wide_tdstState_, 1, 0)
    P(tdst3dData_, h_InitialObjectsTable, 12, 1, MNC_E_Wide_tdstObjectsTablesList_, 1, 0)
    P(tdst3dData_, h_CurrentObjectsTable, 16, 1, MNC_E_Wide_tdstObjectsTablesList_, 1, 0)
    P(tdst3dData_, h_Family, 20, 1, MNC_E_Wide_tdstFamilyList_, 1, 0)
    D(tdst3dData_, stGLIObjectMatrix, 24, stGLIObjectMatrix, 84)
    P(tdst3dData_, p_stGLIObjectAbsoluteMatrix, 108, 1, 0, 1, 0)
    D(tdst3dData_, xCurrentFrame, 112, ucNextEvent, 6)
    P(tdst3dData_, d_ucEventActivation, 120, 1, 0, 1, 0)
    P(tdst3dData_, p_stCurrentHieCouples, 124, 1, 0, 1, 0)
    D(tdst3dData_, wCurrentHieNbCouples, 128, wSizeOfArrayOfElts3d, 4)
    P(tdst3dData_, h_StateInLastFrame, 132, 1, MNC_E_Wide_tdstState_, 1, 0)
    P(tdst3dData_, h_WantedState, 136, 1, MNC_E_Wide_tdstState_, 1, 0)
    D(tdst3dData_, xForcedFrame, 140, ucFlagEndOfAnim, 6)
    P(tdst3dData_, hArrayOfChannels, 148, 1, MNC_E_Wide_tdstAChannel_, 152, 4)
    D(tdst3dData_, ulNumberOfChannels, 152, ulNumberOfChannels, 4)
    P(tdst3dData_, hFirstActiveChannel, 156, 1, MNC_E_Wide_tdstAChannel_, 1, 0)
    E(tdst3dData_, stFrame3d, 160, 1, MNC_E_Wide_tdstFrame3d_)
    P(tdst3dData_, hMorphChannelList, 196, 1, MNC_E_Wide_LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn, 1, 0)
    D(tdst3dData_, ulStartTime, 200, bSkipCurrentFrame, 18)
    P(tdst3dData_, p_stShadowVisualMaterial, 220, 1, MNC_E_Wide_GLI_tdstMaterial_, 1, 0)
    P(tdst3dData_, p_stShadowTexture, 224, 1, MNC_E_Wide_GLI_tdstTexture_, 1, 0)
    D(tdst3dData_, xShadowScaleX, 228, xDistNoDEnv, 164)
    E(tdst3dData_, hForSubAnimInUseArray, 392, 1, MNC_E_Wide_LST2_tdstAnchorTotdxHandleToSubAnimInUseDyn)
    P(tdst3dData_, h_CurrentCineActor, 404, 1, MNC_E_Wide_CINE_tdstCineActor_, 1, 0)
    P(tdst3dData_, hSkinMaterial, 408, 4, MNC_E_Wide_GLI_tdstMaterial_, 1, 0)
    D(tdst3dData_, NbSkinMaterials, 424, xSkinIndex, 12)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstAChannel_[] = {
    P(tdstAChannel_, hSupObject, 0, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(tdstAChannel_, hZoomSupObject, 4, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(tdstAChannel_, p_stNextActiveChannel, 8, 1, MNC_E_Wide_tdstAChannel_, 1, 0)
    P(tdstAChannel_, p_stFatherChannel, 12, 1, MNC_E_Wide_tdstAChannel_, 1, 0)
    D(tdstAChannel_, ax_InterpolatedPositions, 16, bActiveChannel, 124)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstActionParam_[] = {
    UN(tdstActionParam_, a_uParam, 0, 0, 12, 0)
    UN(tdstActionParam_, a_uParam, 1, 12, 12, 0)
    UN(tdstActionParam_, a_uParam, 2, 24, 12, 0)
    UN(tdstActionParam_, a_uParam, 3, 36, 12, 0)
    UN(tdstActionParam_, a_uParam, 4, 48, 12, 0)
    UN(tdstActionParam_, a_uParam, 5, 60, 12, 0)
    UN(tdstActionParam_, a_uParam, 6, 72, 12, 0)
    UN(tdstActionParam_, a_uParam, 7, 84, 12, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstActionTable_[] = {
    P(tdstActionTable_, p_stEntry, 0, 1, MNC_E_Wide_tdstActionTableEntry_, 4, 1)
    D(tdstActionTable_, ucNbEntries, 4, ucCurrentEntry, 3)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstActionTableEntry_[] = {
    E(tdstActionTableEntry_, stActionParam, 0, 1, MNC_E_Wide_tdstActionParam_)
    P(tdstActionTableEntry_, p_stNode, 96, 1, MNC_E_Wide_tdstNodeInterpret_, 1, 0)
    D(tdstActionTableEntry_, bUsed, 100, ucNewActionReturn, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstAlways_[] = {
    D(tdstAlways_, ulMaxNumberOfAlways, 0, ulMaxNumberOfAlways, 4)
    E(tdstAlways_, ALW_h_LstAlwaysModel, 4, 1, MNC_E_Wide_LST2_tdstAnchorToALW_tdxHandleToModelListDyn)
    P(tdstAlways_, d_stAlwaysSuperObject, 16, 1, MNC_E_Wide_HIE_tdstSuperObject_, 0, 4)
    P(tdstAlways_, d_stAlwaysEngineObjectInit, 20, 1, MNC_E_Wide_tdstEngineObject_, 0, 4)
    P(tdstAlways_, d_hAlwaysGenerator, 24, 1, MNC_M_PointerTo(MNC_E_Wide_HIE_tdstSuperObject_, 1), 0, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstAlwaysActiveCharacter_[] = {
    P(tdstAlwaysActiveCharacter_, hNextBrotherDyn, 0, 1, MNC_E_Wide_tdstAlwaysActiveCharacter_, 1, 0)
    P(tdstAlwaysActiveCharacter_, hPrevBrotherDyn, 4, 1, MNC_E_Wide_tdstAlwaysActiveCharacter_, 1, 0)
    P(tdstAlwaysActiveCharacter_, hFatherDyn, 8, 1, MNC_E_Wide_LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn, 1, 0)
    P(tdstAlwaysActiveCharacter_, hAlwActSuperObject, 12, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    D(tdstAlwaysActiveCharacter_, bDynamicAlwaysActive, 16, bDynamicAlwaysActive, 1)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstAlwaysModelList_[] = {
    P(tdstAlwaysModelList_, hNextBrotherDyn, 0, 1, MNC_E_Wide_tdstAlwaysModelList_, 1, 0)
    P(tdstAlwaysModelList_, hPrevBrotherDyn, 4, 1, MNC_E_Wide_tdstAlwaysModelList_, 1, 0)
    P(tdstAlwaysModelList_, hFatherDyn, 8, 1, MNC_E_Wide_LST2_tdstAnchorToALW_tdxHandleToModelListDyn, 1, 0)
    D(tdstAlwaysModelList_, otObjectModelType, 12, otObjectModelType, 4)
    P(tdstAlwaysModelList_, p_stAlwaysObject, 16, 1, MNC_E_Wide_tdstEngineObject_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstAnim3d_[] = {
    D(tdstAnim3d_, uwNumberOfFrames, 0, ucMaxNumberOfElements, 4)
    P(tdstAnim3d_, d_stAnimEvent, 4, 1, MNC_E_Wide_tdstEvent_, 14, 1)
    P(tdstAnim3d_, d_stMorphDataArray, 8, 1, 0, 1, 0)
    D(tdstAnim3d_, uwNumOfA3dGENERAL, 12, ucFlagMergeAnim, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstArrayData_[] = {
    P(tdstArrayData_, p_ucPointer, 0, 1, 0, 1, 0)
    D(tdstArrayData_, ulArraySize, 4, ulArraySize, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstBrain_[] = {
    P(tdstBrain_, p_stMind, 0, 1, MNC_E_Wide_AI_tdstMind_, 1, 0)
    P(tdstBrain_, hLastCollidedGoThroughMaterial, 4, 1, MNC_E_Wide_GMT_tdstGameMaterial_, 1, 0)
    D(tdstBrain_, bWarnMechanicsFlag, 8, bActiveDuringTransition, 2)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstCineinfo_[] = {
    P(tdstCineinfo_, hInit, 0, 1, MNC_E_Wide_tdstInternalStructurCineinfo_, 1, 0)
    P(tdstCineinfo_, hCurrent, 4, 1, MNC_E_Wide_tdstInternalStructurCineinfo_, 1, 0)
    P(tdstCineinfo_, hVisibility, 8, 1, MNC_E_Wide_tdstInternalStructurCineinfo_, 1, 0)
    P(tdstCineinfo_, hWork, 12, 1, MNC_E_Wide_tdstInternalStructurCineinfo_, 1, 0)
    D(tdstCineinfo_, stLastFailedOrigin, 16, bCanDoBestPos, 365)
    E(tdstCineinfo_, a10_stTransparentSuperObjectForCamera, 384, 10, MNC_E_Wide_tdstTransparentSuperObjectForCamera_)
    D(tdstCineinfo_, xNumberOfTransparentSuperObjectForCamera, 584, bLightComputation, 15)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstCollSet_[] = {
    P(tdstCollSet_, hZddList, 0, 1, MNC_E_Wide_tdstZdxList_, 1, 0)
    P(tdstCollSet_, hZdeList, 4, 1, MNC_E_Wide_tdstZdxList_, 1, 0)
    P(tdstCollSet_, hZdmList, 8, 1, MNC_E_Wide_tdstZdxList_, 1, 0)
    P(tdstCollSet_, hZdrList, 12, 1, MNC_E_Wide_tdstZdxList_, 1, 0)
    P(tdstCollSet_, hZddActivationList, 16, 1, MNC_E_Wide_tdstCsaList_, 1, 0)
    P(tdstCollSet_, hZdeActivationList, 20, 1, MNC_E_Wide_tdstCsaList_, 1, 0)
    P(tdstCollSet_, hZdmActivationList, 24, 1, MNC_E_Wide_tdstCsaList_, 1, 0)
    P(tdstCollSet_, hZdrActivationList, 28, 1, MNC_E_Wide_tdstCsaList_, 1, 0)
    P(tdstCollSet_, hZddCurrentActivation, 32, 1, MNC_E_Wide_tdstZoneSetList_, 1, 0)
    P(tdstCollSet_, hZdeCurrentActivation, 36, 1, MNC_E_Wide_tdstZoneSetList_, 1, 0)
    P(tdstCollSet_, hZdrCurrentActivation, 40, 1, MNC_E_Wide_tdstZoneSetList_, 1, 0)
    P(tdstCollSet_, hZdmCurrentActivation, 44, 1, MNC_E_Wide_tdstZoneSetList_, 1, 0)
    D(tdstCollSet_, ulFBZddPriviligedZones, 48, ucCollisionFlag, 19)
    E(tdstCollSet_, stColliderInfo, 68, 1, MNC_E_Wide_stColliderInfo_)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstCollideZdxList_[] = {
    P(tdstCollideZdxList_, hNextBrotherSLk, 0, 1, MNC_E_Wide_tdstCollideZdxList_, 1, 0)
    P(tdstCollideZdxList_, hGeoObj, 4, 1, MNC_E_Wide_COL_tdstCollideObject_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstComport_[] = {
    P(tdstComport_, p_stRules, 0, 1, MNC_E_Wide_tdstTreeInterpret_, 8, 1)
    P(tdstComport_, p_stSchedule, 4, 1, MNC_E_Wide_tdstTreeInterpret_, 1, 0)
    D(tdstComport_, ucNbRules, 8, ucNbRules, 1)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstCsaList_[] = {
    E(tdstCsaList_, hZoneSetEncapsulationList, 0, 1, MNC_E_Wide_LST2_tdstAnchorToZDX_tdxHandleToZoneSetEncapsulationOpt)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstDemoSOList_[] = {
    P(tdstDemoSOList_, hNextBrotherSLk, 0, 1, MNC_E_Wide_tdstDemoSOList_, 1, 0)
    P(tdstDemoSOList_, hCharacterSupObject, 4, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    D(tdstDemoSOList_, ucReInit, 8, ucTransparence, 64)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstDsgMem_[] = {
    P(tdstDsgMem_, p_p_stDsgVar, 0, 1, MNC_M_PointerTo(MNC_E_Wide_tdstDsgVar_, 1), 1, 0)
    P(tdstDsgMem_, p_cDsgMemBufferInit, 4, 1, 0, 1, 0)
    P(tdstDsgMem_, p_cDsgMemBuffer, 8, 1, 0, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstDsgVar_[] = {
    P(tdstDsgVar_, p_cDsgMemDefaultInit, 0, 1, 0, 1, 0)
    P(tdstDsgVar_, p_stDsgVarInfo, 4, 1, 0, 1, 0)
    D(tdstDsgVar_, ulSize, 8, ucNbDsgVar, 5)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstDynam_[] = {
    P(tdstDynam_, p_stDynamics, 0, 1, MNC_E_Wide_DNM_stDynamics, 1, 0)
    P(tdstDynam_, p_stParsingDatas, 4, 1, 0, 1, 0)
    D(tdstDynam_, eUsedMechanics, 8, eUsedMechanics, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstEngineObject_[] = {
    P(tdstEngineObject_, h_3dData, 0, 1, MNC_E_Wide_tdst3dData_, 1, 0)
    P(tdstEngineObject_, h_StandardGame, 4, 1, MNC_E_Wide_tdstStandardGame_, 1, 0)
    P(tdstEngineObject_, h_Dynam, 8, 1, MNC_E_Wide_tdstDynam_, 1, 0)
    P(tdstEngineObject_, h_Brain, 12, 1, MNC_E_Wide_tdstBrain_, 1, 0)
    P(tdstEngineObject_, h_Cineinfo, 16, 1, MNC_E_Wide_tdstCineinfo_, 1, 0)
    P(tdstEngineObject_, h_CollSet, 20, 1, MNC_E_Wide_tdstCollSet_, 1, 0)
    P(tdstEngineObject_, h_MSWay, 24, 1, MNC_E_Wide_tdstMSWay_, 1, 0)
    P(tdstEngineObject_, h_MSLight, 28, 1, MNC_E_Wide_tdstMSLight_, 1, 0)
    P(tdstEngineObject_, h_SectInfo, 32, 1, MNC_E_Wide_tdstSectInfo_, 1, 0)
    P(tdstEngineObject_, h_Micro, 36, 1, MNC_E_Wide_tdstMicro_, 1, 0)
    P(tdstEngineObject_, h_MSSound, 40, 1, MNC_E_Wide_tdstMSSound_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstEvent_[] = {
    P(tdstEvent_, p_stfEventInTBL, 0, 1, MNC_E_Wide_tdstEventInTable_, 1, 0)
    D(tdstEvent_, usEventNumberInTBL, 4, uwIsLocalized, 8)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstEventInTable_[] = {
    P(tdstEventInTable_, p_xEvent, 0, 1, 0, 1, 0)
    D(tdstEventInTable_, ucTypeOfEvent, 4, u32SemaphoreId, 8)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstFamilyList_[] = {
    P(tdstFamilyList_, hNextBrotherDyn, 0, 1, MNC_E_Wide_tdstFamilyList_, 1, 0)
    P(tdstFamilyList_, hPrevBrotherDyn, 4, 1, MNC_E_Wide_tdstFamilyList_, 1, 0)
    P(tdstFamilyList_, hFatherDyn, 8, 1, MNC_E_Wide_LST2_tdstAnchorTotdxHandleToFamilyListDyn, 1, 0)
    D(tdstFamilyList_, otObjectFamilyType, 12, otObjectFamilyType, 4)
    E(tdstFamilyList_, hForStateArray, 16, 1, MNC_E_Wide_LST2_tdstAnchorTotdxHandleToStateOpt)
    E(tdstFamilyList_, hForSubAnimArray, 28, 1, MNC_E_Wide_LST2_tdstAnchorTotdxHandleToSubAnimOpt)
    P(tdstFamilyList_, h_DefaultObjectsTable, 40, 1, MNC_E_Wide_tdstObjectsTablesList_, 1, 0)
    E(tdstFamilyList_, hForObjectsTablesList, 44, 1, MNC_E_Wide_LST2_tdstAnchorTotdxHandleToObjectsTablesListOpt)
    P(tdstFamilyList_, hBoundingSphere, 56, 1, 0, 1, 0)
    P(tdstFamilyList_, ax_stLipsSynchValues, 60, 1, 0, 1, 0)
    D(tdstFamilyList_, ulNumberLipSynchValues, 64, ucProperties, 16)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstFrame3d_[] = {
    P(tdstFrame3d_, p_stArrayOfElts3d, 0, 1, 0, 1, 0)
    P(tdstFrame3d_, p_stAngularSpeedMatrix, 4, 1, 0, 1, 0)
    P(tdstFrame3d_, p_stLinearSpeedVector, 8, 1, 0, 1, 0)
    E(tdstFrame3d_, stHierarchy, 12, 1, MNC_E_Wide_tdstPLA_Hierarchy_)
    E(tdstFrame3d_, stDeformation, 20, 1, MNC_E_Wide_tdstPLA_Deformation_)
    P(tdstFrame3d_, p_stAnim, 28, 1, MNC_E_Wide_tdstAnim3d_, 1, 0)
    D(tdstFrame3d_, uwFrameNumber, 32, ucCacheEntry, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstIntelligence_[] = {
    P(tdstIntelligence_, p_p_stScriptAI, 0, 1, MNC_M_PointerTo(MNC_E_Wide_tdstScriptAI_, 1), 1, 0)
    P(tdstIntelligence_, p_stCurrentSchedule, 4, 1, MNC_E_Wide_tdstNodeInterpret_, 1, 0)
    P(tdstIntelligence_, p_stCurrentComport, 8, 1, MNC_E_Wide_tdstComport_, 1, 0)
    P(tdstIntelligence_, p_stPrevComport, 12, 1, MNC_E_Wide_tdstComport_, 1, 0)
    P(tdstIntelligence_, p_stActionTable, 16, 1, MNC_E_Wide_tdstActionTable_, 1, 0)
    P(tdstIntelligence_, p_stComportInit, 20, 1, MNC_E_Wide_tdstComport_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstInternalStructurCineinfo_[] = {
    D(tdstInternalStructurCineinfo_, stShiftTarget, 0, xZMax, 104)
    P(tdstInternalStructurCineinfo_, hSuperObjectTargeted, 104, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(tdstInternalStructurCineinfo_, hSecondSuperObjectTargeted, 108, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    D(tdstInternalStructurCineinfo_, uwDNMFlags, 112, bDebugCamera, 11)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstList_[] = {
    D(tdstList_, ucNbElt, 0, ucMaxSize, 2)
    P(tdstList_, p_hTabElt, 4, 1, MNC_M_PointerTo(MNC_E_Wide_HIE_tdstSuperObject_, 1), 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstListOfMacro_[] = {
    P(tdstListOfMacro_, p_stMacro, 0, 1, MNC_E_Wide_tdstMacro_, 4, 1)
    D(tdstListOfMacro_, ucNbMacro, 4, ucNbMacro, 1)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstMSLight_[] = {
    D(tdstMSLight_, bLocalLight, 0, xGiroAngle, 44)
    P(tdstMSLight_, p_stLight, 44, 1, 0, 1, 0)
    P(tdstMSLight_, p_stVisuLight, 48, 1, MNC_E_Wide_GEO_tdstGeometricObject_, 1, 0)
    P(tdstMSLight_, hLightInSector, 52, 1, MNC_E_Wide_SECT_tdstListOfDNMLights_, 1, 0)
    D(tdstMSLight_, ucNbRLIUse, 56, ucBlendPercent, 8)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstMSSound_[] = {
    D(tdstMSSound_, stRollOff, 0, stRollOff, 12)
    P(tdstMSSound_, hMechaCharacter, 12, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstMSWay_[] = {
    P(tdstMSWay_, m_hPath, 0, 1, MNC_E_Wide_WP_tdstGraph_, 1, 0)
    D(tdstMSWay_, m_lIndex, 4, m_bIsCircular, 5)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstMacro_[] = {
    P(tdstMacro_, p_stInitTree, 0, 1, MNC_E_Wide_tdstTreeInterpret_, 1, 0)
    P(tdstMacro_, p_stCurrentTree, 4, 1, MNC_E_Wide_tdstTreeInterpret_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstMicro_[] = {
    P(tdstMicro_, hMicroMatrix, 0, 1, 0, 1, 0)
    D(tdstMicro_, bIsActive, 4, bIsActive, 1)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstMorphChannelList_[] = {
    P(tdstMorphChannelList_, hNextBrotherDyn, 0, 1, MNC_E_Wide_tdstMorphChannelList_, 1, 0)
    P(tdstMorphChannelList_, hPrevBrotherDyn, 4, 1, MNC_E_Wide_tdstMorphChannelList_, 1, 0)
    P(tdstMorphChannelList_, hFatherDyn, 8, 1, MNC_E_Wide_LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn, 1, 0)
    D(tdstMorphChannelList_, uwChannelNumber, 12, MorphListIndex, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstNodeInterpret_[] = {
    U(tdstNodeInterpret_, uDummy, 0, 4, 0)
    D(tdstNodeInterpret_, uwNodeToSkip, 4, eType, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstNodeMainCharacter_[] = {
    P(tdstNodeMainCharacter_, hNewCharacterForTheNextFrame, 0, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(tdstNodeMainCharacter_, hCharacter, 4, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(tdstNodeMainCharacter_, hNextBrotherDyn, 8, 1, MNC_E_Wide_tdstNodeMainCharacter_, 1, 0)
    P(tdstNodeMainCharacter_, hPrevBrotherDyn, 12, 1, MNC_E_Wide_tdstNodeMainCharacter_, 1, 0)
    P(tdstNodeMainCharacter_, hFatherDyn, 16, 1, MNC_E_Wide_LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstObjectType_[] = {
    E(tdstObjectType_, hFamilyType, 0, 1, MNC_E_Wide_LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn)
    E(tdstObjectType_, hModelType, 12, 1, MNC_E_Wide_LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn)
    E(tdstObjectType_, hPersonalType, 24, 1, MNC_E_Wide_LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstObjectTypeElement_[] = {
    P(tdstObjectTypeElement_, hNextBrotherDyn, 0, 1, MNC_E_Wide_tdstObjectTypeElement_, 1, 0)
    P(tdstObjectTypeElement_, hPrevBrotherDyn, 4, 1, MNC_E_Wide_tdstObjectTypeElement_, 1, 0)
    P(tdstObjectTypeElement_, hFatherDyn, 8, 1, MNC_E_Wide_LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn, 1, 0)
    P(tdstObjectTypeElement_, szName, 12, 1, 0, 1, 0)
    D(tdstObjectTypeElement_, ucElementPriority, 16, ucPermanentId, 2)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstObjectsTableElement_[] = {
    P(tdstObjectsTableElement_, p_stCustomZoom, 0, 1, 0, 1, 0)
    P(tdstObjectsTableElement_, h_Target, 4, 1, 0, 1, 0)
    D(tdstObjectsTableElement_, uwChannelNumber, 8, ucExpression, 9)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstObjectsTablesList_[] = {
    P(tdstObjectsTablesList_, hNextBrotherSLk, 0, 1, MNC_E_Wide_tdstObjectsTablesList_, 1, 0)
    P(tdstObjectsTablesList_, d_stObjectsTable, 4, 1, MNC_E_Wide_tdstObjectsTableElement_, 12, 2)
    P(tdstObjectsTablesList_, d_stInitObjectsTable, 8, 1, MNC_E_Wide_tdstObjectsTableElement_, 12, 2)
    D(tdstObjectsTablesList_, wNumberOfElement, 12, wZDxUsed, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstPLA_Deformation_[] = {
    D(tdstPLA_Deformation_, ulNbOfDeformationLinks, 0, ulNbOfDeformationLinks, 4)
    P(tdstPLA_Deformation_, d_stDeformationLinks, 4, 1, 0, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstPLA_Hierarchy_[] = {
    D(tdstPLA_Hierarchy_, ulNbOfCouples, 0, ulNbOfCouples, 4)
    P(tdstPLA_Hierarchy_, d_stCouples, 4, 1, 0, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstPhysicalCollSet_[] = {
    P(tdstPhysicalCollSet_, hZdm, 0, 1, MNC_E_Wide_COL_tdstCollideObject_, 1, 0)
    P(tdstPhysicalCollSet_, hZdd, 4, 1, MNC_E_Wide_COL_tdstCollideObject_, 1, 0)
    P(tdstPhysicalCollSet_, hZde, 8, 1, MNC_E_Wide_COL_tdstCollideObject_, 1, 0)
    P(tdstPhysicalCollSet_, hZdr, 12, 1, MNC_E_Wide_COL_tdstCollideObject_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstPointerData_[] = {
    P(tdstPointerData_, p_vPointer, 0, 1, 0, 1, 0)
    D(tdstPointerData_, uwBlocAndModuleID, 4, uwBlocAndModuleID, 2)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstProhibit_[] = {
    P(tdstProhibit_, hNextBrotherSLk, 0, 1, MNC_E_Wide_tdstProhibit_, 1, 0)
    P(tdstProhibit_, h_ProhibitedState, 4, 1, MNC_E_Wide_tdstState_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstScriptAI_[] = {
    P(tdstScriptAI_, p_stComport, 0, 1, MNC_E_Wide_tdstComport_, 4, 4)
    D(tdstScriptAI_, ulNbComport, 4, ulNbComport, 4)
    P(tdstScriptAI_, p_stComportInitDefault, 8, 1, MNC_E_Wide_tdstComport_, 1, 0)
    D(tdstScriptAI_, ucActionTableNbEntry, 12, ucActionTableNbEntry, 1)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstSectInfo_[] = {
    P(tdstSectInfo_, hCurrentSector, 0, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(tdstSectInfo_, hNodeInSector, 4, 1, MNC_E_Wide_SECT_tdstListOfSOCharacters_, 1, 0)
    D(tdstSectInfo_, stPreviousPosition, 8, stPreviousPosition, 12)
    P(tdstSectInfo_, hSectorSynchroCharacter, 20, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstStandardGame_[] = {
    D(tdstStandardGame_, otObjectFamilyType, 0, otObjectPersonalType, 12)
    P(tdstStandardGame_, h_SuperObject, 12, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    D(tdstStandardGame_, eInitFlagWhenOutOfZone, 16, a_stCustomVectors, 84)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstState_[] = {
    P(tdstState_, hNextBrotherSLk, 0, 1, MNC_E_Wide_tdstState_, 1, 0)
    P(tdstState_, p_stAnim, 4, 1, MNC_E_Wide_tdstAnim3d_, 1, 0)
    E(tdstState_, hForTransitionArray, 8, 1, MNC_E_Wide_LST2_tdstAnchorTotdxHandleToTransitionOpt)
    E(tdstState_, hForProhibitArray, 20, 1, MNC_E_Wide_LST2_tdstAnchorTotdxHandleToProhibitOpt)
    P(tdstState_, h_NextState, 32, 1, MNC_E_Wide_tdstState_, 1, 0)
    P(tdstState_, h_LinkedMechanicsIdCard, 36, 1, 0, 1, 0)
    P(tdstState_, szLevelList, 40, 1, 0, 1, 0)
    P(tdstState_, szAnimationSectionName, 44, 1, 0, 1, 0)
    D(tdstState_, ucRepeatAnimation, 48, ucCustomBits, 4)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstSubAnim_[] = {
    P(tdstSubAnim_, hNextBrotherSLk, 0, 1, MNC_E_Wide_tdstSubAnim_, 1, 0)
    P(tdstSubAnim_, p_stSubAnim, 4, 1, MNC_E_Wide_tdstAnim3d_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstSubAnimInUse_[] = {
    P(tdstSubAnimInUse_, hNextBrotherDyn, 0, 1, MNC_E_Wide_tdstSubAnimInUse_, 1, 0)
    P(tdstSubAnimInUse_, hPrevBrotherDyn, 4, 1, MNC_E_Wide_tdstSubAnimInUse_, 1, 0)
    P(tdstSubAnimInUse_, hFatherDyn, 8, 1, MNC_E_Wide_LST2_tdstAnchorTotdxHandleToSubAnimInUseDyn, 1, 0)
    P(tdstSubAnimInUse_, p_stTheSubAnim, 12, 1, MNC_E_Wide_tdstSubAnim_, 1, 0)
    P(tdstSubAnimInUse_, d_ucEventActivation, 16, 1, 0, 1, 0)
    D(tdstSubAnimInUse_, ulStartFrame, 20, bMerge, 19)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstSubMapPosition_[] = {
    D(tdstSubMapPosition_, lSubMap, 0, lSubMap, 4)
    P(tdstSubMapPosition_, hPosition, 4, 1, 0, 1, 0)
    P(tdstSubMapPosition_, p_stNextPosition, 8, 1, MNC_E_Wide_tdstSubMapPosition_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstSuperObjectLinks_[] = {
    P(tdstSuperObjectLinks_, h_SPORef, 0, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    D(tdstSuperObjectLinks_, POS_SPO_Init, 4, ulNbLinksAllocated, 92)
    P(tdstSuperObjectLinks_, LinkedObj, 96, 1, MNC_M_PointerTo(0, 1), 88, 4)
    P(tdstSuperObjectLinks_, eTypeOfLinkedObj, 100, 1, 0, 1, 0)
    P(tdstSuperObjectLinks_, POS_InitOfLinkedObj, 104, 1, 0, 1, 0)
    P(tdstSuperObjectLinks_, ePersistenceOfLinkedObj, 108, 1, 0, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstTransition_[] = {
    P(tdstTransition_, hNextBrotherSLk, 0, 1, MNC_E_Wide_tdstTransition_, 1, 0)
    P(tdstTransition_, h_TargetState, 4, 1, MNC_E_Wide_tdstState_, 1, 0)
    P(tdstTransition_, h_StateToGo, 8, 1, MNC_E_Wide_tdstState_, 1, 0)
    D(tdstTransition_, ucLinkingType, 12, ucLinkingType, 1)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstTransparentSuperObjectForCamera_[] = {
    P(tdstTransparentSuperObjectForCamera_, hSuperObject, 0, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    D(tdstTransparentSuperObjectForCamera_, lInitialDrawMask, 4, bIncrease, 13)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstTreeInterpret_[] = {
    P(tdstTreeInterpret_, p_stNodeInterpret, 0, 1, MNC_E_Wide_tdstNodeInterpret_, 1, 0)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstViewportManagement_[] = {
    P(tdstViewportManagement_, hCamera, 0, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(tdstViewportManagement_, hTempCamera, 4, 1, MNC_E_Wide_HIE_tdstSuperObject_, 1, 0)
    P(tdstViewportManagement_, p_stCamera, 8, 1, 0, 1, 0)
    D(tdstViewportManagement_, bValid, 12, bValid, 1)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstZdxIndexList_[] = {
    P(tdstZdxIndexList_, hNextBrotherSLk, 0, 1, MNC_E_Wide_tdstZdxIndexList_, 1, 0)
    D(tdstZdxIndexList_, uwZdxIndex, 4, uwZdxIndex, 2)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstZdxList_[] = {
    E(tdstZdxList_, hGeoZdxList, 0, 1, MNC_E_Wide_LST2_tdstAnchorToZDX_tdxHandleToGeoZdxListOpt)
    D(tdstZdxList_, uwNumberOfZdx, 12, uwNumberOfZdx, 2)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstZoneSetEncapsulation_[] = {
    P(tdstZoneSetEncapsulation_, hNextBrotherSLk, 0, 1, MNC_E_Wide_tdstZoneSetEncapsulation_, 1, 0)
    P(tdstZoneSetEncapsulation_, p_stZoneSetList, 4, 1, MNC_E_Wide_tdstZoneSetList_, 1, 0)
    D(tdstZoneSetEncapsulation_, uwIndex, 8, uwIndex, 2)
};
static const struct MNC_tdstWideField_ gs_a_st_tdstZoneSetList_[] = {
    E(tdstZoneSetList_, hZdxIndexList, 0, 1, MNC_E_Wide_LST2_tdstAnchorToZDX_tdxHandleToZdxIndexListOpt)
};
static const struct MNC_tdstWideField_ gs_a_st_tdst_EntryActions_[] = {
    P(tdst_EntryActions_, hScreenSnapShot, 0, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDisplayModeToggle, 4, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDisplayRaster, 8, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDisplayRasterMode, 12, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDisplayRasterPCU64, 16, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hReinitTheMap, 20, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDisplayOnlyStatic, 24, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDisplayLight, 28, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDisplayZDC, 32, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDisplaySectorInfos, 36, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDisplayWaypoints, 40, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDisplayBoundingVolumes, 44, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDisplayRayTraceSegments, 48, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDisplayActivatedGendoors, 52, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hClearOptionsDisplayed, 56, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hChooseLevel, 60, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hChooseLevelUp, 64, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hChooseLevelDown, 68, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hChooseLevelValidate, 72, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hChooseLevelInvalidate, 76, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hFlyingMode, 80, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hFlyingModeForward, 84, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hFlyingModeBackward, 88, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hFlyingModeUp, 92, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hFlyingModeDown, 96, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hFlyingModeLeft, 100, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hFlyingModeRight, 104, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hFlyingModeLookUp, 108, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hFlyingModeLookDown, 112, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hFlyingModeStrafeLeft, 116, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hFlyingModeStrafeRight, 120, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hFlyingModeDoubleSpeed, 124, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hFlyingModeHalfSpeed, 128, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hMemoryStackLog, 132, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDisplayTextOverScanLimit, 136, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hAltDisplayTextOverScanLimit, 140, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hGliMenu_Activate, 144, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hGliMenu_Next, 148, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hGliMenu_Prev, 152, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hGliMenu_Select, 156, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hGliMenu_Zoom, 160, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hGliMenu_Goto, 164, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hEngineMenu_Display, 168, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hEngineMenu_Enter, 172, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hEngineMenu_Up, 176, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hEngineMenu_Down, 180, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hEngineMenu_Left, 184, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hEngineMenu_Right, 188, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hEngineMenu_NextPage, 192, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hEngineMenu_PrevPage, 196, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hEngineMenu_Shortcut1, 200, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hEngineMenu_Shortcut2, 204, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hEngineMenu_CloseSubMenu, 208, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hEngineMenu_Plus, 212, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hEngineMenu_Less, 216, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hEngineMenu_Help, 220, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hStartStopStep, 224, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hPulseStep, 228, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDebugCamera, 232, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hPS2EnterSelectMode, 236, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hPS2ChangeMap, 240, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hPS2CaptureScreen, 244, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDemoRecord, 248, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDemoInitRecord, 252, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDemoSave, 256, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDemoLoad, 260, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
    P(tdst_EntryActions_, hDemoLaunch, 264, 1, MNC_E_Wide_IPT_tdstEntryElement_, 1, 0)
};

/* SAI_tdstListEntry_ has a long long, which Visual C++ puts at multiples of 8: a few bytes more at the end */
#define T(Type, Size)    { Size, sizeof(struct Type) + sizeof(char[sizeof(void *) != 4 || sizeof(struct Type) == (Size) || sizeof(struct Type) == ((Size) + 7) / 8 * 8 ? 1 : -1]) * 0, sizeof(gs_a_st_##Type) / sizeof(gs_a_st_##Type[0]), gs_a_st_##Type },
const struct MNC_tdstWideType_ MNC_g_a_stWideTypes[MNC_E_Wide_NbTypes] = {
    { 0, 0, 0, NULL },
    T(AI_tdstAIModel_, 20)
    T(AI_tdstMind_, 20)
    T(CINE_Manager_, 100)
    T(CINE_tdstChannelLink_, 20)
    T(CINE_tdstCine_, 288)
    T(CINE_tdstCineActor_, 400)
    T(COL_tdstCollideObject_, 44)
    T(COL_tdstElementAlignedBoxes_, 8)
    T(COL_tdstElementIndexedTriangles_, 36)
    T(COL_tdstElementSpheres_, 8)
    T(COL_tdstIndexedAlignedBox_, 8)
    T(COL_tdstIndexedSphere_, 12)
    T(COL_tdstOctree_, 36)
    T(COL_tdstOctreeNode_, 32)
    T(DNM_stDynamics, 808)
    T(DNM_stDynamicsBaseBlock, 332)
    T(DNM_stDynamicsComplexBlock, 340)
    T(DNM_stObstacle, 40)
    T(DNM_stReport, 364)
    T(FON_tdstGeneral_, 20)
    T(GEO_tdstDeformationBorder_, 56)
    T(GEO_tdstDeformationVertex_, 8)
    T(GEO_tdstElementAlignedBoxes_, 8)
    T(GEO_tdstElementCones_, 8)
    T(GEO_tdstElementDeformationSetInfo_, 12)
    T(GEO_tdstElementFaceMapDescriptors_, 16)
    T(GEO_tdstElementIndexedTriangles_, 80)
    T(GEO_tdstElementLines_, 20)
    T(GEO_tdstElementPoints_, 16)
    T(GEO_tdstElementSpheres_, 8)
    T(GEO_tdstElementSprite_, 16)
    T(GEO_tdstElementTMeshes_, 28)
    T(GEO_tdstFaceMapDescriptor_, 28)
    T(GEO_tdstFaceMapTriangle_, 12)
    T(GEO_tdstGeometricObject_, 92)
    T(GEO_tdstIndexedAlignedBox_, 8)
    T(GEO_tdstIndexedCone_, 12)
    T(GEO_tdstIndexedSphere_, 12)
    T(GEO_tdstIndexedSprite_, 44)
    T(GEO_tdstSprite_, 24)
    T(GEO_tdstVisualSet_, 24)
    T(GLI_tdstAnimatedTextureNode_, 12)
    T(GLI_tdstMaterial_, 392)
    T(GLI_tdstMultiMaterial_, 72)
    T(GLI_tdstTexture_, 204)
    T(GMT_tdstGameMaterial_, 8)
    T(HIE_tdstModifierObject_, 12)
    T(HIE_tdstSuperObject_, 128)
    T(IPO_tdstInstanciatedPhysicalObject_, 24)
    T(IPT_tdstCommandElement_, 16)
    T(IPT_tdstDevice_, 292)
    T(IPT_tdstEntryElement_, 28)
    T(IPT_tdstInput_, 6876)
    T(IPT_tdstKeyAndPadDefine_, 12)
    T(IPT_tdstKeyWordElement_, 12)
    T(ISI_tdstISI_, 8)
    T(ISI_tdstISILOD_, 12)
    T(LST2_tdstAnchorToALW_tdxHandleToModelListDyn, 12)
    T(LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn, 12)
    T(LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn, 12)
    T(LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn, 12)
    T(LST2_tdstAnchorToCINE_tdxHandleToCineDyn, 12)
    T(LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementOpt, 12)
    T(LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn, 12)
    T(LST2_tdstAnchorToSCT_tdxHandleOfLstSoundEventOpt, 12)
    T(LST2_tdstAnchorToSECT_tdxHandleOfElementLstActivityInteractionOpt, 12)
    T(LST2_tdstAnchorToSECT_tdxHandleOfElementLstCharacterDyn, 12)
    T(LST2_tdstAnchorToSECT_tdxHandleOfElementLstCollisionInteractionOpt, 12)
    T(LST2_tdstAnchorToSECT_tdxHandleOfElementLstDNMLightsDyn, 12)
    T(LST2_tdstAnchorToSECT_tdxHandleOfElementLstGraphicInteractionOpt, 12)
    T(LST2_tdstAnchorToSECT_tdxHandleOfElementLstSoundInteractionOpt, 12)
    T(LST2_tdstAnchorToSECT_tdxHandleOfElementLstStaticLightsOpt, 12)
    T(LST2_tdstAnchorToWP_tdHandleOfArcDyn, 12)
    T(LST2_tdstAnchorToWP_tdhGraphNodeDyn, 12)
    T(LST2_tdstAnchorToZDX_tdxHandleToGeoZdxListOpt, 12)
    T(LST2_tdstAnchorToZDX_tdxHandleToZdxIndexListOpt, 12)
    T(LST2_tdstAnchorToZDX_tdxHandleToZoneSetEncapsulationOpt, 12)
    T(LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn, 12)
    T(LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn, 12)
    T(LST2_tdstAnchorTotdxHandleToFamilyListDyn, 12)
    T(LST2_tdstAnchorTotdxHandleToObjectsTablesListOpt, 12)
    T(LST2_tdstAnchorTotdxHandleToProhibitOpt, 12)
    T(LST2_tdstAnchorTotdxHandleToStateOpt, 12)
    T(LST2_tdstAnchorTotdxHandleToSubAnimInUseDyn, 12)
    T(LST2_tdstAnchorTotdxHandleToSubAnimOpt, 12)
    T(LST2_tdstAnchorTotdxHandleToTransitionOpt, 12)
    T(MOR_stMorphObject_, 12)
    T(PO_tdstPhysicalObject_, 16)
    T(RND_tdstRandom_, 220)
    T(SAI_tdstInternalStructure_, 8)
    T(SAI_tdstListEntry_, 20)
    T(SCT_tdstListOfSoundEvent_, 12)
    T(SECT_tdstListOfDNMLights_, 16)
    T(SECT_tdstListOfSOCharacters_, 16)
    T(SECT_tdstListOfSOSectorsInActivityInteraction_, 8)
    T(SECT_tdstListOfSOSectorsInCollisionInteraction_, 8)
    T(SECT_tdstListOfSOSectorsInGraphicInteraction_, 12)
    T(SECT_tdstListOfSOSectorsInSoundInteraction_, 12)
    T(SECT_tdstListOfStaticLights_, 8)
    T(SECT_tdstSector_, 164)
    T(VID_tdstGeneral_, 24)
    T(VID_tdstVideoDescription_, 8)
    T(WP_tdstArc_, 32)
    T(WP_tdstGraph_, 12)
    T(WP_tdstGraphNode_, 28)
    T(WP_tdstListOfArc_, 12)
    T(WP_tdstWayPoint_, 20)
    T(stColliderInfo_, 44)
    T(stDevice, 32)
    T(stLanguage_, 8)
    T(stMusicMarkerSlot, 40)
    T(tdst3dData_, 436)
    T(tdstAChannel_, 140)
    T(tdstActionParam_, 96)
    T(tdstActionTable_, 8)
    T(tdstActionTableEntry_, 104)
    T(tdstAlways_, 28)
    T(tdstAlwaysActiveCharacter_, 20)
    T(tdstAlwaysModelList_, 20)
    T(tdstAnim3d_, 16)
    T(tdstArrayData_, 8)
    T(tdstBrain_, 12)
    T(tdstCineinfo_, 600)
    T(tdstCollSet_, 112)
    T(tdstCollideZdxList_, 8)
    T(tdstComport_, 12)
    T(tdstCsaList_, 12)
    T(tdstDemoSOList_, 72)
    T(tdstDsgMem_, 12)
    T(tdstDsgVar_, 16)
    T(tdstDynam_, 12)
    T(tdstEngineObject_, 44)
    T(tdstEvent_, 12)
    T(tdstEventInTable_, 12)
    T(tdstFamilyList_, 80)
    T(tdstFrame3d_, 36)
    T(tdstIntelligence_, 24)
    T(tdstInternalStructurCineinfo_, 124)
    T(tdstList_, 8)
    T(tdstListOfMacro_, 8)
    T(tdstMSLight_, 64)
    T(tdstMSSound_, 16)
    T(tdstMSWay_, 12)
    T(tdstMacro_, 8)
    T(tdstMicro_, 8)
    T(tdstMorphChannelList_, 16)
    T(tdstNodeInterpret_, 8)
    T(tdstNodeMainCharacter_, 20)
    T(tdstObjectType_, 36)
    T(tdstObjectTypeElement_, 20)
    T(tdstObjectsTableElement_, 20)
    T(tdstObjectsTablesList_, 16)
    T(tdstPLA_Deformation_, 8)
    T(tdstPLA_Hierarchy_, 8)
    T(tdstPhysicalCollSet_, 16)
    T(tdstPointerData_, 8)
    T(tdstProhibit_, 8)
    T(tdstScriptAI_, 16)
    T(tdstSectInfo_, 24)
    T(tdstStandardGame_, 100)
    T(tdstState_, 52)
    T(tdstSubAnim_, 8)
    T(tdstSubAnimInUse_, 40)
    T(tdstSubMapPosition_, 12)
    T(tdstSuperObjectLinks_, 112)
    T(tdstTransition_, 16)
    T(tdstTransparentSuperObjectForCamera_, 20)
    T(tdstTreeInterpret_, 4)
    T(tdstViewportManagement_, 16)
    T(tdstZdxIndexList_, 8)
    T(tdstZdxList_, 16)
    T(tdstZoneSetEncapsulation_, 12)
    T(tdstZoneSetList_, 12)
    T(tdst_EntryActions_, 268)
};
