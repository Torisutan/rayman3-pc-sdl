#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/stat.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "FIL.h"
#include "TMR.h"
#include "GEO.h"
#include "GLI.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "GLI/Specif/textu_st.h"
#include "PLD.h"
#include "TXT.h"
#include "VID.h"
#include "ago.h"
#include "LDR/Specif/u_string.h"
#include "FIL/Specif/PC_File.h"
#include "GLI/Specif/PC_Device.h"
#include "DPT/DPT.h"
#include "GAM/SnapShot.h"
#include <direct.h>

/* free space that is asked for before a file is written */
#define C_ulSizeOfSave     2000
#define C_ulSizeOfSnapShot 800000

void M2D_fn_vGotoLevel(char* szLevelName);
void M2D_fn_vApplyVolumes(void);
void M2D_fn_vGrayLoadEntry(void);

int g_CurrentIndSubMenu = -1;
int g_NbColForSelection = 1;
int g_NbLineForSelection = 1;
unsigned char g_NbCharForSaveName = 5;
int g_MenuVibrationEffect = -1;
int g_MustCheckMC = 1;
int g_IndCurrentEnv = 1;
int g_MaxIndCurrentEnv = 1;
int g_CurrentEnvInit = 1;
int g_BonusWithExit = 1;
int MENU_g_bVibration = 1;
char* g_aCinematicName[9] = { "Video1", "Video3", "Video7", "Video4", "Video8", "Video5", "Video2", "Video9", "Video10" };
char* g_aXtraVideoName[9] = { "Video12", "Video13", "Video14", "Video15", "Video16", "Video17", "Video18", "Video19", "Video20" };
char* g_aBonusMapName[11] =
{
    "toudi_00", "ten_map", "crush", "raz_map", "sentinel", "snipe_00", "ballmap", "ship_map", "commando",
    "toudi_10", "Wood_30"
};
char g_szLevelForBonusMenu[9] = "BonusTXT";
char* g_aMapName[10] =
{
    "MenuMap", "Intro_10", "Wood_11", "Swamp_60", "Moor_00", "Knaar_10", "Flash_20", "Sea_10", "Fact_40",
    "Tower_10"
};
int g_InGameMenu2DActivated = 0;
int g_GotoRight = 0;
int g_LoadingGame = 0;
int g_FirstCineNameText = 0;
int g_FirstArcadeNameText = 0;
int g_IsSaveOK = 0;
int g_2DMenuID = eMenu2DInGame;
struct GLI_tdstMaterial_* g_hBGMaterialForMenu2D = NULL;
struct GLI_tdstMaterial_* g_hFixMaterialForMenu2D = NULL;
struct GLI_tdstMaterial_* g_hSelectedFrameMaterialForMenu2D = NULL;
struct GLI_tdstMaterial_* g_hFixMaterialForSelectedFilms = NULL;
struct GLI_tdstMaterial_* g_hFixMaterialForArcadeAndFilms = NULL;
struct GLI_tdstMaterial_* g_hFixMaterialForAlbum[2] = { 0 };
int g_NbMenu2DPages = 0;
int g_CurrentMenu2DPage = 0;
int g_NextPage = 0;
int g_EndRevisit = 0;
int g_CurrentActionMenu2D = eActionNothing;
unsigned int g_CurrentSelection = 0;
int g_RevisitMode = 0;
int g_RevisitEnvScoreAtBeginingOfLevel = 0;
int g_RevisitCurrentEnvScore = 0;
int g_RevisitGlobalScoreAtBeginingOfLevel = 0;
int g_RevisitCurrentGlobalScore = 0;
int g_RevisitIndCurrentEnv = 0;
int g_RevisitIndEnvironementFromWhereWeCome = 0;
int g_GlobalScoreAtBeginingOfLevel = 0;
int g_CurrentEnvScoreAtBeginingOfLevel = 0;
int g_ExitForbidden = 0;
int g_EndOfGameIsDone = 0;
int g_NotRight = 0;
int g_NotLeft = 0;
int g_NoBonusShortcut = 0;
int g_NoGameShortcut = 0;
int g_NoValidate = 0;
int MENU_g_bInversionHor = 0;
int MENU_g_bInversionVert = 0;
int MENU_g_bVibrationSaved;
int MENU_g_bInversionHorSaved;
int MENU_g_bInversionVertSaved;
int gStereoMode_Saved;
unsigned char g_aNbGradOnSaved[3];
int g_aSubMenuReturn[5];   /* FIX(BUGS.md#10) */
int g_RecapMenuPage;
int g_PhotoMenuPage;
int g_VideoOptionPage;
int g_AudioOptionPage;
int g_ControlOptionPage;
struct tdstFileEntry_ g_aFileEntryArray[C_NbFileEntries];
char g_szCurrentDirectory[_MAX_PATH];
int g_ControlMenuPage;
int g_KeyConfigPage;
int g_HallOfFamePage;
int g_AlbumPage;
int g_XTraPage;
int g_CinematicPage;
int g_BonusPage;
int g_ArcadePage;
int g_GamePage;
int g_OptionsPage;
int g_CenterScreenPage;
int g_SavePage;
int g_LoadPage;

int __cdecl M2D_fn_iCompareFileEntries(const void* p1, const void* p2)
{
    return *(int*)p2 - *(int*)p1;
}

void M2D_fn_vSortFileEntries(int lNb)
{
    qsort(g_aFileEntryArray, lNb, sizeof(g_aFileEntryArray[0]), M2D_fn_iCompareFileEntries);
}

void M2D_fn_vListSaveFiles(void)
{
    time_t lFirstTime = 0;
    struct _stat stStat;
    struct SAV2_tdstHeader_ stHeader;
    int i, lNb;

    SAV2_fn_bActualizeExistingSave();
    lNb = SAV2_fn_ucGetNumberOfExistingSave();
    if (lNb > C_NbFileEntries)
        lNb = C_NbFileEntries;
    for (i = 0; i < lNb; i++)
    {
        SAV2_fn_bReadHeaderFromDisk(SAV2_fn_p_szGetSaveNameOfSaveNumber(i), &stHeader, &stStat);
        if (i == 0)
            lFirstTime = stStat.st_mtime;
        strcpy(g_aFileEntryArray[i].DateTime, ctime(&stStat.st_mtime));
        strcpy(g_aFileEntryArray[i].Name, SAV2_fn_p_szGetSaveNameOfSaveNumber(i));
        g_aFileEntryArray[i].Reserved_Key = (int)difftime(stStat.st_mtime, lFirstTime);
        g_aFileEntryArray[i].ulScore = stHeader.aEnvValue[0].ulScore;
        g_aFileEntryArray[i].ulNbCage = stHeader.aEnvValue[0].ulNbCage;
    }
    M2D_fn_vSortFileEntries(lNb);
    if (lNb < 3)
        aMenu2DPages[g_LoadPage].NbSelection = lNb;
    else
        aMenu2DPages[g_LoadPage].NbSelection = C_NbFilesOnPage;
    aMenu2DPages[g_LoadPage].NbEntry = lNb;
    aMenu2DPages[g_LoadPage].CurrentFirstEntry = 0;
}

int M2D_fn_bManageSaveAndLoad(void)
{
    if (g_CurrentMenu2DPage == g_SavePage && g_CurrentActionMenu2D == eActionWait)
    {
        ReturnFromSubMenu();
        return 1;
    }
    if (g_CurrentMenu2DPage == g_LoadPage && g_LoadingGame)
    {
        g_LoadingGame = 0;
        memcpy(g_aEnvValue, SAV2_g_stList.stListHeader.aEnvValue, sizeof(g_aEnvValue));
        fn_vR3StoreInitScore();
        M2D_fn_vGotoLevel(SAV2_g_stList.stListHeader.szLevelName);
    }
    return 1;
}

void M2D_fn_vGetFreeSnapShotName(char* p_szLevelName, char* p_szSnapShotName)
{
    if (!fn_bGetFreeSnapShotName(p_szLevelName, p_szSnapShotName))
        strcpy(p_szSnapShotName, "");
}

unsigned char fn_bIsSaveOK(void)
{
    return g_IsSaveOK;
}

void M2D_fn_vListSnapShots(void)
{
    fn_lListSnapShots();
}

void M2D_fn_vDefineVideoOptionPage(void)
{
    aMenu2DPages[g_VideoOptionPage].NbEntry = aMenu2DPages[g_VideoOptionPage].NbSelection = 0;
}

int fn_vDefinePalVideoPages(int IndSubMenuPage)
{
    return IndSubMenuPage;
}

int fn_vDefineProgressiveScanPages(int IndSubMenuPage)
{
    return IndSubMenuPage;
}

char* M2D_fn_szGetQuestionIfSaveExists(char* szName)
{
    char szPath[260];

    sprintf(szPath, "%s\\%s.sav", fn_szGetSaveGamePathOfUbiIni(), szName);
    if (FIL_fn_bIsFileExist(szPath))
        return FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_SureOverwrite].hText);
    return NULL;
}

