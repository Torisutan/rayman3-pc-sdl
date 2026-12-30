#ifndef __AGO_AGO_H__
#define __AGO_AGO_H__

#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"

struct GLD_tdstViewportAttributes_;
struct GLI_tdstMaterial_;
struct IDirect3DSurface8;
struct MTH3D_tdstVector_;

/* AGO_vAddParticle: makes no particle, keeps the parameters for the next one */
#define AGO_C_ulExtraParameters 50

#define FLOAT_RANGED_RANDOM(x, y) ((x) + ((((float)rand()) * ((y) - (x))) * (1.0f / RAND_MAX)))

struct AGO_Part_ {
    unsigned int ulType;
    unsigned int AnimTime;
    float fCreationTime;
    float a3_fInitialPosition[4];
    float a3_fPosition[4];
    float a3_fDirection[4];
    float a3_fAdditionnalVector[4];
    struct GLI_tdstMaterial_ *AdditionnalMaterial;
    float fScale[2];
    float fAnimTimeScale;
    float a2_fScaleSpeed[2];
    float fShadeSpeed;
    union {
        float f_ZLimit;
        float fTimeLimit;
    } LimitParam;
    struct GLI_tdstMaterial_ *VisualMaterial;
    float Transparency;
    unsigned int CreationFrame;
    int pTempTexture;
    unsigned int Displayed;
    unsigned int Channel;
};

struct tdstFootStep_ {
    struct MTH4D_tdstVector_ Position;
    struct MTH4D_tdstVector_ Direction1;
    struct MTH4D_tdstVector_ Direction2;
    struct GLI_tdstMaterial_ *hVisualMaterial;
    float fAlpha;
};

struct AGO_Triangles_ {
    float c[3][3];
    float uv[3][2];
    struct GLI_tdstMaterial_ *VisualMaterial;
    unsigned int DelayTime;
    unsigned int type;
    float fTransparency;
    unsigned int CreationTime;
};

struct AGO_Gauge_ {
    float Coords[4];
    struct GLI_tdstMaterial_ *EmptyMaterial;
    struct GLI_tdstMaterial_ *FullMaterial;
    float Position;
    int Transparency;
    unsigned char DestinationViewport;
};

struct AGO_Icone_ {
    float Coords[4];
    float fZ;
    struct GLI_tdstMaterial_ *Material;
    int Transparency;
    unsigned char DestinationViewport;
    float UVs[2][2];
};

struct AGO_Bitmap_ {
    float a_fCoords[4];
    unsigned long ulWidth;
    unsigned long ulHeight;
    struct IDirect3DSurface8 *p_stBitmapSurface;
    unsigned char ucDestinationViewport;
};

#define LUM_C_MaxNumberOfLums 150

/* a viewport that is none: what is drawn once over the whole screen */
#define AGO_C_ucWholeScreen 0xFF

