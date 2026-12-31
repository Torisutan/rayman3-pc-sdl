#ifndef __GAM_SPECIF_PC_DEMOS_H__
#define __GAM_SPECIF_PC_DEMOS_H__

#include "acp_base.h"

#define DEMO_C_wStateUnchanged 0x7FFF      /* recorded state: the one the character is in */

/* the records of a demo with DEMO_FLAG_EXTENDED, by the number beside the flag */
enum tdeDemoEvent_
{
    eDemoEvent_ChangeViewPort = 4,
    eDemoEvent_SetChannelTransparency = 5,
    eDemoEvent_ClearChannelNotGrided = 6,
    eDemoEvent_SetChannelNotGrided = 7,
    eDemoEvent_MoveChannel = 8,
    eDemoEvent_InvalidateChannel = 9,
    eDemoEvent_AddParticle = 10,
    eDemoEvent_RequestSound = 11,
    eDemoEvent_SinusEffect = 12,
    eDemoEvent_SetSOFlag = 13,
    eDemoEvent_SetDrawMask = 14,
    eDemoEvent_ChangeObjectsTable = 15,
    eDemoEvent_AddTextFromHandle = 16,
    eDemoEvent_SetTextColor = 17,
    eDemoEvent_SetTextTransparence = 18,
    eDemoEvent_FadeInText = 19,
    eDemoEvent_FadeOutText = 20,
    eDemoEvent_SetTextFrameMode = 21,
    eDemoEvent_SetLightColor = 22,
    eDemoEvent_SetLightOnOff = 23,
    eDemoEvent_SetLightLocal = 24,
    eDemoEvent_SetTranslation = 25,
    eDemoEvent_TransformChannel = 26,
    eDemoEvent_AddTextFromString = 27,
    eDemoEvent_ReplaceAndAddText = 28,
    eDemoEvent_AddSubAnimation = 29,
    eDemoEvent_RemoveSubAnimation = 30,
    eDemoEvent_StopSubAnimationAtEnd = 31,
    eDemoEvent_CreateCheapCharacterList = 32,
    eDemoEvent_AddCheapCharacter = 33,
    eDemoEvent_ActivateCheapCharacter = 34,
    eDemoEvent_ReInitObjectsTable = 35,
    eDemoEvent_ExchangeObjectsInTable = 36,
    eDemoEvent_Teleport = 38,
    eDemoEvent_SetCustomBit = 39,
    eDemoEvent_SetSkinMaterial = 40,
    eDemoEvent_UpdateSkin = 41,
    eDemoEvent_KillAGO = 43,
    eDemoEvent_Rotate = 44,
    eDemoEvent_ToggleCinemascope = 45,
    eDemoEvent_InterpolateStates = 46,
    eDemoEvent_LaunchCinematic = 47
};

/* what eDemoEvent_SinusEffect sets */
enum tdeDemoSinus_
{
    eDemoSinus_Freq = 1,
    eDemoSinus_Amplitude = 2,
    eDemoSinus_RLIAmplitude = 3,
    eDemoSinus_RLIBase = 4,
    eDemoSinus_State = 5,
    eDemoSinus_Flag = 6
};

/* tdstDemoCompressedTransform_: what the file holds of it; from UniformScale on with the translation */
enum tdeDemoTransform_
{
    eDemoTransform_Identity = 1,
    eDemoTransform_Translation = 2,
    eDemoTransform_UniformScale = 3,
    eDemoTransform_Scale = 4,
    eDemoTransform_Rotation = 5,
    eDemoTransform_RotationAndUniformScale = 6,
    eDemoTransform_Complete = 7,
    eDemoTransform_Complete2 = 8
};

void DEMO_fn_vLoadDemoIfNeeded(void);

void DEMO_fn_vDesInitGame(void);

#endif