char* M2D_fn_szGetQuestionIfSnapShotExists(char* szName)
{
    if (GLI_bDoesSnapShotExist(szName))
        return FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_SureOverwrite].hText);
    return NULL;
}

void fn_vR3SetEndOfGame(unsigned int ulValue)
{
    g_EndOfGameIsDone = ulValue;
}

void M2D_fn_vForbidExitFromMenu(void)
{
    g_ExitForbidden = 1;
}

unsigned int M2D_fn_ulGetRevisitEnvironmentNumber(void)
{
    if (g_RevisitMode != 0) {
    } else {
        return 0;
    }
    return g_RevisitIndCurrentEnv;
}

void fn_vR3ResetScores(void)
{
    int i;

    for (i = 0; i < C_NbEnv; i++)
    {
        g_aEnvValue[i].ulNbCage = 0;
        g_aEnvValue[i].ulScore = 0;
    }
    g_GlobalScoreAtBeginingOfLevel = 0;
    g_CurrentEnvScoreAtBeginingOfLevel = 0;
    g_RevisitGlobalScoreAtBeginingOfLevel = 0;
    g_RevisitEnvScoreAtBeginingOfLevel = 0;
    g_RevisitCurrentEnvScore = 0;
    g_EndOfGameIsDone = 0;
    g_CurrentEnvInit = 1;
}

void fn_vR3RecomputeGlobalScore(void)
{
    int i;

    g_aEnvValue[0].ulScore = 0;
    for (i = 1; i < C_NbEnv; i++)
    {
        g_aEnvValue[0].ulScore += g_aEnvValue[i].ulScore;
    }
    g_RevisitCurrentGlobalScore = g_aEnvValue[0].ulScore;
}

void fn_vR3SetEnvScore(unsigned int ulIndE, unsigned int ulScore)
{
    if (ulIndE < C_NbEnv)
        g_aEnvValue[ulIndE].ulScore = ulScore;
    fn_vR3RecomputeGlobalScore();
}

void fn_vR3SetEnvScoreWithRevisit(unsigned int ulIndE, unsigned int ulScore)
{
    if (ulIndE < C_NbEnv)
    {
        if (g_RevisitMode)
        {
            if (ulIndE == 0)
                g_RevisitCurrentGlobalScore = ulScore;
            else
                g_RevisitCurrentEnvScore = ulScore;

            if (ulScore > g_aEnvValue[ulIndE].ulScore)
                g_aEnvValue[ulIndE].ulScore = ulScore;
        }
        else
        {
            fn_vR3SetEnvScore(ulIndE, ulScore);
        }
    }
    fn_vR3RecomputeGlobalScore();
}

void fn_vR3SetEnvNbCage(unsigned int ulIndE, unsigned int ulNbCage)
{
    if (ulIndE < C_NbEnv)
        g_aEnvValue[ulIndE].ulNbCage = ulNbCage;
}

unsigned int fn_ulR3GetEnvScore(unsigned int ulIndE)
{
    fn_vR3RecomputeGlobalScore();
    if (ulIndE < C_NbEnv)
        return g_aEnvValue[ulIndE].ulScore;
    return 0;
}

unsigned int fn_ulR3GetEnvScoreWithRevisit(unsigned int ulIndE)
{
    fn_vR3RecomputeGlobalScore();
    if (g_RevisitMode)
    {
        if (ulIndE == 0)
            return g_RevisitCurrentGlobalScore;
        return g_RevisitCurrentEnvScore;
    }
    return fn_ulR3GetEnvScore(ulIndE);
}

unsigned int fn_ulR3GetEnvNbCage(unsigned int ulIndE)
{
    return g_aEnvValue[ulIndE].ulNbCage;
}

void fn_vR3StoreInitScore(void)
{
    fn_vR3RecomputeGlobalScore();
    if (g_RevisitMode)
    {
        g_RevisitEnvScoreAtBeginingOfLevel = g_RevisitCurrentEnvScore;
        g_RevisitGlobalScoreAtBeginingOfLevel = g_RevisitCurrentGlobalScore;
        if ((unsigned int)g_RevisitEnvScoreAtBeginingOfLevel > fn_ulR3GetEnvScore(g_IndCurrentEnv))
            fn_vR3SetEnvScore(g_IndCurrentEnv, g_RevisitEnvScoreAtBeginingOfLevel);
        if ((unsigned int)g_RevisitGlobalScoreAtBeginingOfLevel > fn_ulR3GetEnvScore(0))
            fn_vR3SetEnvScore(0, g_RevisitGlobalScoreAtBeginingOfLevel);
    }
    g_GlobalScoreAtBeginingOfLevel = fn_ulR3GetEnvScore(0);
    g_CurrentEnvScoreAtBeginingOfLevel = fn_ulR3GetEnvScore(g_IndCurrentEnv);
    g_CurrentEnvInit = g_IndCurrentEnv;
}

void fn_vR3ReInitScore(void)
{
    if (g_RevisitMode)
    {
        g_RevisitCurrentEnvScore = g_RevisitEnvScoreAtBeginingOfLevel;
        g_RevisitCurrentGlobalScore = g_RevisitGlobalScoreAtBeginingOfLevel;
    }
    fn_vR3SetEnvScore(0, g_GlobalScoreAtBeginingOfLevel);
    fn_vR3SetEnvScore(g_IndCurrentEnv, g_CurrentEnvScoreAtBeginingOfLevel);
    g_IndCurrentEnv = g_CurrentEnvInit;
    fn_vR3RecomputeGlobalScore();
}

void fn_vUpdatePlayerGameName(void)
{
    strcpy(g_CurrentSaveName, g_aFileEntryArray[g_CurrentSelection + aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry].Name);
}

void fn_vR3SetCurrentEnvNumber(unsigned int ulNum)
{
    g_IndCurrentEnv = ulNum;
    if (g_IndCurrentEnv > g_MaxIndCurrentEnv)
        g_MaxIndCurrentEnv = g_IndCurrentEnv;
    if (g_IndCurrentEnv != g_CurrentEnvInit)
    {

        g_CurrentEnvScoreAtBeginingOfLevel = g_aEnvValue[g_IndCurrentEnv].ulScore;
        g_CurrentEnvInit = g_IndCurrentEnv;
    }
}

void fn_vR3SetNbBonusOpen(unsigned int ulNum)
{
    g_NbArcadeOpen = ulNum;
}

void fn_vR3SetNbCineOpen(unsigned int ulNum)
{
    g_NbCinematicOpen = ulNum;
}

void M2D_fn_vClearNameForSavePage(void)
{
    memset(g_CurrentNameForSavePage, 0, 10);
}

void M2D_fn_vOpenMenu(void)
{
    aMenu2DPages[g_GamePage].abGrayed[eGameEntry_QuitGame] = 0;
    if (!g_stEngineStructure.bEngineFrozen)
    {
        fn_vSaveEngineClock();
        g_stEngineStructure.bEngineFrozen = 1;
    }
    g_InGameMenu2DActivated = 1;
    g_CurrentActionMenu2D = eActionBeginOfPage;
    g_CurrentIndSubMenu = -1;
    g_stEngineStructure.stEngineTimer.ulCurrentTimerCount++;
    IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
    g_stEngineStructure.stEngineTimer.ulCurrentTimerCount++;
    IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
    g_CurrentSelection = 0;
    g_IsWaitingForControl = 0;
    g_NumScrollText = rand() * 5 / RAND_MAX;
}

void ActivateInGameMenu2DBonus(int WithExit)
{
    g_NotRight = 0;
    g_NotLeft = 0;
    g_NoBonusShortcut = 0;
    g_NoGameShortcut = 0;
    g_CurrentMenu2DPage = g_BonusPage;
    g_IsSaveOK = 0;
    M2D_fn_vOpenMenu();
    fn_vInitSoundInGameMenu2D(1);
    g_2DMenuID = eMenu2DBonus;
    g_XTextLeft = 39.0f;
    g_IndCurrentEnv = -1;
    g_MaxIndCurrentEnv = 1;
    g_BonusWithExit = WithExit;
    g_ExitForbidden = WithExit ? 0 : 1;
}

void M2D_fn_vDisplayEndOfGameRecapPage(void)
{
    g_NotRight = 1;
    g_NotLeft = 1;
    g_NoBonusShortcut = 1;
    g_NoGameShortcut = 1;
    g_CurrentMenu2DPage = g_RecapMenuPage;
    g_2DMenuID = eMenu2DEndOfGame;
    M2D_fn_vOpenMenu();
    fn_vInitSoundInGameMenu2D(0);
    g_CurrentSelectedCharNumber = 0;
    g_XTextLeft = 39.0f;
    g_XText = 39.0f;
}

