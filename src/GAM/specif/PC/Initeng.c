#include "GAM.h"

#include "DPT.h"
#include "SVG.h"
#include "SND.h"
#include "GLI.h"
#include "GLI/Specif/DispMode.h"
#include "ago.h"
#include "IPT.h"
#include "AI.h"
#include "PLD.h"
#include "SCT.h"
#include "TXT.h"
#include "RM3.h"
#include "SPO.h"
#include "VID.h"
#include "FIL.h"
#include "GEO.h"
#include "RND.h"
#include "SAI.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DllInterface.h"
#include "GLI/Specif/PC_Quads.h"
#include "GLI/Specif/PC_Surface.h"
#include "VIG/Specif/PC_Vignette.h"
#include "COL/CollElts.h"
#include "GAM/specif/PC/Demos.h"
#include "GAM/specif/PC/LoadGame.h"
#include "GLI/DevVpt.h"
#include "GLI/Specif/PC_ShadowVol.h"
#include "MEC/MecBase.h"
#include "MTH/MTH_fopt.h"
#include <direct.h>
#include "IPT/Specif/PC_ipt.h"
#include "RM3/Specif/PC_gameitf.h"


/* bytes the game reserves when it starts */
#define C_ulFixNormalMemory 0x96000
#define C_ulFixTempMemory   0xC00000
#define C_ulBinaryMemory    0x1200000

#define C_lUbiSoftVideoVolume 0x4000

/* the texts of fn_vDisplayUserInfo are not readable in the program */
#define C_UserInfoLength 64
#define C_ucUserInfoKey  0xE1

char gs_szApplicationName[] = "Rayman3";
unsigned char g_bNoLevelIsLoadedYet = 1;
unsigned char g_bUserInfoIsDisplayed = 0;
unsigned char g_a64_ucUserName[C_UserInfoLength] =
{
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
unsigned char g_a64_ucUserCompany[C_UserInfoLength] =
{
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
unsigned char g_a64_ucUserDate[C_UserInfoLength] =
{
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
struct MAT_tdstTransformation_ g_hCamLocalMatrix;
struct MAT_tdstTransformation_ g_hCamMatrix;
struct MAT_tdstTransformation_ g_hMCLocalMatrix;
struct MAT_tdstTransformation_ g_hMCMatrix;
struct DNM_stDynamics* (*g_a_pfnDynamicFunction[2])(struct DNM_stDynamics*, struct HIE_tdstSuperObject_*, struct DNM_stParsingDatas*, void*, float);
struct GLI_tdstTexture_* GLI_g_p_stLightMapTexture;
struct HIE_tdstSuperObject_* gp_stPersoInDynamicHierarchy[30];

void fn_vInitSoundDataDirectories(void)
{
    char szDirectory[260];
    char szPath[260];

    _getcwd(szDirectory, sizeof(szDirectory));
    if (GAM_g_szGameDirectory[0])
        SND_fn_bAddDataDirectory(GAM_g_szGameDirectory);
    else
        SND_fn_bAddDataDirectory(szDirectory);
    sprintf(szPath, "%s%s\\World\\Sound", g_stDataPath.szGameData, "BIN");
    strcat(szPath, "\\");
    SND_fn_bAddDataDirectory(szPath);
}

void fn_vInitSoundEngine(void)
{
    struct SND_tdstInitStruct stSndInit;

    fn_vInitSoundStruct(&stSndInit);
    SND_fn_iInitSound(&stSndInit);
    SND_fn_vSetDopplerFactorSound(0);
    SND_fn_bInitDataLoadSnd(gs_szApplicationName);
}

void fn_vInitDataPaths(void)
{
    char szPath[256];

    fn_vSetEngineDLLPath("DLL");
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\World");
    fn_vSetWorldDataPath(szPath);
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\World\\Levels");
    fn_vSetLevelsDataPath(szPath);
    fn_vInitSoundDataDirectories();
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\SaveGame");
    fn_vSetSaveGameDataPath(szPath);
    VIG_fn_vCloseBigFileVignette();
    sprintf(szPath, "%sBIN\\%s", g_stDataPath.szGameData, GAM_fn_szGetVignettesFile());
    VIG_fn_vOpenBigFileVignette(szPath);
    GLI_fn_vCloseBigFileTextures();
    sprintf(szPath, "%sBIN\\%s", g_stDataPath.szGameData, GAM_fn_szGetTexturesFile());
    GLI_fn_vOpenBigFileTextures(szPath);
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\Vignette");
    fn_vSetVignettesDataPath(szPath);
    strcpy(szPath, "Videos");
    fn_vSetVideosDataPath(szPath);
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\Options");
    fn_vSetOptionsDataPath(szPath);
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\World\\Sound");
    fn_vSetSoundDataPath(szPath);
}

void fn_vFirstInitEngineStructure(void)
{
    g_stEngineStructure.hGLDDevice = fn_hGetGLDDevice(0);
    g_stEngineStructure.hDrawSem = fn_hGetDrawSemaphore();
    g_stEngineStructure.eInputMode = IM_Normal;
    g_stEngineStructure.eDisplayFixMode = DFM_DisplayAll;
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hCameraList);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hMainCharacterList);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hAlwaysActiveCharactersList);
    g_stEngineStructure.ucPreviousLevel = 0;
    g_stEngineStructure.ucExitIdToQuitPrevLevel = 0;
    g_stEngineStructure.ucLevelGlobalCounter = 0;
    g_stEngineStructure.ucNumberOfPlayersInMultiMode = 1;
    g_stEngineStructure.ucNumberOfColumnsInMultiMode = 1;
    g_stEngineStructure.ucMiniScreenRatioInMultiMode = 0;
    memset(g_stEngineStructure.a_hSO_CurrentMainPlayers, 0, sizeof(g_stEngineStructure.a_hSO_CurrentMainPlayers));
}

