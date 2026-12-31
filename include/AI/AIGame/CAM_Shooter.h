#ifndef __AI_AIGAME_CAM_SHOOTER_H__
#define __AI_AIGAME_CAM_SHOOTER_H__

#include "HDL.h"
#include <math.h>
#include "AI/AIGame/EnumProc.h"
#include "MTH/MTH3d.h"

struct GMT_tdstCollideMaterial_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstCineinfo_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

#define MTH_VECTOR_NORM_TO(_result, _vector)           \
    do {                                                   \
        float _mthX = (_vector).xX;                        \
        float _mthY = (_vector).xY;                        \
        float _mthZ = (_vector).xZ;                        \
        float _mthSquared;                                 \
        MTH_SQR3_TO(_mthSquared, _mthX, _mthY, _mthZ);    \
        MTH_SQRT_TO(_result, _mthSquared);                 \
    } while (0)
#define MTH_SQR3_TO(_result, _x, _y, _z) \
    _result = _x * _x + _y * _y + _z * _z;
#define MTH_SQRT_TO(_result, _value) \
    _result = (float)sqrt((double)(_value));

#define CSH_C_NbCameras 4
#define CSH_C_NbDsgVars 5
#define CSH_C_NbMainActors 4
#define CSH_C_lDeadZone 25

/* iMode, and what the function of a mode returns: the mode that follows */
#define CSH_C_ucSameMode       0
#define CSH_C_ucBackMode       1
#define CSH_C_ucMarioMode      2
#define CSH_C_ucStrafeLockMode 3

/* the variables of the script that the camera reads and writes */
#define CSH_C_IntAxisX 0
#define CSH_C_IntAxisY 1
#define CSH_C_IntAxisV 2
#define CSH_C_IntAxisZ 3
#define CSH_C_FloatViewFinderSpeed 0
#define CSH_C_PersoLocked  0
#define CSH_C_PersoAimedAt 1
#define CSH_C_BooleanStrafeLock    0
#define CSH_C_BooleanActorIsLocked 1
#define CSH_C_BooleanAlignCamera   2
#define CSH_C_BooleanRestart       3
#define CSH_C_BooleanIsBot         4
#define CSH_C_VectorShotDirection   0
#define CSH_C_VectorRestartPosition 1

struct CAM_Shooter_ {
    int* aiExternDsgVarInt[CSH_C_NbDsgVars];
    MTH_tdxReal * axExternDsgVarFloat[CSH_C_NbDsgVars];
    struct HIE_tdstSuperObject_** apExternDsgVarPerso[CSH_C_NbDsgVars];
    char* abExternDsgVarBoolean[CSH_C_NbDsgVars];
    struct MTH3D_tdstVector_* avExternDsgVarVector[CSH_C_NbDsgVars];
    struct HIE_tdstSuperObject_* pCamera;
    struct HIE_tdstSuperObject_* pTargetActor;
    struct HIE_tdstSuperObject_* pTargetSkin;
    struct HIE_tdstSuperObject_* pMultiControl;

