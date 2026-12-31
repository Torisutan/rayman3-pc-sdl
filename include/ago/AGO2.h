#ifndef __AGO_AGO2_H__
#define __AGO_AGO2_H__

#include <stdio.h>
#include "MTH/MTH3d.h"

struct GLD_tdstViewportAttributes_;
struct GLI_tdstMaterial_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;

struct AGO_V4D_ {
    float xX;
    float xY;
    float xZ;
    float xW;
};

struct AGO2_Part_ {
    unsigned int ulType;
    unsigned int ulBaseID;
    unsigned int Channel;
    int pMaterial1;
    int pMaterial2;
    void (*pDisplayFnct)(struct AGO2_Part_*);
    void (*pProcessFnct)(struct AGO2_Part_*);
    void (*pTransparencyFunction)(struct AGO2_Part_*);
    void (*pSizingFunction)(struct AGO2_Part_*);
    struct HIE_tdstSuperObject_* pLauchingCharacter;
    unsigned int AnimTime;
    unsigned int InternalHasBeenDisplayed;
    float fAnimTimeScale;
    unsigned int AssociatedViewport;
    struct AGO_V4D_ Position;
    struct AGO_V4D_ Direction;
    float xTransparency;
    float xTransparencySpeed;
    float xSize[2];
    float xShrinkingSpeed;
    float xLimit;
    unsigned int hGroup;
    unsigned int GroupNumber;
    struct AGO_V4D_ LightColor;
    float xLightNear;
    float xLightFar;
    struct AGO_V4D_ Vector1;
    struct AGO_V4D_ Vector2;
    struct AGO_V4D_ Vector3;
    struct AGO_V4D_ Vector4;
};

struct AGO2_WallExplosionPart_ {
    struct AGO_V4D_ Vertices[8];
    struct AGO_V4D_ Colors[8];
    float UVs[8][2];
    unsigned short Indices[36];
    unsigned int NbVertices;
    unsigned int NbIndices;
    unsigned int Flags;
};

struct AGO2_WallExplosion_ {
    int pMaterial;
    unsigned int NbExplosionParts;
    int pOriginalSPO;
    struct AGO2_WallExplosionPart_ Parts[15];
};

struct AGO2_FlowParticle_ {
    struct AGO_V4D_ Position;
    struct AGO_V4D_ Direction;
    float xTransparency;
    unsigned int Flags;
    unsigned int Pads[2];
    struct AGO_V4D_ PreviousPosition;
};

struct AGO2_BalloonPart_ {
    struct MTH3D_tdstVector_ CenterPosition;
    struct MTH3D_tdstVector_ Points[4];
    struct MTH3D_tdstVector_ RotationAngles;
    struct MTH3D_tdstVector_ Direction;
    float VertexUVs[2][2];
    float fTransparency;
    float fTransparencySpeed;
    unsigned int HasBeenDisplayed;
    float f_GSpeed;
};

struct AGO2_LeavesParticle_ {
    struct AGO_V4D_ Position;
    struct AGO_V4D_ Direction;
    struct AGO_V4D_ StillPosition;
    struct AGO_V4D_ V1;
    struct AGO_V4D_ V2;
    struct AGO_V4D_ UsedV1;
    struct AGO_V4D_ UsedV2;
    struct AGO_V4D_ Parameters;
    float xTransparency;
    unsigned int Flags;
    float Pads[2];
};

struct AGO2_RainParticle_ {
    struct AGO_V4D_ Position;
    struct AGO_V4D_ Direction;
    float xTransparency;
    unsigned int Flags;
    unsigned int Pads[2];
};

struct AGO2_BeeParticle_ {
    struct AGO_V4D_ Position;
    struct AGO_V4D_ Direction;
    float xTransparency;
    unsigned int Flags;
    int Pads[2];
    struct AGO_V4D_ PreviousPosition;
    struct AGO_V4D_ Parameters;
};

extern unsigned int AGO2_g_NbWalls;
extern unsigned int AGO2_g_Walls[10];
extern struct AGO_V4D_ AGO_g_BeeTargetPosition;
extern struct AGO_V4D_ AGO_g_CameraCoordinatesForRain;
extern struct AGO_V4D_ AGO_g_CameraDirectionForRain;
extern int g_AGO2_p_stViewport;
extern int g_PadCircle;
extern struct AGO2_Part_ g_pAGO2Parts[300];
extern unsigned char g_pAGO2TypesDisplayed[50];
extern unsigned int g_ulNumberOfAgos2;

