#include <stddef.h>
#include "AI.h"
#include "GAM.h"
#include "GLI.h"
#include "IPO.h"
#include "IPT.h"
#include "MNC.h"
#include "PLD.h"
#include "VID.h"
#include "GLI/Specif/PC_TextureFormat.h"
#include "GAM/PlayAnim/Interpol/a3x_glob.h"

/* Where pointers are wider than in the files: names the structures and pointers the header of a file begins with, in the order in which
 * pld_call.c reads them afterwards, and has everything rebuilt that they lead to (MNC/load/WideArea.c). */
#ifdef MNC_WIDE

static char *gs_pcHeader;

static unsigned int fn_ulNumber(void)
{
    gs_pcHeader += 4;
    return *(unsigned int *)(gs_pcHeader - 4);
}

/* a pointer to _uiNb structures, or to something without pointers */
static void fn_vPointer(unsigned int _uiType, unsigned int _uiNb)
{
    MNC_fn_vWideAddPointerRoot(gs_pcHeader, _uiType, _uiNb);
    gs_pcHeader += 4;
}

static void fn_vPointers(unsigned int _uiType, unsigned int _uiNb)
{
    while (_uiNb-- > 0)
        fn_vPointer(_uiType, 1);
}

static void fn_vStructs(int _eStruct, unsigned int _uiType, unsigned int _uiNb)
{
    MNC_fn_vWideAddRoot(gs_pcHeader, _uiType, _uiNb, g_stStructArray[_eStruct].u32ActualSize);
    gs_pcHeader += g_stStructArray[_eStruct].u32ActualSize * _uiNb;
}

static void fn_vAnimationBanks(unsigned int _uiNbBanks)
{
    struct tdstStackInfos_ *d_stStacks = (struct tdstStackInfos_ *)gs_pcHeader;
    unsigned int i, j;

    fn_vStructs(eStructStackInfos, MNC_E_Wide_None, _uiNbBanks * eNbAnimStack);
    for (i = 0; i < _uiNbBanks; i++)
    {
        for (j = 0; j < eNbAnimStack; j++, d_stStacks++)
        {
            if ((int)d_stStacks->ulMaxPos > 0)
                fn_vPointer(j == eAnimStackEvents ? MNC_E_Wide_tdstEvent_ : MNC_E_Wide_None, 1);     /* every animation has its own events */
        }
    }
}

/* the last word of a header leads to the animations */
static void fn_vAnimations(unsigned int _uiNbBanks)
{
    char *pcPointer = gs_pcHeader;

    fn_vPointer(MNC_E_Wide_None, 1);
    gs_pcHeader = MNC_fn_pcWideTarget(pcPointer);
    if (gs_pcHeader != NULL)
        fn_vAnimationBanks(_uiNbBanks);
}

static void fn_vLists(ACP_tdxBool _bMainCharacters)
{
    fn_vStructs(eStructFamilyList, MNC_E_Wide_LST2_tdstAnchorTotdxHandleToFamilyListDyn, 1);
    fn_vStructs(eStructAlwaysActiveCharactersList, MNC_E_Wide_LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn, 1);
    if (_bMainCharacters)
        fn_vStructs(eStructMainCharacterList, MNC_E_Wide_LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn, 1);
}

