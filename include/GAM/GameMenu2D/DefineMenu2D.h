#ifndef __GAM_GAMEMENU2D_DEFINEMENU2D_H__
#define __GAM_GAMEMENU2D_DEFINEMENU2D_H__
#include "HDL.h"

struct GLI_tdstMaterial_;

#define C_NbEnv 10              /* the game as a whole, then its nine worlds */
#define C_NbFileEntries 100
#define C_NbFilesOnPage 3        /* lines a page shows, the others are scrolled to */
#define C_NbLinesOnPage 4
#define C_NbArcadeGames 9
#define C_NbLessons 9

/* g_2DMenuID */
enum {
    eMenu2DInGame = 0,
    eMenu2DStart = 1,
    eMenu2DPhoto = 2,
    eMenu2DBonus = 3,
    eMenu2DEndOfGame = 4,
};

/* texts of the menu: g_aBinDataForMenu; the names follow the english texts */
enum {
    eMenuText_TheFairyCouncil = 0,
    eMenuText_ClearleafForest = 1,
    eMenuText_TheBogOfMurk = 2,
    eMenuText_TheLandOfTheLividDead = 3,
    eMenuText_TheDesertOfTheKnaaren = 4,
    eMenuText_TheLongestShortcut = 5,
    eMenuText_TheSummitBeyondTheClouds = 6,
    eMenuText_HoodlumHeadquarters = 7,
    eMenuText_TheTowerOfTheLeptys = 8,
    eMenuText_CineAndreSetsOut = 9,
    eMenuText_CineOttoMeasures = 10,
    eMenuText_CineBegoniaxAndRazoff = 11,
    eMenuText_CineRomeo = 12,
    eMenuText_CineGumsi = 13,
    eMenuText_CineAndreTemptsReflux = 14,
    eMenuText_CineHoodlumsOrganized = 15,
    eMenuText_CineLeptysPower = 16,
    eMenuText_CineWanderingHands = 17,
    eMenuText_Arcade2DMadness = 18,
    eMenuText_ArcadeRacketJump = 19,
    eMenuText_ArcadeCrush = 20,
    eMenuText_ArcadeRazoffCircus = 21,
    eMenuText_ArcadeSentinel = 22,
    eMenuText_ArcadeMissileCommand = 23,
    eMenuText_ArcadeBalloons = 24,
    eMenuText_ArcadeSpecialInvaders = 25,
    eMenuText_ArcadeCommando = 26,
    eMenuText_ArcadeAntibug = 27,
    eMenuText_LevelScore = 28,
    eMenuText_NumberOfCages = 29,
    eMenuText_Save = 30,
    eMenuText_Continue = 31,
    eMenuText_Revisit = 32,
    eMenuText_Cancel = 33,
    eMenuText_ReturnToGame = 34,
    eMenuText_Back = 35,
    eMenuText_Validate = 36,
    eMenuText_Load = 37,
    eMenuText_LoadSave = 38,
    eMenuText_Characters = 39,
    eMenuText_Name = 40,
    eMenuText_EndOfName = 41,
    eMenuText_Hash = 42,
    eMenuText_Bonus = 43,
    eMenuText_Arcade = 44,
    eMenuText_Cinematic = 45,
    eMenuText_Album = 46,
    eMenuText_Extra = 47,
    eMenuText_Lesson = 48,
    eMenuText_LumsRace = 49,
    eMenuText_LumsRaceKey = 50,
    eMenuText_Options = 51,
    eMenuText_Controls = 52,
    eMenuText_Audio = 53,
    eMenuText_Video = 54,
    eMenuText_Game = 55,
    eMenuText_QuitGame = 56,
    eMenuText_Antibug = 57,
    eMenuText_Ok = 58,
    eMenuText_Score = 59,
    eMenuText_Cages = 60,
    eMenuText_TotalScore = 61,
    eMenuText_Music = 62,
    eMenuText_SpecialFX = 63,
    eMenuText_Dialog = 64,
    eMenuText_VerticalInversion = 65,
    eMenuText_HorizontalInversion = 66,
    eMenuText_Vibration = 67,
    eMenuText_On = 68,
    eMenuText_Off = 69,
    eMenuText_Stereo = 70,
    eMenuText_New = 71,
    eMenuText_TakePicture = 72,
    eMenuText_AreYouSure = 73,
    eMenuText_SureLoadBonus = 74,
    eMenuText_SureLoadCinematic = 75,
    eMenuText_SureLoadBonusVideo = 76,
    eMenuText_SureLoadGame = 77,
    eMenuText_SureRevisit = 78,
    eMenuText_SureEndRevisit = 79,
    eMenuText_SureQuitGame = 80,
    eMenuText_UseDirectionalButtons = 81,
    eMenuText_Yes = 82,
    eMenuText_No = 83,
    eMenuText_Screenshot = 84,
    eMenuText_InvalidScreenshot = 85,
    eMenuText_WideScreen = 86,
    eMenuText_CenterScreen = 87,
    eMenuText_Progressive60Hz = 88,
    eMenuText_PleaseCenterScreen = 89,
    eMenuText_Interlaced60Hz = 90,
    eMenuText_Test60Hz = 91,
    eMenuText_PleaseWait = 92,
    eMenuText_WasDisplayCorrect = 93,
    eMenuText_TestProgressive = 94,
    eMenuText_Interlaced50Hz = 95,
    eMenuText_Interlaced50HzBis = 96,
    eMenuText_ProgressiveScan = 97,
    eMenuText_Interlaced = 98,
    eMenuText_NotAvailable = 99,
    eMenuText_Loading = 100,
    eMenuText_PressSelectForHelp = 101,
    eMenuText_WellPlayed = 102,
    eMenuText_ImproveScore = 103,
    eMenuText_LumsRaceKeySite = 104,
    eMenuText_SaveOptions = 105,
    eMenuText_SureOverwrite = 106,
    eMenuText_KeysReset = 107,
    eMenuText_OptionsSaved = 108,
    eMenuText_Jump = 109,
    eMenuText_Roll = 110,
    eMenuText_Strafe = 111,
    eMenuText_Fire = 112,
    eMenuText_LookMode = 113,
    eMenuText_Grimace = 114,
    eMenuText_Up = 115,
    eMenuText_Down = 116,
    eMenuText_Right = 117,
    eMenuText_Left = 118,
    eMenuText_Scroll1 = 119,
    eMenuText_Scroll2 = 120,
    eMenuText_Scroll3 = 121,
    eMenuText_Scroll4 = 122,
    eMenuText_Scroll5 = 123,
    eMenuText_KeyDefinition = 124,
    eMenuText_AdvancedOption = 125,
    eMenuText_ResetToDefault = 126,
    eMenuText_Walk = 127,
    eMenuText_DiskFull = 128,
    eMenuText_SureQuitProgram = 129,
    eMenuText_QuitProgram = 130,
    eMenuText_Number = 131
};

