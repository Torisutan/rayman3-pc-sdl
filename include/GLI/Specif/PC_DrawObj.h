#ifndef __GLI_SPECIF_PC_DRAWOBJ_H__
#define __GLI_SPECIF_PC_DRAWOBJ_H__

#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/GLI_Drivers.h"
#include "HDL.h"
#include "MTH/MTH3d.h"

struct GEO_tdstColor_;
struct GEO_tdstElementIndexedTriangles_;
struct GEO_tdstGeometricObject_;
struct GEO_tdstIndexedSprite_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstDrawMatrix_;
struct GLI_tdstMaterial_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;

#define GLI_C_ulNbDelayedSprites 1024
#define GLI_C_ulNbSpriteVertices 4000    /* of the dynamic buffer */

/* leaves the function if it cannot; the user of the macros includes PC_DeviceState.h */
#define GLI_M_vLockSpriteVertices(_lNb) \
    if (((GLI_g_ulNextSpriteVertex + (_lNb)) & ~3) <= GLI_C_ulNbSpriteVertices) \
    { \
        if ((GLI_g_d_stSpriteVertices = GLI_g_p_stDriver->p_vLockBuffer(GLI_g_p_stDynamicVertexBuffer, 0, 0, GLI_E_LockNoOverwrite)) == NULL) \
        { \
            GLI_g_d_stSpriteVertices = NULL; \
            return; \
        } \
    } \
    else \
    { \
        GLI_g_lCurrentVertexBuffer = 1 - GLI_g_lCurrentVertexBuffer; \
        if ((GLI_g_d_stSpriteVertices = GLI_g_p_stDriver->p_vLockBuffer(GLI_g_p_stDynamicVertexBuffer, 0, 0, GLI_E_LockDiscard)) == NULL) \
        { \
            GLI_g_d_stSpriteVertices = NULL; \
            return; \
        } \
        GLI_g_ulNextSpriteVertex = 0; \
        GLI_g_ulFirstSpriteVertex = 0; \
    }

#define GLI_M_vResetTextureTransform() \
    if (GLI_g_bTextureTransformIsOff) \
    { \
        if (GLI_g_a_stTextureStages[0].xTextureTransformFlags != 0.0f) \
        { \
            GLI_g_p_stDriver->vSetStageState(0, GLI_E_StageTextureTransformFlags, GLI_E_TextureTransformDisable); \
            GLI_g_a_stTextureStages[0].xTextureTransformFlags = 0.0f; \
        } \
        GLI_g_bTextureTransformIsOff = FALSE; \
    }

/* cType of a delayed sprite */
#define GLI_C_cSpriteLookat   0
#define GLI_C_cSpritePlanar   1
#define GLI_C_cSpriteOriented 2
#define GLI_C_cSpriteQuad     3

typedef struct GLI_tdstSpriteToDraw_ {
    signed char cType;  /* GLI_C_cSprite... */
    ACP_tdxHandleOfMaterial hMaterial;
    struct MTH3D_tdstVector_ stCenter;
    union {
        struct {
            MTH_tdxReal xSizeX;
            MTH_tdxReal xSizeY;
            struct MTH3D_tdstVector_ stAxisX;
            struct MTH3D_tdstVector_ stAxisZ;
        } stSize;
        struct MTH3D_tdstVector_ a3_stCorner[3];
    } u;
    long  lColor;
} GLI_tdstSpriteToDraw;

struct GLI_tdstDrawMatrix_
{
	float a4_a4_f[4][4];
};

extern GLI_tdstSpriteVertex *GLI_g_d_stSpriteVertices;
extern unsigned long GLI_g_ulNbQuadVertices;
extern struct GLI_tdstDriverBuffer_ *GLI_g_p_stQuadVertexBuffer;
extern struct GLI_tdstDriverBuffer_ *GLI_g_p_stQuadIndexBuffer;