void PLD_fn_vRebuildFix(char *_pcFix)
{
    unsigned int i, ulNb;
    unsigned char ucNbLevels, ucNbDemos, ucNbBitmaps, ucNbFonts;

    gs_pcHeader = _pcFix + 12 + 4 + PLD_C_lSizeOfTimeStamp + 12;
    MNC_fn_vWideSetNumberOfRLITables(0);
    fn_vPointer(MNC_E_Wide_None, 1);                                        /* g_p_stIdentityMatrixOfFix */
    fn_vStructs(eStructFontGeneral, MNC_E_Wide_FON_tdstGeneral_, 1);
    ucNbLevels = (unsigned char)fn_ulNumber();
    ucNbDemos = (unsigned char)fn_ulNumber();
    gs_pcHeader += ucNbDemos * (sizeof(g_stEngineStructure.a_szDemoName[0]) + sizeof(g_stEngineStructure.a_szDemoLevelName[0]))
        + ucNbLevels * sizeof(g_stEngineStructure.a_szLevelName[0]) + 30 + sizeof(g_stEngineStructure.szNextLevelName) + sizeof(g_stEngineStructure.szFirstLevelName);
    gs_pcHeader += 4 - ((size_t)gs_pcHeader & 3);
    fn_ulNumber();
    fn_vPointer(MNC_E_Wide_None, 1);                                        /* g_stEngineStructure.p_stLanguageTable */
    ulNb = fn_ulNumber();
    fn_vPointers(MNC_E_Wide_GLI_tdstTexture_, ulNb);
    gs_pcHeader += ulNb * 4;                                                /* their memory channels */
    fn_vStructs(eStructInputStructure, MNC_E_Wide_IPT_tdstInput_, 1);
    fn_vPointer(MNC_E_Wide_IPT_tdstKeyAndPadDefine_, 1);
    fn_vStructs(eStructEntryActions, MNC_E_Wide_tdst_EntryActions_, 1);
    ulNb = fn_ulNumber();
    fn_vPointers(MNC_E_Wide_tdstEngineObject_, ulNb);
    fn_vStructs(eStructRandomStructure, MNC_E_Wide_RND_tdstRandom_, 1);
    fn_ulNumber();
    fn_vPointer(MNC_E_Wide_None, 1);                                        /* g_d_ulSoundEventsOfFix */
    ucNbBitmaps = gs_pcHeader[0];
    ucNbFonts = gs_pcHeader[1];
    gs_pcHeader += 2;
    fn_vStructs(eStructFont, MNC_E_Wide_None, ucNbFonts);
    PLD_fn_vAlign(&gs_pcHeader, 4);
    fn_vPointers(MNC_E_Wide_GLI_tdstTexture_, ucNbBitmaps);
    fn_vStructs(eStructGeneralVideos, MNC_E_Wide_VID_tdstGeneral_, 1);
    ulNb = fn_ulNumber();
    for (i = 0; i < ulNb; i++, gs_pcHeader += PLD_C_lSizeOfMusicMarkerSlot)
        MNC_fn_vWideAddRoot(gs_pcHeader, MNC_E_Wide_stMusicMarkerSlot, 1, PLD_C_lSizeOfMusicMarkerSlot);
    fn_vStructs(eStructDataForMenu, MNC_E_Wide_None, sizeof(g_aBinDataForMenu) / sizeof(g_aBinDataForMenu[0]));
    fn_vPointers(MNC_E_Wide_GLI_tdstMaterial_, 4 + sizeof(aMenu2DPages) / sizeof(aMenu2DPages[0]));
    fn_vAnimations(1);
    MNC_fn_vWideCloseArea();
}