void fn_vPlayUbiSoftVideo(void)
{
    VID_fn_vPlayVideoFileNow("Ubi.bik", FALSE, FALSE, FALSE, C_lUbiSoftVideoVolume);
}

void fn_vInitAnimStacksOfFix(void)
{
    fn_vSetMaxPosOfAnimStack(0, eAnimStackGeneral, 1500);
    fn_vSetMaxPosOfAnimStack(0, eAnimStackVectors, 65534);
    fn_vSetMaxPosOfAnimStack(0, eAnimStackQuaternions, 60000);
    fn_vSetMaxPosOfAnimStack(0, eAnimStackHierarchies, 5000);
    fn_vSetMaxPosOfAnimStack(0, eAnimStackNTTO, 40000);
    fn_vSetMaxPosOfAnimStack(0, eAnimStackOnlyFrames, 30000);
    fn_vSetMaxPosOfAnimStack(0, eAnimStackChannels, 30000);
    fn_vSetMaxPosOfAnimStack(0, eAnimStackFramesNumOfNTTO, 52000);
    fn_vSetMaxPosOfAnimStack(0, eAnimStackFramesKFIndex, 230000);
    fn_vSetMaxPosOfAnimStack(0, eAnimStackKeyFrames, 70000);
    fn_vSetMaxPosOfAnimStack(0, eAnimStackEvents, 10000);
    fn_vSetMaxPosOfAnimStack(0, eAnimStackMorphData, 30000);
    fn_vSetMaxPosOfAnimStack(0, eAnimStackDeformations, 3000);
}

SYSTEMTIME g_stStartTime;
void fn_vDisplayUserInfo(void);

