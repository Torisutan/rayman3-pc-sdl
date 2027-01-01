#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "ERM.h"
#include "FIL.h"
#include "FMN.h"
#include "MMG.h"
#include "GAM.h"
#include "GEO.h"
#include "GMT.h"
#include "HMU.h"
#include "IPO.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PCS.h"
#include "PO.h"
#include "LST.h"
#include "AI/AIBase/ActParam.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/VisuS_st.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/light_st.h"
#include "GLI/Specif/mater_st.h"
#include "SCT.h"
#include "GLD.h"
#include "GLI.h"
#include "TMR.h"
#include "INO.h"
#include "MNC.h"
#include "PLD.h"
#include "RND.h"
#include "SND.h"
#include "SPO.h"
#include "TEX.H"
#include "TXT.h"
#include "VID.h"
#include "ago.h"
#include "GAM/locale/fonfont.h"
#include "SAI/Sai_str.h"
#include "GLI/Specif/Init_Gli.h"
#include "VIG/Specif/PC_Vignette.h"
#include "GLI/Specif/PC_DrawBuf.h"
#include "GLI/Specif/PC_TextureFormat.h"
#include "SHW/ShadDraw.h"
#include "SHW/ShwFunct.h"
#include "GAM/specif/PC/LoadGame.h"
#include "GAM/specif/PC/Initeng.h"

#define HIE_fn_bIsSuperObjectValid(hSuperObject) ((hSuperObject)!=HIE_C_InvalidSuperObject)
#define PLD_M_vRead(_xType, _xDest) \
    _xDest = *(_xType *)p_cAddress; \
    p_cAddress += 4
#ifdef MNC_WIDE
#define PLD_M_vReadPointer(_xType, _xDest) \
    _xDest = (_xType)*(void **)MNC_fn_p_vWideAddress(p_cAddress); \
    p_cAddress += 4
#define PLD_M_pcInProgram(_pcInFile)    ((char *)MNC_fn_p_vWideAddress(_pcInFile))
#else
#define PLD_M_vReadPointer(_xType, _xDest) PLD_M_vRead(_xType, _xDest)
#define PLD_M_pcInProgram(_pcInFile)    (_pcInFile)
#endif

#define PLD_M_vReadBank(_a_lTable, _iStack) \
    if (g_tdstStackInfos[i][_iStack].ulMaxPos > 0) \
    { \
        _a_lTable[i] = *(void **)PLD_M_pcInProgram(*_ppcCMBAddress); \
        *_ppcCMBAddress += 4; \
    }

struct stStructDef_ g_stStructArray[eNbStruct] =
{
         1,    1,  128,   12,   44,  164,   16,   24,  436,  400,   12,   12,
        20,  100,   12,  288,    8,   40,   12,   12,   52,   12,   16,   12,
        12,   12,    8,   38,   16,    8,   12,   12,   60,   16,   16,   12,
        20,   24,    4,    2,   92,   76,   76,   12,    8,   56,    4,    4,
         8,    8,   12,    8,   16,  112,   44,   36,    8,   12,   16,    8,
         8,    8,  392,  204,   12,   72,   24,   16,    8,   24,    6,    6,
         4,   36,   32,    2,    2,   16,   80,   16,   12,   36,    4,   36,
         6,    8,    8,    8,    8,  100,   12,  332,  468,  808,  332,  136,
       340,  364,   40,   28,   16,  124,   28,   28,   16,    6,  256, 6876,
        12,  292,   32,    1,    1,   20,   24,  272,   28,   12,   12,   12,
        12,   32,    8,    8,    8,    4,   16,   16,   16,   24,   12,  104,
         8,   96,   20,   12,  124,  600,   20,  224,   36,   16,    8,   12,
        12,   12,   12,   12,   12,   80,    8,   24,   44,   16,   12,    8,
         8,    8,   28,   24,   24,   16,   12,   64,   24,   12,   16,    8,
        16,   12,    8,   12,   12,   12,    8,   12,    8,   12,   12,   12,
        12,   12,   12,   12,   20,   20,   60,    4,   14,   16,   14,   12,
        28,   12,   20,   36,   20,   12,    8,   12,   20,    8,   40,   12,
         8,   12,  220,   16,   12,   16,   12,   20,   12,   20,    6,  220,
         4,    4,    8,   24,    4,   12,   72,   42,   64,   16,   84,   14,
         6, 4786,   24,    8,    4,    4,  112,    8,   16,   52,   12,   16,
        40,    4,
};
unsigned int g_ulEngineClass = 2;
char gs_szActorBankName[8] = "I";

struct stCharSettings g_a_SettingsOfPerso[30];

char gs_szFamilyBankName[4] = "";
unsigned int g_NbPersoWithSettingsInFix = 0;
int COL_g_lMaxNumberOfTaggedFaces;
struct MAT_tdstTransformation_ *g_p_stIdentityMatrixOfFix;
struct FON_tdstGeneral_ FON_g_stGeneral;
struct tdstPLA_DeformationLink_ *g_ax_pDeformations[C_NbAnimBanks];
struct stMorphData *g_ax_pMorphData[C_NbAnimBanks];
struct tdstEvent_ *g_ax_pEvents[C_NbAnimBanks];
struct tdstKeyFrame_ *g_ax_pKeyFrames[C_NbAnimBanks];
int *g_ax_pFramesKFIndex[C_NbAnimBanks];
unsigned short *g_ax_pFramesNumOfNTTO[C_NbAnimBanks];
struct tdstChannel_ *g_ax_pChannels[C_NbAnimBanks];
struct tdstOnlyFrame_ *g_ax_pOnlyFrames[C_NbAnimBanks];
struct tdstNTTO_ *g_ax_pNTTO[C_NbAnimBanks];
struct tdstCouple_ *g_ax_pHierarchies[C_NbAnimBanks];
short (*g_ax_pQuaternions[C_NbAnimBanks])[4];
struct MTH3D_tdstVector_ *g_ax_pVectors[C_NbAnimBanks];
struct tdstA3dGENERAL_* g_ax_pA3dGENERAL[C_NbAnimBanks];
struct tdstStackInfos_ g_tdstStackInfos[C_NbAnimBanks][eNbAnimStack];
struct tdst_EntryActions_ g_st_3DOS_EntryActions;
struct GLI_tdstLight_ *gp_stLight;
HIE_tdxHandleToSuperObject SECT_g_hFatherSector;
struct HIE_tdstSuperObject_* gp_stInactiveDynamicWorld;
struct HIE_tdstSuperObject_* gp_stActualWorld;
int G_DMM_CurrentAllocMode;
struct _tdstFixInfo g_stFixInfo;
struct _stSPOLinks* g_a_LinksOfSuperObjectInFix;
char szLastFixLoaded[256];
unsigned int *g_d_ulSoundEventsOfFix;
unsigned int g_ulFixChecksum;
unsigned int g_ulNbSoundEventsOfFix;