void ActivateInGameMenu2DPhoto(void)
{
    g_NotRight = 1;
    g_NotLeft = 1;
    g_NoBonusShortcut = 1;
    g_NoGameShortcut = 1;
    g_CurrentMenu2DPage = g_PhotoMenuPage;
    g_2DMenuID = eMenu2DPhoto;
    M2D_fn_vOpenMenu();
    fn_vInitSoundInGameMenu2D(0);
    g_NbColForSelection = 10;
    g_NbLineForSelection = 5;
    g_CurrentColForSelection = 6;
    g_CurrentLineForSelection = 4;
    g_CurrentSelectedCharNumber = 0;
    g_NbCharForSaveName = 7;
    g_XTextLeft = 18.0f;
    g_XText = 18.0f;
    M2D_fn_vClearNameForSavePage();
    M2D_fn_vGetFreeSnapShotName(g_CurrentSaveName, g_CurrentNameForSavePage);
    g_CurrentSelectedCharNumber = strlen(g_CurrentNameForSavePage);
}

void ActivateInGameMenu2DStart(void)
{
    g_IsSaveOK = 0;
    g_NotRight = 1;
    g_NotLeft = 1;
    g_NoBonusShortcut = 1;
    g_NoGameShortcut = 1;
    g_CurrentMenu2DPage = g_StartMenuPage;
    M2D_fn_vOpenMenu();
    fn_vInitSoundInGameMenu2D(1);
    g_2DMenuID = eMenu2DStart;
    g_XTextLeft = 39.0f;
    SAV2_fn_bActualizeExistingSave();
    if (!SAV2_fn_ucGetNumberOfExistingSave())
        M2D_fn_vGrayLoadEntry();
}

void ActivateInGameMenu2D(void)
{
    g_NotRight = 0;
    g_NotLeft = 0;
    g_NoBonusShortcut = 0;
    g_NoGameShortcut = 0;
    g_2DMenuID = eMenu2DInGame;
    M2D_fn_vOpenMenu();
    if (g_IndCurrentEnv >= 1)
        g_CurrentMenu2DPage = g_IndCurrentEnv - 1;
    else
        g_CurrentMenu2DPage = 0;
    fn_vInitSoundInGameMenu2D(1);
    g_XTextLeft = 39.0f;
}

void CloseInGameMenu2D(void)
{
    unsigned int ulCurrentTime;

    DesinitGameMenu2D();

    if (g_stEngineStructure.bEngineFrozen)
        fn_vLoadEngineClock();
    g_stEngineStructure.bEngineFrozen = 0;

    ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    g_InGameMenu2DActivated = 0;

    if (MENU_g_bVibration)
    {
        IPT_fn_vResumeAllConstantFFBEffectForAllDevices(ulCurrentTime);
    }
    else
    {
        IPT_fn_vPauseAllConstantFFBEffectForAllDevices(ulCurrentTime);
    }
}

void M2D_fn_vGotoLevel(char* szLevelName)
{
    CloseInGameMenu2D();
    GAM_fn_vAskToChangeLevel(szLevelName, 0);
}

void M2D_fn_vInitSelectedFrameMaterial(void)
{
    struct GEO_tdstColor_ stColor;

    stColor.xA = 0.5f;
    stColor.xR = 0.1f;
    stColor.xG = 0.7f;
    stColor.xB = 0.7f;
    GLI_xCreateMaterial(&g_hSelectedFrameMaterialForMenu2D);
    GLI_xSetMaterialAmbientCoef(g_hSelectedFrameMaterialForMenu2D, &stColor);
    GLI_xSetMaterialDiffuseCoef(g_hSelectedFrameMaterialForMenu2D, &stColor);
    GLI_Material_fn_lSetTextureOp(g_hSelectedFrameMaterialForMenu2D, 0, GLI_C_ucOperatorTransparent);
}

void M2D_fn_vStoreVolumes(void)
{
    g_aNbGradOn[eVolumeMusic] = (g_stGameOptions.s32VolumeMusic * 10 + 60) / 127;
    g_aNbGradOn[eVolumeSound] = (g_stGameOptions.s32VolumeSound * 10 + 60) / 127;
    g_aNbGradOn[eVolumeVoice] = (g_stGameOptions.s32VolumeVoice * 10 + 60) / 127;
    g_aNbGradOnSaved[eVolumeMusic] = g_aNbGradOn[eVolumeMusic];
    g_aNbGradOnSaved[eVolumeSound] = g_aNbGradOn[eVolumeSound];
    g_aNbGradOnSaved[eVolumeVoice] = g_aNbGradOn[eVolumeVoice];
}

void M2D_fn_vRestoreVolumes(void)
{
    g_aNbGradOn[eVolumeMusic] = g_aNbGradOnSaved[eVolumeMusic];
    g_aNbGradOn[eVolumeSound] = g_aNbGradOnSaved[eVolumeSound];
    g_aNbGradOn[eVolumeVoice] = g_aNbGradOnSaved[eVolumeVoice];
    fn_vSetStereoGameMenu2D(gStereoMode_Saved);
    M2D_fn_vApplyVolumes();
}

void M2D_fn_vApplyVolumes(void)
{
    GAM_fn_vSetVolumeMusic(g_aNbGradOn[eVolumeMusic] * 127 / 10);
    GAM_fn_vSetVolumeSound(g_aNbGradOn[eVolumeSound] * 127 / 10);
    GAM_fn_vSetVolumeMenu(g_aNbGradOn[eVolumeSound] * 127 / 10);
    GAM_fn_vSetVolumeAmbiance(g_aNbGradOn[eVolumeSound] * 127 / 10);
    GAM_fn_vSetVolumeVoice(g_aNbGradOn[eVolumeVoice] * 127 / 10);
}

void DesinitGameMenu2D(void)
{
    g_CurrentSelection = 0;
    g_EndRevisit = 0;
    g_ExitForbidden = 0;
    fn_vDeinitSoundInGameMenu2D((g_2DMenuID != eMenu2DPhoto) ? 1 : 0);
    if (g_2DMenuID == eMenu2DPhoto)
        GLI_vFreeSnapShot();
    if (g_CurrentMenu2DPage == g_AudioOptionPage)
        M2D_fn_vApplyVolumes();
    fn_vFreeAlbumMaterials();
    g_bAlbumInitialized = 0;
    g_bAlbumIsWorking = 0;
    g_bAlbumLoadInProgress = 0;
    if (g_stEngineStructure.bEngineFrozen)
        fn_vLoadEngineClock();
    if (g_MenuVibrationEffect != -1)
    {
        IPT_fn_vStopFFBEffect(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount, 0, g_MenuVibrationEffect);
        g_MenuVibrationEffect = -1;
    }
}