void fn_vFirstInitEngine(void)
{
    GetLocalTime(&g_stStartTime);
    G_DMM_CurrentAllocMode = 0;
    GAM_fn_vActivateClipCursor();
    GAM_fn_vClipCursor();
    fn_vInitDefaultValuesForSoundVolumes();
    GLI_vCreateShadowMaterial();
    fn_vFirstInitEngineStructure();
    MTH_fn_vInit();
    g_ucIsEdInGhostMode = 0;
    fn_vFirstInitEngineClock();
    fn_vVerifySomeProgramVariables();
    GAM_fn_vActivateClipCursor();
    GAM_fn_vClipCursor();
    fn_vInitFrameLenght();
    GAM_fn_vCreateGameDeviceAndViewPorts();
    GLI_PC_fn_vSetOverlayDevice(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[0] - 1, g_stEngineStructure.hDrawSem);
    VIG_fn_vInitVignette();
    FON_fn_vInitFonts();
    DEMO_fn_vAllocateMemory();
    fn_vPlayUbiSoftVideo();
    fn_vFirstInitAnimStacks();
    fn_vInitDataPaths();
    VIG_fn_vFreeVignette();
    VIG_fn_vLoadVignetteInStructure("UbiSoft.bmp");
    VIG_fn_vDisplayVignette(1);
    fn_vDisplayUserInfo();
    g_cChooseLevel = -1;
    fn_vInitAnimStacksOfFix();
    GAM_fn_vActivateClipCursor();
    GAM_fn_vClipCursor();
    fn_v_InitInterpol();
    fn_vInitSoundEngine();
    GAM_fn_bInitSoundTypes();
    fn_vInitMicrosFunction();
    GAM_fn_vCreateListOfLevel();
    fn_vFirstInitObjectTypeStructure();
    PLD_fn_vLoadFix();
    IPT_fn_vInitDevices(GAM_PC_fn_hGetAppInstance(), GAM_fn_hGetMainWindow(), 0);
    GLI_vComputeTextures(HMU_fn_ucGetFixNormalMemoryBlock() + 1);
    GLI_vComputeTextures(HMU_fn_ucGetFixNormalMemoryBlock());
    PLA_fn_vCreateAndInitHeaps();
    fn_vFirstTimeInitCollisionGeometricObject();
    MAT_fn_vSetIdentity(&g_stEngineStructure.stMainCharacterPosition);
    MAT_fn_vSetIdentity(&g_stEngineStructure.stMainCameraPosition);
    g_stEngineStructure.bResurection = 0;
    HIE_fn_vCreateMatrixStack();
    fn_vInitInGameMenu2D();
    GEO_vCreateCullingMaterial();
    TFMT_vSetDefaultValuesCharacter(1.0f, 2.0f, 0.0f);
    PLA_fn_vInitStateOfSupObjHeap();
    GLI_xCreateMaterial(&g_hMaterialForText);
    GLI_xSetMaterialType(g_hMaterialForText, 0x4DDC47F6);
    GLI_fn_vDoCompleteFadeOut(4);
}