void PLD_fn_vRebuildLevel(char *_pcTransition, char *_pcLevel)
{
    unsigned int i, ulNb;
    ACP_tdxBool bTransition = _pcTransition != NULL;

    if (bTransition)
    {
        gs_pcHeader = _pcTransition;
        fn_vPointer(MNC_E_Wide_tdstViewportManagement_, PLD_C_lNbViewports);
        fn_vStructs(eStructMainCharacterList, MNC_E_Wide_LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn, 1);
        fn_vPointers(MNC_E_Wide_GLI_tdstTexture_, 2);
        fn_vPointers(MNC_E_Wide_HIE_tdstSuperObject_, 4);
        ulNb = fn_ulNumber();                                               /* GLI_g_lNbObjectsWithBuffers */
        fn_vPointer(MNC_E_Wide_None, 1);
        fn_vPointer(MNC_M_PointerTo(MNC_E_Wide_GEO_tdstGeometricObject_, 1), ulNb);
        fn_vPointer(MNC_M_PointerTo(MNC_E_Wide_ISI_tdstISI_, 1), ulNb);
    }
    gs_pcHeader = _pcLevel + 4 + 12 + 4 + PLD_C_lSizeOfTimeStamp + 8 + 4 + 0x104 + 4;
    ulNb = fn_ulNumber();
    fn_vPointers(MNC_E_Wide_GLI_tdstTexture_, GLI_C_lNbMaxTextures - ulNb);
    gs_pcHeader += (GLI_C_lNbMaxTextures - ulNb) * 4;
    if (!bTransition)
    {
        fn_vPointers(MNC_E_Wide_GLI_tdstTexture_, 2);
        fn_vPointers(MNC_E_Wide_HIE_tdstSuperObject_, 2);
        gs_pcHeader += 4;
        fn_vPointers(MNC_E_Wide_HIE_tdstSuperObject_, 2);
    }
    else
    {
        gs_pcHeader += 16;
        fn_vPointer(MNC_E_Wide_HIE_tdstSuperObject_, 1);
    }
    fn_vPointer(MNC_E_Wide_tdstSubMapPosition_, 1);
    fn_vStructs(eStructAlways, MNC_E_Wide_tdstAlways_, 1);
    fn_vStructs(eStructObjectTypes, MNC_E_Wide_tdstObjectType_, 1);
    fn_vPointer(MNC_E_Wide_None, 1);                                        /* gp_stLight */
    fn_vPointer(MNC_E_Wide_HIE_tdstSuperObject_, 1);
    fn_vPointers(MNC_E_Wide_COL_tdstCollideObject_, 2);
    if (!bTransition)
        fn_vPointer(MNC_E_Wide_tdstViewportManagement_, PLD_C_lNbViewports);
    fn_vStructs(eStructNotUsedList, MNC_E_Wide_None, 1);
    fn_vLists(!bTransition);
    fn_vPointer(MNC_E_Wide_HIE_tdstSuperObject_, 1);
    fn_ulNumber();
    fn_ulNumber();
    fn_vPointer(MNC_M_PointerTo(MNC_E_Wide_tdstSuperObjectLinks_, 1), 1);
    fn_vPointer(MNC_E_Wide_CINE_Manager_, 1);
    MNC_fn_vWideSetNumberOfRLITables((unsigned char)gs_pcHeader[1]);
    gs_pcHeader += 4;
    fn_vPointer(MNC_E_Wide_None, 1);                                        /* COL_g_d_lTaggedFacesTable */
    fn_ulNumber();
    fn_vPointers(MNC_E_Wide_COL_tdstCollideObject_, 2);
    gs_pcHeader += 12;
    fn_vPointer(MNC_E_Wide_None, 1);                                        /* d_ulSoundEvents */
    fn_vStructs(eStructSaiStructure, MNC_E_Wide_SAI_tdstInternalStructure_, 1);
    if (!bTransition)
    {
        ulNb = fn_ulNumber();
        fn_vPointer(MNC_M_PointerTo(MNC_E_Wide_GEO_tdstGeometricObject_, 1), ulNb);
        fn_vPointer(MNC_M_PointerTo(MNC_E_Wide_ISI_tdstISI_, 1), ulNb);
        fn_vPointer(MNC_E_Wide_None, 1);
    }
    ulNb = fn_ulNumber();
    fn_vPointer(MNC_M_PointerTo(MNC_E_Wide_GLI_tdstMaterial_, 1), ulNb);
    fn_vPointer(MNC_E_Wide_LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementOpt, 1);
    ulNb = fn_ulNumber();
    for (i = 0; i < ulNb; i++)
    {
        fn_vPointer(MNC_E_Wide_HIE_tdstSuperObject_, 1);
        gs_pcHeader += g_stStructArray[eStructMatrix].u32ActualSize + 8;
    }
    fn_vAnimations(C_FirstFamilyAnimBank - C_FirstLvlAnimBank);
    MNC_fn_vWideCloseArea();
}

void PLD_fn_vRebuildFamilyAnimations(char *_pcStacks)
{
    gs_pcHeader = _pcStacks;
    fn_vAnimationBanks(1);
    MNC_fn_vWideCloseArea();
}

#endif