void GLI_vLockSpriteVertices(unsigned long ulNbVertices);
void GLI_vResetDelayedSprites(void);
void GLI_vCreateDynamicBuffers(void);
void GLI_vReleaseDynamicBuffers(void);
void GLI_vDrawSpriteOfObject(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, struct GEO_tdstIndexedSprite_ *p_stSprite, struct GLI_tdstDrawMatrix_ *p_stMatrix);
void GLI_vDrawWorldTwoTrianglesWithUVs(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, MTH_tdxReal xU0, MTH_tdxReal xV0, MTH_tdxReal xU1, MTH_tdxReal xV1, struct MTH3D_tdstVector_ *p_stD, struct MTH3D_tdstVector_ *p_stE, struct MTH3D_tdstVector_ *p_stF, MTH_tdxReal xU2, MTH_tdxReal xV2, MTH_tdxReal xU3, MTH_tdxReal xV3, ACP_tdxHandleOfMaterial hMaterial);
void GLI_vEnableDepthTest(void);
void GLI_vDisableDepthTest(void);
long GLI_vDrawWorldSpriteColor(struct MTH3D_tdstVector_ *p_stCenter, ACP_tdxHandleOfMaterial hMaterial, MTH_tdxReal xSizeX, MTH_tdxReal xSizeY, void *p_vViewport, unsigned long ulDepth, long lColor);
long GLI_vDrawWorldOrthoPlanarSpriteColor(struct MTH3D_tdstVector_ *p_stCenter, ACP_tdxHandleOfMaterial hMaterial, MTH_tdxReal xSizeX, MTH_tdxReal xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulDepth, struct MTH3D_tdstVector_ *p_stAxisX, struct MTH3D_tdstVector_ *p_stAxisZ, unsigned long ulColor);
void GLI_vDrawWorldOrthoPlanarOrientedSprite(struct MTH3D_tdstVector_ *p_stCenter, ACP_tdxHandleOfMaterial hMaterial, MTH_tdxReal xSizeX, MTH_tdxReal xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stAxisX, struct MTH3D_tdstVector_ *p_stAxisZ, MTH_tdxReal xAngle);
void GLI_vDrawWorldSemiLookatSpriteWithUVs(struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, ACP_tdxHandleOfMaterial hMaterial, MTH_tdxReal xSize, struct GLD_tdstViewportAttributes_ *p_stVpt, MTH_tdxReal xU0, MTH_tdxReal xV0, MTH_tdxReal xU1, MTH_tdxReal xV1);
void GLI_vDrawWorldQuadWithUVsAndAlpha(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, MTH_tdxReal xU0, MTH_tdxReal xV0, MTH_tdxReal xU1, MTH_tdxReal xV1, MTH_tdxReal xAlphaA, MTH_tdxReal xAlphaB, MTH_tdxReal xAlphaC, MTH_tdxReal xAlphaD, ACP_tdxHandleOfMaterial hMaterial);
void GLI_vDrawWorldQuadWithUVsAndFade(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, MTH_tdxReal xU0, MTH_tdxReal xV0, MTH_tdxReal xU1, MTH_tdxReal xV1, ACP_tdxHandleOfMaterial hMaterial, MTH_tdxReal xAlpha, MTH_tdxReal xFade);
void GLI_vDrawScreenQuadWithUVs(float (*d_a4_xCorner)[4], float (*d_a2_xUV)[2]);
void GLI_vAddLifeBars(float PosRightX, float PosBottomY, float CirclePerCent, float CurrentLife, float MaxLife, float CenterIcon, struct GLI_tdstMaterial_ *pMat, float fAlpha);
void GLI_vAddBigBossLifeBars(float PosRightX, float PosBottomY, float CurrentLife, float MaxLife, float CenterIcon, struct GLI_tdstMaterial_ *pMat, float fAlpha);
void GLI_vDrawCinemascopeBands(struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulTopInPercent, unsigned long ulHeightInPercent);
void GLI_vBeginFade(BOOL bInvert, struct GEO_tdstColor_ *p_stColor, MTH_tdxReal xDepth);
void GLI_vDrawFade(struct GLD_tdstViewportAttributes_ *p_stVpt);
void GLI_vReleaseColorBuffers(void);
unsigned long GLI_ulComputeNbVerticesOfElement(struct GEO_tdstElementIndexedTriangles_ *p_stElement);
long GLI_lHasObjectOnlyTriangles(struct GEO_tdstGeometricObject_ *p_stObj);
void GLI_vCopyObjectVertexBuffers(void);
struct tdstFamilyList_;
void GLI_vAddObjectsOfFamilyToTable(tdxHandleToFamilyList hFamily, void *p_vNotUsed, ACP_tdxHandleOfObject *d_hObjects, void **d_pvTransitions, long *p_lNbObjects, long lMaxObjects);
void GLI_vAddObjectsOfHierarchyToTable(HIE_tdxHandleToSuperObject hSprObj, ACP_tdxHandleOfObject *d_hObjects, void **d_hRadiosities, void **d_pvTransitions, long *p_lNbObjects, long lMaxObjects);