void fn_vDisplayUserInfo(void)
{
    char szText[512];
    RECT stRect;
    HWND hWnd;
    HDC hDC;
    char *pcText;
    unsigned char *pucSource;
    int i;

    hWnd = GAM_fn_hGetMainWindow();
    hDC = GetDC(hWnd);
    stRect.left = 0;
    stRect.right = GLI_fn_lDisplayModeWidth();
    stRect.top = 0;
    stRect.bottom = GLI_fn_lDisplayModeHeight();
    if (g_bUserInfoIsDisplayed == 1)
    {
        pcText = szText;
        pucSource = g_a64_ucUserName;
        *pcText++ = 'U';
        *pcText++ = 's';
        *pcText++ = 'e';
        *pcText++ = 'r';
        *pcText++ = ' ';
        *pcText++ = 'N';
        *pcText++ = 'a';
        *pcText++ = 'm';
        *pcText++ = 'e';
        *pcText++ = ' ';
        *pcText++ = ':';
        *pcText++ = ' ';
        for (i = 0; i < C_UserInfoLength; i++)
        {
            *pcText = *pucSource++;
            *pcText ^= C_ucUserInfoKey;
            if (*pcText == 0)
                break;
            pcText++;
        }
        *pcText++ = '\n';
        pucSource = g_a64_ucUserCompany;
        *pcText++ = 'U';
        *pcText++ = 's';
        *pcText++ = 'e';
        *pcText++ = 'r';
        *pcText++ = ' ';
        *pcText++ = 'C';
        *pcText++ = 'o';
        *pcText++ = 'm';
        *pcText++ = 'p';
        *pcText++ = 'a';
        *pcText++ = 'n';
        *pcText++ = 'y';
        *pcText++ = ' ';
        *pcText++ = ':';
        *pcText++ = ' ';
        for (i = 0; i < C_UserInfoLength; i++)
        {
            *pcText = *pucSource++;
            *pcText ^= C_ucUserInfoKey;
            if (*pcText == 0)
                break;
            pcText++;
        }
        *pcText++ = '\n';
        pucSource = g_a64_ucUserDate;
        *pcText++ = 'D';
        *pcText++ = 'a';
        *pcText++ = 't';
        *pcText++ = 'e';
        *pcText++ = ' ';
        *pcText++ = ':';
        *pcText++ = ' ';
        for (i = 0; i < C_UserInfoLength; i++)
        {
            *pcText = *pucSource++;
            *pcText ^= C_ucUserInfoKey;
            if (*pcText == 0)
                break;
            pcText++;
        }
        SetTextColor(hDC, RGB(255, 0, 0));
        DrawTextA(hDC, szText, -1, &stRect, DT_CENTER);
    }
    ReleaseDC(hWnd, hDC);
}

void fn_vInitEngineWhenInitApplication(void)
{
    HMU_fn_vFirstInit();
    if (g_ucGameModuleId == C_ucModuleNotInitialized)
        g_ucGameModuleId = Erm_fn_ucInitErrMsg();
    fn_vComputeTempDataPath();
    GAM_fn_vReadUbiIniFileForGame();
    fn_vInitLoadingLevelProperties();
    GAM_fn_vTreatExeParameters();
    g_stEngineStructure.eEngineMode = EM_ModeStartingProgram;
    GEO_xInitGEOError();
    IPT_fn_vFirstInitInput();
    RND_fn_vFirstInitRandom();
    COL_fn_vFirstInit();
    SAI_fn_vFirstInit();
    FIL_fn_vFirstInit();
    FON_fn_vFirstInit();
    AI_fn_vFirstInit();
    MAT_fn_vFirstInit();
    SCT_fn_vFirstInit();
    VID_fn_vFirstInit();
    VIG_fn_vFirstInit();
    SAV2_fn_vFirstInit();
    fn_vInitAndRegisterAllScriptSections();
    HMU_fn_vInitNormalFixMemory(C_ulFixNormalMemory);
    HMU_fn_vSetMemoriesInFixMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetFixNormalMemoryBlock());
    HMU_fn_vInitTempFixMemory(C_ulFixTempMemory);
    HMU_fn_vInitBinaryMemory(C_ulBinaryMemory);
    GAM_fn_vSetEngineInFixMode();
}