void fn_vInitMenuPages(void)
{
    int IndSubMenuPage;
    int j;

    srand(time(NULL));

    g_FirstCineNameText = eMenuText_CineAndreSetsOut;
    g_FirstArcadeNameText = eMenuText_Arcade2DMadness;

    M2D_fn_vInitSelectedFrameMaterial();
    fn_vR3ResetScores();

    for (j = 1; j < C_NbEnv; j++)
    {
        aMenu2DPages[j - 1].eTypePage = eLevelTypePage;
        strcpy(aMenu2DPages[j - 1].Title, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[j - 1].hText));
        aMenu2DPages[j - 1].NbSelection = 0;
        aMenu2DPages[j - 1].NbEntry = 0;
    }

    g_BonusPage = 9;
    aMenu2DPages[g_BonusPage].eTypePage = eBonusTypePage;
    strcpy(aMenu2DPages[g_BonusPage].Title, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Bonus].hText));
    aMenu2DPages[g_BonusPage].NbEntry = aMenu2DPages[g_BonusPage].NbSelection = eBonusEntry_Number;
    strcpy(aMenu2DPages[g_BonusPage].aText[eBonusEntry_Arcade], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Arcade].hText));
    strcpy(aMenu2DPages[g_BonusPage].aText[eBonusEntry_Cinematic], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Cinematic].hText));
    strcpy(aMenu2DPages[g_BonusPage].aText[eBonusEntry_XTra], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Extra].hText));
    strcpy(aMenu2DPages[g_BonusPage].aText[eBonusEntry_HallOfFame], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_LumsRace].hText));
    if (!g_EndOfGameIsDone)
        aMenu2DPages[g_BonusPage].abGrayed[eBonusEntry_HallOfFame] = 1;

    g_GamePage = 10;
    aMenu2DPages[g_GamePage].eTypePage = eGameTypePage;
    strcpy(aMenu2DPages[g_GamePage].Title, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Game].hText));
    strcpy(aMenu2DPages[g_GamePage].aText[eGameEntry_Options], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Options].hText));
    strcpy(aMenu2DPages[g_GamePage].aText[eGameEntry_Load], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Load].hText));
    strcpy(aMenu2DPages[g_GamePage].aText[eGameEntry_QuitGame], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_QuitGame].hText));
    strcpy(aMenu2DPages[g_GamePage].aText[eGameEntry_QuitProgram], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_QuitProgram].hText));
    aMenu2DPages[g_GamePage].NbEntry = aMenu2DPages[g_GamePage].NbSelection = eGameEntry_Number;

    IndSubMenuPage = g_NbMenu2DPages = 11;
    g_CurrentActionMenu2D = eActionBeginOfPage;

    g_OptionsPage = IndSubMenuPage;
    aMenu2DPages[g_OptionsPage].eTypePage = eOptionsTypePage;
    strcpy(aMenu2DPages[g_OptionsPage].Title, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Options].hText));
    strcpy(aMenu2DPages[g_OptionsPage].aText[eOptionsEntry_Controls], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Controls].hText));
    strcpy(aMenu2DPages[g_OptionsPage].aText[eOptionsEntry_Audio], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Audio].hText));
    strcpy(aMenu2DPages[g_OptionsPage].aText[eOptionsEntry_Save], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_SaveOptions].hText));
    aMenu2DPages[g_OptionsPage].NbEntry = aMenu2DPages[g_OptionsPage].NbSelection = eOptionsEntry_Number;

    g_LoadPage = IndSubMenuPage + 1;
    aMenu2DPages[g_LoadPage].eTypePage = eLoadFileTypePage;
    strcpy(aMenu2DPages[g_LoadPage].Title, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Load].hText));

    g_SavePage = IndSubMenuPage + 2;
    g_PhotoMenuPage = g_SavePage;
    aMenu2DPages[g_SavePage].eTypePage = eSaveFileTypePage;
    strcpy(aMenu2DPages[g_SavePage].Title, "");

    g_KeyConfigPage = IndSubMenuPage + 3;
    aMenu2DPages[g_KeyConfigPage].eTypePage = eKeyConfigTypePage;
    strcpy(aMenu2DPages[g_KeyConfigPage].Title, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_KeyDefinition].hText));
    aMenu2DPages[g_KeyConfigPage].NbSelection = C_NbLinesOnPage;
    aMenu2DPages[g_KeyConfigPage].NbEntry = eMenuControl_Number;

    g_ControlMenuPage = IndSubMenuPage + 4;
    aMenu2DPages[g_ControlMenuPage].eTypePage = eControlMenuTypePage;
    strcpy(aMenu2DPages[g_ControlMenuPage].Title, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Controls].hText));
    aMenu2DPages[g_ControlMenuPage].NbEntry = aMenu2DPages[g_ControlMenuPage].NbSelection = eControlMenuEntry_Number;
    strcpy(aMenu2DPages[g_ControlMenuPage].aText[eControlMenuEntry_KeyDefinition], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_KeyDefinition].hText));
    strcpy(aMenu2DPages[g_ControlMenuPage].aText[eControlMenuEntry_Options], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_AdvancedOption].hText));
    strcpy(aMenu2DPages[g_ControlMenuPage].aText[eControlMenuEntry_Reset], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_ResetToDefault].hText));

    g_ControlOptionPage = IndSubMenuPage + 5;
    aMenu2DPages[g_ControlOptionPage].eTypePage = eControlOptionTypePage;
    strcpy(aMenu2DPages[g_ControlOptionPage].Title, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Controls].hText));
    aMenu2DPages[g_ControlOptionPage].NbEntry = aMenu2DPages[g_ControlOptionPage].NbSelection = eControlOptionEntry_Number;
    strcpy(aMenu2DPages[g_ControlOptionPage].aText[eControlOptionEntry_InversionVert], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_VerticalInversion].hText));
    strcpy(aMenu2DPages[g_ControlOptionPage].aText[eControlOptionEntry_InversionHor], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_HorizontalInversion].hText));
    strcpy(aMenu2DPages[g_ControlOptionPage].aText[eControlOptionEntry_Vibration], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Vibration].hText));

    g_AudioOptionPage = IndSubMenuPage + 6;
    aMenu2DPages[g_AudioOptionPage].eTypePage = eAudioOptionTypePage;
    strcpy(aMenu2DPages[g_AudioOptionPage].Title, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Audio].hText));
    strcpy(aMenu2DPages[g_AudioOptionPage].aText[eAudioOptionEntry_Music], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Music].hText));
    strcpy(aMenu2DPages[g_AudioOptionPage].aText[eAudioOptionEntry_SpecialFX], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_SpecialFX].hText));
    strcpy(aMenu2DPages[g_AudioOptionPage].aText[eAudioOptionEntry_Dialog], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Dialog].hText));
    /* the stereo switch comes last and is not shown on the PC */
    aMenu2DPages[g_AudioOptionPage].NbEntry = aMenu2DPages[g_AudioOptionPage].NbSelection = eAudioOptionEntry_Stereo;

    g_VideoOptionPage = IndSubMenuPage + 7;
    aMenu2DPages[g_VideoOptionPage].eTypePage = eVideoOptionTypePage;
    strcpy(aMenu2DPages[g_VideoOptionPage].Title, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Video].hText));
    M2D_fn_vDefineVideoOptionPage();

    g_ArcadePage = IndSubMenuPage + 8;
    aMenu2DPages[g_ArcadePage].eTypePage = eArcadeTypePage;
    strcpy(aMenu2DPages[g_ArcadePage].Title, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Arcade].hText));
    aMenu2DPages[g_ArcadePage].NbSelection = C_NbLinesOnPage;
    aMenu2DPages[g_ArcadePage].NbEntry = C_NbArcadeGames;

    g_CinematicPage = IndSubMenuPage + 9;
    aMenu2DPages[g_CinematicPage].eTypePage = eCinematicTypePage;
    strcpy(aMenu2DPages[g_CinematicPage].Title, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Cinematic].hText));

    g_XTraPage = IndSubMenuPage + 10;
    aMenu2DPages[g_XTraPage].eTypePage = eXTraTypePage;
    strcpy(aMenu2DPages[g_XTraPage].Title, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Extra].hText));
    aMenu2DPages[g_XTraPage].NbSelection = C_NbLinesOnPage;
    aMenu2DPages[g_XTraPage].NbEntry = C_NbLessons;

    g_AlbumPage = IndSubMenuPage + 11;
    aMenu2DPages[g_AlbumPage].eTypePage = eAlbumTypePage;
    strcpy(aMenu2DPages[g_AlbumPage].Title, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Album].hText));

    g_HallOfFamePage = IndSubMenuPage + 12;
    aMenu2DPages[g_HallOfFamePage].eTypePage = eHallOfFameTypePage;
    strcpy(aMenu2DPages[g_HallOfFamePage].Title, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_LumsRace].hText));

    g_StartMenuPage = IndSubMenuPage + 13;
    aMenu2DPages[g_StartMenuPage].eTypePage = eStartMenuTypePage;
    strcpy(aMenu2DPages[g_StartMenuPage].Title, "");
    strcpy(aMenu2DPages[g_StartMenuPage].aText[eStartMenuEntry_New], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_New].hText));
    strcpy(aMenu2DPages[g_StartMenuPage].aText[eStartMenuEntry_Continue], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Continue].hText));
    strcpy(aMenu2DPages[g_StartMenuPage].aText[eStartMenuEntry_Options], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Options].hText));
    strcpy(aMenu2DPages[g_StartMenuPage].aText[eStartMenuEntry_Album], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Album].hText));
    strcpy(aMenu2DPages[g_StartMenuPage].aText[eStartMenuEntry_Quit], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_QuitGame].hText));
    aMenu2DPages[g_StartMenuPage].NbEntry = aMenu2DPages[g_StartMenuPage].NbSelection = eStartMenuEntry_Number;

    g_CenterScreenPage = IndSubMenuPage + 14;
    aMenu2DPages[g_CenterScreenPage].eTypePage = eCenterScreenTypePage;
    strcpy(aMenu2DPages[g_CenterScreenPage].Title, "");
    aMenu2DPages[g_CenterScreenPage].NbEntry = aMenu2DPages[g_CenterScreenPage].NbSelection = 0;
    strcpy(aMenu2DPages[g_CenterScreenPage].aText[0], FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_PleaseCenterScreen].hText));

    IndSubMenuPage = fn_vDefinePalVideoPages(IndSubMenuPage + 15);
    IndSubMenuPage = fn_vDefineProgressiveScanPages(IndSubMenuPage);

    g_RecapMenuPage = IndSubMenuPage;
    strcpy(aMenu2DPages[g_RecapMenuPage].Title, "");
    aMenu2DPages[g_RecapMenuPage].eTypePage = eEndOfGamePage;
    aMenu2DPages[g_CenterScreenPage].NbSelection = 0;
    aMenu2DPages[g_RecapMenuPage].NbEntry = 0;
}

void fn_vInitInGameMenu2D(void)
{
    fn_vInitMenuPages();
    fn_vInitMenuControls();
}

void fn_vReinitGrayedEntries(int PageNumber)
{
    int i;

    for (i = 0; i < 10; i++)
        aMenu2DPages[PageNumber].abGrayed[i] = 0;
    if (g_2DMenuID == eMenu2DBonus || g_2DMenuID == eMenu2DStart)
        aMenu2DPages[g_OptionsPage].abGrayed[eOptionsEntry_Save] = 1;
    SAV2_fn_bActualizeExistingSave();
    if (!SAV2_fn_ucGetNumberOfExistingSave())
        M2D_fn_vGrayLoadEntry();
    if (!g_EndOfGameIsDone)
        aMenu2DPages[g_BonusPage].abGrayed[eBonusEntry_HallOfFame] = 1;
    g_MustCheckMC = 1;
}

