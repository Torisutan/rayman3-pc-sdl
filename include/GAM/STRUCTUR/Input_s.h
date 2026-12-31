#ifndef __GAM_STRUCTUR_INPUT_S_H__
#define __GAM_STRUCTUR_INPUT_S_H__
#include "HDL.h"

struct IPT_tdstEntryElement_;

struct tdst_EntryActions_ {
    IPT_tdxHandleToEntryElement hScreenSnapShot;
    IPT_tdxHandleToEntryElement hDisplayModeToggle;
    IPT_tdxHandleToEntryElement hDisplayRaster;
    IPT_tdxHandleToEntryElement hDisplayRasterMode;
    IPT_tdxHandleToEntryElement hDisplayRasterPCU64;
    IPT_tdxHandleToEntryElement hReinitTheMap;
    IPT_tdxHandleToEntryElement hDisplayOnlyStatic;
    IPT_tdxHandleToEntryElement hDisplayLight;
    IPT_tdxHandleToEntryElement hDisplayZDC;
    IPT_tdxHandleToEntryElement hDisplaySectorInfos;
    IPT_tdxHandleToEntryElement hDisplayWaypoints;
    IPT_tdxHandleToEntryElement hDisplayBoundingVolumes;
    IPT_tdxHandleToEntryElement hDisplayRayTraceSegments;
    IPT_tdxHandleToEntryElement hDisplayActivatedGendoors;
    IPT_tdxHandleToEntryElement hClearOptionsDisplayed;
    IPT_tdxHandleToEntryElement hChooseLevel;
    IPT_tdxHandleToEntryElement hChooseLevelUp;
    IPT_tdxHandleToEntryElement hChooseLevelDown;
    IPT_tdxHandleToEntryElement hChooseLevelValidate;
    IPT_tdxHandleToEntryElement hChooseLevelInvalidate;
    IPT_tdxHandleToEntryElement hFlyingMode;
    IPT_tdxHandleToEntryElement hFlyingModeForward;
    IPT_tdxHandleToEntryElement hFlyingModeBackward;
    IPT_tdxHandleToEntryElement hFlyingModeUp;
    IPT_tdxHandleToEntryElement hFlyingModeDown;
    IPT_tdxHandleToEntryElement hFlyingModeLeft;
    IPT_tdxHandleToEntryElement hFlyingModeRight;
    IPT_tdxHandleToEntryElement hFlyingModeLookUp;
    IPT_tdxHandleToEntryElement hFlyingModeLookDown;
    IPT_tdxHandleToEntryElement hFlyingModeStrafeLeft;
    IPT_tdxHandleToEntryElement hFlyingModeStrafeRight;
    IPT_tdxHandleToEntryElement hFlyingModeDoubleSpeed;
    IPT_tdxHandleToEntryElement hFlyingModeHalfSpeed;
    IPT_tdxHandleToEntryElement hMemoryStackLog;
    IPT_tdxHandleToEntryElement hDisplayTextOverScanLimit;
    IPT_tdxHandleToEntryElement hAltDisplayTextOverScanLimit;
    IPT_tdxHandleToEntryElement hGliMenu_Activate;
    IPT_tdxHandleToEntryElement hGliMenu_Next;
    IPT_tdxHandleToEntryElement hGliMenu_Prev;
    IPT_tdxHandleToEntryElement hGliMenu_Select;
    IPT_tdxHandleToEntryElement hGliMenu_Zoom;
    IPT_tdxHandleToEntryElement hGliMenu_Goto;
    IPT_tdxHandleToEntryElement hEngineMenu_Display;
    IPT_tdxHandleToEntryElement hEngineMenu_Enter;
    IPT_tdxHandleToEntryElement hEngineMenu_Up;
    IPT_tdxHandleToEntryElement hEngineMenu_Down;
    IPT_tdxHandleToEntryElement hEngineMenu_Left;
    IPT_tdxHandleToEntryElement hEngineMenu_Right;
    IPT_tdxHandleToEntryElement hEngineMenu_NextPage;
    IPT_tdxHandleToEntryElement hEngineMenu_PrevPage;
    IPT_tdxHandleToEntryElement hEngineMenu_Shortcut1;
    IPT_tdxHandleToEntryElement hEngineMenu_Shortcut2;
    IPT_tdxHandleToEntryElement hEngineMenu_CloseSubMenu;
    IPT_tdxHandleToEntryElement hEngineMenu_Plus;
    IPT_tdxHandleToEntryElement hEngineMenu_Less;
    IPT_tdxHandleToEntryElement hEngineMenu_Help;
    IPT_tdxHandleToEntryElement hStartStopStep;
    IPT_tdxHandleToEntryElement hPulseStep;
    IPT_tdxHandleToEntryElement hDebugCamera;
    IPT_tdxHandleToEntryElement hPS2EnterSelectMode;
    IPT_tdxHandleToEntryElement hPS2ChangeMap;
    IPT_tdxHandleToEntryElement hPS2CaptureScreen;
    IPT_tdxHandleToEntryElement hDemoRecord;
    IPT_tdxHandleToEntryElement hDemoInitRecord;
    IPT_tdxHandleToEntryElement hDemoSave;
    IPT_tdxHandleToEntryElement hDemoLoad;
    IPT_tdxHandleToEntryElement hDemoLaunch;
};

extern signed char g_cChooseLevel;
extern struct tdst_EntryActions_ g_st_3DOS_EntryActions;
extern unsigned char g_ucSCTDisplaySectors;

#endif