static __inline struct tdstEngineObject_* PLD_fn_pstGetPerso(struct HIE_tdstSuperObject_* h)
{ struct tdstEngineObject_* p; if (h->ulTypeOfLinkedObject != HIE_C_ulActor) p = NULL; else p = h->hLinkedObject.p_stCharacter; return p; }

ACP_tdxBool PLD_fn_bIsInFix(void* Ptr)
{
    unsigned int ulI;
    unsigned int ulNbObject;

    ulNbObject = g_stFixInfo.ulNbObject;
    for (ulI = 0; ulI < ulNbObject; ulI++)
    {
        if (g_stFixInfo.a20_stObjects[ulI] == Ptr)
            return 1;
    }
    return 0;
}

void PLD_fn_vAlign(char **p_pcAddress, unsigned int ulAlign)
{
    if ((size_t)*p_pcAddress % ulAlign)
        *p_pcAddress = *p_pcAddress - (size_t)*p_pcAddress % ulAlign + ulAlign;
}

void PLD_fn_vReadStruct(int lType, int lNumber, char **p_pSource, void *p_vDest)
{
    struct stStructDef_ *p_stDef = &g_stStructArray[lType];
#ifdef MNC_WIDE
    int i;

    for (i = 0; p_vDest && i < lNumber; i++)
        p_vDest = (char *)p_vDest + MNC_fn_uiWideRead(*p_pSource + i * p_stDef->u32ActualSize, p_stDef->u32ActualSize, p_vDest);
#else

    if (p_vDest)
        memcpy(p_vDest, *p_pSource, p_stDef->u32ActualSize * lNumber);
#endif
    *p_pSource += p_stDef->u32ActualSize * lNumber;
}

char* PLD_fn_pcLoadArea(enum _tdeAreaName _eAreaId, char* _szAreaName)
{
    char *szFile;

    szFile = PLD_szLocationFromAreaId(_eAreaId, _szAreaName);
    if (_eAreaId == E_FixArea)
        strcpy(szLastFixLoaded, szFile);
    else if (_eAreaId == E_TransitionArea)
        _eAreaId = fn_lGetTransitionBloc() == 2 ? E_TransitionAreaOdd : E_TransitionAreaEven;
    return MNC_fn_pcLoadArea(szFile, _eAreaId);
}

void PLD_fn_vSetSoundEvent(char *p_cBase, int lOffset)
{
    union _SND_tduRefEvt *p_uRefEvt = (union _SND_tduRefEvt *)PLD_M_pcInProgram(p_cBase + lOffset);

    p_uRefEvt->pstPtr = SND_fn_pstGetBlockEventFromId(p_uRefEvt->Id);
}

char *PLD_fn_szGetFamilyBankName(unsigned char ucId)
{
    sprintf(gs_szFamilyBankName, "%d", ucId);
    return gs_szFamilyBankName;
}

char *PLD_fn_szGetActorBankName(unsigned char ucId)
{
    sprintf(&gs_szActorBankName[1], "%d", ucId);
    return gs_szActorBankName;
}

/* The menu as on the Xbox: stick or directional pad, A enters, B goes back. The data is made for a PlayStation 2 pad: it goes back
   with triangle, the directional pad is its buttons 12 to 15, and the stick does nothing. Y takes over the short cut of B. */
static void fn_vSetMenuPadActions(void)
{
    IPT_fn_vSetPadActionInEntry(g_st_3DOS_EntryActions.hEngineMenu_Up, IPT_E_PadUp);
    IPT_fn_vSetPadActionInEntry(g_st_3DOS_EntryActions.hEngineMenu_Down, IPT_E_PadDown);
    IPT_fn_vSetPadActionInEntry(g_st_3DOS_EntryActions.hEngineMenu_Left, IPT_E_PadLeft);
    IPT_fn_vSetPadActionInEntry(g_st_3DOS_EntryActions.hEngineMenu_Right, IPT_E_PadRight);
    IPT_fn_vSetPadActionInEntry(g_st_3DOS_EntryActions.hEngineMenu_CloseSubMenu, IPT_E_PadButton1);
    IPT_fn_vSetPadActionInEntry(g_st_3DOS_EntryActions.hEngineMenu_Shortcut1, IPT_E_PadButton0);
}

