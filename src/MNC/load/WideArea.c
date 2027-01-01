#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "GEO.h"
#include "HIE.h"
#include "MNC.h"
#include "AI/AIBase/Array.h"
#include "AI/AIBase/DsgMem.h"
#include "AI/AIBase/EnumType.h"
#include "AI/AIBase/List.h"
#include "GAM/STRUCTUR/ObjsTbls.h"
#include "GEO/Element.h"
#include "SPO/HieConst.h"
#include "MEC/dnmdynam.h"
#include "MNC/load/WideArea.h"

/* The files of the levels hold the structures of a 32-bit program. They stay in memory as they are, and whatever has no pointers inside is used
 * there. The structures with pointers are rebuilt beside them: from the pointers of the header everything is followed along the types of
 * WideTab.c, then every structure found gets its new place and is copied. docs/WIDE.md */
#ifdef MNC_WIDE

#if defined(MNC_WIDEN)
#define C_uiGap         64      /* between structures that do not follow each other: whoever reads past the end shall notice */
#else
#define C_uiGap         0
#endif

/* a place in a file: the area and the offset */
#define M_ulPlace(u32AreaId, u32Offset)     ((((unsigned int)(u32AreaId) + 1) << 24) + (u32Offset))
#define M_u32Area(ulPlace)                  (((ulPlace) >> 24) - 1)
#define M_u32Offset(ulPlace)                ((ulPlace) & 0xffffff)
#define C_uiSizeOfPointer32                 4

static struct tdstWideArea_ gs_a_stArea[MNC_C_NbMaxAreas];
static struct tdstFound_ *gs_d_stFound;
static unsigned int gs_uiNbFound, gs_uiMaxFound;
static unsigned int *gs_d_uiHash, gs_uiHashSize;
static unsigned int gs_uiNbRLITables;

static void *fn_p_vAlloc(void *_p_vOld, size_t _uiSize)
{
    void *p_vNew = realloc(_p_vOld, _uiSize);

    if (p_vNew == NULL)
        Erm_fn_vShowError("error", "not enough memory for the level");
    return p_vNew;
}

static ACP_tdxBool fn_bIsLoaded(unsigned int _ulPlace)
{
    unsigned int u32Area = M_u32Area(_ulPlace);

    return u32Area < MNC_C_NbMaxAreas && g_a_pcAreaBasePointers[u32Area] != NULL && g_a_pcAreaBasePointers[u32Area] + M_u32Offset(_ulPlace) < g_a_pcEndOfArea[u32Area];
}

static char *fn_pcInFile(unsigned int _ulPlace)
{
    return g_a_pcAreaBasePointers[M_u32Area(_ulPlace)] + M_u32Offset(_ulPlace);
}

static unsigned int fn_ulRead(unsigned int _ulPlace)
{
    return *(unsigned int *)fn_pcInFile(_ulPlace);
}

static unsigned int fn_uiReadNumber(unsigned int _ulPlace, unsigned int _uiWidth)
{
    if (_uiWidth == 1)
        return *(unsigned char *)fn_pcInFile(_ulPlace);
    return _uiWidth == 2 ? *(unsigned short *)fn_pcInFile(_ulPlace) : fn_ulRead(_ulPlace);
}

static ACP_tdxBool fn_bIsPointer(unsigned int _ulPlace)
{
    unsigned int uiWord = M_u32Offset(_ulPlace) / C_uiSizeOfPointer32;

    return gs_a_stArea[M_u32Area(_ulPlace)].d_ucIsPointer[uiWord / 8] >> uiWord % 8 & 1;
}

static void fn_vSetPointer(unsigned int _ulPlace, unsigned int _ulTo, ACP_tdxBool _bIsPointer)
{
    unsigned int uiWord = M_u32Offset(_ulPlace) / C_uiSizeOfPointer32;
    unsigned char *p_ucBits = &gs_a_stArea[M_u32Area(_ulPlace)].d_ucIsPointer[uiWord / 8];

    *(unsigned int *)fn_pcInFile(_ulPlace) = _ulTo;
    *p_ucBits = (unsigned char)(_bIsPointer ? *p_ucBits | 1 << uiWord % 8 : *p_ucBits & ~(1 << uiWord % 8));
}

static unsigned int fn_uiSize32(unsigned int _uiType)
{
    return _uiType >= MNC_C_uwPointer ? C_uiSizeOfPointer32 : MNC_g_a_stWideTypes[_uiType].uwSize32;
}

/**********************************************************************************************************************
 the variables of the scripts
 **********************************************************************************************************************/

/* what an array of this type holds */
static unsigned int fn_uiElementType(unsigned int _uiArrayType)
{
    static const unsigned char s_a_ucElement[] = {
        eDsgVarType_Integer, eDsgVarType_Float, eDsgVarType_Vector, eDsgVarType_Perso, eDsgVarType_WayPoint, eDsgVarType_Graph, eDsgVarType_Text,
        eDsgVarType_SuperObject, eDsgVarType_SOLinks, eDsgVarType_SoundEvent, eDsgVarType_VisualMaterial };

    return s_a_ucElement[_uiArrayType - eDsgVarType_IntegerArray];
}

static ACP_tdxBool fn_bIsArray(unsigned int _uiType)
{
    return _uiType >= eDsgVarType_IntegerArray && _uiType < eNbDsgVarType;
}

/* the structure a handle of this type leads to; *_p_bHandle: whether it is one at all */
static unsigned int fn_uiTypeOfHandle(unsigned int _uiType, ACP_tdxBool *_p_bHandle)
{
    *_p_bHandle = TRUE;
    switch (_uiType)
    {
    case eDsgVarType_Comport: return MNC_E_Wide_tdstComport_;
    case eDsgVarType_Action: return MNC_E_Wide_tdstState_;
    case eDsgVarType_Input: return MNC_E_Wide_IPT_tdstEntryElement_;
    case eDsgVarType_GameMaterial: return MNC_E_Wide_GMT_tdstGameMaterial_;
    case eDsgVarType_VisualMaterial: return MNC_E_Wide_GLI_tdstMaterial_;
    case eDsgVarType_Perso: return MNC_E_Wide_tdstEngineObject_;
    case eDsgVarType_WayPoint: return MNC_E_Wide_WP_tdstWayPoint_;
    case eDsgVarType_Graph: return MNC_E_Wide_WP_tdstGraph_;
    case eDsgVarType_SuperObject: return MNC_E_Wide_HIE_tdstSuperObject_;
    case eDsgVarType_SOLinks: return MNC_E_Wide_tdstSuperObjectLinks_;
    case eDsgVarType_SoundEvent:
    case eDsgVarType_Light: return MNC_E_Wide_None;
    }
    *_p_bHandle = FALSE;
    return MNC_E_Wide_None;
}

static struct tdstDsgLayout_ gs_stLayout;    /* of the last model asked for */