extern void GLI_vDrawWorldQuadOpt(struct GLD_tdstViewportAttributes_* p_stVpt, struct MTH3D_tdstVector_* p_stA, struct MTH3D_tdstVector_* p_stB, struct MTH3D_tdstVector_* p_stC, struct MTH3D_tdstVector_* p_stD, struct GLI_tdstMaterial_* hMaterial);
extern float PS2_dl_cosf(float val);
extern float PS2_dl_sinf(float val);
unsigned char AGO2_CreateBalloon(unsigned int ulParticleType, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber);
unsigned char AGO2_CreateBees(unsigned int ulParticleType, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber);
unsigned char AGO2_CreateCylinder(unsigned int ulParticleType, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber);
unsigned char AGO2_CreateFFRing(unsigned int ulParticleType, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber);
unsigned char AGO2_CreateFire(unsigned int ulParticleType, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber);
unsigned char AGO2_CreateFireWall(unsigned int ulParticleType, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber);
unsigned char AGO2_CreateFlow(unsigned int ulParticleType, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber);
unsigned char AGO2_CreateForceField(unsigned int ulParticleType, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber);
unsigned char AGO2_CreateIce(unsigned int ulParticleType, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber);
unsigned char AGO2_CreateLightning(unsigned int ulParticleType, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber);
unsigned char AGO2_CreateOrdinaryParticle(unsigned int ulParticleType, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber);
unsigned char AGO2_CreateSerialCameraParticleLeaves(unsigned int ulParticleType, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber);
unsigned char AGO2_CreateSerialCameraParticleRain(unsigned int ulParticleType, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber);
unsigned char AGO2_CreateSerialCameraParticleSnow(unsigned int ulParticleType, struct AGO2_Part_* p, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber);
void AGO2_DisplayAuraStorm(struct AGO2_Part_* p);
void AGO2_DisplayBalloon(struct AGO2_Part_* p);
void AGO2_DisplayBees(struct AGO2_Part_* p);
void AGO2_DisplayCylinder(struct AGO2_Part_* p);
void AGO2_DisplayFFRing(struct AGO2_Part_* p);
void AGO2_DisplayFFWhirl(struct AGO2_Part_* p);
void AGO2_DisplayFireWall(struct AGO2_Part_* p);
void AGO2_DisplayFireWall2(struct AGO2_Part_* p);
void AGO2_DisplayFlow(struct AGO2_Part_* p);
void AGO2_DisplayFlowMotionBlur(struct AGO2_Part_* p);
void AGO2_DisplayForceField(struct AGO2_Part_* p);
void AGO2_DisplayIce(struct AGO2_Part_* p);
void AGO2_DisplayLeaves(struct AGO2_Part_* p);
void AGO2_DisplayLightning(struct AGO2_Part_* p);
void AGO2_DisplayOrdinarySprite(struct AGO2_Part_* p);
void AGO2_DisplayRainParticleSpriteGroup(struct AGO2_Part_* p);
void AGO2_FadeFire(struct AGO2_Part_* p);
void AGO2_FadeFlow(struct AGO2_Part_* p);
void AGO2_FadeNormal(struct AGO2_Part_* p);
unsigned int AGO2_MEM_Alloc(unsigned int Size);
void AGO2_ProcessBalloon(struct AGO2_Part_* p);
void AGO2_ProcessBees(struct AGO2_Part_* p);
void AGO2_ProcessDieAtOnce(struct AGO2_Part_* p);
void AGO2_ProcessEmpty(struct AGO2_Part_* p);
void AGO2_ProcessFire(struct AGO2_Part_* p);
void AGO2_ProcessFlow(struct AGO2_Part_* p);
void AGO2_ProcessForceField(struct AGO2_Part_* p);
void AGO2_ProcessIce(struct AGO2_Part_* p);
void AGO2_ProcessLeavesParticleGroupWithSpeedAndGravityAndKillWithLowerZLimit(struct AGO2_Part_* p);
void AGO2_ProcessLightning(struct AGO2_Part_* p);
void AGO2_ProcessRainNearCameraParticleGroupWithSpeedAndGravityAndKillWithLowerZLimit(struct AGO2_Part_* p);
void AGO2_ProcessRainParticleGroupWithSpeedAndGravityAndKillWithLowerZLimit(struct AGO2_Part_* p);
void AGO2_ProcessSimpleParticleWithSpeedAndGravity(struct AGO2_Part_* p);
void AGO2_ProcessSnowParticleGroupWithSpeedAndGravityAndKillWithLowerZLimit(struct AGO2_Part_* p);
void AGO2_ShrinkFire(struct AGO2_Part_* p);
void AGO2_ShrinkNormal(struct AGO2_Part_* p);
struct AGO2_Part_* AGO2_bIsTypeAlreadyExists(unsigned int PartType);
void AGO2_vClearParticlesOfThatType(unsigned int PartType);
void AGO2_vClearParticlesOfThatTypeWithChannel(unsigned int PartType, unsigned int Channel);
struct AGO2_Part_* AGO2_vCreatePart(unsigned int ulParticleType, struct AGO_V4D_* Position, struct AGO_V4D_* Direction, struct AGO_V4D_* Vector1, struct AGO_V4D_* Vector2, struct AGO_V4D_* Vector3, struct AGO_V4D_* Vector4, void* pMaterial1, void* pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_* pLaunchingCharacter, unsigned int ParticleNumber);
void AGO2_vDestroyAllParts(void);
void AGO2_vDisplayAllParts(struct GLD_tdstViewportAttributes_* _p_stViewport);
extern void AGO2_vDisplayWall(struct GLD_tdstViewportAttributes_* p_stViewport, struct AGO2_WallExplosion_* p);
void AGO2_vFirstInitAndRegisterAGO2Types(void);
void AGO2_vProcessAllParts(void);
void AGO2_vTestExploseWall(void);
void AGO2_vTestWall(void);
void DisplayIcePic(struct AGO2_Part_* p, float radius, float smallRadius, struct MTH3D_tdstVector_* Temp1, struct MTH3D_tdstVector_* Temp2, struct MTH3D_tdstVector_* Temp3);
extern void GLI_vDisplaySerialBees(struct GLD_tdstViewportAttributes_* pViewport, struct AGO2_BeeParticle_* _pParticleArray_, int NumberOfParticles, void* pMaterial, void* pMaterial2, float sx, float sy);
extern void GLI_vDisplaySerialFlow(struct GLD_tdstViewportAttributes_ *pViewport, struct AGO2_RainParticle_ *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy);
extern void GLI_vDisplaySerialFlowBlured(struct GLD_tdstViewportAttributes_* param0, struct AGO2_FlowParticle_* pParticleArray, int NumberOfParticles, void* pMaterial, float sx, float sy);
extern void GLI_vDisplaySerialLeaves(struct GLD_tdstViewportAttributes_* pViewport, struct AGO2_LeavesParticle_* pParticleArray, int NumberOfParticles, void* pMaterial, float sx, float sy);
extern void GLI_vDisplaySerialParticleRain(struct GLD_tdstViewportAttributes_* param0, struct AGO2_RainParticle_* pParticleArray, int NumberOfParticles, void* pMaterial, float sx, float sy);
extern void GLI_vDrawWorldQuadWithUVsOpt(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, float xU0, float xV0, float xU1, float xV1, struct GLI_tdstMaterial_ *hMaterial);
extern int GLI_vDrawWorldSpriteWithUVsOpt(struct MTH3D_tdstVector_* param0, struct GLI_tdstMaterial_* hVisualMaterial, float SizeX, float SizeY, float U1, float V1, float U2, float V2, struct GLD_tdstViewportAttributes_* _p_stViewport, unsigned int AnimTime);
void GLI_v_DisplayLightning(struct GLD_tdstViewportAttributes_ *pViewport, struct MTH3D_tdstVector_ *pDestination, struct MTH3D_tdstVector_ *pSource, struct GLI_tdstMaterial_ *hMaterial, float xSize);
void GLI_v_StartDrawingRain(struct GLD_tdstViewportAttributes_* p_stViewport);
void GLI_v_StopDrawingRain(struct GLD_tdstViewportAttributes_* p_stViewport);

struct AGO2_MiniStruct_Sprite_ {
    struct AGO_V4D_ Position;
    float xTransparency;
    float xSize[2];
    unsigned int AnimTime;
    unsigned int ulType;
};

struct AGO2_Types_ {
    unsigned char (*pCreationFunction)(unsigned int, struct AGO2_Part_*, struct AGO_V4D_*, struct AGO_V4D_*, struct AGO_V4D_*, struct AGO_V4D_*, struct AGO_V4D_*, struct AGO_V4D_*, void*, void*, float, float, float, float, struct HIE_tdstSuperObject_*, unsigned int);
    void (*pStartDisplayFunction)(struct GLD_tdstViewportAttributes_*);
    void (*pDisplayFunction)(struct AGO2_Part_*);
    void (*pEndDisplayFunction)(struct GLD_tdstViewportAttributes_*);
    void (*pProcessFunction)(struct AGO2_Part_*);
    void (*pTransparencyFunction)(struct AGO2_Part_*);
    void (*pSizingFunction)(struct AGO2_Part_*);
};

#endif