void PLD_fn_vLoadFix(void)
{
    char *p_cAddress;
    char *p_cStart;
    char *p_cAnimAddress;
    char szUnused[32];
    char szBuffer[260];
    unsigned int i;
    int lLanguage;
    unsigned int ulNbTextures;
    unsigned int ulClass;
    unsigned int ulRandomIndex;
    int lNbSlots;
    HIE_tdxHandleToSuperObject hSuperObject;

    p_cAddress = p_cStart = PLD_fn_pcLoadArea(E_FixArea, NULL);
#ifdef MNC_WIDE
    PLD_fn_vRebuildFix(p_cStart);
#endif
    HMU_fn_vSetMemoriesInFixMode();
    p_cAddress += 12;
    PLD_M_vRead(unsigned int, ulClass);
    if (ulClass != g_ulEngineClass)
    {
        sprintf(szBuffer, "fix data class (%08x) does not match engine class (%08x)", ulClass, g_ulEngineClass);
        Erm_fn_vShowError("error", szBuffer);
    }
    p_cAddress += PLD_C_lSizeOfTimeStamp;
    p_cAddress += 12;
    PLD_M_vReadPointer(struct MAT_tdstTransformation_ *, g_p_stIdentityMatrixOfFix);
    PLD_fn_vReadStruct(eStructFontGeneral, 1, &p_cAddress, &FON_g_stGeneral);
    PLD_M_vRead(unsigned char, g_stEngineStructure.ucNumberOfLevels);
    PLD_M_vRead(unsigned char, g_stEngineStructure.ucNumberOfDemos);
    for (i = 0; i < g_stEngineStructure.ucNumberOfDemos; i++)
        PLD_fn_vReadStruct(eStructChar, sizeof(g_stEngineStructure.a_szDemoName[i]), &p_cAddress, g_stEngineStructure.a_szDemoName[i]);
    for (i = 0; i < g_stEngineStructure.ucNumberOfDemos; i++)
        PLD_fn_vReadStruct(eStructChar, sizeof(g_stEngineStructure.a_szDemoLevelName[i]), &p_cAddress, g_stEngineStructure.a_szDemoLevelName[i]);
    for (i = 0; i < g_stEngineStructure.ucNumberOfLevels; i++)
        PLD_fn_vReadStruct(eStructChar, sizeof(g_stEngineStructure.a_szLevelName[i]), &p_cAddress, g_stEngineStructure.a_szLevelName[i]);
    PLD_fn_vReadStruct(eStructChar, 30, &p_cAddress, szUnused);
    PLD_fn_vReadStruct(eStructChar, sizeof(g_stEngineStructure.szNextLevelName), &p_cAddress, g_stEngineStructure.szNextLevelName);
    PLD_fn_vReadStruct(eStructChar, sizeof(g_stEngineStructure.szFirstLevelName), &p_cAddress, g_stEngineStructure.szFirstLevelName);
    p_cAddress += 4 - ((size_t)p_cAddress & 3);
    PLD_M_vRead(unsigned char, g_stEngineStructure.ucNbLanguages);
    PLD_M_vReadPointer(struct tdstLanguageStructure_ *, g_stEngineStructure.p_stLanguageTable);
    PLD_M_vRead(unsigned int, ulNbTextures);
    for (i = 0; i < ulNbTextures; i++)
    {
        PLD_M_vReadPointer(struct GLI_tdstTexture_ *, GLI_gs_aDEFTableOfTextureAlreadyRead[i]);
    }
    for (i = 0; i < ulNbTextures; i++)
    {
        PLD_M_vRead(unsigned int, GLI_gs_aDEFTableOfTextureMemoryChannels[i]);
    }
    PLD_fn_vReadStruct(eStructInputStructure, 1, &p_cAddress, &IPT_g_hInputStructure);
    PLD_M_vReadPointer(struct IPT_tdstKeyAndPadDefine_ *, IPT_gd_hKeyAndPadDefine);
    PLD_fn_vReadStruct(eStructEntryActions, 1, &p_cAddress, &g_st_3DOS_EntryActions);
    fn_vSetMenuPadActions();
    PLD_M_vRead(unsigned int, g_stFixInfo.ulNbObject);
    if (g_stFixInfo.ulNbObject)
    {
        g_a_LinksOfSuperObjectInFix = (struct _stSPOLinks *)HMU_fn_p_vMalloc(g_stFixInfo.ulNbObject * sizeof(struct _stSPOLinks), 1);
        memset(g_a_LinksOfSuperObjectInFix, 0, g_stFixInfo.ulNbObject * sizeof(struct _stSPOLinks));
    }
    else
        g_a_LinksOfSuperObjectInFix = NULL;
    for (i = 0; i < g_stFixInfo.ulNbObject; i++)
    {
        PLD_M_vReadPointer(void *, g_stFixInfo.a20_stObjects[i]);
        hSuperObject = ((struct tdstEngineObject_ *)g_stFixInfo.a20_stObjects[i])->h_StandardGame->h_SuperObject;
        if (hSuperObject)
            memcpy(&g_a_LinksOfSuperObjectInFix[i], &hSuperObject->hFirstElementDyn, sizeof(struct _stSPOLinks));
    }
    ulRandomIndex = RND_g_stRandomStructure.a_ulIndex[0];
    PLD_fn_vReadStruct(eStructRandomStructure, 1, &p_cAddress, &RND_g_stRandomStructure);
    RND_g_stRandomStructure.a_ulIndex[0] = ulRandomIndex;
    szBuffer[0] = 0;
    GAM_fn_vReadUbiIniString("Rayman3", "Language", sizeof(szBuffer), szBuffer);
    g_stEngineStructure.ucCurrentLanguage = 0;
    for (lLanguage = 0; lLanguage < g_stEngineStructure.ucNbLanguages; lLanguage++)
    {
        if (_stricmp(szBuffer, g_stEngineStructure.p_stLanguageTable[lLanguage].szLanguageCode) == 0)
        {
            g_stEngineStructure.ucCurrentLanguage = (unsigned char)lLanguage;
            break;
        }
    }
    SND_fn_bInitDataLoadSnd("Rayman3");
    SND_fn_bLoadBank("fixe");
    SND_fn_vFinishLoad("fixe");
    PLD_M_vRead(unsigned int, g_ulNbSoundEventsOfFix);
    PLD_M_vReadPointer(unsigned int *, g_d_ulSoundEventsOfFix);
    for (i = 0; i < g_ulNbSoundEventsOfFix; i++)
        PLD_fn_vSetSoundEvent(p_cStart, g_d_ulSoundEventsOfFix[i]);
    g_ucNbFontBitmap = *(unsigned char *)p_cAddress;
    p_cAddress++;
    g_NbFont = *(unsigned char *)p_cAddress;
    p_cAddress++;
    PLD_fn_vReadStruct(eStructFont, g_NbFont, &p_cAddress, g_ListOfFonts);
    PLD_fn_vAlign(&p_cAddress, 4);
    for (i = 0; i < g_ucNbFontBitmap; i++)
    {
        PLD_M_vReadPointer(struct GLI_tdstTexture_ *, g_TabBitmapFont[i].p_TextureData);
    }
    PLD_fn_vReadStruct(eStructGeneralVideos, 1, &p_cAddress, &VID_g_stGeneralVideos);
    PLD_M_vRead(int, lNbSlots);
    SND_fn_iSetNbMusicMarkerSlots(lNbSlots);
    if (lNbSlots)
    {
        SND_fn_p_stSetMusicMarkerSlots((struct stMusicMarkerSlot *)PLD_M_pcInProgram(p_cAddress));
        p_cAddress += lNbSlots * PLD_C_lSizeOfMusicMarkerSlot;
    }
    PLD_fn_vReadStruct(eStructDataForMenu, sizeof(g_aBinDataForMenu) / sizeof(g_aBinDataForMenu[0]), &p_cAddress, g_aBinDataForMenu);
    PLD_M_vReadPointer(struct GLI_tdstMaterial_ *, g_hBGMaterialForMenu2D);
    PLD_M_vReadPointer(struct GLI_tdstMaterial_ *, g_hFixMaterialForMenu2D);
    PLD_M_vReadPointer(struct GLI_tdstMaterial_ *, g_hFixMaterialForSelectedFilms);
    PLD_M_vReadPointer(struct GLI_tdstMaterial_ *, g_hFixMaterialForArcadeAndFilms);
    for (i = 0; i < sizeof(aMenu2DPages) / sizeof(aMenu2DPages[0]); i++)
    {
        PLD_M_vReadPointer(struct GLI_tdstMaterial_ *, aMenu2DPages[i].hMaterial);
    }
    p_cAnimAddress = *(char **)PLD_M_pcInProgram(p_cAddress);
    PLD_fn_vReadAnimationsBanks(&p_cAnimAddress, C_FixAnimBank, 1);
    SHW_fn_vInitShadow(g_stEngineStructure.hGLDDevice, 1);
}