static const struct tdstDsgLayout_ *fn_p_stDsgLayout(unsigned int _ulModel)
{
    struct tdstDsgVarInfo_ *d_stInfo;
    unsigned int i, j, uiOffset = 0, uiType, uiAlign, uiNb;
    ACP_tdxBool bHandle;

    if (gs_stLayout.ulModel == _ulModel)
        return &gs_stLayout;
    gs_stLayout.ulModel = _ulModel;
    gs_stLayout.uiNb = fn_uiReadNumber(_ulModel + MNC_E_At_tdstDsgVar_ucNbDsgVar, 1);
    if (!fn_bIsPointer(_ulModel + MNC_E_At_tdstDsgVar_p_stDsgVarInfo))
        gs_stLayout.uiNb = 0;
    else
        d_stInfo = (struct tdstDsgVarInfo_ *)fn_pcInFile(fn_ulRead(_ulModel + MNC_E_At_tdstDsgVar_p_stDsgVarInfo));
    for (i = 0; i < gs_stLayout.uiNb; i++)
    {
        for (j = i; j > 0 && gs_stLayout.a_stVar[j - 1].uiOffset32 > d_stInfo[i].ulOffsetInDsgMem; j--)
            gs_stLayout.a_stVar[j] = gs_stLayout.a_stVar[j - 1];
        gs_stLayout.a_stVar[j].uiOffset32 = d_stInfo[i].ulOffsetInDsgMem;
        gs_stLayout.a_stVar[j].uiType = d_stInfo[i].eDsgVarTypeId;
    }
    for (i = 0; i < gs_stLayout.uiNb; i++)
    {
        unsigned int uiEnd = i + 1 < gs_stLayout.uiNb ? gs_stLayout.a_stVar[i + 1].uiOffset32 : fn_ulRead(_ulModel + MNC_E_At_tdstDsgVar_ulSize);
        unsigned int uiSize;

        uiType = gs_stLayout.a_stVar[i].uiType;
        gs_stLayout.a_stVar[i].uiSize32 = uiSize = uiEnd - gs_stLayout.a_stVar[i].uiOffset32;
        uiAlign = gs_stLayout.a_stVar[i].uiOffset32 % 4 == 0 ? 4 : gs_stLayout.a_stVar[i].uiOffset32 % 2 == 0 ? 2 : 1;
        if (fn_bIsArray(uiType))
        {
            uiNb = (uiSize - offsetof(struct tdstArray_, d_ArrayElement)) / C_uiSizeOfPointer32;
            fn_uiTypeOfHandle(fn_uiElementType(uiType), &bHandle);
            if (bHandle)
                uiSize = offsetof(struct tdstArray_, d_ArrayElement) + uiNb * sizeof(void *);
            uiAlign = sizeof(void *);
        }
        else
        {
            fn_uiTypeOfHandle(uiType, &bHandle);
            if (bHandle || uiType == eDsgVarType_List)
            {
                uiSize = fn_ulSizeOfDsgVar(uiType, 0);
                uiAlign = sizeof(void *);
            }
        }
        uiOffset = (uiOffset + uiAlign - 1) / uiAlign * uiAlign;
        gs_stLayout.a_stVar[i].uiOffset = uiOffset;
        uiOffset += uiSize;
    }
    gs_stLayout.uiSize = (uiOffset + sizeof(void *) - 1) / sizeof(void *) * sizeof(void *);
    return &gs_stLayout;
}

/**********************************************************************************************************************
 following the pointers
 **********************************************************************************************************************/

/* the rebuilt structure this place lies in */
static struct tdstFound_ *fn_p_stFindRebuilt(unsigned int _ulPlace)
{
    struct tdstWideArea_ *p_stArea = &gs_a_stArea[M_u32Area(_ulPlace)];
    unsigned int uiFirst = 0, uiLast = p_stArea->uiNbRebuilt;

    while (uiFirst < uiLast)
    {
        unsigned int uiMiddle = (uiFirst + uiLast) / 2;

        if (p_stArea->d_stRebuilt[uiMiddle].ulPlace <= _ulPlace)
            uiFirst = uiMiddle + 1;
        else
            uiLast = uiMiddle;
    }
    if (uiFirst == 0 || _ulPlace >= p_stArea->d_stRebuilt[uiFirst - 1].ulPlace + p_stArea->d_stRebuilt[uiFirst - 1].uiSize32)
        return NULL;
    return &p_stArea->d_stRebuilt[uiFirst - 1];
}

static unsigned int fn_uiHash(unsigned int _ulPlace, unsigned int _uiType)
{
    return (_ulPlace * 0x9e3779b1U ^ _uiType * 0x85ebca77U) >> 7;
}

static void fn_vAddHash(unsigned int _uiFound)
{
    unsigned int i = fn_uiHash(gs_d_stFound[_uiFound].ulPlace, gs_d_stFound[_uiFound].uiType) % gs_uiHashSize;

    while (gs_d_uiHash[i] != 0)
        i = (i + 1) % gs_uiHashSize;
    gs_d_uiHash[i] = _uiFound + 1;
}

static void fn_vAdd(unsigned int _ulPlace, unsigned int _uiType, unsigned int _uiSize32, unsigned int _ulModel)
{
    unsigned int i;

    if (_uiType == MNC_E_Wide_None || _uiSize32 == 0 || !fn_bIsLoaded(_ulPlace) || !fn_bIsLoaded(_ulPlace + _uiSize32 - 1) || fn_p_stFindRebuilt(_ulPlace) != NULL)
        return;
    if (gs_uiNbFound == gs_uiMaxFound)
    {
        gs_uiMaxFound = gs_uiMaxFound ? gs_uiMaxFound * 2 : 0x10000;
        gs_d_stFound = fn_p_vAlloc(gs_d_stFound, gs_uiMaxFound * sizeof(*gs_d_stFound));
        gs_uiHashSize = gs_uiMaxFound * 2 + 1;
        gs_d_uiHash = fn_p_vAlloc(gs_d_uiHash, gs_uiHashSize * sizeof(*gs_d_uiHash));
        memset(gs_d_uiHash, 0, gs_uiHashSize * sizeof(*gs_d_uiHash));
        for (i = 0; i < gs_uiNbFound; i++)
            fn_vAddHash(i);
    }
    for (i = fn_uiHash(_ulPlace, _uiType) % gs_uiHashSize; gs_d_uiHash[i] != 0; i = (i + 1) % gs_uiHashSize)
    {
        if (gs_d_stFound[gs_d_uiHash[i] - 1].ulPlace == _ulPlace && gs_d_stFound[gs_d_uiHash[i] - 1].uiType == _uiType)
            return;
    }
    gs_d_stFound[gs_uiNbFound].ulPlace = _ulPlace;
    gs_d_stFound[gs_uiNbFound].uiType = _uiType;
    gs_d_stFound[gs_uiNbFound].uiSize32 = _uiSize32;
    gs_d_stFound[gs_uiNbFound].ulModel = _ulModel;
    gs_d_stFound[gs_uiNbFound].pcRebuilt = NULL;
    gs_d_uiHash[i] = ++gs_uiNbFound;
}