    struct HIE_tdstSuperObject_* apMainActors[CSH_C_NbMainActors];
    struct HIE_tdstSuperObject_* apSkins[CSH_C_NbMainActors];
    short iNumberOfMainActors;
    struct GLD_tdstViewportAttributes_* p_stViewport;
    MS_tdxHandleToCineinfo hCineInfo;
    struct HIE_tdstSuperObject_* pLockedActor;
    struct MTH3D_tdstVector_* pTargetActor_position;
    struct MTH3D_tdstVector_* pTargetActor_speed;
    struct MTH3D_tdstVector_ vStartProjectilePosition;
    struct MTH3D_tdstVector_ vViewFinderPosition;
    struct MTH3D_tdstVector_ v2DViewFinderPosition;
    struct MTH3D_tdstVector_ vRefAxis;
    struct MTH3D_tdstVector_ vDirection;
    struct MTH3D_tdstVector_ vNormalCollision;
    struct MTH3D_tdstVector_ vCollisionPoint;
    struct MTH3D_tdstVector_ vCheckCollisionShift;
    struct MTH3D_tdstVector_ vCheckCollisionShift1;
    struct MTH3D_tdstVector_ vCollisionPointWall;
    struct MTH3D_tdstVector_ vRayCastCeiling;
    struct MTH3D_tdstVector_ vNormalCollisionWall;
    struct MTH3D_tdstVector_ vTheoreticalPosition;
    struct MTH3D_tdstVector_ vOldPosition;
    struct MTH3D_tdstVector_ vProposedSpeed;
    struct MTH3D_tdstVector_ vActualSpeed;
    struct MTH3D_tdstVector_ vCollisionDirectionV;
    struct MTH3D_tdstVector_ vCollisionDirectionH;
    struct MTH3D_tdstVector_ vRayCastOrigin;
    struct MTH3D_tdstVector_ vRayCastDirection;
    struct MTH3D_tdstVector_ vCameraSighting;
    struct MTH3D_tdstVector_ vOldSighting;
    struct MTH3D_tdstVector_* vCameraPosition;
    int iIndexSector;
    MTH_tdxReal xTheta_Default;
    MTH_tdxReal xTheta_Min;
    MTH_tdxReal xTheta_Max;
    MTH_tdxReal xTheta_Current;
    MTH_tdxReal xTheta_User;
    MTH_tdxReal xDeltaTheta_User;
    MTH_tdxReal xTheta_Imposed;
    MTH_tdxReal xAlpha_User;
    MTH_tdxReal xDistMax_Default;
    MTH_tdxReal xDistMax;
    MTH_tdxReal xOldDistMax;
    MTH_tdxReal xTargetAngle;
    MTH_tdxReal xShift;
    MTH_tdxReal xAlphaLock;
    MTH_tdxReal xThetaLock;
    MTH_tdxReal xStartAlignAngle;
    struct tdstComport_* pMAComport_Climb;
    struct tdstComport_* pMAComport_Fall;
    struct tdstComport_* pMAComport_Reborn;
    struct tdstComport_* pMAComport_Heli;
    struct tdstComport_* pMAComport_Hang;
    struct tdstComport_* pMAComport_Wait;
    struct tdstComport_* pMAComport_Victory;
    struct tdstComport_* pMAComport_Run;
    int bWasClimbing;
    int bMouseDriven;
    int bIsDigitalInput;
    int bAlignCamera;
    int bStartAlignCamera;
    int bAutoAlign;
    int bCollision;
    int bCollisionAlign;
    int bSideCollision;
    int bVerticalCollision;
    int bObstacleCollision;
    int bIsJumpFalling;
    int bFastAlign;
    int bLowCeiling;
    int bIsBot;
    int bRaiseCamera;
    int bAutoAim;
    MTH_tdxReal xFastAlign_StartDistance;
    unsigned int ulDelayTime;
    unsigned int ulAlignDelayTime;
    unsigned int ulZeroPadStartTime;
    unsigned int iTime;
    unsigned int iTimeToRaiseCamera;
    unsigned int iViewFinderIconId;
    int iViewportIndex;
    unsigned char iMode;
    struct MTH3D_tdstVector_ vCeilingCollisionPoint;

    int iOldInputAxisZ;
    unsigned int m_ulOldButtons;
    int m_ulButtons;
    unsigned int m_ulJustPressedButtons;
    GMT_tdxHandleToGameMaterial hWaterGMT;
    MTH_tdxReal xViewFinderWidth_2;
    MTH_tdxReal xViewFinderHeight_2;
};