extern struct GLI_tdstMaterial_* LNK_g_a3_hVisualMaterial[3];
extern unsigned char g_bInGameMenu;
extern unsigned int AGO_G_CurrentVU1Frame;
extern float AGO_G_fCurrentTime;
extern float AGO_G_fCurrentTime_Saved;
extern signed char AGO_bPrevAGOWasExtraParam;
extern float AGO_gExtraFloatParameter;
extern struct GLI_tdstMaterial_ *AGO_gExtraMaterial;
extern float AGO_gExtraParameter1[3];
extern float AGO_gExtraParameter2[3];
extern struct GLI_tdstMaterial_ *AGO_g_BigRainMaterial;
extern unsigned int AGO_g_CurrentFrame;
extern unsigned int AGO_g_CurrentFrame_Saved;
extern signed char AGO_g_MainCharacterPreviousPositionIsValid;
extern unsigned int AGO_g_NbFootSteps;
extern int AGO_g_OddFrame;
extern unsigned int AGO_g_PreviousCurrentFrame;
extern unsigned int AGO_g_PreviousCurrentFrame_Saved;
extern struct GLI_tdstMaterial_ *AGO_g_WaterLightMaterial;
extern int AGO_g_b_DisplayingAGOs;
extern int AGO_g_iIndexOfClippedSprite;
extern struct GLI_tdstMaterial_ *AGO_g_pCurrentMaterial;
extern struct MTH3D_tdstVector_ AGO_g_stMainCharacterCurrentPosition;
extern struct MTH3D_tdstVector_ AGO_g_stMainCharacterFinalPosition;
extern struct MTH3D_tdstVector_ AGO_g_stMainCharacterPreviousPosition;
extern int GLI_g_AnimatedTextureToUse;
extern unsigned int GLI_g_DontRefreshAnimated;
extern int HasAGO2BeenInit;
extern char LUM_g_LumActivity[LUM_C_MaxNumberOfLums];
extern float LUM_g_LumPositions[LUM_C_MaxNumberOfLums][4];
extern unsigned int LUM_g_NumberOfActiveLums;
extern unsigned int LUM_g_NumberOfLums;
extern float LUM_g_fSquaredDistance;
extern struct GLI_tdstMaterial_ *LUM_g_pMaterial;
extern unsigned int SCT_g_DrawingMirrored;
extern float g_AGO_AnimTimeLag;
extern int g_AGO_MustReinitStaticVars;
extern unsigned int g_AGO_NbEngineFramesSinceStart;
extern struct GLI_tdstMaterial_ *g_AGO_PloufMaterial;
extern float g_BaseTimeForParticleAnimation;
extern signed char g_DoSmallPlouf;
extern unsigned int g_NbAGO_Triangles;
extern int g_NumberOfZeldaAgos;
extern float g_a3f_WindDirection[3];
extern signed char g_bForceWhiteFog;
extern unsigned char g_bHasTextureAnimationFinished;
extern unsigned char g_bOneShotAnim;
extern unsigned char g_bTakeCareOfAnimationCoordination;
extern unsigned char g_bUsingMapMondeAGOs;
extern float g_fNextPlouf;
extern struct GLI_tdstMaterial_ *g_pHeatSFXMaterial;
extern unsigned char g_ucCurrentViewport;
extern unsigned int g_ulNumberOfAgos;
extern float gs_fCoefOfMultiplicationForAnimatedTexture;