/* _uiNb structures (or pointers) _uiType where the pointer at this place leads */
static void fn_vFollow(unsigned int _ulPlace, unsigned int _uiType, unsigned int _uiNb)
{
    unsigned int i, ulTo, uiSize32;

    if (_uiType == MNC_E_Wide_None || !fn_bIsPointer(_ulPlace))
        return;
    ulTo = fn_ulRead(_ulPlace);
    for (i = 0; i < _uiNb; i++)
    {
        uiSize32 = fn_uiSize32(_uiType);
        if (_uiType == MNC_E_Wide_DNM_stDynamics && fn_bIsLoaded(ulTo))      /* as long as the actor needs it */
        {
            unsigned int ulEndFlags = fn_ulRead(ulTo + MNC_E_At_DNM_stDynamics_m_tdstDynamicsBaseBlock_ulEndFlags);

            if (!(ulEndFlags & DNM_C_ComplexSize))
                uiSize32 = ulEndFlags & DNM_C_AdvancedSize ? MNC_E_At_DNM_stDynamics_m_tdstDynamicsComplexBlock : MNC_E_At_DNM_stDynamics_m_tdstDynamicsAdvancedBlock;
        }
        fn_vAdd(ulTo + i * fn_uiSize32(_uiType), _uiType, uiSize32, 0);
    }
}

static void fn_vFollowHandle(unsigned int _ulPlace, unsigned int _uiType)
{
    ACP_tdxBool bHandle;

    /* an actor is given by itself or by its super object */
    if (_uiType == eDsgVarType_Perso && fn_bIsPointer(_ulPlace) && fn_bIsLoaded(fn_ulRead(_ulPlace)) && fn_ulRead(fn_ulRead(_ulPlace)) == HIE_C_ulActor)
        _uiType = eDsgVarType_SuperObject;
    fn_vFollow(_ulPlace, fn_uiTypeOfHandle(_uiType, &bHandle), 1);
}

static void fn_vFollowDsgMem(unsigned int _ulPlace, unsigned int _ulModel)
{
    const struct tdstDsgLayout_ *p_stLayout = fn_p_stDsgLayout(_ulModel);
    unsigned int i, j;

    for (i = 0; i < p_stLayout->uiNb; i++)
    {
        unsigned int ulVar = _ulPlace + p_stLayout->a_stVar[i].uiOffset32;
        unsigned int uiType = p_stLayout->a_stVar[i].uiType;

        if (uiType == eDsgVarType_List)
            fn_vFollow(ulVar + MNC_E_At_tdstList_p_hTabElt, MNC_M_PointerTo(MNC_E_Wide_HIE_tdstSuperObject_, 1), fn_uiReadNumber(ulVar + MNC_E_At_tdstList_ucMaxSize, 1));
        else if (fn_bIsArray(uiType))
        {
            for (j = offsetof(struct tdstArray_, d_ArrayElement); j + C_uiSizeOfPointer32 <= p_stLayout->a_stVar[i].uiSize32; j += C_uiSizeOfPointer32)
                fn_vFollowHandle(ulVar + j, fn_uiElementType(uiType));
        }
        else
            fn_vFollowHandle(ulVar, uiType);
    }
}

static unsigned int fn_uiTypeOfNode(unsigned int _uiNode)
{
    switch (_uiNode)
    {
    case E_ti_Button: return MNC_E_Wide_IPT_tdstEntryElement_;
    case E_ti_FamilyRef: return MNC_E_Wide_tdstFamilyList_;
    case E_ti_PersoRef: return MNC_E_Wide_tdstEngineObject_;
    case E_ti_ActionRef: return MNC_E_Wide_tdstState_;
    case E_ti_SuperObjectRef: return MNC_E_Wide_HIE_tdstSuperObject_;
    case E_ti_SOLinksRef: return MNC_E_Wide_tdstSuperObjectLinks_;
    case E_ti_WayPointRef: return MNC_E_Wide_WP_tdstWayPoint_;
    case E_ti_ComportRef: return MNC_E_Wide_tdstComport_;
    case E_ti_ObjectTableRef: return MNC_E_Wide_tdstObjectsTablesList_;
    case E_ti_GameMaterialRef: return MNC_E_Wide_GMT_tdstGameMaterial_;
    case E_ti_VisualMaterialRef: return MNC_E_Wide_GLI_tdstMaterial_;
    case E_ti_ModelRef: return MNC_E_Wide_AI_tdstAIModel_;
    case E_ti_Graph: return MNC_E_Wide_WP_tdstGraph_;
    case E_ti_MacroRef: return MNC_E_Wide_tdstMacro_;
    case E_ti_CineRef: return MNC_E_Wide_CINE_tdstCine_;
    }
    return MNC_E_Wide_None;
}

static unsigned int fn_uiTypeOfLinkedObject(unsigned int _ulType)
{
    switch (_ulType)
    {
    case HIE_C_ulSuperObject: return MNC_E_Wide_HIE_tdstSuperObject_;
    case HIE_C_ulActor: return MNC_E_Wide_tdstEngineObject_;
    case HIE_C_ulSector: return MNC_E_Wide_SECT_tdstSector_;
    case HIE_C_ulPO:
    case HIE_C_ulPO_Mirror: return MNC_E_Wide_PO_tdstPhysicalObject_;
    case HIE_C_ulIPO:
    case HIE_C_ulIPO_Mirror: return MNC_E_Wide_IPO_tdstInstanciatedPhysicalObject_;
    case HIE_C_ulEDT_Geometric: return MNC_E_Wide_GEO_tdstGeometricObject_;
    case HIE_C_ulModifier: return MNC_E_Wide_HIE_tdstModifierObject_;
    }
    return MNC_E_Wide_None;
}

static unsigned int fn_uiTypeOfElement(unsigned int _uiElement)
{
    switch (_uiElement)
    {
    case GEO_C_xElementIndexedTriangles: return MNC_E_Wide_GEO_tdstElementIndexedTriangles_;
    case GEO_C_xElementFaceMapDescriptors: return MNC_E_Wide_GEO_tdstElementFaceMapDescriptors_;
    case GEO_C_xElementSprites: return MNC_E_Wide_GEO_tdstElementSprite_;
    case GEO_C_xElementTMeshes: return MNC_E_Wide_GEO_tdstElementTMeshes_;
    case GEO_C_xElementPoints: return MNC_E_Wide_GEO_tdstElementPoints_;
    case GEO_C_xElementLines: return MNC_E_Wide_GEO_tdstElementLines_;
    case GEO_C_xElementSpheres: return MNC_E_Wide_GEO_tdstElementSpheres_;
    case GEO_C_xElementAlignedBoxes: return MNC_E_Wide_GEO_tdstElementAlignedBoxes_;
    case GEO_C_xElementCones: return MNC_E_Wide_GEO_tdstElementCones_;
    case GEO_C_xElementDeformationSetInfo: return MNC_E_Wide_GEO_tdstElementDeformationSetInfo_;
    }
    return MNC_E_Wide_None;
}

static unsigned int fn_uiTypeOfCollideElement(unsigned int _uiElement)
{
    switch (_uiElement)
    {
    case GEO_C_xElementIndexedTriangles: return MNC_E_Wide_COL_tdstElementIndexedTriangles_;
    case GEO_C_xElementSpheres: return MNC_E_Wide_COL_tdstElementSpheres_;
    case GEO_C_xElementAlignedBoxes: return MNC_E_Wide_COL_tdstElementAlignedBoxes_;
    }
    return MNC_E_Wide_None;
}