void fn_vLoadLevelAndKeepEngineData(void)
{
    float a_xNear[5];
    struct tdstEngineTimerStructure_ stEngineTimer;
    char szFirstLevelName[260];
    char szNextLevelName[260];
    struct FIL_tdstFileNameList_* hLevelNameList;
    unsigned char eEngineMode;
    unsigned char ucPreviousLevel, ucExitIdToQuitPrevLevel;
    unsigned char ucIndex;
    void* hDrawSem;

    hLevelNameList = g_stEngineStructure.hLevelNameList;
    eEngineMode = g_stEngineStructure.eEngineMode;
    strcpy(szFirstLevelName, g_stEngineStructure.szFirstLevelName);
    strcpy(szNextLevelName, g_stEngineStructure.szNextLevelName);
    ucPreviousLevel = g_stEngineStructure.ucPreviousLevel;
    ucExitIdToQuitPrevLevel = g_stEngineStructure.ucExitIdToQuitPrevLevel;
    hDrawSem = g_stEngineStructure.hDrawSem;
    for (ucIndex = 0; ucIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; ucIndex++)
        a_xNear[ucIndex] = ((struct GLI_tdstSpecificAttributesFor3D_*)g_stEngineStructure.a_stFixViewportAttr[ucIndex].p_vSpecificToXD)->xNear;
    a_xNear[4] = ((struct GLI_tdstSpecificAttributesFor3D_*)g_stEngineStructure.a_stFixViewportAttr[4].p_vSpecificToXD)->xNear;      /* FIX(BUGS.md#28) */
    stEngineTimer = g_stEngineStructure.stEngineTimer;
    if (fn_bLevelHadTransitionMemory())
    {
        fn_vInitTransitionHierarchy();
        fn_vBeginTransition();
    }
    if (fn_lGetTransitionBloc() != 1)
        fn_vSetTransitionBloc(1);
    else
        fn_vSetTransitionBloc(2);
    PLD_fn_vLoadLevel(g_stEngineStructure.szLevelName);
    DEMO_fn_vLoadDemoIfNeeded();
    for (ucIndex = 0; ucIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; ucIndex++)
    {
        ((struct GLI_tdstSpecificAttributesFor3D_*)g_stEngineStructure.a_stFixViewportAttr[ucIndex].p_vSpecificToXD)->p_stCam = g_stEngineStructure.a_p_stFixCamera[ucIndex];
        ((struct GLI_tdstSpecificAttributesFor3D_*)g_stEngineStructure.a_stFixViewportAttr[ucIndex].p_vSpecificToXD)->xNear = a_xNear[ucIndex];
    }
    ((struct GLI_tdstSpecificAttributesFor3D_*)g_stEngineStructure.a_stFixViewportAttr[4].p_vSpecificToXD)->p_stCam = g_stEngineStructure.a_p_stFixCamera[4];
    ((struct GLI_tdstSpecificAttributesFor3D_*)g_stEngineStructure.a_stFixViewportAttr[4].p_vSpecificToXD)->xNear = a_xNear[4];
    strcpy(g_stEngineStructure.szFirstLevelName, szFirstLevelName);
    strcpy(g_stEngineStructure.szNextLevelName, szNextLevelName);
    g_stEngineStructure.ucExitIdToQuitPrevLevel = ucExitIdToQuitPrevLevel;
    g_stEngineStructure.ucPreviousLevel = ucPreviousLevel;
    g_stEngineStructure.hDrawSem = hDrawSem;
    g_stEngineStructure.stEngineTimer = stEngineTimer;
    g_stEngineStructure.hLevelNameList = hLevelNameList;
    g_stEngineStructure.eEngineMode = eEngineMode;
}