void M2D_fn_vGotoLeftPage(void)
{
    fn_vPlaySoundInGameMenu2D(eSoundMenu2DChangePage);
    g_GotoRight = 1;
    g_CurrentActionMenu2D = eActionEndOfPage;
    if (g_CurrentMenu2DPage == 0)
        g_NextPage = g_NbMenu2DPages - 1;
    else
        g_NextPage = g_CurrentMenu2DPage - 1;
    if (g_NextPage > g_MaxIndCurrentEnv - 1 && g_NextPage <= 8)
        g_NextPage = g_2DMenuID == eMenu2DBonus ? g_GamePage : g_MaxIndCurrentEnv - 1;
    fn_vReinitGrayedEntries(g_NextPage);
}

void M2D_fn_vGotoRightPage(void)
{
    fn_vPlaySoundInGameMenu2D(eSoundMenu2DChangePage);
    g_GotoRight = 0;
    g_CurrentActionMenu2D = eActionEndOfPage;
    if (g_CurrentMenu2DPage == g_NbMenu2DPages - 1)
        g_NextPage = g_2DMenuID == eMenu2DBonus ? g_BonusPage : 0;
    else
        g_NextPage = g_CurrentMenu2DPage + 1;
    if (g_NextPage > g_MaxIndCurrentEnv - 1 && g_NextPage <= 8)
        g_NextPage = 9;
    fn_vReinitGrayedEntries(g_NextPage);
}

void fn_vNextSelectionNoWrap(void)
{
    unsigned int uiSound = eSoundMenu2DMove;

    if (g_CurrentSelection == aMenu2DPages[g_CurrentMenu2DPage].NbSelection - 1)
    {
        if (aMenu2DPages[g_CurrentMenu2DPage].NbSelection == aMenu2DPages[g_CurrentMenu2DPage].NbEntry)
            uiSound = eSoundMenu2DForbidden;
        else if (aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry != aMenu2DPages[g_CurrentMenu2DPage].NbEntry - aMenu2DPages[g_CurrentMenu2DPage].NbSelection)
            aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry++;
        else
            uiSound = eSoundMenu2DForbidden;
    }
    else
    {
        g_CurrentSelection++;
    }
    fn_vPlaySoundInGameMenu2D(uiSound);
    if (aMenu2DPages[g_CurrentMenu2DPage].abGrayed[g_CurrentSelection])
        fn_vNextSelectionNoWrap();
}

void fn_vPreviousSelectionNoWrap(void)
{
    unsigned int uiSound = eSoundMenu2DMove;

    if (g_CurrentSelection == 0)
    {
        if (aMenu2DPages[g_CurrentMenu2DPage].NbSelection == aMenu2DPages[g_CurrentMenu2DPage].NbEntry)
            uiSound = eSoundMenu2DForbidden;
        else if (aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry == 0)
            uiSound = eSoundMenu2DForbidden;
        else
            aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry--;
    }
    else
    {
        g_CurrentSelection--;
    }
    fn_vPlaySoundInGameMenu2D(uiSound);
    if (aMenu2DPages[g_CurrentMenu2DPage].abGrayed[g_CurrentSelection])
        fn_vPreviousSelectionNoWrap();
}

void fn_vNextSelection(void)
{
    if (g_CurrentSelection == aMenu2DPages[g_CurrentMenu2DPage].NbSelection - 1)
    {
        if (aMenu2DPages[g_CurrentMenu2DPage].NbSelection == aMenu2DPages[g_CurrentMenu2DPage].NbEntry)
        {
            g_CurrentSelection = 0;
        }
        else
        {
            if (aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry == aMenu2DPages[g_CurrentMenu2DPage].NbEntry - aMenu2DPages[g_CurrentMenu2DPage].NbSelection)
            {
                aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry = 0;
                g_CurrentSelection = 0;
            }
            else
            {
                aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry++;
            }
        }
    }
    else
    {
        g_CurrentSelection++;
    }

    if (aMenu2DPages[g_CurrentMenu2DPage].NbSelection > 0)
    {
        fn_vPlaySoundInGameMenu2D(eSoundMenu2DMove);
    }

    if (aMenu2DPages[g_CurrentMenu2DPage].abGrayed[g_CurrentSelection] != 0)
    {
        fn_vNextSelection();
    }
}

void fn_vPreviousSelection(void)
{
    if (g_CurrentSelection == 0)
    {
        if (aMenu2DPages[g_CurrentMenu2DPage].NbSelection == aMenu2DPages[g_CurrentMenu2DPage].NbEntry)
        {
            g_CurrentSelection = aMenu2DPages[g_CurrentMenu2DPage].NbSelection - 1;
        }
        else
        {
            if (aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry == 0)
            {
                aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry = aMenu2DPages[g_CurrentMenu2DPage].NbEntry - aMenu2DPages[g_CurrentMenu2DPage].NbSelection;
                g_CurrentSelection = aMenu2DPages[g_CurrentMenu2DPage].NbSelection - 1;
            }
            else
            {
                aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry--;
            }
        }
    }
    else
    {
        g_CurrentSelection--;
    }

    if (aMenu2DPages[g_CurrentMenu2DPage].NbSelection > 0)
    {
        fn_vPlaySoundInGameMenu2D(eSoundMenu2DMove);
    }

    if (aMenu2DPages[g_CurrentMenu2DPage].abGrayed[g_CurrentSelection] != 0)
    {
        fn_vPreviousSelection();
    }
}

void fn_vGotoSubMenu(int SubPage)
{
    fn_vPlaySoundInGameMenu2D(eSoundMenu2DChangePage);
    if (g_CurrentIndSubMenu < 4)
    {
        g_NextPage = SubPage;
        g_GotoRight = 1;
        g_CurrentActionMenu2D = eActionEndOfPage;
        g_aSubMenuReturn[++g_CurrentIndSubMenu] = g_CurrentMenu2DPage;
        g_NotRight = 1;
        g_NotLeft = 1;
        g_NoBonusShortcut = 1;
        g_NoGameShortcut = 1;
        if (SubPage == g_VideoOptionPage ||
            SubPage == g_AlbumPage ||
            SubPage == g_HallOfFamePage ||
            (SubPage == g_CinematicPage && g_NbCinematicOpen == 0))
        {
            g_NoValidate = 1;
        }
        fn_vReinitGrayedEntries(SubPage);
    }
}

void ReturnFromSubMenu(void)
{
    fn_vPlaySoundInGameMenu2D(eSoundMenu2DChangePage);

    if (g_CurrentMenu2DPage == g_ControlOptionPage ||
        g_CurrentMenu2DPage == g_AudioOptionPage ||
        g_CurrentMenu2DPage == g_VideoOptionPage ||
        g_CurrentMenu2DPage == g_AlbumPage ||
        g_CurrentMenu2DPage == g_HallOfFamePage ||
        (g_CurrentMenu2DPage == g_CinematicPage && g_NbCinematicOpen == 0))
    {
        g_NoValidate = 0;
    }

    if (g_CurrentMenu2DPage == g_AudioOptionPage)
        M2D_fn_vApplyVolumes();

    if (g_2DMenuID == eMenu2DStart && g_CurrentMenu2DPage == g_SavePage && fn_bIsSaveOK())
    {
        g_IsSaveOK = 0;
        VID_fn_vNextVideoToPlay(g_aCinematicName[0], 1, 0);
        VID_fn_vPlayVideoAfterLevel();
        M2D_fn_vGotoLevel(g_aMapName[1]);
    }

    if (g_CurrentIndSubMenu > -1)
    {
        g_NextPage = g_aSubMenuReturn[g_CurrentIndSubMenu--];
        g_GotoRight = 1;
        g_CurrentActionMenu2D = eActionEndOfPage;
        if (g_CurrentIndSubMenu == -1 && (g_2DMenuID == eMenu2DInGame || g_2DMenuID == eMenu2DBonus))
        {
            g_NotRight = 0;
            g_NotLeft = 0;
            g_NoBonusShortcut = 0;
            g_NoGameShortcut = 0;
        }
        g_MustCheckMC = 1;
        fn_vReinitGrayedEntries(g_NextPage);
    }
    else if (g_2DMenuID != eMenu2DStart && !g_ExitForbidden)
    {
        if (g_2DMenuID != eMenu2DBonus || g_BonusWithExit == 1)
            CloseInGameMenu2D();
    }
}

void M2D_fn_vGrayLoadEntry(void)
{
    aMenu2DPages[g_StartMenuPage].abGrayed[eStartMenuEntry_Continue] = 1;
    if (g_CurrentSelection == eStartMenuEntry_Continue)
        fn_vPreviousSelection();
}