/* the elements of an object: an array of types and one of pointers */
static void fn_vFollowElements(unsigned int _ulTypes, unsigned int _ulElements, unsigned int _uiNb, unsigned int (*_pfn_uiType)(unsigned int))
{
    unsigned int i;

    if (!fn_bIsPointer(_ulTypes) || !fn_bIsPointer(_ulElements))
        return;
    fn_vFollow(_ulElements, MNC_C_uwPointer, _uiNb);
    for (i = 0; i < _uiNb; i++)
        fn_vFollow(fn_ulRead(_ulElements) + i * C_uiSizeOfPointer32, _pfn_uiType(fn_uiReadNumber(fn_ulRead(_ulTypes) + i * sizeof(short), sizeof(short))), 1);
}

/* what the types do not say: unions, and arrays whose elements depend on something */
static void fn_vFollowRule(unsigned int _ulPlace, unsigned int _uiType)
{
    unsigned int i, ulTo, ulModel, uiNb;

    switch (_uiType)
    {
    case MNC_E_Wide_HIE_tdstSuperObject_:
        fn_vFollow(_ulPlace + MNC_E_At_HIE_tdstSuperObject_hLinkedObject, fn_uiTypeOfLinkedObject(fn_ulRead(_ulPlace + MNC_E_At_HIE_tdstSuperObject_ulTypeOfLinkedObject)), 1);
        break;
    case MNC_E_Wide_tdstNodeInterpret_:
        i = fn_uiReadNumber(_ulPlace + MNC_E_At_tdstNodeInterpret_eType, 1);
        fn_vFollow(_ulPlace + MNC_E_At_tdstNodeInterpret_uDummy, fn_uiTypeOfNode(i), 1);
        if (i != E_ti_EndTree)
            fn_vAdd(_ulPlace + fn_uiSize32(_uiType), _uiType, fn_uiSize32(_uiType), 0);
        break;
    case MNC_E_Wide_GEO_tdstGeometricObject_:
        fn_vFollowElements(_ulPlace + MNC_E_At_GEO_tdstGeometricObject_d_xListOfElementsTypes, _ulPlace + MNC_E_At_GEO_tdstGeometricObject_d_stListOfElements,
                           fn_uiReadNumber(_ulPlace + MNC_E_At_GEO_tdstGeometricObject_xNbElements, 2), fn_uiTypeOfElement);
        break;
    case MNC_E_Wide_COL_tdstCollideObject_:
        fn_vFollowElements(_ulPlace + MNC_E_At_COL_tdstCollideObject_d_xListOfElementsTypes, _ulPlace + MNC_E_At_COL_tdstCollideObject_d_stListOfElements,
                           fn_uiReadNumber(_ulPlace + MNC_E_At_COL_tdstCollideObject_xNbElements, 2), fn_uiTypeOfCollideElement);
        break;
    case MNC_E_Wide_GEO_tdstVisualSet_:
        if (fn_bIsPointer(_ulPlace + MNC_E_At_GEO_tdstVisualSet_d_p_stLodDefinitions))
        {
            ulTo = fn_ulRead(_ulPlace + MNC_E_At_GEO_tdstVisualSet_d_p_stLodDefinitions);
            uiNb = fn_uiReadNumber(_ulPlace + MNC_E_At_GEO_tdstVisualSet_xNbLodDefinitions, 2);
            for (i = 0; i < uiNb; i++)
                fn_vFollow(ulTo + i * C_uiSizeOfPointer32, fn_uiReadNumber(_ulPlace + MNC_E_At_GEO_tdstVisualSet_xType, 2) ? MNC_E_Wide_MOR_stMorphObject_ : MNC_E_Wide_GEO_tdstGeometricObject_, 1);
        }
        break;
    case MNC_E_Wide_tdstObjectsTableElement_:
        i = fn_uiReadNumber(_ulPlace + MNC_E_At_tdstObjectsTableElement_wTypeOfTarget, 2);
        if (i != C_wTdO_None)
            fn_vFollow(_ulPlace + MNC_E_At_tdstObjectsTableElement_h_Target, i == C_wTdO_PhysicalObject || i == C_wTdO_Mirror ? MNC_E_Wide_PO_tdstPhysicalObject_ : MNC_E_Wide_tdstEventInTable_, 1);
        break;
    case MNC_E_Wide_IPT_tdstKeyAndPadDefine_:
        if (fn_uiReadNumber(_ulPlace + MNC_E_At_IPT_tdstKeyAndPadDefine_uwBasedKey, 2) != 0xffff)
            fn_vAdd(_ulPlace + fn_uiSize32(_uiType), _uiType, fn_uiSize32(_uiType), 0);
        break;
    case MNC_E_Wide_tdstDsgVar_:
        if (fn_bIsPointer(_ulPlace + MNC_E_At_tdstDsgVar_p_stDsgVarInfo))
            fn_vAdd(fn_ulRead(_ulPlace + MNC_E_At_tdstDsgVar_p_stDsgVarInfo), E_Wide_DsgVarInfo, fn_uiReadNumber(_ulPlace + MNC_E_At_tdstDsgVar_ucNbDsgVar, 1) * sizeof(struct tdstDsgVarInfo_), _ulPlace);
        if (fn_bIsPointer(_ulPlace + MNC_E_At_tdstDsgVar_p_cDsgMemDefaultInit))
            fn_vAdd(fn_ulRead(_ulPlace + MNC_E_At_tdstDsgVar_p_cDsgMemDefaultInit), E_Wide_DsgMem, fn_ulRead(_ulPlace + MNC_E_At_tdstDsgVar_ulSize), _ulPlace);
        break;
    case MNC_E_Wide_tdstDsgMem_:
        if (!fn_bIsPointer(_ulPlace + MNC_E_At_tdstDsgMem_p_p_stDsgVar) || !fn_bIsPointer(fn_ulRead(_ulPlace + MNC_E_At_tdstDsgMem_p_p_stDsgVar)))
            break;
        ulModel = fn_ulRead(fn_ulRead(_ulPlace + MNC_E_At_tdstDsgMem_p_p_stDsgVar));
        if (fn_bIsPointer(_ulPlace + MNC_E_At_tdstDsgMem_p_cDsgMemBufferInit))
            fn_vAdd(fn_ulRead(_ulPlace + MNC_E_At_tdstDsgMem_p_cDsgMemBufferInit), E_Wide_DsgMem, fn_ulRead(ulModel + MNC_E_At_tdstDsgVar_ulSize), ulModel);
        if (fn_bIsPointer(_ulPlace + MNC_E_At_tdstDsgMem_p_cDsgMemBuffer))
            fn_vAdd(fn_ulRead(_ulPlace + MNC_E_At_tdstDsgMem_p_cDsgMemBuffer), E_Wide_DsgMem, fn_ulRead(ulModel + MNC_E_At_tdstDsgVar_ulSize), ulModel);
        break;
    }
}

