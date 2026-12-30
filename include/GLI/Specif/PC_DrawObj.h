#ifndef __GLI_SPECIF_PC_DRAWOBJ_H__
#define __GLI_SPECIF_PC_DRAWOBJ_H__

#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/d3d8.h"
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

/* cType of a delayed sprite */
#define GLI_C_cSpriteLookat   0
#define GLI_C_cSpritePlanar   1
#define GLI_C_cSpriteOriented 2
#define GLI_C_cSpriteQuad     3

typedef struct GLI_tdstSpriteToDraw_ {
    signed char cType;  /* GLI_C_cSprite... */
    struct GLI_tdstMaterial_ *hMaterial;
    struct MTH3D_tdstVector_ stCenter;
    union {
        struct {
            float xSizeX;
            float xSizeY;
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
extern IDirect3DVertexBuffer8 *GLI_g_p_stQuadVertexBuffer;
extern IDirect3DIndexBuffer8 *GLI_g_p_stQuadIndexBuffer;

void GLI_vLockSpriteVertices(unsigned long ulNbVertices);
void GLI_vResetDelayedSprites(void);
void GLI_vCreateDynamicBuffers(void);
void GLI_vReleaseDynamicBuffers(void);
void GLI_vDrawSpriteOfObject(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, struct GEO_tdstIndexedSprite_ *p_stSprite, struct GLI_tdstDrawMatrix_ *p_stMatrix);
void GLI_vDrawWorldTwoTrianglesWithUVs(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, float xU0, float xV0, float xU1, float xV1, struct MTH3D_tdstVector_ *p_stD, struct MTH3D_tdstVector_ *p_stE, struct MTH3D_tdstVector_ *p_stF, float xU2, float xV2, float xU3, float xV3, struct GLI_tdstMaterial_ *hMaterial);
void GLI_vEnableDepthTest(void);
void GLI_vDisableDepthTest(void);
long GLI_vDrawWorldSpriteColor(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, void *p_vViewport, unsigned long ulDepth, long lColor);
long GLI_vDrawWorldOrthoPlanarSpriteColor(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulDepth, struct MTH3D_tdstVector_ *p_stAxisX, struct MTH3D_tdstVector_ *p_stAxisZ, unsigned long ulColor);
void GLI_vDrawWorldOrthoPlanarOrientedSprite(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stAxisX, struct MTH3D_tdstVector_ *p_stAxisZ, float xAngle);
void GLI_vDrawWorldSemiLookatSpriteWithUVs(struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct GLI_tdstMaterial_ *hMaterial, float xSize, struct GLD_tdstViewportAttributes_ *p_stVpt, float xU0, float xV0, float xU1, float xV1);
void GLI_vDrawWorldQuadWithUVsAndAlpha(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, float xU0, float xV0, float xU1, float xV1, float xAlphaA, float xAlphaB, float xAlphaC, float xAlphaD, struct GLI_tdstMaterial_ *hMaterial);
void GLI_vDrawWorldQuadWithUVsAndFade(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, float xU0, float xV0, float xU1, float xV1, struct GLI_tdstMaterial_ *hMaterial, float xAlpha, float xFade);
void GLI_vDrawScreenQuadWithUVs(float (*d_a4_xCorner)[4], float (*d_a2_xUV)[2]);
void GLI_vAddLifeBars(float PosRightX, float PosBottomY, float CirclePerCent, float CurrentLife, float MaxLife, float CenterIcon, struct GLI_tdstMaterial_ *pMat, float fAlpha);
void GLI_vAddBigBossLifeBars(float PosRightX, float PosBottomY, float CurrentLife, float MaxLife, float CenterIcon, struct GLI_tdstMaterial_ *pMat, float fAlpha);
void GLI_vDrawCinemascopeBands(struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulTopInPercent, unsigned long ulHeightInPercent);
void GLI_vBeginFade(BOOL bInvert, struct GEO_tdstColor_ *p_stColor, float xDepth);
void GLI_vDrawFade(struct GLD_tdstViewportAttributes_ *p_stVpt);
void GLI_vReleaseColorBuffers(void);
unsigned long GLI_ulComputeNbVerticesOfElement(struct GEO_tdstElementIndexedTriangles_ *p_stElement);
long GLI_lHasObjectOnlyTriangles(struct GEO_tdstGeometricObject_ *p_stObj);
void GLI_vCopyObjectVertexBuffers(void);
struct tdstFamilyList_;
void GLI_vAddObjectsOfFamilyToTable(struct tdstFamilyList_ *hFamily, void *p_vNotUsed, ACP_tdxHandleOfObject *d_hObjects, void **d_pvTransitions, long *p_lNbObjects, long lMaxObjects);
void GLI_vAddObjectsOfHierarchyToTable(struct HIE_tdstSuperObject_ *hSprObj, ACP_tdxHandleOfObject *d_hObjects, void **d_hRadiosities, void **d_pvTransitions, long *p_lNbObjects, long lMaxObjects);

void GLI_vDraw2DSpriteWithUVWithOptimization(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xRight, float xTop, float xBottom, float xU0, float xU1, float xV0, float xV1, struct GLI_tdstMaterial_ *hMaterial);

struct GLI_tdst2DUVValues_;
struct GLI_tdstDrawSpriteList_;
void GLI_vDeleteVertexShader(void);
void GLI_vDrawWorldTriangleWithUVs(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *a3_stPoint, struct GLI_tdst2DUVValues_ *a3_stUV, struct GLI_tdstMaterial_ *hMaterial);
void GLI_vDrawDelayedSprite(GLI_tdstSpriteToDraw *p_stSprite);
void GLI_vDrawSpriteList(struct GLI_tdstDrawSpriteList_ *p_stList);

long GLI_lCreateObjectVertexBuffers(struct GEO_tdstGeometricObject_ **d_hObjects, void **d_hRadiosities, void **d_pvTransitions, long lNbObjects, void *pvTransition, long lDeformed);
extern unsigned char GLI_g_bLightingIsOff;
extern long GLI_g_lCurrentVertexBuffer;
extern IDirect3DVertexBuffer8 * GLI_g_p_stDynamicVertexBuffer;
extern unsigned long GLI_g_ulNextSpriteVertex;
extern unsigned long GLI_g_ulFirstSpriteVertex;

#endif