extern void AGO3_DisplayDigitalScore(struct GLD_tdstViewportAttributes_* p_stVpt);
void AGO3_vAddPart(unsigned int PartNumber, struct MTH3D_tdstVector_* pPosition, struct MTH3D_tdstVector_* pDirection, struct GLI_tdstMaterial_* pMat1, float fParam1, struct MTH3D_tdstVector_* V1, struct MTH3D_tdstVector_* V2, struct MTH3D_tdstVector_* V3, float fParam2);
extern void AGO3_vBurryDiedParts(void);
extern void AGO3_vDisplayAll(struct GLD_tdstViewportAttributes_* p_stViewport);
extern void AGO3_vInit(void);
void AGO3_vRemoveAllParts(void);
extern void AGO3_vProcessAll(void);
void AGO_Define_OrthogonalVectors(struct MTH3D_tdstVector_* p_stDirection, struct MTH3D_tdstVector_* p_stV1, struct MTH3D_tdstVector_* p_stV2);
void AGO_Define_OrthogonalVectorsV1Flat(struct MTH3D_tdstVector_* p_stDirection, struct MTH3D_tdstVector_* p_stV1, struct MTH3D_tdstVector_* p_stV2);
void AGO_fn_vDisplayBitmaps(struct GLD_tdstViewportAttributes_* p_stVpt);
int AGO_ulGetElderOne(void);
void AGO_vAddParticleContd(unsigned int PartType, struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void AGO_vClearCop0Register24(void);
void AGO_vClearUnwanted110AGOsForDemos(void);
void AGO_vCreateFootStep(float* Pos, float* Direction, struct MTH4D_tdstVector_ stNormal, void* hVisualMaterial);
struct AGO_Part_ *AGO_vCreatePart(unsigned long parm_ulType, struct MTH3D_tdstVector_ *pPosition, struct MTH3D_tdstVector_ *pDirection, MTH_tdxReal TimeLimit, MTH_tdxReal fScaleX, MTH_tdxReal fScaleY, void *pVisualMaterial);
void AGO_vCreateTriangle(float* c1, float* c2, float* c3, void* VisualMat, float U1, float V1, float U2, float V2, float U3, float V3, float DelayTime, unsigned int Parameter);
void AGO_vDestroyAllParts(void);
void AGO_vDisplayIcones(struct GLD_tdstViewportAttributes_* p_stVpt);
void AGO_vDisplayPart(unsigned int ulPartNumber, struct GLD_tdstViewportAttributes_* _p_stViewport);
void AGO_vDisplayTriangles(struct GLD_tdstViewportAttributes_* p_stVpt);
void AGO_vProcessAllPartsREAL(struct GLD_tdstViewportAttributes_* _p_stViewport);
void AGO_vReDisplayAllParts(struct GLD_tdstViewportAttributes_* _p_stViewport);
void AGO_vReDisplayAllPartsREAL(struct GLD_tdstViewportAttributes_* _p_stViewport);
void AGO_vSetGauge(int NumeroVp, int NumeroGauge, float* V1, float* V2, float xNiveau, float xTransparency, void* hVisualMaterial1, void* hVisualMaterial2);
void AGO_vSetIcon(int NumeroVp, int Num, float* V1, float* V2, float xTransparency, void* Mat);
void AddIcone(MTH_tdxReal *V1, MTH_tdxReal *V2, MTH_tdxReal Num, void *Mat);
void AddIconeWithUVs(MTH_tdxReal *V1, MTH_tdxReal *V2, MTH_tdxReal Num, void *Mat, MTH_tdxReal *UV1, MTH_tdxReal *UV2);
extern void ChangeClippingMode(void);
void CreateType104AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType1202AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType1203AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType1204AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType13AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType15AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, MTH_tdxReal parameter);
void CreateType17AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType18AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType21AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType22AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType24AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType25AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType28AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType35AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType3AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType52AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType5AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType60AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType62AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType65AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType67AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType6AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType72AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void CreateType83AGO(struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stDirection, void *hVisualMaterial, MTH_tdxReal parameter);
void CreateType8AGO(struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
extern void GLI_fn_vBlitSurfaceForBlitInBackBuffer(struct IDirect3DSurface8 *p_stSurface, long lWidth, long lHeight, long lX0, long lY0, long lX1, long lY1, long lFlags);
extern void GLI_fn_vFreeSurfaceForBlit(struct IDirect3DSurface8 **pp_stSurface);
extern void GLI_vDesinitBigBossLifeBars(void);
extern void GLI_vDesinitLifeBars(void);
extern void GLI_vDisplayBigBossLifeBars(void);
extern void GLI_vDisplayLifeBars(void);
extern void GLI_vDraw2DSpriteWithPercent(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xTop, float xRight, float xBottom, struct GLI_tdstMaterial_ *hMaterial);
extern void GLI_vDrawWorldSemiLookatSprite(struct MTH3D_tdstVector_* p_stPos1, struct MTH3D_tdstVector_* p_stPos2, struct GLI_tdstMaterial_* hMaterial, float SizeX, struct GLD_tdstViewportAttributes_* p_stVpt, float AnimTime, long bMode, float fAlpha1, float fAlpha2);
extern long GLI_vDrawWorldSpriteOpt(struct MTH3D_tdstVector_* pPosition, struct GLI_tdstMaterial_* pMaterial, float SizeX, float SizeY, struct GLD_tdstViewportAttributes_* p_stViewport, unsigned long AnimTime);
extern int GLI_vDrawWorldSpriteWithUVAnimation(struct GLI_tdstMaterial_* hMaterial, struct MTH3D_tdstVector_* p_stPos, float SizeX, float SizeY, float AnimTime);
extern void GLI_vEndNewSprite(void);
extern void GLI_vPrepareDisplayingAGOs(struct GLD_tdstViewportAttributes_* p_stViewport);
extern void GLI_vProcessFilters(void);
extern void GLI_vRemoveLights(void);
extern void GLI_v_DisplayTobies(struct GLD_tdstViewportAttributes_* p_stViewport);
extern long GLI_xRefreshAnimatedTextureIfNeeded(struct GLI_tdstMaterial_* hMaterial);
unsigned int LUM_TestPosition(float* pPosition);
extern void PS2GL_SetDestinationFrame(unsigned int ulFrame);
extern void ProcessOldMovieEffect(void);
void GLI_vEndWorldSprites(void);

void AGO_fn_vSetBitmap(int NumeroVp, int Num, MTH_tdxReal *V1, MTH_tdxReal *V2, struct IDirect3DSurface8 *p_stSurface, unsigned long ulWidth, unsigned long ulHeight);

unsigned int AGO3_dwGetLastHandle(void);

void AGO3_DisplayTransitionMessage(struct GLD_tdstViewportAttributes_ *hVp);

#endif