/* everything the pointers of a structure lead to */
static void fn_vFollowStruct(unsigned int _ulPlace, unsigned int _uiType, unsigned int _uiSize32, unsigned int _ulModel)
{
    const struct MNC_tdstWideType_ *p_stType;
    unsigned int i, j, uiNb;

    if (_uiType >= MNC_C_uwPointer)
    {
        fn_vFollow(_ulPlace, _uiType - MNC_C_uwPointer, 1);
        return;
    }
    if (_uiType == E_Wide_DsgMem)
    {
        fn_vFollowDsgMem(_ulPlace, _ulModel);
        return;
    }
    if (_uiType == E_Wide_DsgVarInfo)
        return;
    p_stType = &MNC_g_a_stWideTypes[_uiType];
    for (i = 0; i < p_stType->uiNbFields && p_stType->d_stFields[i].uwOffset32 < _uiSize32; i++)
    {
        const struct MNC_tdstWideField_ *p_stField = &p_stType->d_stFields[i];
        unsigned int ulField = _ulPlace + p_stField->uwOffset32;

        switch (p_stField->ucKind)
        {
        case MNC_E_WidePointer:
            if (p_stField->ucCountWidth == MNC_C_WidthConstant)
                uiNb = p_stField->uwCountOffset;
            else if (p_stField->ucCountWidth == MNC_C_WidthRLITables)
                uiNb = gs_uiNbRLITables;
            else
                uiNb = fn_uiReadNumber(_ulPlace + p_stField->uwCountOffset, p_stField->ucCountWidth);
            for (j = 0; j < p_stField->uwNb; j++)
                fn_vFollow(ulField + j * C_uiSizeOfPointer32, p_stField->uwType, uiNb > 0 ? uiNb : 1);
            break;
        case MNC_E_WideUnion:
            fn_vFollow(ulField, p_stField->uwType, 1);
            break;
        case MNC_E_WideStruct:
            for (j = 0; j < p_stField->uwNb; j++)
                fn_vFollowStruct(ulField + j * fn_uiSize32(p_stField->uwType), p_stField->uwType, fn_uiSize32(p_stField->uwType), 0);
            break;
        }
    }
    fn_vFollowRule(_ulPlace, _uiType);
}

/**********************************************************************************************************************
 rebuilding
 **********************************************************************************************************************/

static unsigned int fn_uiSize(const struct tdstFound_ *_p_stFound)
{
    const struct MNC_tdstWideType_ *p_stType;
    unsigned int i;

    if (_p_stFound->uiType >= MNC_C_uwPointer)
        return sizeof(void *);
    if (_p_stFound->uiType == E_Wide_DsgMem)
        return fn_p_stDsgLayout(_p_stFound->ulModel)->uiSize;
    if (_p_stFound->uiType == E_Wide_DsgVarInfo)
        return _p_stFound->uiSize32;
    p_stType = &MNC_g_a_stWideTypes[_p_stFound->uiType];
    if (_p_stFound->uiSize32 < p_stType->uwSize32)
    {
        for (i = 0; i < p_stType->uiNbFields; i++)
        {
            if (p_stType->d_stFields[i].uwOffset32 >= _p_stFound->uiSize32)
                return p_stType->d_stFields[i].uwOffset;
        }
    }
    return p_stType->uwSize;
}

/* where the byte _uiOffset32 of a structure stands now */
static unsigned int fn_uiOffsetInStruct(unsigned int _uiType, unsigned int _ulModel, unsigned int _uiOffset32)
{
    const struct MNC_tdstWideType_ *p_stType;
    const struct MNC_tdstWideField_ *p_stField;
    unsigned int i;

    if (_uiOffset32 == 0 || _uiType >= MNC_C_uwPointer || _uiType == E_Wide_DsgVarInfo)
        return _uiOffset32;
    if (_uiType == E_Wide_DsgMem)
    {
        const struct tdstDsgLayout_ *p_stLayout = fn_p_stDsgLayout(_ulModel);
        ACP_tdxBool bHandle = FALSE;

        for (i = p_stLayout->uiNb; i > 1 && p_stLayout->a_stVar[i - 1].uiOffset32 > _uiOffset32; i--)
            ;
        if (i == 0)
            return _uiOffset32;
        _uiOffset32 -= p_stLayout->a_stVar[i - 1].uiOffset32;
        if (fn_bIsArray(p_stLayout->a_stVar[i - 1].uiType))
            fn_uiTypeOfHandle(fn_uiElementType(p_stLayout->a_stVar[i - 1].uiType), &bHandle);
        if (bHandle && _uiOffset32 > offsetof(struct tdstArray_, d_ArrayElement))
            _uiOffset32 = offsetof(struct tdstArray_, d_ArrayElement) + (_uiOffset32 - offsetof(struct tdstArray_, d_ArrayElement)) / C_uiSizeOfPointer32 * sizeof(void *);
        return p_stLayout->a_stVar[i - 1].uiOffset + _uiOffset32;
    }
    p_stType = &MNC_g_a_stWideTypes[_uiType];
    for (i = p_stType->uiNbFields; i > 1 && p_stType->d_stFields[i - 1].uwOffset32 > _uiOffset32; i--)
        ;
    p_stField = &p_stType->d_stFields[i - 1];
    _uiOffset32 -= p_stField->uwOffset32;
    switch (p_stField->ucKind)
    {
    case MNC_E_WidePointer:
        return p_stField->uwOffset + _uiOffset32 / C_uiSizeOfPointer32 * sizeof(void *) + _uiOffset32 % C_uiSizeOfPointer32;
    case MNC_E_WideStruct:
        i = _uiOffset32 / fn_uiSize32(p_stField->uwType);
        return p_stField->uwOffset + i * MNC_g_a_stWideTypes[p_stField->uwType].uwSize + fn_uiOffsetInStruct(p_stField->uwType, 0, _uiOffset32 - i * fn_uiSize32(p_stField->uwType));
    }
    return p_stField->uwOffset + _uiOffset32;
}

static void *fn_p_vAddress(unsigned int _ulPlace)
{
    struct tdstFound_ *p_stRebuilt;

    if (M_u32Area(_ulPlace) >= MNC_C_NbMaxAreas || g_a_pcAreaBasePointers[M_u32Area(_ulPlace)] == NULL)
        return NULL;
    p_stRebuilt = fn_p_stFindRebuilt(_ulPlace);
    if (p_stRebuilt == NULL)
        return fn_pcInFile(_ulPlace);
    return p_stRebuilt->pcRebuilt + fn_uiOffsetInStruct(p_stRebuilt->uiType, p_stRebuilt->ulModel, _ulPlace - p_stRebuilt->ulPlace);
}

/* a pointer, or the number that stands in its place */
static void *fn_p_vValue(unsigned int _ulValue, ACP_tdxBool _bIsPointer)
{
    return _bIsPointer ? fn_p_vAddress(_ulValue) : (void *)(ptrdiff_t)(int)_ulValue;
}

static void fn_vCopyPointers(char *_pcDest, unsigned int _ulPlace, unsigned int _uiNb)
{
    unsigned int i;

    for (i = 0; i < _uiNb; i++)
        ((void **)_pcDest)[i] = fn_p_vValue(fn_ulRead(_ulPlace + i * C_uiSizeOfPointer32), fn_bIsPointer(_ulPlace + i * C_uiSizeOfPointer32));
}

