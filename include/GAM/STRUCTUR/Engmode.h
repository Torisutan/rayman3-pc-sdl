#ifndef __GAM_STRUCTUR_ENGMODE_H__
#define __GAM_STRUCTUR_ENGMODE_H__

#include "HDL.h"
#include "GAM/AlwAct.h"
#include "GAM/Family.h"
#include "GAM/MainChar.h"
#include "GLD/GLD_Pub.h"
#include "GLI/Vpt3D.h"
#include "MAT/matsprot.h"
#include "TMR/Struct.h"

struct CINE_Manager_;
struct FIL_tdstFileNameList_;
struct GLI_tdstCamera_;
struct HIE_tdstSuperObject_;
struct tdstGraphChainedListNode_;
struct tdstNodeCamera_;
struct tdstSuperObjectLinks_;
struct tdstViewportManagement_;

struct LST2_tdstAnchorTotdxHandleToNodeCameraDyn {
    tdxHandleToNodeCamera hFirstElementDyn;
    tdxHandleToNodeCamera hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct tdstEngineTimerStructure_ {
    unsigned int ulTrameNumber;
    short sTimerHandle;
    unsigned int ulCurrentTimerCount;
    unsigned int ulDeltaTimerCount;
    unsigned int a_ulCounter[16];
    unsigned int ulUsefulDeltaTime;
    unsigned int ulPauseTime;
    MTH_tdxReal xFrameLength;
    struct _stTimerCount stRealTimeCount;
    struct _stTimerCount stPauseTime;
    unsigned int ulTickPerMS;
};

struct tdstEngineStructure_ {
    unsigned char eEngineMode;
    char szLevelName[30];
    char szNextLevelName[30];
    char szFirstLevelName[30];
    unsigned char eInputMode;
    unsigned char eDisplayFixMode;
    unsigned int ulDisplayMode;
    struct tdstEngineTimerStructure_ stEngineTimer;
    unsigned char ucNumberOfPlayersInMultiMode;
    unsigned char ucNumberOfColumnsInMultiMode;
    unsigned char ucMiniScreenRatioInMultiMode;
    HIE_tdxHandleToSuperObject a_hSO_CurrentMainPlayers[4];
    short hGLDDevice;
    short a_hGLDViewport[5];
    struct GLD_tdstViewportAttributes_ a_stViewportAttr[5];
    struct GLI_tdstCamera_* a_p_stGameViewportCamera[5];
    short a_hGLDFixViewport[5];
    struct GLD_tdstViewportAttributes_ a_stFixViewportAttr[5];
    struct GLI_tdstSpecificAttributesFor3D_ a_stFixAttributes3D[5];
    struct GLI_tdstCamera_* a_p_stFixCamera[5];
    struct GLI_tdstSpecificAttributesFor3D_ a_stGameAttributes3D[5];
    tdxHandleToViewportManagement a_hViewportArray;
    struct LST2_tdstAnchorTotdxHandleToNodeCameraDyn hCameraList;
    void* hDrawSem;
    struct LST2_tdstAnchorTotdxHandleToFamilyListDyn hFamilyList;
    struct LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn hAlwaysActiveCharactersList;
    struct LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn hMainCharacterList;
    HIE_tdxHandleToSuperObject h_StdCamCaracter;
    HIE_tdxHandleToSuperObject h_DbgCamCharacter;
    struct tdstLanguageStructure_* p_stLanguageTable;
    FIL_tdxHandleToFileNameList hLevelNameList;
    struct MAT_tdstTransformation_ stMainCharacterPosition;
    struct MAT_tdstTransformation_ stMainCameraPosition;
    int lSubMapNumber;
    ACP_tdxBool bEngineIsInPaused;
    ACP_tdxBool bEngineHasInPaused;
    ACP_tdxBool bEngineIsInSaveGamePart;
    char a_szLevelName[150][30];
    char a_szDemoName[30][12];
    char a_szDemoLevelName[30][12];
    unsigned char ucNumberOfDemos;
    unsigned char ucNumberOfLevels;
    unsigned char ucCurrentLevel;
    unsigned char ucPreviousLevel;
    unsigned char ucExitIdToQuitPrevLevel;
    unsigned char ucLevelGlobalCounter;
    unsigned char xDemoMode;
    unsigned char ucCurrentLanguage;
    unsigned char ucNbLanguages;
    ACP_tdxBool bEngineFrozen;
    ACP_tdxBool bResurection;
    signed char cCameraMode;
    unsigned char ucCurrentImportance;
    unsigned int ulNumberOfSOLAllocated;
    unsigned int ulNumberOfSOLLoaded;
    unsigned int ulNumberOfNonPersitentLinksPerSOL;
    struct tdstSuperObjectLinks_** p_hSOL;
    struct tdstGraphChainedListNode_* p_GraphChainedList;
    struct CINE_Manager_* stCineManager;
};

struct tdstLanguageStructure_ {
    char szLanguageCode[20];
    char szLanguageText[20];
};

extern struct tdstEngineStructure_ g_stEngineStructure;
extern signed char g_cIsLevelOk;

enum tdeEngineMode_
{
 EM_ModeInvalid = 0,
 EM_ModeStartingProgram,
 EM_ModeStoppingProgram,
 EM_ModeEnterGame,
 EM_ModeQuitGame,
 EM_ModeEnterLevel,
 EM_ModeChangeLevel,
 EM_ModeDeadLoop,
 EM_ModePlayerDead,
 EM_ModePlaying,
 NbTotalEngineMode
};
#define C_CamModeLook	1
#define C_NumberOfCounter 16
#define M_ulGetUsefulDeltaTimeInMilliSeconds(stTimer) ((stTimer).ulUsefulDeltaTime)
#define M_xGetFrameLength(stTimer) ((stTimer).xFrameLength)

/* the game is made for 60 steps a second; a faster monitor makes more, shorter ones */
#define GAM_C_xNominalFrameLength (1.0f / 60.0f)
#define GAM_C_xFrameLengthEpsilon 1.0e-3f
#define M_bHasShortFrames(stTimer) ((stTimer).xFrameLength < GAM_C_xNominalFrameLength - GAM_C_xFrameLengthEpsilon)
#define M_xGetUsefulDeltaTimeInSeconds(stTimer)\
	(MTH_M_xMul(MTH_M_xLongToReal(stTimer.ulUsefulDeltaTime),\
				MTH_M_xInv(MTH_M_xLongToReal(1000))))

#endif