void PLD_fn_vReadAnimationsBanks(char **_ppcCMBAddress, int iStartBank, int iNumberOfBanks)
{
    int i;

    PLD_fn_vReadStruct(eStructStackInfos, iNumberOfBanks * eNbAnimStack, _ppcCMBAddress, g_tdstStackInfos[iStartBank]);
    for (i = iStartBank; i < iStartBank + iNumberOfBanks; i++)
    {
        PLD_M_vReadBank(g_ax_pA3dGENERAL, eAnimStackGeneral)
        PLD_M_vReadBank(g_ax_pVectors, eAnimStackVectors)
        PLD_M_vReadBank(g_ax_pQuaternions, eAnimStackQuaternions)
        PLD_M_vReadBank(g_ax_pHierarchies, eAnimStackHierarchies)
        PLD_M_vReadBank(g_ax_pNTTO, eAnimStackNTTO)
        PLD_M_vReadBank(g_ax_pOnlyFrames, eAnimStackOnlyFrames)
        PLD_M_vReadBank(g_ax_pChannels, eAnimStackChannels)
        PLD_M_vReadBank(g_ax_pFramesNumOfNTTO, eAnimStackFramesNumOfNTTO)
        PLD_M_vReadBank(g_ax_pFramesKFIndex, eAnimStackFramesKFIndex)
        PLD_M_vReadBank(g_ax_pKeyFrames, eAnimStackKeyFrames)
        PLD_M_vReadBank(g_ax_pEvents, eAnimStackEvents)
        PLD_M_vReadBank(g_ax_pMorphData, eAnimStackMorphData)
        PLD_M_vReadBank(g_ax_pDeformations, eAnimStackDeformations)
    }
}

void PLD_fn_vClearAnimationsBanks(int iStartBank, int iNumberOfBanks)
{
    int iEndBank;
    int i;

    iEndBank = iStartBank + iNumberOfBanks;
    for (i = iStartBank; i < iEndBank; i++)
    {
        g_tdstStackInfos[i][eAnimStackGeneral].ulMaxPos = 0;
        g_ax_pA3dGENERAL[i] = 0;
        g_tdstStackInfos[i][eAnimStackVectors].ulMaxPos = 0;
        g_ax_pVectors[i] = 0;
        g_tdstStackInfos[i][eAnimStackQuaternions].ulMaxPos = 0;
        g_ax_pQuaternions[i] = 0;
        g_tdstStackInfos[i][eAnimStackHierarchies].ulMaxPos = 0;
        g_ax_pHierarchies[i] = 0;
        g_tdstStackInfos[i][eAnimStackNTTO].ulMaxPos = 0;
        g_ax_pNTTO[i] = 0;
        g_tdstStackInfos[i][eAnimStackOnlyFrames].ulMaxPos = 0;
        g_ax_pOnlyFrames[i] = 0;
        g_tdstStackInfos[i][eAnimStackChannels].ulMaxPos = 0;
        g_ax_pChannels[i] = 0;
        g_tdstStackInfos[i][eAnimStackFramesNumOfNTTO].ulMaxPos = 0;
        g_ax_pFramesNumOfNTTO[i] = 0;
        g_tdstStackInfos[i][eAnimStackFramesKFIndex].ulMaxPos = 0;
        g_ax_pFramesKFIndex[i] = 0;
        g_tdstStackInfos[i][eAnimStackKeyFrames].ulMaxPos = 0;
        g_ax_pKeyFrames[i] = 0;
        g_tdstStackInfos[i][eAnimStackEvents].ulMaxPos = 0;
        g_ax_pEvents[i] = 0;
        g_tdstStackInfos[i][eAnimStackMorphData].ulMaxPos = 0;
        g_ax_pMorphData[i] = 0;
        g_tdstStackInfos[i][eAnimStackDeformations].ulMaxPos = 0;
        g_ax_pDeformations[i] = 0;
    }
}

void PLD_fn_vLoadFamilyAnimations(char *szName, unsigned char ucId)
{
    char *pcFamilyAnimCMBAddress;

    pcFamilyAnimCMBAddress = PLD_fn_pcLoadArea(E_FirstAnimationsArea + ucId - C_FirstFamilyAnimBank, szName);
    if (pcFamilyAnimCMBAddress)
    {
        pcFamilyAnimCMBAddress += PLD_C_lSizeOfTimeStamp;
        pcFamilyAnimCMBAddress += 4;
#ifdef MNC_WIDE
        PLD_fn_vRebuildFamilyAnimations(pcFamilyAnimCMBAddress);
#endif
        PLD_fn_vReadAnimationsBanks(&pcFamilyAnimCMBAddress, ucId, 1);
    }
}

void PLD_fn_vUnLoadFamilyAnimations(unsigned char ucId)
{
    PLD_fn_vClearAnimationsBanks(ucId, 1);
    MNC_fn_pcUnLoadArea(E_FirstAnimationsArea + ucId - C_FirstFamilyAnimBank);
}