extern struct MTH3D_tdstVector_ vVectorZ;
extern int bGCubeVersion;
extern int bMovedCameraX;
extern int bMovedCameraY;
extern int bMovedX;
extern int bMovedY;
extern struct MTH3D_tdstVector_ g_stCollideResultPoint;
extern struct MTH3D_tdstVector_ g_stCollideResultVector;
extern MS_tdxHandleToCineinfo CSH_g_hCineInfo;
extern int lInputAxisV;
extern int lInputAxisX;
extern int lInputAxisY;
extern int lInputAxisZ;
extern MTH_tdxReal xCameraDelayAlign;
extern MTH_tdxReal xMouseSensitivityFactor[4];
extern GMT_tdxHandleToCollideMaterial g_hColMatHit;

unsigned char fn_BackMode(struct CAM_Shooter_* pcs);
void fn_ChangeCameraRealParameter(MS_tdxHandleToCineinfo hCineInfo, enum tdeProcedureId_ eProcedureId, int lTypeOfChange, int lChangingMode, MTH_tdxReal xValue);
void fn_ChangeCameraVectorParameter(MS_tdxHandleToCineinfo hCineInfo, enum tdeProcedureId_ eProcedureId, int lTypeOfChange, int lChangingMode, struct MTH3D_tdstVector_* p_stValue);
void fn_CreateRaycastDirection(struct CAM_Shooter_* pcs, struct MTH3D_tdstVector_* vRayCastDirection, struct MTH3D_tdstVector_* vCentralSegment, struct MTH3D_tdstVector_* p_vShift);
void fn_GetTheoreticalPosition_UsingRealPosition(struct MTH3D_tdstVector_* vTPosition, struct CAM_Shooter_* pcs, unsigned int iMode);
void fn_InitBackMode(struct CAM_Shooter_* pcs);
void fn_InitCSH_Common(void);
void fn_InitMarioMode(struct CAM_Shooter_* pcs);
void fn_InitStrafeLockMode(struct CAM_Shooter_* pcs);
unsigned char fn_MarioMode(struct CAM_Shooter_* pcs);
void fn_PutCameraAgainstWall(struct CAM_Shooter_* pcs, struct MTH3D_tdstVector_* p_vOrigin, MTH_tdxReal xDistanceToTarget);
unsigned char fn_StrafeLockMode(struct CAM_Shooter_* pcs);
struct tdstNodeInterpret_* fn_p_AddMainActor(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_BackMode(HIE_tdxHandleToSuperObject hCamera, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_GetMainActorComports(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_GetViewFinderDistance(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_GetViewFinderVMT(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_InitBackMode(HIE_tdxHandleToSuperObject hCamera, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_InitCamShooter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_InitMarioMode(HIE_tdxHandleToSuperObject hCamera, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_InitStrafeLockMode(HIE_tdxHandleToSuperObject hCamera, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_MarioMode(HIE_tdxHandleToSuperObject hCamera, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_RegisterDesignVar(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_RemoveMainActor(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_SetGCubeVersion(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_SetSkin(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_StrafeLockMode(HIE_tdxHandleToSuperObject hCamera, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);

struct CAM_Shooter_CV_ {
    MTH_tdxReal xTheta_Init;
    MTH_tdxReal xDistMax_Init;
    MTH_tdxReal xTheta_Init_mario;
    MTH_tdxReal xDistMax_Init_mario;
    MTH_tdxReal xTheta_Init_Climb;
    MTH_tdxReal xDistMax_Init_Climb;
    MTH_tdxReal xTheta_Init_Swim;
    MTH_tdxReal xDistMax_Init_Swim;
    MTH_tdxReal xMouseFactorX;
    MTH_tdxReal xMouseFactorY;
    ACP_tdxHandleOfMaterial hVMTViewFinder_white;
    ACP_tdxHandleOfMaterial hVMTViewFinder_red;
    struct MTH3D_tdstVector_ vViewFinderWhiteIconUV1;
    struct MTH3D_tdstVector_ vViewFinderWhiteIconUV2;
    struct MTH3D_tdstVector_ vViewFinderRedIconUV1;
    struct MTH3D_tdstVector_ vViewFinderRedIconUV2;
    MTH_tdxReal xAngleRotationCollisionShift[4];
    int iMouseSensitivity;
};

#endif