void M2D_fn_vGotoShortcutPage(int Page)
{
    if (g_CurrentMenu2DPage != Page)
    {
        fn_vPlaySoundInGameMenu2D(eSoundMenu2DChangePage);
        g_NextPage = Page;
        g_GotoRight = 1;
        g_CurrentActionMenu2D = eActionEndOfPage;
        g_CurrentIndSubMenu = -1;
        g_NotRight = 0;
        g_NotLeft = 0;
        g_NoBonusShortcut = 0;
        g_NoGameShortcut = 0;
        g_MustCheckMC = 1;
        fn_vReinitGrayedEntries(Page);
    }
    else
    {
        fn_vPlaySoundInGameMenu2D(eSoundMenu2DForbidden);
    }
}

void M2D_fn_vStoreControlOptions(void)
{
    aMenu2DPages[g_ControlOptionPage].aValue[eControlOptionEntry_InversionVert] = MENU_g_bInversionVert;
    aMenu2DPages[g_ControlOptionPage].aValue[eControlOptionEntry_InversionHor] = MENU_g_bInversionHor;
    aMenu2DPages[g_ControlOptionPage].aValue[eControlOptionEntry_Vibration] = MENU_g_bVibration;
    MENU_g_bVibrationSaved = MENU_g_bVibration;
    MENU_g_bInversionHorSaved = MENU_g_bInversionHor;
    MENU_g_bInversionVertSaved = MENU_g_bInversionVert;
}