void fn_vInitLevelLoop(void)
{
    char szText[1024];

    sprintf(szText, "Enter function = fn_vInitLevelLoop (%s)", fn_p_szGetLevelName());
    fn_vSetLevelHadTransitionMemory(fn_bLevelHasTransitionMemory());
    fn_vSetLevelHasTransitionMemory(0);
    g_bLoadNewLevel = 1;
    InitListOfCheapCharacterList();
    SCT_fn_vInitMaterialForGoThrough();
    SECT_fnvInitGlobalsForActivity();
    fn_vLoadLevelAndKeepEngineData();
    fn_vReInitAllMiscFlagForAlwaysActiveState();
    GAM_fn_vInitFamiliesToLoad();
    GAM_fn_vInitActorsToLoad();
    GLI_g_bSaveFog = 0;
    GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
    g_AlphabetCharacterPointer = 0;
    g_bInGameMenu = 0;
    fn_vSetDisplayFlag(0, 1);
    if (!fn_bLevelHasTransitionMemory())
        memset(g_a_hSOCurrentMainSector, 0, sizeof(g_a_hSOCurrentMainSector));
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hCameraList);
    GLI_vComputeTextures(HMU_fn_ucGetLevelNormalMemoryBlock());
    if (fn_bLevelHasTransitionMemory())
    {
        if (fn_lGetTransitionBloc() == 1)
        {
            HMU_fn_vSetMemoriesInTransition2Mode();
            GLI_vComputeTextures(HMU_fn_ucGetTransition2NormalMemoryBlock());
        }
        else
        {
            HMU_fn_vSetMemoriesInTransition1Mode();
            GLI_vComputeTextures(HMU_fn_ucGetTransition1NormalMemoryBlock());
        }
        HMU_fn_vSetMemoriesInLevelMode();
    }
    if (fn_bLevelHadTransitionMemory())
    {
        fn_vSetLoadInProgress(0);
        while (fn_bIsTransitionRunning())
            Sleep(0);
        fn_vEndTransition();
    }
    g_cChooseLevel = -1;
    fn_vSaveInitialPosOfDynSpos();
    fn_vInitAllObjectsWhenMapJustLoaded();
    CAM_fn_vInitCameras();
    GLI_vSetLightMapTexture(GLI_g_p_stLightMapTexture);
    g_hLoadedSuperObjectRoot = SECT_g_hFatherSector;
    PLD_fn_vReinitPositionOfFixCharacters();
    SAI_fn_bInitAllWhen(2);
    fn_vInitDeadLoop();
    GAM_fn_vActualizeAllGameViewportSize();
    TXT_vInit();
    if (g_stEngineStructure.eEngineMode == EM_ModeEnterLevel || g_stEngineStructure.eEngineMode == EM_ModeEnterGame)
    {
        if (g_bBeginMapSoundEventFlag)
        {
            GAM_fn_vSaveBlockEventSlotMemory(g_stBeginMapSoundEvent.pstPtr, 0);
            SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeMusic, g_stBeginMapSoundEvent, 0, NULL);
        }
    }
    InitArrayOfDynamicFunction(g_a_pfnDynamicFunction);
    IPT_fn_vResetInputEntry();
    PLA_fn_vInitHeaps();
    GAM_g_bFirst = 0;
    GLI_cGlobalFogIsOn = 0;
    GLI_vInitWaterplaneModule();
    SCT_fn_vInitMirrorFlagForAllSectors(SECT_g_hFatherSector);
    IPT_fn_vActivateAllEntryElements();
    IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
    IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
    memset(g_a_hSOCurrentMainSector, 0, sizeof(g_a_hSOCurrentMainSector));
    AGO_vInit();
    GAM_MultiVP_fn_vInitMultiPlayerMode();
    GLD_PC_fn_vRestartFrameTimer();
    g_bLoadNewLevel = 0;
    AGO_g_iIndexOfClippedSprite = -1;
    fn_vCreateVertexBuffersOfFamilies(0);
    fn_vCreateVertexBuffersOfSectors(0);
    fn_vCreateVertexBuffersOfFamilies(1);
    fn_vCreateVertexBuffersOfSectors(1);
    g_bNoLevelIsLoadedYet = 0;
    GLI_vCreateVertexBuffersOfAllObjects();
    if (fn_bLevelHadTransitionMemory() && fn_bLevelHasTransitionMemory())
        MEC_fn_vImposeActorMatrix(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()));
    sprintf(szText, "Leave function = fn_vInitLevelLoop (%s)", fn_p_szGetLevelName());
    GLI_fn_vCloseBigFileTextures();
}