void PLD_fn_vLoadLevel(char *_szLevelName)
{
    HIE_tdxHandleToSuperObject hNewDynamicWorld;
    struct CINE_Manager_ *hNewCineManager;
    char *p_cAddress;
    char *p_cStart;
    char *p_cTransitStart;
    char *p_cAnimAddress;
    char szAnimName[32];
    char szError[256];
    char szBankName[1024];
    unsigned int i;
    unsigned int ulFixChecksum;
    unsigned int ulClass;
    unsigned int ulNbTextures;
    unsigned int ulChannel;
    unsigned int ulMapSoundEventId;
    unsigned int ulNbSoundEvents;
    unsigned int ulNbSoundEventsForLevel;
    unsigned int ulNbSoundEventsForTransit;
    unsigned int *d_ulSoundEvents;
    unsigned char ucTransitionBlock;
    unsigned char ucId;
    int lIndex;
    tdxHandleToFamilyList hFamily;
    HIE_tdxHandleToSuperObject hSuperObject;
    HIE_tdxHandleToSuperObject hNextSuperObject;

    G_DMM_CurrentAllocMode++;
    for (i = 0; i < g_stFixInfo.ulNbObject; i++)
    {
        hSuperObject = ((struct tdstEngineObject_ *)g_stFixInfo.a20_stObjects[i])->h_StandardGame->h_SuperObject;
        if (hSuperObject)
            memcpy(&hSuperObject->hFirstElementDyn, &g_a_LinksOfSuperObjectInFix[i], sizeof(struct _stSPOLinks));
    }
    hNewDynamicWorld = NULL;
    p_cAddress = p_cTransitStart = PLD_fn_pcLoadArea(E_TransitionArea, _szLevelName);
    p_cStart = PLD_fn_pcLoadArea(E_LvlArea, _szLevelName);
#ifdef MNC_WIDE
    PLD_fn_vRebuildLevel(p_cTransitStart, p_cStart);
#endif
    if (p_cAddress != NULL)
    {
        fn_vSetLevelHasTransitionMemory(TRUE);
        PLD_M_vReadPointer(struct tdstViewportManagement_ *, g_stEngineStructure.a_hViewportArray);
        PLD_fn_vReadStruct(eStructMainCharacterList, 1, &p_cAddress, &g_stEngineStructure.hMainCharacterList);
        PLD_M_vReadPointer(struct GLI_tdstTexture_ *, GLI_g_p_stLightMapTexture);
        PLD_M_vReadPointer(struct GLI_tdstTexture_ *, GLI_BIG_GLOBALS->p_stOverLightTexture);
        PLD_M_vReadPointer(struct HIE_tdstSuperObject_ *, gp_stDynamicWorld);
        PLD_M_vReadPointer(struct HIE_tdstSuperObject_ *, gp_stActualWorld);
        PLD_M_vReadPointer(struct HIE_tdstSuperObject_ *, hNewDynamicWorld);
        PLD_M_vReadPointer(struct HIE_tdstSuperObject_ *, gp_stInactiveDynamicWorld);
        PLD_M_vRead(int, GLI_g_lNbObjectsWithBuffers);
        PLD_M_vReadPointer(unsigned char *, GLI_g_d_ucObjectIsInTransition);
        PLD_M_vReadPointer(ACP_tdxHandleOfObject *, GLI_g_d_hObjectsWithBuffers);
        PLD_M_vReadPointer(void **, GLI_g_d_hRLIsOfObjectsWithBuffers);
    }
    else
        fn_vSetLevelHasTransitionMemory(FALSE);

    p_cAddress = p_cStart;
    PLD_M_vRead(unsigned int, ulFixChecksum);
    if (ulFixChecksum != g_ulFixChecksum)
        printf("level checksum doesn't match with fix checksum !!!\n");
    p_cAddress += 12;
    PLD_M_vRead(unsigned int, ulClass);
    if (ulClass != g_ulEngineClass)
    {
        sprintf(szError, "level data class (%08x) does not match engine class (%08x)", ulClass, g_ulEngineClass);
        Erm_fn_vShowError("error", szError);
    }
    HMU_fn_vInitNormalLevelMemory(0x100000);
    HMU_fn_vSetMemoriesInLevelMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetLevelNormalMemoryBlock());
    p_cAddress += PLD_C_lSizeOfTimeStamp;
    p_cAddress += 8;
    HMU_fn_vInitTempLevelMemory(0x480000);
    PLD_M_vRead(unsigned int, ulClass);
    if (ulClass)
    {
        if (fn_lGetTransitionBloc() != 1)
        {
            HMU_fn_vInitNormalTransition1Memory(50000);
            HMU_fn_vInitTempTransition1Memory(0x19000);
        }
        else
        {
            HMU_fn_vInitNormalTransition2Memory(50000);
            HMU_fn_vInitTempTransition2Memory(0x19000);
        }
    }
    PLD_fn_vReadStruct(eStructChar, 0x104, &p_cAddress, &VIG_g_stActualVignette.szName[0x104]);
    VIG_fn_vLoadVignetteInStructure(&VIG_g_stActualVignette.szName[0x104]);
    VIG_fn_vDisplayVignette(1);
    VIG_g_stActualVignette.a_xBorderBlend[0] = 0.0f;
    VIG_g_stActualVignette.a_xBorderBlend[1] = 0.0f;
    VIG_g_stActualVignette.a_xBorderBlend[2] = 0.0f;
    VIG_g_stActualVignette.a_xBorderBlend[3] = 150.0f / 255.0f;
    VIG_g_stActualVignette.a_xBackgroundBlend[0] = 0.0f;
    VIG_g_stActualVignette.a_xBackgroundBlend[1] = 0.0f;
    VIG_g_stActualVignette.a_xBackgroundBlend[2] = 0.0f;
    VIG_g_stActualVignette.a_xBackgroundBlend[3] = 0.0f;
    VIG_g_stActualVignette.a_xCornerBlend[0][0] = 49.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[0][1] = 149.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[0][2] = 190.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[0][3] = 0.0f;
    VIG_g_stActualVignette.a_xCornerBlend[1][0] = 49.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[1][1] = 149.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[1][2] = 190.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[1][3] = 0.0f;
    VIG_g_stActualVignette.a_xCornerBlend[2][0] = 35.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[2][1] = 69.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[2][2] = 79.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[2][3] = 0.0f;
    VIG_g_stActualVignette.a_xCornerBlend[3][0] = 35.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[3][1] = 69.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[3][2] = 79.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[3][3] = 0.0f;
    VIG_g_stActualVignette.ulBarXStart = 151 * (unsigned int)VIG_g_stActualVignette.lBufferDimC / 640;
    VIG_g_stActualVignette.ulBarYStart = 412 * (unsigned int)VIG_g_stActualVignette.lBufferDim8 / 480;
    VIG_g_stActualVignette.ulBarXEnd = 501 * (unsigned int)VIG_g_stActualVignette.lBufferDimC / 640;
    VIG_g_stActualVignette.ulProgressBarLastPos = 0;
    VIG_g_stActualVignette.ulProgressBarCurPos = 0;
    VIG_g_stActualVignette.ulBarYEnd = 429 * (unsigned int)VIG_g_stActualVignette.lBufferDim8 / 480;
    VIG_g_stActualVignette.ulProgressBarDivisor = 3;
    VIG_g_stActualVignette.ulProgressBarAccum = 0;
    VIG_fn_vAddBarToVignette();
    VIG_g_stActualVignette.ucProgressBarEnabled = 1;
    VIG_fn_vAddToProgressBar(1);
    VIG_fn_vRefreshActualVignette();
    PLD_M_vRead(unsigned int, ulClass);
    g_bFrozenWhenStart = (unsigned char)ulClass;
    PLD_M_vRead(unsigned int, ulNbTextures);
    for (i = ulNbTextures; i < GLI_C_lNbMaxTextures; i++)
        GLI_gs_aDEFTableOfTextureAlreadyRead[i] = NULL;
    for (i = ulNbTextures; i < GLI_C_lNbMaxTextures; i++)
    {
        PLD_M_vReadPointer(struct GLI_tdstTexture_ *, GLI_gs_aDEFTableOfTextureAlreadyRead[i]);
    }
    if (fn_lGetTransitionBloc() == 1)
        ucTransitionBlock = HMU_fn_ucGetTransition2NormalMemoryBlock();
    else
        ucTransitionBlock = HMU_fn_ucGetTransition1NormalMemoryBlock();
    for (i = ulNbTextures; i < GLI_C_lNbMaxTextures; i++)
    {
        PLD_M_vRead(unsigned int, ulChannel);
        if (ulChannel != HMU_fn_ucGetTransition1NormalMemoryBlock() && ulChannel != HMU_fn_ucGetTransition2NormalMemoryBlock())
            GLI_gs_aDEFTableOfTextureMemoryChannels[i] = ulChannel;
        else
            GLI_gs_aDEFTableOfTextureMemoryChannels[i] = ucTransitionBlock;
    }
    if (!fn_bLevelHasTransitionMemory())
    {
        PLD_M_vReadPointer(struct GLI_tdstTexture_ *, GLI_g_p_stLightMapTexture);
    }
    if (!fn_bLevelHasTransitionMemory())
    {
        PLD_M_vReadPointer(struct GLI_tdstTexture_ *, GLI_BIG_GLOBALS->p_stOverLightTexture);
    }
    GLI_vInitLightMap(GLI_g_p_stLightMapTexture);
    if (!fn_bLevelHasTransitionMemory())
    {
        PLD_M_vReadPointer(struct HIE_tdstSuperObject_ *, gp_stActualWorld);
        PLD_M_vReadPointer(struct HIE_tdstSuperObject_ *, gp_stDynamicWorld);
        p_cAddress += 4;
        PLD_M_vReadPointer(struct HIE_tdstSuperObject_ *, gp_stInactiveDynamicWorld);
        PLD_M_vReadPointer(struct HIE_tdstSuperObject_ *, SECT_g_hFatherSector);
    }
    else
    {
        p_cAddress += 16;
        PLD_M_vReadPointer(struct HIE_tdstSuperObject_ *, SECT_g_hFatherSector);
    }
    PLD_M_vReadPointer(struct tdstSubMapPosition_ *, gs_hFirstSubMapPosition);
    PLD_fn_vReadStruct(eStructAlways, 1, &p_cAddress, &g_stAlways);
    PLD_fn_vReadStruct(eStructObjectTypes, 1, &p_cAddress, &g_stObjectTypes);
    PLD_M_vReadPointer(struct GLI_tdstLight_ *, gp_stLight);
    PLD_M_vReadPointer(struct HIE_tdstSuperObject_ *, g_hCharacterLauchingSoundEvents);
    PLD_M_vReadPointer(struct COL_tdstCollideObject_ *, g_hCollisionGeoObj);
    PLD_M_vReadPointer(struct COL_tdstCollideObject_ *, g_hStaticCollisionGeoObj);
    if (!fn_bLevelHasTransitionMemory())
    {
        PLD_M_vReadPointer(struct tdstViewportManagement_ *, g_stEngineStructure.a_hViewportArray);
    }
    PLD_fn_vReadStruct(eStructNotUsedList, 1, &p_cAddress, NULL);
    PLD_fn_vReadStruct(eStructFamilyList, 1, &p_cAddress, &g_stEngineStructure.hFamilyList);
    PLD_fn_vReadStruct(eStructAlwaysActiveCharactersList, 1, &p_cAddress, &g_stEngineStructure.hAlwaysActiveCharactersList);
    if (!fn_bLevelHasTransitionMemory())
        PLD_fn_vReadStruct(eStructMainCharacterList, 1, &p_cAddress, &g_stEngineStructure.hMainCharacterList);
    PLD_M_vReadPointer(struct HIE_tdstSuperObject_ *, g_stEngineStructure.h_StdCamCaracter);
    PLD_M_vRead(unsigned int, g_stEngineStructure.ulNumberOfSOLAllocated);
    PLD_M_vRead(unsigned int, g_stEngineStructure.ulNumberOfSOLLoaded);
    PLD_M_vReadPointer(struct tdstSuperObjectLinks_ **, g_stEngineStructure.p_hSOL);
    PLD_M_vReadPointer(struct CINE_Manager_ *, hNewCineManager);
    g_stEngineStructure.ucCurrentLevel = *(unsigned char *)p_cAddress;
    p_cAddress++;
    IPO_g_ucNumberOfRLITables = *(unsigned char *)p_cAddress;
    p_cAddress += 3;
    PLD_M_vReadPointer(int *, COL_g_d_lTaggedFacesTable);
    PLD_M_vRead(int, COL_g_lMaxNumberOfTaggedFaces);
    PLD_M_vReadPointer(struct COL_tdstCollideObject_ *, g_hCollisionGeoObj);
    PLD_M_vReadPointer(struct COL_tdstCollideObject_ *, g_hStaticCollisionGeoObj);
    PLD_M_vRead(unsigned int, ulMapSoundEventId);
    PLD_M_vRead(unsigned int, ulNbSoundEventsForLevel);
    PLD_M_vRead(unsigned int, ulNbSoundEventsForTransit);
    ulNbSoundEvents = ulNbSoundEventsForLevel + ulNbSoundEventsForTransit;
    PLD_M_vReadPointer(unsigned int *, d_ulSoundEvents);
    PLD_fn_vReadStruct(eStructSaiStructure, 1, &p_cAddress, &SAI_g_stInternalStructure);
    if (!fn_bLevelHasTransitionMemory())
    {
        PLD_M_vRead(int, GLI_g_lNbObjectsWithBuffers);
        PLD_M_vReadPointer(ACP_tdxHandleOfObject *, GLI_g_d_hObjectsWithBuffers);
        PLD_M_vReadPointer(void **, GLI_g_d_hRLIsOfObjectsWithBuffers);
        PLD_M_vReadPointer(unsigned char *, GLI_g_d_ucObjectIsInTransition);
    }
    PLD_M_vRead(unsigned int, GLI_g_ulNumberOfVisualMaterials);
    PLD_M_vReadPointer(struct GLI_tdstMaterial_ **, GLI_g_pArrayOfVisualMaterial);
    for (i = 0; i < GLI_g_ulNumberOfVisualMaterials; i++)
        GLI_vInitMaterialAnimation(GLI_g_pArrayOfVisualMaterial[i]);
    PLD_M_vReadPointer(struct LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementOpt *, g_hDemoSOList);
    PLD_M_vRead(unsigned int, g_NbPersoWithSettingsInFix);
    for (i = 0; i < g_NbPersoWithSettingsInFix; i++)
    {
        PLD_M_vReadPointer(struct HIE_tdstSuperObject_ *, g_a_SettingsOfPerso[i].hCharacter);
        PLD_fn_vReadStruct(eStructMatrix, 1, &p_cAddress, &g_a_SettingsOfPerso[i].tdstMatrix);
        PLD_M_vRead(unsigned int, g_a_SettingsOfPerso[i].ulFlags);
        PLD_M_vRead(unsigned char, g_a_SettingsOfPerso[i].ucTransparency);
    }
    if (fn_bLevelHasTransitionMemory() == TRUE)
    {
        HIE_M_ForEachMovingChildOf(gp_stDynamicWorld, hSuperObject, hNextSuperObject, lIndex)
        {
            if (hSuperObject->ulTypeOfLinkedObject == HIE_C_ulActor)
            {
                HIE_tdxHandleToSuperObject hFather;

                hFather = hNewDynamicWorld;
                HIE_M_vAddTail(hFather, hSuperObject);
            }
        }
        gp_stDynamicWorld = hNewDynamicWorld;
        for (i = 0; i < g_NbPersoWithSettingsInFix; i++)
        {
            g_a_SettingsOfPerso[i].hCharacter->hLinkedObject.p_stCharacter->h_3dData->stGLIObjectMatrix = g_a_SettingsOfPerso[i].tdstMatrix;
            g_a_SettingsOfPerso[i].hCharacter->ulFlags = g_a_SettingsOfPerso[i].ulFlags;
            g_a_SettingsOfPerso[i].hCharacter->fTransparenceLevel = g_a_SettingsOfPerso[i].ucTransparency;
            PLD_fn_pstGetPerso(g_a_SettingsOfPerso[i].hCharacter)->h_3dData->ucTransparency = g_a_SettingsOfPerso[i].ucTransparency;
        }
    }
    else
    {
        for (i = 0; i < g_NbPersoWithSettingsInFix; i++)
        {
            g_a_SettingsOfPerso[i].hCharacter->hLinkedObject.p_stCharacter->h_3dData->stGLIObjectMatrix = g_a_SettingsOfPerso[i].tdstMatrix;
            g_a_SettingsOfPerso[i].hCharacter->ulFlags = g_a_SettingsOfPerso[i].ulFlags;
            g_a_SettingsOfPerso[i].hCharacter->fTransparenceLevel = g_a_SettingsOfPerso[i].ucTransparency;
            PLD_fn_pstGetPerso(g_a_SettingsOfPerso[i].hCharacter)->h_3dData->ucTransparency = g_a_SettingsOfPerso[i].ucTransparency;
        }
    }
    p_cAnimAddress = *(char **)PLD_M_pcInProgram(p_cAddress);
    PLD_fn_vReadAnimationsBanks(&p_cAnimAddress, C_FirstLvlAnimBank, C_FirstFamilyAnimBank - C_FirstLvlAnimBank);
    SND_fn_bInitDataLoadSnd("Rayman3");
    strcpy(szBankName, "trans\\");
    strcat(szBankName, fn_p_szGetLevelName());
    SND_fn_bLoadBank(szBankName);
    {
        static char szTransitIdentifier[9] = "transit ";

        szTransitIdentifier[7] = (char)('0' + fn_lGetTransitionBloc());
        SND_fn_vFinishLoad(szTransitIdentifier);
    }
    strcpy(szBankName, fn_p_szGetLevelName());
    SND_fn_bLoadBank(szBankName);
    for (hFamily = g_stEngineStructure.hFamilyList.hFirstElementDyn; hFamily; hFamily = hFamily->hNextBrotherDyn)
    {
        if (fn_bGetFamilyProperty(hFamily, GAM_C_ucFamilyOwnsAnimBank))
        {
            ucId = fn_ucFindFamilyIdOfFamilyType(hFamily->otObjectFamilyType);
            if (!g_ax_pA3dGENERAL[hFamily->ucStorageBank])
                GAM_fn_bIsFamilyToLoad(ucId);
        }
    }
    GAM_fn_vInitFamiliesToLoad();
    for (hFamily = g_stEngineStructure.hFamilyList.hFirstElementDyn; hFamily; hFamily = hFamily->hNextBrotherDyn)
    {
        if (fn_bGetFamilyProperty(hFamily, GAM_C_ucFamilyOwnsAnimBank))
            GAM_fn_vSetFamilyToLoad(hFamily);
    }
    for (hFamily = g_stEngineStructure.hFamilyList.hFirstElementDyn; hFamily; hFamily = hFamily->hNextBrotherDyn)
    {
        if (fn_bGetFamilyProperty(hFamily, GAM_C_ucFamilyOwnsAnimBank))
        {
            ucId = fn_ucFindFamilyIdOfFamilyType(hFamily->otObjectFamilyType);
            if (!g_ax_pA3dGENERAL[hFamily->ucStorageBank] && GAM_fn_bIsFamilyToLoad(ucId))
            {
                sprintf(szAnimName, "Anim\\ani%d", ucId);
                PLD_fn_vLoadFamilyAnimations(szAnimName, hFamily->ucStorageBank);
                SND_fn_bLoadBank(PLD_fn_szGetFamilyBankName(ucId));
            }
        }
    }
    for (hSuperObject = gp_stDynamicWorld->hFirstElementDyn; hSuperObject; hSuperObject = hSuperObject->hNextBrotherDyn)
    {
        if (hSuperObject->ulTypeOfLinkedObject == HIE_C_ulActor && (hSuperObject->hLinkedObject.p_stCharacter->h_StandardGame->ucOptional & GAM_C_ucLoadActorBank))
        {
            ucId = fn_ucFindPersonalIdOfPersonalType(hSuperObject->hLinkedObject.p_stCharacter->h_StandardGame->otObjectPersonalType);
            printf("dyn. inst. %s (%3d) \n", fn_szFindPersonalTypeNameOfPersonalType(hSuperObject->hLinkedObject.p_stCharacter->h_StandardGame->otObjectPersonalType), ucId);
            if (GAM_fn_bIsActorToLoad(ucId))
            {
                printf("loading !\n");
                SND_fn_bLoadBank(PLD_fn_szGetActorBankName(ucId));
            }
        }
    }
    SND_fn_vFinishLoad("GAME");
    g_stBeginMapSoundEvent.pstPtr = SND_fn_pstGetBlockEventFromId(ulMapSoundEventId);
    g_bBeginMapSoundEventFlag = g_stBeginMapSoundEvent.pstPtr != NULL;
    for (i = 0; i < ulNbSoundEventsForTransit; i++)
        PLD_fn_vSetSoundEvent(p_cTransitStart, d_ulSoundEvents[i]);
    for (i = ulNbSoundEventsForTransit; i < ulNbSoundEvents; i++)
        PLD_fn_vSetSoundEvent(p_cStart, d_ulSoundEvents[i]);
    VIG_fn_vAddToProgressBar(1);
    HMU_fn_vSetMemoriesInLevelMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetLevelNormalMemoryBlock());
    g_stEngineStructure.stCineManager = hNewCineManager;
    SND_fn_bDesInitDataLoadSnd();
}