static void fn_vCopyDsgMem(char *_pcDest, unsigned int _ulPlace, unsigned int _ulModel)
{
    const struct tdstDsgLayout_ *p_stLayout = fn_p_stDsgLayout(_ulModel);
    const unsigned int uiHead = offsetof(struct tdstArray_, d_ArrayElement);
    unsigned int i;
    ACP_tdxBool bHandle;

    for (i = 0; i < p_stLayout->uiNb; i++)
    {
        unsigned int ulVar = _ulPlace + p_stLayout->a_stVar[i].uiOffset32;
        unsigned int uiType = p_stLayout->a_stVar[i].uiType;
        char *pcVar = _pcDest + p_stLayout->a_stVar[i].uiOffset;

        fn_uiTypeOfHandle(fn_bIsArray(uiType) ? fn_uiElementType(uiType) : uiType, &bHandle);
        if (uiType == eDsgVarType_List)
        {
            memcpy(pcVar, fn_pcInFile(ulVar), MNC_E_At_tdstList_p_hTabElt);
            fn_vCopyPointers((char *)&((struct tdstList_ *)pcVar)->p_hTabElt, ulVar + MNC_E_At_tdstList_p_hTabElt, 1);
        }
        else if (!bHandle)
            memcpy(pcVar, fn_pcInFile(ulVar), p_stLayout->a_stVar[i].uiSize32);
        else if (fn_bIsArray(uiType))
        {
            memcpy(pcVar, fn_pcInFile(ulVar), uiHead);
            fn_vCopyPointers(pcVar + uiHead, ulVar + uiHead, (p_stLayout->a_stVar[i].uiSize32 - uiHead) / C_uiSizeOfPointer32);
        }
        else
            fn_vCopyPointers(pcVar, ulVar, 1);
    }
}

static void fn_vCopyDsgVarInfo(char *_pcDest, unsigned int _ulPlace, unsigned int _ulModel, unsigned int _uiSize)
{
    const struct tdstDsgLayout_ *p_stLayout = fn_p_stDsgLayout(_ulModel);
    struct tdstDsgVarInfo_ *d_stInfo = (struct tdstDsgVarInfo_ *)_pcDest;
    unsigned int i, j;

    memcpy(_pcDest, fn_pcInFile(_ulPlace), _uiSize);
    for (i = 0; i < p_stLayout->uiNb; i++)
    {
        for (j = 0; p_stLayout->a_stVar[j].uiOffset32 != d_stInfo[i].ulOffsetInDsgMem; j++)
            ;
        d_stInfo[i].ulOffsetInDsgMem = p_stLayout->a_stVar[j].uiOffset;
    }
}

static void fn_vCopyStruct(char *_pcDest, unsigned int _ulPlace, unsigned int _uiType, unsigned int _uiSize32, unsigned int _ulModel)
{
    const struct MNC_tdstWideType_ *p_stType;
    unsigned int i, j;

    if (_uiType >= MNC_C_uwPointer)
    {
        fn_vCopyPointers(_pcDest, _ulPlace, 1);
        return;
    }
    if (_uiType == E_Wide_DsgMem)
    {
        fn_vCopyDsgMem(_pcDest, _ulPlace, _ulModel);
        return;
    }
    if (_uiType == E_Wide_DsgVarInfo)
    {
        fn_vCopyDsgVarInfo(_pcDest, _ulPlace, _ulModel, _uiSize32);
        return;
    }
    p_stType = &MNC_g_a_stWideTypes[_uiType];
    for (i = 0; i < p_stType->uiNbFields && p_stType->d_stFields[i].uwOffset32 < _uiSize32; i++)
    {
        const struct MNC_tdstWideField_ *p_stField = &p_stType->d_stFields[i];
        unsigned int ulField = _ulPlace + p_stField->uwOffset32;
        char *pcField = _pcDest + p_stField->uwOffset;

        switch (p_stField->ucKind)
        {
        case MNC_E_WideData:
            memcpy(pcField, fn_pcInFile(ulField), p_stField->uwNb);
            break;
        case MNC_E_WidePointer:
            fn_vCopyPointers(pcField, ulField, p_stField->uwNb);
            break;
        case MNC_E_WideUnion:
            if (fn_bIsPointer(ulField) || p_stField->uwNb == C_uiSizeOfPointer32)
            {
                fn_vCopyPointers(pcField, ulField, 1);
                memcpy(pcField + sizeof(void *), fn_pcInFile(ulField) + C_uiSizeOfPointer32, p_stField->uwNb - C_uiSizeOfPointer32);
            }
            else
                memcpy(pcField, fn_pcInFile(ulField), p_stField->uwNb);
            break;
        case MNC_E_WideStruct:
            for (j = 0; j < p_stField->uwNb; j++)
                fn_vCopyStruct(pcField + j * MNC_g_a_stWideTypes[p_stField->uwType].uwSize, ulField + j * fn_uiSize32(p_stField->uwType), p_stField->uwType, fn_uiSize32(p_stField->uwType), 0);
            break;
        }
    }
    if (_uiType == MNC_E_Wide_tdstDsgVar_)
        ((struct tdstDsgVar_ *)_pcDest)->ulSize = fn_p_stDsgLayout(_ulPlace)->uiSize;
}

static int fn_iCompareFound(const void *_p_vA, const void *_p_vB)
{
    const struct tdstFound_ *p_stA = _p_vA, *p_stB = _p_vB;

    if (p_stA->ulPlace != p_stB->ulPlace)
        return p_stA->ulPlace < p_stB->ulPlace ? -1 : 1;
    if (p_stA->uiSize32 != p_stB->uiSize32)     /* the one around the others first */
        return p_stA->uiSize32 > p_stB->uiSize32 ? -1 : 1;
    return p_stA->uiType < p_stB->uiType ? -1 : p_stA->uiType > p_stB->uiType;
}

/* gives the structures of one area their places; they stand in gs_d_stFound from _uiFirst to _uiEnd, members of others are left out already */
/* the mind of an object that is still to be created is empty, and the file leaves room behind it for the memory of the largest
   model: fn_vSimulateMindAllocationFromAnotherMind fills it. With wider pointers it is at most twice as large */
static unsigned int fn_uiRoomBehind(unsigned int _uiFound, unsigned int _uiEnd)
{
    const struct tdstFound_ *p_stFound = &gs_d_stFound[_uiFound];

    if (p_stFound->uiType != MNC_E_Wide_AI_tdstMind_ || _uiFound + 1 == _uiEnd
        || fn_bIsPointer(p_stFound->ulPlace + MNC_E_At_AI_tdstMind_p_stIntelligence)
        || fn_bIsPointer(p_stFound->ulPlace + MNC_E_At_AI_tdstMind_p_stReflex)
        || fn_bIsPointer(p_stFound->ulPlace + MNC_E_At_AI_tdstMind_p_stDsgMem))
        return 0;
    return (p_stFound[1].ulPlace - p_stFound->ulPlace - p_stFound->uiSize32) * 2;
}