/* the entries of each page, from top to bottom: g_CurrentSelection, aText, abGrayed, aValue */
enum {
    eBonusEntry_Arcade = 0,
    eBonusEntry_Cinematic = 1,
    eBonusEntry_XTra = 2,
    eBonusEntry_HallOfFame = 3,
    eBonusEntry_Number = 4
};
enum {
    eGameEntry_Options = 0,
    eGameEntry_Load = 1,
    eGameEntry_QuitGame = 2,
    eGameEntry_QuitProgram = 3,
    eGameEntry_Number = 4
};
enum {
    eOptionsEntry_Controls = 0,
    eOptionsEntry_Audio = 1,
    eOptionsEntry_Save = 2,
    eOptionsEntry_Number = 3
};
enum {
    eControlMenuEntry_KeyDefinition = 0,
    eControlMenuEntry_Options = 1,
    eControlMenuEntry_Reset = 2,
    eControlMenuEntry_Number = 3
};
enum {
    eControlOptionEntry_InversionVert = 0,
    eControlOptionEntry_InversionHor = 1,
    eControlOptionEntry_Vibration = 2,
    eControlOptionEntry_Number = 3
};
enum {
    eAudioOptionEntry_Music = 0,
    eAudioOptionEntry_SpecialFX = 1,
    eAudioOptionEntry_Dialog = 2,
    eAudioOptionEntry_Stereo = 3
};
enum {
    eVideoOptionEntry_CenterScreen = 0,
    eVideoOptionEntry_OnOff = 1
};
enum {
    eStartMenuEntry_New = 0,
    eStartMenuEntry_Continue = 1,
    eStartMenuEntry_Options = 2,
    eStartMenuEntry_Album = 3,
    eStartMenuEntry_Quit = 4,
    eStartMenuEntry_Number = 5
};