void PLD_fn_vUnLoadActorBanks(void)
{
    HIE_tdxHandleToSuperObject hSprObj;
    unsigned char ucId;

    for (hSprObj = gp_stDynamicWorld->hFirstElementDyn; hSprObj; hSprObj = hSprObj->hNextBrotherDyn)
    {
        if (hSprObj->ulTypeOfLinkedObject == HIE_C_ulActor && (hSprObj->hLinkedObject.p_stCharacter->h_StandardGame->ucOptional & GAM_C_ucUnloadActorBank))
        {
            ucId = fn_ucFindPersonalIdOfPersonalType(hSprObj->hLinkedObject.p_stCharacter->h_StandardGame->otObjectPersonalType);
            if (GAM_fn_bIsActorToLoad(ucId))
                SND_fn_bUnloadBank(PLD_fn_szGetActorBankName(ucId));
        }
    }
}

void PLD_fn_vUnLoadLevelFamilies(void)
{
    struct tdstFamilyList_* p_stThisFamily;

    PLD_fn_vUnLoadActorBanks();
    for (p_stThisFamily = g_stEngineStructure.hFamilyList.hFirstElementDyn; p_stThisFamily; p_stThisFamily = p_stThisFamily->hNextBrotherDyn)
    {
        if (fn_bGetFamilyProperty(p_stThisFamily, GAM_C_ucFamilyOwnsAnimBank) && g_ax_pA3dGENERAL[p_stThisFamily->ucStorageBank])
            PLD_fn_vUnLoadFamilyAnimations(p_stThisFamily->ucStorageBank);
    }
}