void M2D_fn_vRestoreControlOptions(void)
{
    MENU_g_bInversionVert = MENU_g_bInversionVertSaved;
    MENU_g_bInversionHor = MENU_g_bInversionHorSaved;
    MENU_g_bVibration = MENU_g_bVibrationSaved;
    if (MENU_g_bVibration)
    {
        if (g_MenuVibrationEffect != -1)
        {
            IPT_fn_vStopFFBEffect(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount, 0, g_MenuVibrationEffect);
            g_MenuVibrationEffect = -1;
        }
        IPT_fn_vResumeAllConstantFFBEffectForAllDevices(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
    }
    else
    {
        if (g_MenuVibrationEffect != -1)
        {
            IPT_fn_vStopFFBEffect(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount, 0, g_MenuVibrationEffect);
            g_MenuVibrationEffect = -1;
        }
        IPT_fn_vPauseAllConstantFFBEffectForAllDevices(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
    }
}

void fn_vChangeCurrentValue(signed char Value)
{
    if (aMenu2DPages[g_CurrentMenu2DPage].aValue[g_CurrentSelection] != Value)
    {
        fn_vPlaySoundInGameMenu2D(eSoundMenu2DValidate);
        aMenu2DPages[g_CurrentMenu2DPage].aValue[g_CurrentSelection] = Value;
    }

    switch (aMenu2DPages[g_CurrentMenu2DPage].eTypePage)
    {
    case eControlOptionTypePage:
        switch (g_CurrentSelection)
        {
        case eControlOptionEntry_InversionVert:
            MENU_g_bInversionVert = Value;
            break;
        case eControlOptionEntry_InversionHor:
            MENU_g_bInversionHor = Value;
            break;
        case eControlOptionEntry_Vibration:
            if (MENU_g_bVibration != Value)
            {
                MENU_g_bVibration = Value;

                if (Value != 0)
                {
                    if (g_MenuVibrationEffect != -1)
                    {
                        IPT_fn_vStopFFBEffect(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount, 0, g_MenuVibrationEffect);
                        g_MenuVibrationEffect = -1;
                    }

                    IPT_fn_vResumeAllConstantFFBEffectForAllDevices(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
                    g_MenuVibrationEffect = IPT_fn_cCreateAndLaunchConstantFFBEffect(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount, 0, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f);
                }
                else
                {
                    IPT_fn_vPauseAllConstantFFBEffectForAllDevices(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
                }
            }
            break;
        }
        break;

    case eAudioOptionTypePage:
        fn_vSetStereoGameMenu2D(Value);
        break;
    }
}

void M2D_fn_vSaveGame(void)
{
    unsigned int ulGlobalScore;
    unsigned int ulEnvScore;

    fn_vR3RecomputeGlobalScore();
    ulGlobalScore = fn_ulR3GetEnvScore(0);
    ulEnvScore = fn_ulR3GetEnvScore(g_IndCurrentEnv);
    fn_vR3SetEnvScore(0, g_GlobalScoreAtBeginingOfLevel);
    fn_vR3SetEnvScore(g_IndCurrentEnv, g_CurrentEnvScoreAtBeginingOfLevel);
    fn_vR3RecomputeGlobalScore();
    SAV2_fn_bSaveAllOnDisk(g_CurrentSaveName);
    fn_vR3SetEnvScore(0, ulGlobalScore);
    fn_vR3SetEnvScore(g_IndCurrentEnv, ulEnvScore);
    fn_vR3RecomputeGlobalScore();
    g_CurrentActionMenu2D = eActionWait;
}

void fn_vManageMenu2D(void)
{
    char* szText;

    if (g_IsWaitingForControl)
    {
        if (IPT_fn_bChangeIPTValue(g_hWaitingKeyEntry, 3) || IPT_fn_bChangeIPTValue(g_hWaitingPadEntry, 3))
            fn_vChangeWaitForControl();
    }
    else if (M2D_fn_bManageSaveAndLoad())
    {
        if ((g_CurrentActionMenu2D != eActionEndOfPage && g_CurrentActionMenu2D != eActionBeginOfPage) ||
            IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_NextPage) == 1 ||
            IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_PrevPage) == 1)
        {
            if (g_CurrentActionMenu2D == eActionHelp)
            {
                if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_CloseSubMenu) == 1)
                    g_CurrentActionMenu2D = eActionNothing;
                else if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_Enter) == 1)
                    g_CurrentActionMenu2D = eActionNothing;
            }
            else if (g_CurrentActionMenu2D == eActionAreYouSure)
            {
                if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_CloseSubMenu) == 1)
                    g_CurrentActionMenu2D = eActionNothing;
                else if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_Left) == 1 ||
                         IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_Right) == 1)
                {
                    fn_vPlaySoundInGameMenu2D(eSoundMenu2DMove);
                    fn_vChangeAreYouSureValue();
                }
                else if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_Enter) == 1)
                {
                    g_CurrentActionMenu2D = eActionNothing;
                    if (fn_GetAreYouSureValue())
                    {
                        fn_vPlaySoundInGameMenu2D(eSoundMenu2DValidate);
                        switch (aMenu2DPages[g_CurrentMenu2DPage].eTypePage)
                        {
                            case eArcadeTypePage:
                                M2D_fn_vGotoLevel(g_aBonusMapName[g_CurrentSelection + aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry]);
                                break;
                            case eCinematicTypePage:
                                VID_fn_vNextVideoToPlay(g_aCinematicName[g_CurrentColForSelection + g_NbColForSelection * g_CurrentLineForSelection], 1, 0);
                                VID_fn_vPlayVideoAfterLevel();
                                M2D_fn_vGotoLevel(g_szLevelForBonusMenu);
                                break;
                            case eXTraTypePage:
                                VID_fn_vNextVideoToPlay(g_aXtraVideoName[g_CurrentSelection + aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry], 1, 0);
                                VID_fn_vPlayVideoAfterLevel();
                                M2D_fn_vGotoLevel(g_szLevelForBonusMenu);
                                break;
                            case eLevelTypePage:
                                if (g_EndRevisit)
                                {
                                    g_RevisitMode = 0;
                                    fn_vR3StoreInitScore();
                                    g_RevisitIndCurrentEnv = 0;
                                    g_CurrentEnvScoreAtBeginingOfLevel = g_RevisitCurrentEnvScore = g_RevisitEnvScoreAtBeginingOfLevel = g_aEnvValue[g_RevisitIndEnvironementFromWhereWeCome].ulScore;
                                    g_CurrentEnvInit = g_RevisitIndEnvironementFromWhereWeCome;
                                    M2D_fn_vGotoLevel(SAV2_g_LevelNameAfterReinitToSave);
                                }
                                else
                                {
                                    fn_vR3ReInitScore();
                                    if (g_RevisitMode == 0)
                                    {
                                        strcpy(SAV2_g_LevelNameAfterReinitToSave, SAV2_g_LevelNameToSave);
                                        g_RevisitMode = 1;
                                        g_RevisitIndEnvironementFromWhereWeCome = g_IndCurrentEnv;
                                    }
                                    g_RevisitEnvScoreAtBeginingOfLevel = 0;
                                    g_RevisitCurrentEnvScore = 0;
                                    g_RevisitIndCurrentEnv = g_CurrentMenu2DPage + 1;
                                    g_CurrentEnvScoreAtBeginingOfLevel = fn_ulR3GetEnvScore(g_RevisitIndCurrentEnv);
                                    M2D_fn_vGotoLevel(g_aMapName[g_CurrentMenu2DPage + 1]);
                                }
                                break;
                            case eLoadFileTypePage:
                                SAV2_fn_bReadAllFromDisk(g_aFileEntryArray[g_CurrentSelection + aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry].Name);
                                g_LoadingGame = 1;
                                break;
                            case eGameTypePage:
                                if (g_CurrentSelection == eGameEntry_QuitGame)
                                {
                                    g_RevisitMode = 0;
                                    g_RevisitEnvScoreAtBeginingOfLevel = 0;
                                    g_RevisitCurrentEnvScore = 0;
                                    fn_vR3ResetScores();
                                    g_MaxIndCurrentEnv = 1;
                                    M2D_fn_vGotoLevel(g_aMapName[0]);
                                }
                                else
                                    fn_vChangeEngineMode(EM_ModeStoppingProgram);
                                break;
                            case eStartMenuTypePage:
                                fn_vChangeEngineMode(EM_ModeStoppingProgram);
                                break;
                            case eSaveFileTypePage:
                                g_IsSaveOK = 1;
                                if (g_2DMenuID == eMenu2DPhoto)
                                {
                                    GLI_vSaveSnapShot(g_CurrentNameForSavePage);
                                    g_CurrentActionMenu2D = eActionWait;
                                }
                                else
                                    M2D_fn_vSaveGame();
                                break;
                        }
                    }
                    else
                        fn_vPlaySoundInGameMenu2D(eSoundMenu2DValidate);
                }
            }
            else if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_Display) == 1)
            {
                if (g_2DMenuID != eMenu2DStart && !g_ExitForbidden)
                    CloseInGameMenu2D();
            }
            else if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_Shortcut1) == 1)
            {
                if (!g_NoBonusShortcut)
                    M2D_fn_vGotoShortcutPage(g_BonusPage);
            }
            else if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_Shortcut2) == 1)
            {
                if (!g_NoGameShortcut)
                    M2D_fn_vGotoShortcutPage(g_GamePage);
            }
            else if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_Left) == 1)
            {
                if (g_CurrentMenu2DPage == g_SavePage || g_CurrentMenu2DPage == g_CinematicPage)
                {
                    fn_vPlaySoundInGameMenu2D(eSoundMenu2DMove);
                    if (g_CurrentColForSelection > 0)
                        g_CurrentColForSelection = g_CurrentColForSelection - 1;
                    else
                        g_CurrentColForSelection = g_NbColForSelection - 1;
                    fn_vReinitSpriteScale();
                }
                else if (g_CurrentMenu2DPage == g_AudioOptionPage)
                {
                    if (g_CurrentSelection == eAudioOptionEntry_Stereo)
                        fn_vChangeCurrentValue(1);
                    else
                        fn_vDecreaseGrad();
                }
                else if (g_CurrentMenu2DPage == g_VideoOptionPage)
                {
                    if (g_CurrentSelection == eVideoOptionEntry_OnOff)
                        fn_vChangeCurrentValue(1);
                }
                else if (g_CurrentMenu2DPage == g_ControlOptionPage)
                    fn_vChangeCurrentValue(1);
                else if (g_CurrentMenu2DPage == g_AlbumPage)
                    fn_vPreviousSnapShot();
            }
            else if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_Right) == 1)
            {
                if (g_CurrentMenu2DPage == g_SavePage || g_CurrentMenu2DPage == g_CinematicPage)
                {
                    fn_vPlaySoundInGameMenu2D(eSoundMenu2DMove);
                    if (g_CurrentColForSelection < g_NbColForSelection - 1)
                        g_CurrentColForSelection = g_CurrentColForSelection + 1;
                    else
                        g_CurrentColForSelection = 0;
                    fn_vReinitSpriteScale();
                }
                else if (g_CurrentMenu2DPage == g_AudioOptionPage)
                {
                    if (g_CurrentSelection == eAudioOptionEntry_Stereo)
                        fn_vChangeCurrentValue(0);
                    else
                        fn_vIncreaseGrad();
                }
                else if (g_CurrentMenu2DPage == g_VideoOptionPage)
                {
                    if (g_CurrentSelection == eVideoOptionEntry_OnOff)
                        fn_vChangeCurrentValue(0);
                }
                else if (g_CurrentMenu2DPage == g_ControlOptionPage)
                    fn_vChangeCurrentValue(0);
                else if (g_CurrentMenu2DPage == g_AlbumPage)
                    fn_vNextSnapShot();
            }
            else if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_NextPage) == 1)
            {
                if (!g_NotLeft)
                    M2D_fn_vGotoLeftPage();
            }
            else if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_PrevPage) == 1)
            {
                if (!g_NotRight)
                    M2D_fn_vGotoRightPage();
            }
            else if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_Up) == 1)
            {
                if (g_CurrentMenu2DPage == g_LoadPage || g_CurrentMenu2DPage == g_ArcadePage || g_CurrentMenu2DPage == g_XTraPage)
                    fn_vPreviousSelectionNoWrap();
                else
                {
                    fn_vPreviousSelection();
                    if (g_CurrentMenu2DPage == g_SavePage || g_CurrentMenu2DPage == g_CinematicPage)
                    {
                        fn_vPlaySoundInGameMenu2D(eSoundMenu2DMove);
                        if (g_CurrentLineForSelection > 0)
                            g_CurrentLineForSelection = g_CurrentLineForSelection - 1;
                        else
                            g_CurrentLineForSelection = g_NbLineForSelection - 1;
                    }
                }
            }
            else if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_Down) == 1)
            {
                if (g_CurrentMenu2DPage == g_LoadPage || g_CurrentMenu2DPage == g_ArcadePage || g_CurrentMenu2DPage == g_XTraPage)
                    fn_vNextSelectionNoWrap();
                else
                {
                    fn_vNextSelection();
                    if (g_CurrentMenu2DPage == g_SavePage || g_CurrentMenu2DPage == g_CinematicPage)
                    {
                        fn_vPlaySoundInGameMenu2D(eSoundMenu2DMove);
                        if (g_CurrentLineForSelection < g_NbLineForSelection - 1)
                            g_CurrentLineForSelection = g_CurrentLineForSelection + 1;
                        else
                            g_CurrentLineForSelection = 0;
                    }
                }
            }
            else if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_Enter) == 1)
            {
                switch (aMenu2DPages[g_CurrentMenu2DPage].eTypePage)
                {
                    case eCinematicTypePage:
                        if (g_CurrentColForSelection + g_NbColForSelection * g_CurrentLineForSelection < g_NbCinematicOpen)
                        {
                            if (!g_ExitForbidden)
                            {
                                g_CurrentActionMenu2D = eActionAreYouSure;
                                g_szAreYouSureQuestion = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_SureLoadCinematic].hText);
                                SetAreYouSureValue(0);
                            }
                            else
                            {
                                VID_fn_vNextVideoToPlay(g_aCinematicName[g_CurrentColForSelection + g_NbColForSelection * g_CurrentLineForSelection], 1, 0);
                                VID_fn_vPlayVideoAfterLevel();
                                M2D_fn_vGotoLevel(g_szLevelForBonusMenu);
                            }
                        }
                        break;
                    case eArcadeTypePage:
                        if (g_CurrentSelection + aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry < g_NbArcadeOpen)
                        {
                            if (!g_ExitForbidden)
                            {
                                g_CurrentActionMenu2D = eActionAreYouSure;
                                g_szAreYouSureQuestion = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_SureLoadBonus].hText);
                                SetAreYouSureValue(0);
                            }
                            else
                                M2D_fn_vGotoLevel(g_aBonusMapName[g_CurrentSelection + aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry]);
                        }
                        break;
                    case eXTraTypePage:
                        if (g_CurrentSelection + aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry < g_NbArcadeOpen)
                        {
                            if (!g_ExitForbidden)
                            {
                                g_CurrentActionMenu2D = eActionAreYouSure;
                                g_szAreYouSureQuestion = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_SureLoadBonusVideo].hText);
                                SetAreYouSureValue(0);
                            }
                            else
                            {
                                VID_fn_vNextVideoToPlay(g_aXtraVideoName[g_CurrentSelection + aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry], 1, 0);
                                VID_fn_vPlayVideoAfterLevel();
                                M2D_fn_vGotoLevel(g_szLevelForBonusMenu);
                            }
                        }
                        break;
                    case eLevelTypePage:
                        g_EndRevisit = 0;
                        if (g_CurrentMenu2DPage == g_MaxIndCurrentEnv - 1)
                        {
                            if (g_EndOfGameIsDone)
                            {
                                g_szAreYouSureQuestion = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_SureRevisit].hText);
                                g_CurrentActionMenu2D = eActionAreYouSure;
                                SetAreYouSureValue(0);
                            }
                            else if (g_RevisitMode)
                            {
                                g_EndRevisit = 1;
                                g_szAreYouSureQuestion = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_SureEndRevisit].hText);
                                g_CurrentActionMenu2D = eActionAreYouSure;
                                SetAreYouSureValue(0);
                            }
                        }
                        else
                        {
                            g_szAreYouSureQuestion = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_SureRevisit].hText);
                            g_CurrentActionMenu2D = eActionAreYouSure;
                            SetAreYouSureValue(0);
                        }
                        break;
                    case eLoadFileTypePage:
                        if (g_2DMenuID == eMenu2DStart)
                        {
                            SAV2_fn_bReadAllFromDisk(g_aFileEntryArray[g_CurrentSelection + aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry].Name);
                            g_LoadingGame = 1;
                        }
                        else
                        {
                            g_CurrentActionMenu2D = eActionAreYouSure;
                            g_szAreYouSureQuestion = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_SureLoadGame].hText);
                            SetAreYouSureValue(0);
                        }
                        fn_vPlaySoundInGameMenu2D(eSoundMenu2DValidate);
                        return;
                    case eGameTypePage:
                        switch (g_CurrentSelection)
                        {
                            case eGameEntry_Options:
                                fn_vGotoSubMenu(g_OptionsPage);
                                break;
                            case eGameEntry_Load:
                                M2D_fn_vListSaveFiles();
                                fn_vGotoSubMenu(g_LoadPage);
                                break;
                            case eGameEntry_QuitGame:
                                g_CurrentActionMenu2D = eActionAreYouSure;
                                g_szAreYouSureQuestion = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_SureQuitGame].hText);
                                SetAreYouSureValue(0);
                                break;
                            case eGameEntry_QuitProgram:
                                g_CurrentActionMenu2D = eActionAreYouSure;
                                g_szAreYouSureQuestion = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_SureQuitProgram].hText);
                                SetAreYouSureValue(0);
                                break;
                        }
                        break;
                    case eOptionsTypePage:
                        switch (g_CurrentSelection)
                        {
                            case eOptionsEntry_Controls:
                                fn_vGotoSubMenu(g_ControlMenuPage);
                                break;
                            case eOptionsEntry_Audio:
                                M2D_fn_vStoreVolumes();
                                fn_vGotoSubMenu(g_AudioOptionPage);
                                break;
                            case eOptionsEntry_Save:
                                M2D_fn_vSaveGame();
                                g_CurrentActionMenu2D = eActionHelp;
                                g_szHelp = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_OptionsSaved].hText);
                                break;
                        }
                        break;
                    case eBonusTypePage:
                        switch (g_CurrentSelection)
                        {
                            case eBonusEntry_Arcade:
                                fn_vGotoSubMenu(g_ArcadePage);
                                aMenu2DPages[g_ArcadePage].CurrentFirstEntry = 0;
                                break;
                            case eBonusEntry_Cinematic:
                                fn_vGotoSubMenu(g_CinematicPage);
                                g_CurrentColForSelection = 0;
                                g_CurrentLineForSelection = 0;
                                g_NbColForSelection = 3;
                                g_NbLineForSelection = 3;
                                break;
                            case eBonusEntry_XTra:
                                fn_vGotoSubMenu(g_XTraPage);
                                aMenu2DPages[g_XTraPage].CurrentFirstEntry = 0;
                                break;
                            case eBonusEntry_HallOfFame:
                                fn_vGotoSubMenu(g_HallOfFamePage);
                                break;
                        }
                        break;
                    case eSaveFileTypePage:
                        if (g_CurrentLineForSelection < g_NbLineForSelection - 1)
                        {
                            fn_vPlaySoundInGameMenu2D(eSoundMenu2DValidate);
                            fn_vChangeCurrentSelectedChar();
                        }
                        else
                        {
                            if (g_2DMenuID == eMenu2DInGame || g_2DMenuID == eMenu2DStart)
                            {
                                strcpy(g_CurrentSaveName, g_CurrentNameForSavePage);
                                if (strlen(g_CurrentSaveName) != 0)
                                {
                                    fn_vPlaySoundInGameMenu2D(eSoundMenu2DValidate);
                                    if (g_2DMenuID == eMenu2DStart)
                                    {
                                        fn_uiGetSomeBytes(g_aForKeyAlgo, 4, 0);
                                        strcpy(g_stEngineStructure.szLevelName, g_aMapName[1]);
                                        strcpy(SAV2_g_LevelNameToSave, g_aMapName[1]);
                                        g_IsSaveOK = 1;
                                    }
                                    szText = M2D_fn_szGetQuestionIfSaveExists(g_CurrentSaveName);
                                    if (szText != NULL)
                                    {
                                        g_CurrentActionMenu2D = eActionAreYouSure;
                                        g_szAreYouSureQuestion = szText;
                                        SetAreYouSureValue(0);
                                        g_IsSaveOK = 0;
                                    }
                                    else
                                        M2D_fn_vSaveGame();
                                }
                                else
                                    fn_vPlaySoundInGameMenu2D(eSoundMenu2DForbidden);
                            }
                            else if (g_2DMenuID == eMenu2DPhoto)
                            {
                                if (strlen(g_CurrentNameForSavePage) != 0)
                                {
                                    fn_vPlaySoundInGameMenu2D(eSoundMenu2DValidate);
                                    _getcwd(g_szCurrentDirectory, sizeof(g_szCurrentDirectory));
                                    if (!SAV2_fn_bIsEnoughSpaceOnDisk(g_szCurrentDirectory, C_ulSizeOfSnapShot))
                                    {
                                        g_CurrentActionMenu2D = eActionHelp;
                                        g_szHelp = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_DiskFull].hText);
                                    }
                                    else
                                    {
                                        szText = M2D_fn_szGetQuestionIfSnapShotExists(g_CurrentNameForSavePage);
                                        if (szText != NULL)
                                        {
                                            g_CurrentActionMenu2D = eActionAreYouSure;
                                            g_szAreYouSureQuestion = szText;
                                            SetAreYouSureValue(0);
                                        }
                                        else
                                        {
                                            GLI_vSaveSnapShot(g_CurrentNameForSavePage);
                                            g_CurrentActionMenu2D = eActionWait;
                                        }
                                    }
                                }
                                else
                                    fn_vPlaySoundInGameMenu2D(eSoundMenu2DForbidden);
                            }
                        }
                        break;
                    case eKeyConfigTypePage:
                        fn_vChangeWaitForControl();
                        break;
                    case eControlMenuTypePage:
                        switch (g_CurrentSelection)
                        {
                            case eControlMenuEntry_KeyDefinition:
                                fn_vGotoSubMenu(g_KeyConfigPage);
                                break;
                            case eControlMenuEntry_Options:
                                M2D_fn_vStoreControlOptions();
                                fn_vGotoSubMenu(g_ControlOptionPage);
                                break;
                            case eControlMenuEntry_Reset:
                                fn_vResetMenuControls();
                                g_CurrentActionMenu2D = eActionHelp;
                                g_szHelp = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_KeysReset].hText);
                                break;
                        }
                        break;
                    case eVideoOptionTypePage:
                        switch (g_CurrentSelection)
                        {
                            case eVideoOptionEntry_CenterScreen:
                                fn_vGotoSubMenu(g_CenterScreenPage);
                                break;
                            case eVideoOptionEntry_OnOff:
                                break;
                        }
                        break;
                    case eStartMenuTypePage:
                        switch (g_CurrentSelection)
                        {
                            case eStartMenuEntry_New:
                                _getcwd(g_szCurrentDirectory, sizeof(g_szCurrentDirectory));
                                if (!SAV2_fn_bIsEnoughSpaceOnDisk(g_szCurrentDirectory, C_ulSizeOfSave))
                                {
                                    g_CurrentActionMenu2D = eActionHelp;
                                    g_szHelp = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_DiskFull].hText);
                                }
                                else
                                {
                                    g_NbColForSelection = 10;
                                    g_CurrentColForSelection = 0;
                                    g_CurrentLineForSelection = 0;
                                    g_NbLineForSelection = 5;
                                    M2D_fn_vClearNameForSavePage();
                                    g_CurrentSelectedCharNumber = 0;
                                    fn_vGotoSubMenu(g_SavePage);
                                }
                                return;
                            case eStartMenuEntry_Continue:
                                M2D_fn_vListSaveFiles();
                                fn_vGotoSubMenu(g_LoadPage);
                                return;
                            case eStartMenuEntry_Options:
                                fn_vGotoSubMenu(g_OptionsPage);
                                break;
                            case eStartMenuEntry_Album:
                                M2D_fn_vListSnapShots();
                                fn_vGotoSubMenu(g_AlbumPage);
                                return;
                            case eStartMenuEntry_Quit:
                                g_CurrentActionMenu2D = eActionAreYouSure;
                                g_szAreYouSureQuestion = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_SureQuitProgram].hText);
                                SetAreYouSureValue(0);
                                break;
                        }
                        return;
                    case eControlOptionTypePage:
                        ReturnFromSubMenu();
                        return;
                    case eAudioOptionTypePage:
                        ReturnFromSubMenu();
                        return;
                    case eCenterScreenTypePage:
                        ReturnFromSubMenu();
                        return;
                    case eEndOfGamePage:
                        ReturnFromSubMenu();
                        return;
                    default:
                        return;
                }
            }
            else if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hEngineMenu_CloseSubMenu) == 1)
            {
                if (g_CurrentMenu2DPage == g_ControlOptionPage)
                    M2D_fn_vRestoreControlOptions();
                if (g_CurrentMenu2DPage == g_AudioOptionPage)
                    M2D_fn_vRestoreVolumes();
                ReturnFromSubMenu();
            }
        }
    }
}