/* g_aMenuControl */
enum {
    eMenuControl_Menu = 0,
    eMenuControl_Jump = 1,
    eMenuControl_Roll = 2,
    eMenuControl_Strafe = 3,
    eMenuControl_Fire = 4,
    eMenuControl_Look = 5,
    eMenuControl_Grimace = 6,
    eMenuControl_Screenshot = 7,
    eMenuControl_Walk = 8,
    eMenuControl_Up = 9,
    eMenuControl_Down = 10,
    eMenuControl_Right = 11,
    eMenuControl_Left = 12,
    eMenuControl_Number = 13
};

struct tdstMenu2DPages_ {
    ACP_tdxHandleOfMaterial hMaterial;
    int eTypePage;
    char Title[50];
    char aText[10][50];
    signed char abGrayed[10];
    signed char aValue[10];
    unsigned int NbSelection;
    unsigned int NbEntry;
    unsigned int CurrentFirstEntry;
};

extern int GLI_g_bWideScreenMode;
extern int GLI_g_50_or_60_HzMode;
extern int MENU_g_bInversionHor;
extern int MENU_g_bInversionVert;
extern char SAV2_g_LevelNameToSave[20];
extern char g_CurrentSaveName[];
extern int MENU_g_bVibration;
extern int g_EndOfGameIsDone;
extern int g_IndCurrentEnv;
extern int g_MaxIndCurrentEnv;
extern int g_RevisitCurrentEnvScore;
extern int g_RevisitCurrentGlobalScore;
extern int g_RevisitEnvScoreAtBeginingOfLevel;
extern int g_RevisitGlobalScoreAtBeginingOfLevel;
extern int g_RevisitIndCurrentEnv;
extern int g_RevisitMode;
extern struct tdstEnvValue_ {
    unsigned int ulNbCage;
    unsigned int ulScore;
} g_aEnvValue[C_NbEnv];
extern int g_InGameMenu2DActivated;
extern float GLI_g_ScreenPos_DX_Saved;
extern float GLI_g_ScreenPos_DY_Saved;
extern int MENU_g_bInversionHorSaved;
extern int MENU_g_bInversionVertSaved;
extern int MENU_g_bVibrationSaved;
extern int MNU_g_SavingScreenshot;
extern unsigned int PS2MC_g_NbFilesFound;
extern struct tdstMenu2DPages_ aMenu2DPages[35];
extern int gStereoMode_Saved;
extern int g_2DMenuID;
extern int g_AlbumHadMemoryCardAtInit;
extern int g_AlbumPage;
extern int g_ArcadePage;
extern int g_AudioOptionPage;
extern int g_BonusPage;
extern int g_BonusWithExit;
extern int g_CenterScreenPage;
extern int g_CinematicPage;
extern int g_ControlOptionPage;
extern int g_CurrentActionMenu2D;
extern int g_CurrentEnvInit;
extern int g_CurrentEnvScoreAtBeginingOfLevel;
extern int g_CurrentIndSubMenu;
extern int g_CurrentLanguage;
extern int g_CurrentMenu2DPage;
extern int g_CurrentSelectedCharNumber;
extern unsigned int g_CurrentSelection;
extern int g_EndRevisit;
extern int g_ExitForbidden;
extern int g_GamePage;
extern int g_GlobalScoreAtBeginingOfLevel;
extern int g_GotoRight;
extern int g_HallOfFamePage;
extern int g_IsSaveOK;
extern int g_LoadPage;
extern int g_LoadingGame;
extern int g_Menu2D_IsInterrupted;
extern int g_MenuVibrationEffect;
extern int g_MustCheckMC;
extern unsigned char g_NbCinematicOpen;
extern int g_NbMenu2DPages;
extern int g_NextPage;
extern int g_NoBonusShortcut;
extern int g_NoGameShortcut;
extern int g_NotLeft;
extern int g_NotRight;
extern int g_OptionsPage;
extern int g_PAL60Page2;
extern int g_PAL60Page3;
extern int g_PScanPage1;
extern int g_PScanPage2;
extern int g_PScanPage3;
extern int g_PhotoMenuPage;
extern int g_PreviousVideoMode;
extern int g_RecapMenuPage;
extern int g_SavePage;
extern int g_VideoOptionPage;
extern float g_XTextLeft;
extern int g_XTraPage;
extern char* g_aBonusMapName[11];
extern char* g_aCinematicName[9];
extern char* g_aMapName[10];
extern unsigned char g_aNbGradOn[3];
extern unsigned char g_aNbGradOnSaved[3];
extern int g_aSubMenuReturn[5];
extern char* g_aXtraVideoName[9];
extern int g_bAlbumInitialized;
extern char g_szLevelForBonusMenu[9];