void fn_vDesInitLevelLoop(void)
{
    char szText[1024];
    long i;
    struct HIE_tdstSuperObject_* hCharacter;
    struct HIE_tdstSuperObject_* hNextCharacter;
    struct HIE_tdstSuperObject_* hMainChar;

    sprintf(szText, "Enter function = fn_vDesInitLevelLoop (%s)", fn_p_szGetLevelName());
    SND_fn_vKillAllObjectSound();
    if (SAV2_g_szSaveAfterTransition[0])
    {
        SAV2_fn_bSaveAllOnDisk(SAV2_g_szSaveAfterTransition);
        SAV2_g_szSaveAfterTransition[0] = 0;
    }
    SAV2_fn_vFreeListOfExistingSaves();
    GLI_vFreeVertexBuffersOfAllObjects();
    Toby_DestroyAll();
    GLI_g_hQuadMaterial = NULL;
    fn_vDesInitDeadLoop();
    if (!fn_bLevelHasTransitionMemory())
        fn_vStopEngineClock();
    SPO_ReinitSuperimposedArray();
    fn_vKillAllAlwaysModel();
    fn_vLastDesinitAlwaysStructure();
    CINE_fn_pResetCineList();
    PLD_fn_vUnLoadLevelFamilies();
    fn_vDesinitFamilyStructureForPriority(HMU_fn_ucGetLevelNormalMemoryBlock());
    if (!fn_bDoTransition())
        fn_vDestroyAllHierarchy(gp_stActualWorld);
    else
    {
        CAM_fn_vInvalidateViewports();
        hCharacter = gp_stDynamicWorld->hFirstElementDyn;
        hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hCharacter);
        while (hCharacter != NULL)
        {
            if (hCharacter->ulTypeOfLinkedObject == HIE_C_ulActor)
            {
                if (!fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hCharacter,SectInfo))->xTransition)
                    fn_vRemoveObjectInSectorList(hCharacter);
            }
            hCharacter = hNextCharacter;
            hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hNextCharacter);
        }
        fn_vRemoveCharactersFromTransitionSector(GAM_fn_hGetCurrentSector(g_stEngineStructure.h_StdCamCaracter));
        fn_vPartiallyDestroyHierarchy(gp_stActualWorld);
        for (i = 0; i < g_iNbPersoOfFixInDynamicHierarchy; i++)
            HIE_fn_vIsolate(gp_stPersoInDynamicHierarchy[i]);
        for (i = 0; i < g_iNbPersoOfFixInDynamicHierarchy; i++)
        {
            struct HIE_tdstSuperObject_* hPerso = gp_stPersoInDynamicHierarchy[i];
            struct HIE_tdstSuperObject_* hWorld = gp_stDynamicWorld;

            LST2_M_DynamicIsolate(hPerso);
            LST2_M_DynamicAddTail(hWorld, hPerso);
        }
        hMainChar = MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode());
        g_hMCMatrix = *hMainChar->hGlobalMatrix;
        g_hMCLocalMatrix = *hMainChar->hLocalMatrix;
        g_hCamMatrix = *g_stEngineStructure.h_StdCamCaracter->hGlobalMatrix;
        g_hCamLocalMatrix = *g_stEngineStructure.h_StdCamCaracter->hLocalMatrix;
        fn_vRemoveWorldSectInfo();
    }
    fn_vLastDeinitMorphTaskList();
    fn_vDesInitAnimStacksOfLevel();
    g_hLoadedSuperObjectRoot = NULL;
    fn_vRemoveAllMicros();
    fn_vReputGameViewportCamera();
    GLI_vReleaseRenderSurface();
    fn_vTakeControlOfLipChannel(NULL, 0);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hCameraList);
    if (!fn_bLevelHasTransitionMemory())
        LST2_M_DynamicInitAnchor(&g_stEngineStructure.hMainCharacterList);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hAlwaysActiveCharactersList);
    fn_vFreeLevelAllowedMemory();
    if (fn_bLevelHasTransitionMemory() && !fn_bDoTransition())
        fn_vFreeTransitionAllocatedMemory();
    if (g_stEngineStructure.eEngineMode == EM_ModeChangeLevel)
        VID_fn_vPlayVideoIfAskedAfterLevel();
    sprintf(szText, "Leave function = fn_vDesInitLevelLoop (%s)", fn_p_szGetLevelName());
}
