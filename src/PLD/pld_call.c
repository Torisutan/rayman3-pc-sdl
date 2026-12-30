#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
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
#include "SVG.h"
#include "TEX.H"
#include "TXT.h"
#include "VID.h"
#include "ago.h"
#include "GAM/locale/fonfont.h"
#include "LDR/Specif/u_memory.h"
#include "LDR/Specif/u_script.h"
#include "LDR/Specif/u_string.h"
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

#define PLD_M_vReadBank(_a_lTable, _iStack) \
    if (g_tdstStackInfos[i][_iStack].ulMaxPos > 0) \
    { \
        _a_lTable[i] = *(void **)*_ppcCMBAddress; \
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
unsigned long g_NbPersoWithSettingsInFix = 0;
int g_iNbPersoOfFixInDynamicHierarchy = 0;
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
struct CINE_Manager_* g_stNewCineManager;
struct LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn g_pstMainCharacterList;
struct tdstViewportManagement_* g_pstBinaryViewport;
struct tdst_EntryActions_ g_st_3DOS_EntryActions;
struct HIE_tdstSuperObject_* gp_stNewActualWorld;
int gp_stLight;
struct HIE_tdstSuperObject_* SECT_g_hFatherSector;
struct HIE_tdstSuperObject_* gp_stInactiveDynamicWorld;
struct HIE_tdstSuperObject_* SECT_hNewFatherSector;
struct HIE_tdstSuperObject_* gp_stNewDynamicWorld;
struct HIE_tdstSuperObject_* gp_stNewInactiveDynamicWorld;
struct HIE_tdstSuperObject_* gp_stActualWorld;
int G_DMM_CurrentAllocMode;
struct _tdstFixInfo g_stFixInfo;
struct _stSPOLinks* g_a_LinksOfSuperObjectInFix;
int g_pcFixTimeStamp;
char szLastFixLoaded[256];
int g_pcAnimationsTimeStamp;
unsigned long *g_d_ulSoundEventsOfFix;
int g_pcLvlTimeStamp;
unsigned int g_ulFixChecksum;
unsigned long gs_a_ulMemoryChannelsOfLastLevel[GLI_C_lNbMaxTextures];
struct GLI_tdstTexture_ *gs_a_p_stTexturesOfLastLevel[GLI_C_lNbMaxTextures];
unsigned long g_ulNbSoundEventsOfFix;

__inline struct tdstEngineObject_* PLD_fn_pstGetPerso(struct HIE_tdstSuperObject_* h)
{ struct tdstEngineObject_* p; if (h->ulTypeOfLinkedObject != HIE_C_ulActor) p = NULL; else p = h->hLinkedObject.p_stCharacter; return p; }

unsigned char PLD_fn_bIsInFix(void* Ptr)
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

void PLD_fn_vAlign(unsigned long *p_ulValue, unsigned long ulAlign)
{
    if (*p_ulValue % ulAlign)
        *p_ulValue = *p_ulValue - *p_ulValue % ulAlign + ulAlign;
}

void PLD_fn_vReadStruct(long lType, long lNumber, char **p_pSource, void *p_vDest)
{
    struct stStructDef_ *p_stDef = &g_stStructArray[lType];

    if (p_vDest)
        memcpy(p_vDest, *p_pSource, p_stDef->u32ActualSize * lNumber);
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

void PLD_fn_vSetSoundEvent(char *p_cBase, long lOffset)
{
    *(unsigned long *)(p_cBase + lOffset) = (unsigned long)SND_fn_pstGetBlockEventFromId(*(unsigned long *)(p_cBase + lOffset));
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

void PLD_fn_vLoadFix(void)
{
    char *p_cAddress;
    char *p_cStart;
    char *p_cAnimAddress;
    char szUnused[32];
    char szBuffer[260];
    unsigned long i;
    long lLanguage;
    unsigned long ulNbTextures;
    unsigned long ulClass;
    unsigned long ulRandomIndex;
    long lNbSlots;
    struct HIE_tdstSuperObject_ *hSuperObject;

    p_cAddress = p_cStart = PLD_fn_pcLoadArea(E_FixArea, NULL);
    HMU_fn_vSetMemoriesInFixMode();
    p_cAddress += 12;
    PLD_M_vRead(unsigned long, ulClass);
    if (ulClass != g_ulEngineClass)
    {
        sprintf(szBuffer, "fix data class (%08x) does not match engine class (%08x)", ulClass, g_ulEngineClass);
        MessageBoxA(NULL, szBuffer, "error", 0);
    }
    g_pcFixTimeStamp = (int)p_cAddress;
    p_cAddress += PLD_C_lSizeOfTimeStamp;
    p_cAddress += 12;
    PLD_M_vRead(struct MAT_tdstTransformation_ *, g_p_stIdentityMatrixOfFix);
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
    p_cAddress += 4 - ((unsigned long)p_cAddress & 3);
    PLD_M_vRead(unsigned char, g_stEngineStructure.ucNbLanguages);
    PLD_M_vRead(struct tdstLanguageStructure_ *, g_stEngineStructure.p_stLanguageTable);
    PLD_M_vRead(unsigned long, ulNbTextures);
    for (i = 0; i < ulNbTextures; i++)
    {
        PLD_M_vRead(struct GLI_tdstTexture_ *, GLI_gs_aDEFTableOfTextureAlreadyRead[i]);
    }
    for (i = 0; i < ulNbTextures; i++)
    {
        PLD_M_vRead(unsigned long, GLI_gs_aDEFTableOfTextureMemoryChannels[i]);
    }
    PLD_fn_vReadStruct(eStructInputStructure, 1, &p_cAddress, &IPT_g_hInputStructure);
    PLD_M_vRead(struct IPT_tdstKeyAndPadDefine_ *, IPT_gd_hKeyAndPadDefine);
    PLD_fn_vReadStruct(eStructEntryActions, 1, &p_cAddress, &g_st_3DOS_EntryActions);
    PLD_M_vRead(unsigned long, g_stFixInfo.ulNbObject);
    if (g_stFixInfo.ulNbObject)
    {
        g_a_LinksOfSuperObjectInFix = (struct _stSPOLinks *)HMU_fn_p_vMalloc(g_stFixInfo.ulNbObject * sizeof(struct _stSPOLinks), 1);
        memset(g_a_LinksOfSuperObjectInFix, 0, g_stFixInfo.ulNbObject * sizeof(struct _stSPOLinks));
    }
    else
        g_a_LinksOfSuperObjectInFix = NULL;
    for (i = 0; i < g_stFixInfo.ulNbObject; i++)
    {
        PLD_M_vRead(void *, g_stFixInfo.a20_stObjects[i]);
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
        if (stricmp(szBuffer, g_stEngineStructure.p_stLanguageTable[lLanguage].szLanguageCode) == 0)
        {
            g_stEngineStructure.ucCurrentLanguage = (unsigned char)lLanguage;
            break;
        }
    }
    SND_fn_bInitDataLoadSnd("Rayman3");
    SND_fn_bLoadBank("fixe");
    SND_fn_vFinishLoad("fixe");
    PLD_M_vRead(unsigned long, g_ulNbSoundEventsOfFix);
    PLD_M_vRead(unsigned long *, g_d_ulSoundEventsOfFix);
    for (i = 0; i < g_ulNbSoundEventsOfFix; i++)
        PLD_fn_vSetSoundEvent(p_cStart, g_d_ulSoundEventsOfFix[i]);
    g_ucNbFontBitmap = *(unsigned char *)p_cAddress;
    p_cAddress++;
    g_NbFont = *(unsigned char *)p_cAddress;
    p_cAddress++;
    PLD_fn_vReadStruct(eStructFont, g_NbFont, &p_cAddress, g_ListOfFonts);
    PLD_fn_vAlign((unsigned long *)&p_cAddress, 4);
    for (i = 0; i < g_ucNbFontBitmap; i++)
    {
        PLD_M_vRead(struct GLI_tdstTexture_ *, g_TabBitmapFont[i].p_TextureData);
    }
    PLD_fn_vReadStruct(eStructGeneralVideos, 1, &p_cAddress, &VID_g_stGeneralVideos);
    PLD_M_vRead(long, lNbSlots);
    SND_fn_iSetNbMusicMarkerSlots(lNbSlots);
    if (lNbSlots)
    {
        SND_fn_p_stSetMusicMarkerSlots((struct stMusicMarkerSlot *)p_cAddress);
        p_cAddress += lNbSlots * 40;
    }
    PLD_fn_vReadStruct(eStructDataForMenu, sizeof(g_aBinDataForMenu) / sizeof(g_aBinDataForMenu[0]), &p_cAddress, g_aBinDataForMenu);
    PLD_M_vRead(struct GLI_tdstMaterial_ *, g_hBGMaterialForMenu2D);
    PLD_M_vRead(struct GLI_tdstMaterial_ *, g_hFixMaterialForMenu2D);
    PLD_M_vRead(struct GLI_tdstMaterial_ *, g_hFixMaterialForSelectedFilms);
    PLD_M_vRead(struct GLI_tdstMaterial_ *, g_hFixMaterialForArcadeAndFilms);
    for (i = 0; i < sizeof(aMenu2DPages) / sizeof(aMenu2DPages[0]); i++)
    {
        PLD_M_vRead(struct GLI_tdstMaterial_ *, aMenu2DPages[i].hMaterial);
    }
    p_cAnimAddress = *(char **)p_cAddress;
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
        g_pcAnimationsTimeStamp = (int)pcFamilyAnimCMBAddress;
        pcFamilyAnimCMBAddress += PLD_C_lSizeOfTimeStamp;
        pcFamilyAnimCMBAddress += 4;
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
    char *p_cAddress;
    char *p_cStart;
    char *p_cTransitStart;
    char *p_cAnimAddress;
    char szAnimName[32];
    char szError[256];
    char szBankName[1024];
    unsigned long i;
    unsigned long ulFixChecksum;
    unsigned long ulClass;
    unsigned long ulNbTextures;
    unsigned long ulChannel;
    unsigned long ulMapSoundEventId;
    unsigned long ulNbSoundEvents;
    unsigned long ulNbSoundEventsForLevel;
    unsigned long ulNbSoundEventsForTransit;
    unsigned long *d_ulSoundEvents;
    unsigned char ucTransitionBlock;
    unsigned char ucId;
    long lIndex;
    struct tdstFamilyList_ *hFamily;
    struct HIE_tdstSuperObject_ *hSuperObject;
    struct HIE_tdstSuperObject_ *hNextSuperObject;

    G_DMM_CurrentAllocMode++;
    if (!fn_bLevelHadTransitionMemory())
    {
        for (i = 0; i < g_stFixInfo.ulNbObject; i++)
        {
            hSuperObject = ((struct tdstEngineObject_ *)g_stFixInfo.a20_stObjects[i])->h_StandardGame->h_SuperObject;
            if (hSuperObject)
                memcpy(&hSuperObject->hFirstElementDyn, &g_a_LinksOfSuperObjectInFix[i], sizeof(struct _stSPOLinks));
        }
    }
    gp_stNewActualWorld = NULL;
    gp_stNewDynamicWorld = NULL;
    gp_stNewInactiveDynamicWorld = NULL;
    GLI_g_d_ucLastObjectIsInTransition = GLI_g_d_ucObjectIsInTransition;
    GLI_g_d_hLastObjectsWithBuffers = GLI_g_d_hObjectsWithBuffers;
    GLI_g_lNbLastObjectsWithBuffers = GLI_g_lNbObjectsWithBuffers;
    p_cAddress = p_cTransitStart = PLD_fn_pcLoadArea(E_TransitionArea, _szLevelName);
    if (p_cAddress != NULL)
    {
        fn_vSetLevelHasTransitionMemory(TRUE);
        if (!fn_bLevelHadTransitionMemory())
        {
            PLD_M_vRead(struct tdstViewportManagement_ *, g_stEngineStructure.a_hViewportArray);
            PLD_fn_vReadStruct(eStructMainCharacterList, 1, &p_cAddress, &g_stEngineStructure.hMainCharacterList);
            PLD_M_vRead(struct GLI_tdstTexture_ *, GLI_g_p_stLightMapTexture);
            PLD_M_vRead(struct GLI_tdstTexture_ *, GLI_BIG_GLOBALS->p_stOverLightTexture);
            PLD_M_vRead(struct HIE_tdstSuperObject_ *, gp_stDynamicWorld);
            PLD_M_vRead(struct HIE_tdstSuperObject_ *, gp_stActualWorld);
            PLD_M_vRead(struct HIE_tdstSuperObject_ *, gp_stNewDynamicWorld);
            PLD_M_vRead(struct HIE_tdstSuperObject_ *, gp_stInactiveDynamicWorld);
        }
        else
        {
            PLD_M_vRead(struct tdstViewportManagement_ *, g_pstBinaryViewport);
            PLD_fn_vReadStruct(eStructMainCharacterList, 1, &p_cAddress, &g_pstMainCharacterList);
            PLD_M_vRead(struct GLI_tdstTexture_ *, GLI_g_p_stLightMapTexture);
            PLD_M_vRead(struct GLI_tdstTexture_ *, GLI_BIG_GLOBALS->p_stOverLightTexture);
            p_cAddress += 4;
            PLD_M_vRead(struct HIE_tdstSuperObject_ *, gp_stNewActualWorld);
            PLD_M_vRead(struct HIE_tdstSuperObject_ *, gp_stNewDynamicWorld);
            PLD_M_vRead(struct HIE_tdstSuperObject_ *, gp_stNewInactiveDynamicWorld);
        }
        PLD_M_vRead(long, GLI_g_lNbObjectsWithBuffers);
        PLD_M_vRead(unsigned char *, GLI_g_d_ucObjectIsInTransition);
        PLD_M_vRead(ACP_tdxHandleOfObject *, GLI_g_d_hObjectsWithBuffers);
        PLD_M_vRead(void **, GLI_g_d_hRLIsOfObjectsWithBuffers);
    }
    else
        fn_vSetLevelHasTransitionMemory(FALSE);

    p_cAddress = p_cStart = PLD_fn_pcLoadArea(E_LvlArea, _szLevelName);
    PLD_M_vRead(unsigned long, ulFixChecksum);
    if (ulFixChecksum != g_ulFixChecksum)
        printf("level checksum doesn't match with fix checksum !!!\n");
    p_cAddress += 12;
    PLD_M_vRead(unsigned long, ulClass);
    if (ulClass != g_ulEngineClass)
    {
        sprintf(szError, "level data class (%08x) does not match engine class (%08x)", ulClass, g_ulEngineClass);
        MessageBoxA(NULL, szError, "error", 0);
    }
    g_pcLvlTimeStamp = (int)p_cAddress;
    HMU_fn_vInitNormalLevelMemory(0x100000);
    HMU_fn_vSetMemoriesInLevelMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetLevelNormalMemoryBlock());
    p_cAddress += PLD_C_lSizeOfTimeStamp;
    p_cAddress += 8;
    HMU_fn_vInitTempLevelMemory(0x480000);
    PLD_M_vRead(unsigned long, ulClass);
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
    if (!fn_bLevelHadTransitionMemory())
    {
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
        VIG_g_stActualVignette.ulBarXStart = 151 * (unsigned long)VIG_g_stActualVignette.lBufferDimC / 640;
        VIG_g_stActualVignette.ulBarYStart = 412 * (unsigned long)VIG_g_stActualVignette.lBufferDim8 / 480;
        VIG_g_stActualVignette.ulBarXEnd = 501 * (unsigned long)VIG_g_stActualVignette.lBufferDimC / 640;
        VIG_g_stActualVignette.ulProgressBarLastPos = 0;
        VIG_g_stActualVignette.ulProgressBarCurPos = 0;
        VIG_g_stActualVignette.ulBarYEnd = 429 * (unsigned long)VIG_g_stActualVignette.lBufferDim8 / 480;
        VIG_g_stActualVignette.ulProgressBarDivisor = 3;
        VIG_g_stActualVignette.ulProgressBarAccum = 0;
        VIG_fn_vAddBarToVignette();
        VIG_g_stActualVignette.ucProgressBarEnabled = 1;
        VIG_fn_vAddToProgressBar(1);
        VIG_fn_vRefreshActualVignette();
    }
    PLD_M_vRead(unsigned long, ulClass);
    g_bFrozenWhenStart = (unsigned char)ulClass;
    if (fn_bDoTransition())
    {
        memcpy(gs_a_p_stTexturesOfLastLevel, GLI_gs_aDEFTableOfTextureAlreadyRead, sizeof(gs_a_p_stTexturesOfLastLevel));
        memcpy(gs_a_ulMemoryChannelsOfLastLevel, GLI_gs_aDEFTableOfTextureMemoryChannels, sizeof(gs_a_ulMemoryChannelsOfLastLevel));
    }
    PLD_M_vRead(unsigned long, ulNbTextures);
    for (i = ulNbTextures; i < GLI_C_lNbMaxTextures; i++)
        GLI_gs_aDEFTableOfTextureAlreadyRead[i] = NULL;
    for (i = ulNbTextures; i < GLI_C_lNbMaxTextures; i++)
    {
        PLD_M_vRead(struct GLI_tdstTexture_ *, GLI_gs_aDEFTableOfTextureAlreadyRead[i]);
    }
    if (fn_lGetTransitionBloc() == 1)
        ucTransitionBlock = HMU_fn_ucGetTransition2NormalMemoryBlock();
    else
        ucTransitionBlock = HMU_fn_ucGetTransition1NormalMemoryBlock();
    for (i = ulNbTextures; i < GLI_C_lNbMaxTextures; i++)
    {
        PLD_M_vRead(unsigned long, ulChannel);
        if (ulChannel != HMU_fn_ucGetTransition1NormalMemoryBlock() && ulChannel != HMU_fn_ucGetTransition2NormalMemoryBlock())
            GLI_gs_aDEFTableOfTextureMemoryChannels[i] = ulChannel;
        else
            GLI_gs_aDEFTableOfTextureMemoryChannels[i] = ucTransitionBlock;
    }
    if (!fn_bLevelHasTransitionMemory())
    {
        PLD_M_vRead(struct GLI_tdstTexture_ *, GLI_g_p_stLightMapTexture);
    }
    if (!fn_bLevelHasTransitionMemory())
    {
        PLD_M_vRead(struct GLI_tdstTexture_ *, GLI_BIG_GLOBALS->p_stOverLightTexture);
    }
    GLI_vInitLightMap(GLI_g_p_stLightMapTexture);
    if (fn_bLevelHadTransitionMemory())
    {
        p_cAddress += 16;
        PLD_M_vRead(struct HIE_tdstSuperObject_ *, SECT_hNewFatherSector);
    }
    else if (!fn_bLevelHasTransitionMemory())
    {
        PLD_M_vRead(struct HIE_tdstSuperObject_ *, gp_stActualWorld);
        PLD_M_vRead(struct HIE_tdstSuperObject_ *, gp_stDynamicWorld);
        p_cAddress += 4;
        PLD_M_vRead(struct HIE_tdstSuperObject_ *, gp_stInactiveDynamicWorld);
        PLD_M_vRead(struct HIE_tdstSuperObject_ *, SECT_g_hFatherSector);
    }
    else
    {
        p_cAddress += 16;
        PLD_M_vRead(struct HIE_tdstSuperObject_ *, SECT_g_hFatherSector);
    }
    PLD_M_vRead(struct tdstSubMapPosition_ *, gs_hFirstSubMapPosition);
    PLD_fn_vReadStruct(eStructAlways, 1, &p_cAddress, &g_stAlways);
    PLD_fn_vReadStruct(eStructObjectTypes, 1, &p_cAddress, &g_stObjectTypes);
    PLD_M_vRead(int, gp_stLight);
    PLD_M_vRead(struct HIE_tdstSuperObject_ *, g_hCharacterLauchingSoundEvents);
    PLD_M_vRead(int, g_hCollisionGeoObj);
    PLD_M_vRead(int, g_hStaticCollisionGeoObj);
    if (!fn_bLevelHasTransitionMemory())
    {
        PLD_M_vRead(struct tdstViewportManagement_ *, g_stEngineStructure.a_hViewportArray);
    }
    PLD_fn_vReadStruct(eStructNotUsedList, 1, &p_cAddress, NULL);
    PLD_fn_vReadStruct(eStructFamilyList, 1, &p_cAddress, &g_stEngineStructure.hFamilyList);
    PLD_fn_vReadStruct(eStructAlwaysActiveCharactersList, 1, &p_cAddress, &g_stEngineStructure.hAlwaysActiveCharactersList);
    if (!fn_bLevelHasTransitionMemory())
        PLD_fn_vReadStruct(eStructMainCharacterList, 1, &p_cAddress, &g_stEngineStructure.hMainCharacterList);
    if (!fn_bLevelHadTransitionMemory())
        g_stEngineStructure.h_StdCamCaracter = *(struct HIE_tdstSuperObject_ **)p_cAddress;
    p_cAddress += 4;
    PLD_M_vRead(unsigned long, g_stEngineStructure.ulNumberOfSOLAllocated);
    PLD_M_vRead(unsigned long, g_stEngineStructure.ulNumberOfSOLLoaded);
    PLD_M_vRead(struct tdstSuperObjectLinks_ **, g_stEngineStructure.p_hSOL);
    PLD_M_vRead(struct CINE_Manager_ *, g_stNewCineManager);
    g_stEngineStructure.ucCurrentLevel = *(unsigned char *)p_cAddress;
    p_cAddress++;
    IPO_g_ucNumberOfRLITables = *(unsigned char *)p_cAddress;
    p_cAddress += 3;
    PLD_M_vRead(int *, COL_g_d_lTaggedFacesTable);
    PLD_M_vRead(int, COL_g_lMaxNumberOfTaggedFaces);
    PLD_M_vRead(int, g_hCollisionGeoObj);
    PLD_M_vRead(int, g_hStaticCollisionGeoObj);
    PLD_M_vRead(unsigned long, ulMapSoundEventId);
    PLD_M_vRead(unsigned long, ulNbSoundEventsForLevel);
    PLD_M_vRead(unsigned long, ulNbSoundEventsForTransit);
    ulNbSoundEvents = ulNbSoundEventsForLevel + ulNbSoundEventsForTransit;
    PLD_M_vRead(unsigned long *, d_ulSoundEvents);
    PLD_fn_vReadStruct(eStructSaiStructure, 1, &p_cAddress, &SAI_g_stInternalStructure);
    if (!fn_bLevelHasTransitionMemory())
    {
        PLD_M_vRead(long, GLI_g_lNbObjectsWithBuffers);
        PLD_M_vRead(ACP_tdxHandleOfObject *, GLI_g_d_hObjectsWithBuffers);
        PLD_M_vRead(void **, GLI_g_d_hRLIsOfObjectsWithBuffers);
        PLD_M_vRead(unsigned char *, GLI_g_d_ucObjectIsInTransition);
    }
    PLD_M_vRead(unsigned long, GLI_g_ulNumberOfVisualMaterials);
    PLD_M_vRead(struct GLI_tdstMaterial_ **, GLI_g_pArrayOfVisualMaterial);
    for (i = 0; i < GLI_g_ulNumberOfVisualMaterials; i++)
        GLI_vInitMaterialAnimation(GLI_g_pArrayOfVisualMaterial[i]);
    PLD_M_vRead(struct LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementOpt *, g_hDemoSOList);
    PLD_M_vRead(unsigned long, g_NbPersoWithSettingsInFix);
    for (i = 0; i < g_NbPersoWithSettingsInFix; i++)
    {
        PLD_M_vRead(struct HIE_tdstSuperObject_ *, g_a_SettingsOfPerso[i].hCharacter);
        PLD_fn_vReadStruct(eStructMatrix, 1, &p_cAddress, &g_a_SettingsOfPerso[i].tdstMatrix);
        PLD_M_vRead(unsigned long, g_a_SettingsOfPerso[i].ulFlags);
        PLD_M_vRead(unsigned char, g_a_SettingsOfPerso[i].ucTransparency);
    }
    if (fn_bLevelHasTransitionMemory() == TRUE)
    {
        if (!fn_bLevelHadTransitionMemory())
        {
            g_iNbPersoOfFixInDynamicHierarchy = 0;
            HIE_M_ForEachMovingChildOf(gp_stDynamicWorld, hSuperObject, hNextSuperObject, lIndex)
            {
                if (hSuperObject->ulTypeOfLinkedObject == HIE_C_ulActor)
                {
                    struct HIE_tdstSuperObject_ *hFather;

                    gp_stPersoInDynamicHierarchy[g_iNbPersoOfFixInDynamicHierarchy] = hSuperObject;
                    g_iNbPersoOfFixInDynamicHierarchy++;
                    hFather = gp_stNewDynamicWorld;
                    HIE_M_vAddTail(hFather, hSuperObject);
                }
            }
            gp_stDynamicWorld = gp_stNewDynamicWorld;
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
                if (g_a_SettingsOfPerso[i].hCharacter->hLinkedObject.p_stCharacter->h_Brain && !g_a_SettingsOfPerso[i].hCharacter->hLinkedObject.p_stCharacter->h_Brain->bActiveDuringTransition)
                    g_a_SettingsOfPerso[i].hCharacter->hLinkedObject.p_stCharacter->h_3dData->stGLIObjectMatrix = g_a_SettingsOfPerso[i].tdstMatrix;
                fn_v3dDataInitValueSAI(g_a_SettingsOfPerso[i].hCharacter->hLinkedObject.p_stCharacter->h_3dData);
            }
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
    p_cAnimAddress = *(char **)p_cAddress;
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
    if (!fn_bLevelHadTransitionMemory())
        VIG_fn_vAddToProgressBar(1);
    HMU_fn_vSetMemoriesInLevelMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetLevelNormalMemoryBlock());
    if (!fn_bDoTransition())
        g_stEngineStructure.stCineManager = g_stNewCineManager;
    SND_fn_bDesInitDataLoadSnd();
}

void PLD_fn_vUnLoadActorBanks(void)
{
    struct HIE_tdstSuperObject_ *hSprObj;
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
    unsigned long i;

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
    struct GLI_tdstTexture_ *a_p_stTexture[GLI_C_lNbMaxTextures];
    unsigned long a_ulMemoryChannel[GLI_C_lNbMaxTextures];
    char szTransitIdentifier[9] = "transit ";
    long lTransitionNumber;
    long lAreaToFree;

    lTransitionNumber = fn_lGetTransitionBloc();
    if (fn_bDoTransition())
    {
        memcpy(a_p_stTexture, GLI_gs_aDEFTableOfTextureAlreadyRead, sizeof(a_p_stTexture));
        memcpy(a_ulMemoryChannel, GLI_gs_aDEFTableOfTextureMemoryChannels, sizeof(a_ulMemoryChannel));
        memcpy(GLI_gs_aDEFTableOfTextureAlreadyRead, gs_a_p_stTexturesOfLastLevel, sizeof(a_p_stTexture));
        memcpy(GLI_gs_aDEFTableOfTextureMemoryChannels, gs_a_ulMemoryChannelsOfLastLevel, sizeof(a_ulMemoryChannel));
    }
    if (fn_bDoTransition())
        lTransitionNumber = (lTransitionNumber == 1) ? 2 : 1;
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
    if (fn_bDoTransition())
    {
        memcpy(GLI_gs_aDEFTableOfTextureAlreadyRead, a_p_stTexture, sizeof(a_p_stTexture));
        memcpy(GLI_gs_aDEFTableOfTextureMemoryChannels, a_ulMemoryChannel, sizeof(a_ulMemoryChannel));
    }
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
    unsigned long i;

    for (i = 0; i < g_NbPersoWithSettingsInFix; i++) {
        g_a_SettingsOfPerso[i].hCharacter->hLinkedObject.p_stCharacter->h_3dData->stGLIObjectMatrix = g_a_SettingsOfPerso[i].tdstMatrix;
        *g_a_SettingsOfPerso[i].hCharacter->hGlobalMatrix = g_a_SettingsOfPerso[i].tdstMatrix;
    }
}