void GLI_fn_vSwitchTo60Hz(void);
void ActivateInGameMenu2D(void);
void ActivateInGameMenu2DBonus(int WithExit);
void ActivateInGameMenu2DPhoto(void);
void ActivateInGameMenu2DStart(void);
void CloseInGameMenu2D(void);
void DesinitGameMenu2D(void);
extern void GAM_fn_vSetVolumeAmbiance(long s32_Value);
extern void GAM_fn_vSetVolumeMenu(long s32_Value);
extern void GAM_fn_vSetVolumeMusic(long s32_Value);
extern void GAM_fn_vSetVolumeSound(long s32_Value);
extern void GAM_fn_vSetVolumeVoice(long s32_Value);
extern void GLI_vFreeTempMaterial(int* ppMaterial);
extern void GLI_vSavePicture(char* szName);
unsigned int M2D_fn_ulGetRevisitEnvironmentNumber(void);
void M2D_fn_vDisplayEndOfGameRecapPage(void);
void M2D_fn_vForbidExitFromMenu(void);
extern void PS2MC_DisableAutoSave(void);
extern int PS2MC_GetCurrentMemoryCardStatus(void);
int PS2MC_fn_bHasBootCheckBeenDoneYet(void);
extern unsigned int PS2MC_fn_iGetFunctionResult(int FlagID);
extern void PS2MC_vClearFlag(int FlagID);
void ReturnFromSubMenu(void);
unsigned int fn_ulR3GetEnvNbCage(unsigned int ulIndE);
unsigned int fn_ulR3GetEnvScore(unsigned int ulIndE);
unsigned int fn_ulR3GetEnvScoreWithRevisit(unsigned int ulIndE);
void fn_vChangeCurrentValue(signed char Value);
extern int fn_vDefinePalVideoPages(int IndSubMenuPage);
extern int fn_vDefineProgressiveScanPages(int IndSubMenuPage);
void fn_vGotoSubMenu(int SubPage);
void fn_vInitInGameMenu2D(void);
void fn_vInitMaterialForMenu(void);
void fn_vInitMenuPages(void);
void fn_vInterruptMenu2D(int bPauseMenu);
void fn_vManageMenu2D(void);
extern void fn_vManagePalAndProgressiveVideoPage(void);
extern void fn_vManageValidatePalAndProgressiveVideoPage(void);
void fn_vNextSelection(void);
void fn_vNextSelectionNoWrap(void);
void fn_vPreviousSelection(void);
void fn_vPreviousSelectionNoWrap(void);
void fn_vR3ReInitScore(void);
void fn_vR3RecomputeGlobalScore(void);
void fn_vR3SetCurrentEnvNumber(unsigned int ulNum);
void fn_vR3SetEndOfGame(unsigned int ulValue);
void fn_vR3SetEnvNbCage(unsigned int ulIndE, unsigned int ulNbCage);
void fn_vR3SetEnvScoreWithRevisit(unsigned int ulIndE, unsigned int ulScore);
void fn_vR3SetNbBonusOpen(unsigned int ulNum);
void fn_vR3SetNbCineOpen(unsigned int ulNum);
void fn_vR3StoreInitScore(void);
void fn_vReinitGrayedEntries(int PageNumber);
extern int fn_vSpecificManageMenu2D(void);
void fn_vUpdatePlayerGameName(void);

extern struct tdstFileEntry_ {
    unsigned int Reserved_Key;
    unsigned int Reserved_Key2;
    char Name[8];
    char DateTime[26];
    unsigned int ulScore;
    unsigned int ulNbCage;
} g_aFileEntryArray[C_NbFileEntries];

#endif