static void fn_vPlace(unsigned int _uiFirst, unsigned int _uiEnd)
{
    struct tdstWideArea_ *p_stArea = &gs_a_stArea[M_u32Area(gs_d_stFound[_uiFirst].ulPlace)];
    unsigned int i;
    size_t uiSize = 0;
    char *pcBlock = NULL;

    for (;;)            /* first the size, then the places */
    {
        for (i = _uiFirst, uiSize = 0; i < _uiEnd; i++)
        {
            struct tdstFound_ *p_stFound = &gs_d_stFound[i];

            if (C_uiGap && i > _uiFirst && p_stFound[-1].ulPlace + p_stFound[-1].uiSize32 != p_stFound->ulPlace)
                uiSize += C_uiGap;
            if (pcBlock != NULL)
                p_stFound->pcRebuilt = pcBlock + uiSize;
            uiSize += (fn_uiSize(p_stFound) + fn_uiRoomBehind(i, _uiEnd) + sizeof(void *) - 1) / sizeof(void *) * sizeof(void *);
        }
        if (pcBlock != NULL)
            break;
        pcBlock = fn_p_vAlloc(NULL, uiSize);
        memset(pcBlock, C_uiGap ? 0xcd : 0, uiSize);
    }
    if (p_stArea->uiNbBlocks == sizeof(p_stArea->a_pcBlock) / sizeof(p_stArea->a_pcBlock[0]))
        Erm_fn_vShowError("error", "too many areas lead into another");
    p_stArea->a_pcBlock[p_stArea->uiNbBlocks] = pcBlock;
    p_stArea->a_uiBlockSize[p_stArea->uiNbBlocks++] = (unsigned int)uiSize;
    p_stArea->d_stRebuilt = fn_p_vAlloc(p_stArea->d_stRebuilt, (p_stArea->uiNbRebuilt + _uiEnd - _uiFirst) * sizeof(*p_stArea->d_stRebuilt));
    memcpy(p_stArea->d_stRebuilt + p_stArea->uiNbRebuilt, gs_d_stFound + _uiFirst, (_uiEnd - _uiFirst) * sizeof(*gs_d_stFound));
    p_stArea->uiNbRebuilt += _uiEnd - _uiFirst;
    if (p_stArea->uiNbBlocks > 1)
        qsort(p_stArea->d_stRebuilt, p_stArea->uiNbRebuilt, sizeof(*p_stArea->d_stRebuilt), fn_iCompareFound);
}

#ifdef MNC_WIDEN
/* pointers the program would find in the file as they are there: none may be left */
static void fn_vReport(unsigned int _u32AreaId)
{
    struct tdstWideArea_ *p_stArea = &gs_a_stArea[_u32AreaId];
    unsigned int i, uiNb = 0, uiLeft = 0;
    static ACP_tdxBool s_bOpen;

    if (!s_bOpen)
        s_bOpen = freopen("wide.log", "w", stderr) != NULL;

    for (i = 0; i + C_uiSizeOfPointer32 <= (unsigned int)(g_a_pcEndOfArea[_u32AreaId] - g_a_pcAreaBasePointers[_u32AreaId]); i += C_uiSizeOfPointer32)
    {
        if (fn_bIsPointer(M_ulPlace(_u32AreaId, i)))
        {
            uiNb++;
            if (fn_p_stFindRebuilt(M_ulPlace(_u32AreaId, i)) == NULL && uiLeft++ < 8)
                fprintf(stderr, "wide: area %u, pointer at %x not rebuilt\n", _u32AreaId, i);
        }
    }
    fprintf(stderr, "wide: area %u, %u structures in %u bytes, %u pointers, %u not rebuilt\n", _u32AreaId, p_stArea->uiNbRebuilt, p_stArea->a_uiBlockSize[0], uiNb, uiLeft);
    fflush(stderr);
}
#endif

/**********************************************************************************************************************
 what the loading calls
 **********************************************************************************************************************/

void MNC_fn_vWideOpenArea(unsigned int _u32AreaId, const struct MNC_tdstPointer_ *_d_stPointers, unsigned int _u32NbPointers, const struct MNC_tdstLink_ *_d_stLinks, unsigned int _u32NbLinks)
{
    struct tdstWideArea_ *p_stArea = &gs_a_stArea[_u32AreaId];
    unsigned int u32Size = (unsigned int)(g_a_pcEndOfArea[_u32AreaId] - g_a_pcAreaBasePointers[_u32AreaId]);
    unsigned int i;

    if (M_u32Offset(u32Size) != u32Size)
        Erm_fn_vShowError("error", "a level file is too large");
    gs_stLayout.ulModel = 0;
    memset(p_stArea, 0, sizeof(*p_stArea));
    p_stArea->d_ucIsPointer = fn_p_vAlloc(NULL, u32Size / 32 + 1);
    memset(p_stArea->d_ucIsPointer, 0, u32Size / 32 + 1);
    for (i = 0; i < _u32NbPointers; i++)
    {
        unsigned int ulPlace = M_ulPlace(_u32AreaId, _d_stPointers[i].u32Offset);

        fn_vSetPointer(ulPlace, M_ulPlace(_d_stPointers[i].u32AreaId, fn_ulRead(ulPlace)), TRUE);
    }
    p_stArea->d_stLinks = fn_p_vAlloc(NULL, (_u32NbLinks + 1) * sizeof(*p_stArea->d_stLinks));
    p_stArea->uiNbLinks = _u32NbLinks;
    p_stArea->bLinksPending = TRUE;
    for (i = 0; i < _u32NbLinks; i++)
    {
        struct tdstWideLink_ *p_stLink = &p_stArea->d_stLinks[i];

        p_stLink->ulPlace = M_ulPlace(_d_stLinks[i].u32AreaId, _d_stLinks[i].u32AreaOffset);
        p_stLink->ulNew = M_ulPlace(_d_stLinks[i].u32CMBAreaId, _d_stLinks[i].u32CMBOffset);
        p_stLink->ulOld = fn_ulRead(p_stLink->ulPlace);
        p_stLink->bOldIsPointer = fn_bIsPointer(p_stLink->ulPlace);
        p_stLink->p_p_vRebuilt = fn_p_stFindRebuilt(p_stLink->ulPlace) ? fn_p_vAddress(p_stLink->ulPlace) : NULL;
        p_stLink->p_vOld = NULL;
        fn_vSetPointer(p_stLink->ulPlace, p_stLink->ulNew, TRUE);
    }
}

static unsigned int fn_ulPlaceOf(const void *_pvInFile)
{
    unsigned int i;

    for (i = 0; i < MNC_C_NbMaxAreas; i++)
    {
        if (g_a_pcAreaBasePointers[i] != NULL && (const char *)_pvInFile >= g_a_pcAreaBasePointers[i] && (const char *)_pvInFile < g_a_pcEndOfArea[i])
            return M_ulPlace(i, (unsigned int)((const char *)_pvInFile - g_a_pcAreaBasePointers[i]));
    }
    return 0;
}

void MNC_fn_vWideAddRoot(const char *_pcHeader, unsigned int _uiType, unsigned int _uiNb, unsigned int _uiSize32)
{
    unsigned int i;

    for (i = 0; i < _uiNb; i++)
        fn_vAdd(fn_ulPlaceOf(_pcHeader) + i * _uiSize32, _uiType, _uiSize32, 0);
}

void MNC_fn_vWideAddPointerRoot(const char *_pcHeader, unsigned int _uiTarget, unsigned int _uiNbTargets)
{
    fn_vAdd(fn_ulPlaceOf(_pcHeader), _uiTarget + MNC_C_uwPointer, C_uiSizeOfPointer32, 0);
    fn_vFollow(fn_ulPlaceOf(_pcHeader), _uiTarget, _uiNbTargets);
}

void MNC_fn_vWideSetNumberOfRLITables(unsigned int _uiNb)
{
    gs_uiNbRLITables = _uiNb;
}