void PLD_fn_vUnLoadLevel(void)
{
    unsigned int i;

    SND_fn_bUnloadBank("GAME");
    HMU_fn_vDeleteLevelMemories();
    MNC_fn_pcUnLoadArea(E_LvlArea);
    for (i = 0; i < g_stFixInfo.ulNbObject; i++)
    {
        ((struct tdstEngineObject_ *)g_stFixInfo.a20_stObjects[i])->h_3dData->p_stCurrentHieCouples = NULL;
        ((struct tdstEngineObject_ *)g_stFixInfo.a20_stObjects[i])->h_3dData->wCurrentHieNbCouples = 0;
    }
}

void PLD_fn_vUnLoadTransition(void)
{
    char szTransitIdentifier[9] = "transit ";
    int lTransitionNumber;
    int lAreaToFree;

    lTransitionNumber = fn_lGetTransitionBloc();
    lAreaToFree = (lTransitionNumber == 2) ? E_TransitionAreaOdd : E_TransitionAreaEven;
    if (lTransitionNumber == 2)
    {
        GLI_TEX_vKillMemoryChannel(HMU_fn_ucGetTransition1NormalMemoryBlock());
        HMU_fn_vDeleteTransition1Memories();
    }
    else
    {
        GLI_TEX_vKillMemoryChannel(HMU_fn_ucGetTransition2NormalMemoryBlock());
        HMU_fn_vDeleteTransition2Memories();
    }
    szTransitIdentifier[7] = (char)('0' + lTransitionNumber);
    SND_fn_bUnloadBank(szTransitIdentifier);
    MNC_fn_pcUnLoadArea(lAreaToFree);
}

void PLD_fn_vUnLoadFix(void)
{
    MNC_fn_pcUnLoadArea(E_FixArea);
    SHW_fn_vCloseShadow(g_stEngineStructure.hGLDDevice);
    SND_fn_bUnloadBank("fixe");
    strcpy(g_stEngineStructure.szLevelName, g_stEngineStructure.szNextLevelName);
    if (g_a_LinksOfSuperObjectInFix)
        HMU_fn_vFree((void **)&g_a_LinksOfSuperObjectInFix, 1);
}

void PLD_fn_vReinitPositionOfFixCharacters(void)
{
    unsigned int i;

    for (i = 0; i < g_NbPersoWithSettingsInFix; i++) {
        g_a_SettingsOfPerso[i].hCharacter->hLinkedObject.p_stCharacter->h_3dData->stGLIObjectMatrix = g_a_SettingsOfPerso[i].tdstMatrix;
        *g_a_SettingsOfPerso[i].hCharacter->hGlobalMatrix = g_a_SettingsOfPerso[i].tdstMatrix;
    }
}