void GLI_vDraw2DSpriteWithUVWithOptimization(struct GLD_tdstViewportAttributes_ *p_stVpt, MTH_tdxReal xLeft, MTH_tdxReal xRight, MTH_tdxReal xTop, MTH_tdxReal xBottom, MTH_tdxReal xU0, MTH_tdxReal xU1, MTH_tdxReal xV0, MTH_tdxReal xV1, ACP_tdxHandleOfMaterial hMaterial);

struct GLI_tdst2DUVValues_;
struct GLI_tdstDrawSpriteList_;
void GLI_vDeleteVertexShader(void);
void GLI_vDrawWorldTriangleWithUVs(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *a3_stPoint, struct GLI_tdst2DUVValues_ *a3_stUV, ACP_tdxHandleOfMaterial hMaterial);
void GLI_vDrawDelayedSprite(GLI_tdstSpriteToDraw *p_stSprite);
void GLI_vDrawSpriteList(struct GLI_tdstDrawSpriteList_ *p_stList);

long GLI_lCreateObjectVertexBuffers(ACP_tdxHandleOfObject *d_hObjects, void **d_hRadiosities, void **d_pvTransitions, long lNbObjects, void *pvTransition, long lDeformed);
extern ACP_tdxBool GLI_g_bLightingIsOff;
extern long GLI_g_lCurrentVertexBuffer;
extern struct GLI_tdstDriverBuffer_ *GLI_g_p_stDynamicVertexBuffer;
extern unsigned long GLI_g_ulNextSpriteVertex;
extern unsigned long GLI_g_ulFirstSpriteVertex;

typedef struct GLI_tdstScreenVertex_ {
    MTH_tdxReal xX;
    MTH_tdxReal xY;
    MTH_tdxReal xZ;
    MTH_tdxReal xRHW;
    unsigned long ulColor;
    MTH_tdxReal xU;
    MTH_tdxReal xV;
} GLI_tdstScreenVertex;
#define GLI_C_ulScreenVertexFormat (GLI_E_VertexScreenPosition | GLI_E_VertexColor | GLI_E_VertexTex1)

typedef struct LifeBarStruct_ {
    float PosRightX;
    float PosBottomY;
    float CirclePerCent;
    float CurrentLife;
    float MaxLife;
    float CenterIcon;
    struct GLI_tdstMaterial_ *pMat;
} LifeBarStruct;

typedef struct BigBossLifeBarStruct_ {
    float PosRightX;
    float PosBottomY;
    float CurrentLife;
    float MaxLife;
    float CenterIcon;
    struct GLI_tdstMaterial_ *pMat;
} BigBossLifeBarStruct;

#endif