void MNC_fn_vWideCloseArea(void)
{
    unsigned int i, j, uiArea, uiNb, uiEnd;
    struct tdstFound_ *p_stFound;

    /* a link may lead on from a structure that was rebuilt before */
    for (uiArea = 0; uiArea < MNC_C_NbMaxAreas; uiArea++)
    {
        for (j = 0; gs_a_stArea[uiArea].bLinksPending && j < gs_a_stArea[uiArea].uiNbLinks; j++)
        {
            p_stFound = fn_p_stFindRebuilt(gs_a_stArea[uiArea].d_stLinks[j].ulPlace);
            if (p_stFound != NULL)
                fn_vFollowStruct(p_stFound->ulPlace, p_stFound->uiType, p_stFound->uiSize32, p_stFound->ulModel);
        }
    }
    for (i = 0; i < gs_uiNbFound; i++)
        fn_vFollowStruct(gs_d_stFound[i].ulPlace, gs_d_stFound[i].uiType, gs_d_stFound[i].uiSize32, gs_d_stFound[i].ulModel);
    qsort(gs_d_stFound, gs_uiNbFound, sizeof(*gs_d_stFound), fn_iCompareFound);
    for (i = uiNb = uiEnd = 0; i < gs_uiNbFound; i++)
    {
        if (i > 0 && gs_d_stFound[i].ulPlace < uiEnd)       /* a member of the one before */
        {
            if (gs_d_stFound[i].ulPlace + gs_d_stFound[i].uiSize32 > uiEnd)
                fprintf(stderr, "wide: structure %u at %x reaches over the end of structure %u\n", gs_d_stFound[i].uiType, gs_d_stFound[i].ulPlace, gs_d_stFound[uiNb - 1].uiType);
            continue;
        }
        uiEnd = gs_d_stFound[i].ulPlace + gs_d_stFound[i].uiSize32;
        gs_d_stFound[uiNb++] = gs_d_stFound[i];
    }
    for (i = 0; i < uiNb; i = j)
    {
        for (j = i + 1; j < uiNb && M_u32Area(gs_d_stFound[j].ulPlace) == M_u32Area(gs_d_stFound[i].ulPlace); j++)
            ;
        fn_vPlace(i, j);
    }
    for (i = 0; i < uiNb; i++)
        fn_vCopyStruct(gs_d_stFound[i].pcRebuilt, gs_d_stFound[i].ulPlace, gs_d_stFound[i].uiType, gs_d_stFound[i].uiSize32, gs_d_stFound[i].ulModel);
    for (uiArea = 0; uiArea < MNC_C_NbMaxAreas; uiArea++)
    {
        if (!gs_a_stArea[uiArea].bLinksPending)
            continue;
        gs_a_stArea[uiArea].bLinksPending = FALSE;
        for (j = 0; j < gs_a_stArea[uiArea].uiNbLinks; j++)
        {
            struct tdstWideLink_ *p_stLink = &gs_a_stArea[uiArea].d_stLinks[j];

            if (p_stLink->p_p_vRebuilt != NULL)
            {
                p_stLink->p_vOld = *p_stLink->p_p_vRebuilt;
                *p_stLink->p_p_vRebuilt = fn_p_vAddress(p_stLink->ulNew);
            }
            else if (fn_p_stFindRebuilt(p_stLink->ulPlace) != NULL)
            {
                p_stLink->p_p_vRebuilt = fn_p_vAddress(p_stLink->ulPlace);
                p_stLink->p_vOld = fn_p_vValue(p_stLink->ulOld, p_stLink->bOldIsPointer);
            }
        }
#ifdef MNC_WIDEN
        fn_vReport(uiArea);
#endif
    }
    gs_uiNbFound = gs_uiMaxFound = 0;
    free(gs_d_stFound);
    free(gs_d_uiHash);
    gs_d_stFound = NULL;
    gs_d_uiHash = NULL;
}

/* whether a pointer of the program leads into an area, in the file or rebuilt */
static ACP_tdxBool fn_bLeadsInto(const char *_pcPointer, unsigned int _u32AreaId)
{
    struct tdstWideArea_ *p_stArea = &gs_a_stArea[_u32AreaId];
    unsigned int i;

    if (_pcPointer >= g_a_pcAreaBasePointers[_u32AreaId] && _pcPointer <= g_a_pcEndOfArea[_u32AreaId])
        return TRUE;
    for (i = 0; i < p_stArea->uiNbBlocks; i++)
    {
        if (_pcPointer >= p_stArea->a_pcBlock[i] && _pcPointer < p_stArea->a_pcBlock[i] + p_stArea->a_uiBlockSize[i])
            return TRUE;
    }
    return FALSE;
}

/* _bOnlyOwnLinks: what leads somewhere else by now stays */
void MNC_fn_vWideUnloadArea(unsigned int _u32AreaId, ACP_tdxBool _bOnlyOwnLinks)
{
    struct tdstWideArea_ *p_stArea = &gs_a_stArea[_u32AreaId];
    unsigned int i;

    for (i = 0; i < p_stArea->uiNbLinks; i++)
    {
        struct tdstWideLink_ *p_stLink = &p_stArea->d_stLinks[i];

        if (!fn_bIsLoaded(p_stLink->ulPlace))
            continue;
        if (p_stLink->p_p_vRebuilt != NULL && (!_bOnlyOwnLinks || fn_bLeadsInto(*p_stLink->p_p_vRebuilt, _u32AreaId)))
            *p_stLink->p_p_vRebuilt = p_stLink->p_vOld;
        if (!_bOnlyOwnLinks || M_u32Area(fn_ulRead(p_stLink->ulPlace)) == _u32AreaId)
            fn_vSetPointer(p_stLink->ulPlace, p_stLink->ulOld, p_stLink->bOldIsPointer);
    }
    for (i = 0; i < p_stArea->uiNbBlocks; i++)
        free(p_stArea->a_pcBlock[i]);
    free(p_stArea->d_stRebuilt);
    free(p_stArea->d_stLinks);
    free(p_stArea->d_ucIsPointer);
    memset(p_stArea, 0, sizeof(*p_stArea));
}

void *MNC_fn_p_vWideAddress(const void *_pvInFile)
{
    unsigned int ulPlace = fn_ulPlaceOf(_pvInFile);

    return ulPlace ? fn_p_vAddress(ulPlace) : (void *)_pvInFile;
}

char *MNC_fn_pcWideTarget(const char *_pcPointer)
{
    unsigned int ulPlace = fn_ulPlaceOf(_pcPointer);

    return fn_bIsPointer(ulPlace) ? fn_pcInFile(fn_ulRead(ulPlace)) : NULL;
}

unsigned int MNC_fn_uiWideRead(const char *_pcHeader, unsigned int _uiSize32, void *_p_vDest)
{
    unsigned int ulPlace = fn_ulPlaceOf(_pcHeader), uiSize = _uiSize32;
    struct tdstFound_ *p_stRebuilt = fn_p_stFindRebuilt(ulPlace);

    if (p_stRebuilt != NULL)
        uiSize = fn_uiSize(p_stRebuilt);
    memcpy(_p_vDest, fn_p_vAddress(ulPlace), uiSize);
    return uiSize;
}

#endif
