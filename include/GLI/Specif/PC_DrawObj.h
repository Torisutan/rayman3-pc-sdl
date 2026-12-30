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

typedef struct GLI_tdstSpriteToDraw_ {
    char  cType;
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

extern GLI_tdstSpriteVertex *DAT_007eb1ec;
extern unsigned long DAT_00637dbc;
extern IDirect3DVertexBuffer8 *DAT_00637dc0;
extern IDirect3DIndexBuffer8 *DAT_00637dc4;

void FUN_00472310(unsigned long ulNbVertices);
void GLI_vResetDelayedSprites(void);
void FUN_00472430(void);
void GLI_vReleaseDynamicBuffers(void);
void GLI_vDrawSpriteOfObject(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, struct GEO_tdstIndexedSprite_ *p_stSprite, struct GLI_tdstDrawMatrix_ *p_stMatrix);
void GLI_vDrawWorldTwoTrianglesWithUVs(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, float xU0, float xV0, float xU1, float xV1, struct MTH3D_tdstVector_ *p_stD, struct MTH3D_tdstVector_ *p_stE, struct MTH3D_tdstVector_ *p_stF, float xU2, float xV2, float xU3, float xV3, struct GLI_tdstMaterial_ *hMaterial);
void FUN_004782e0(float (*d_a4_xCorner)[4], float (*d_a2_xUV)[2]);
void GLI_vAddLifeBars(float PosRightX, float PosBottomY, float CirclePerCent, float CurrentLife, float MaxLife, float CenterIcon, struct GLI_tdstMaterial_ *pMat, float fAlpha);
void GLI_vAddBigBossLifeBars(float PosRightX, float PosBottomY, float CurrentLife, float MaxLife, float CenterIcon, struct GLI_tdstMaterial_ *pMat, float fAlpha);
void FUN_0047a6e0(struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulTopInPercent, unsigned long ulHeightInPercent);
void FUN_0047b550(BOOL bInvert, struct GEO_tdstColor_ *p_stColor, float xDepth);
void FUN_0047b600(struct GLD_tdstViewportAttributes_ *p_stVpt);
void FUN_00486710(void);
unsigned long FUN_00486810(struct GEO_tdstElementIndexedTriangles_ *p_stElement);
long FUN_004869f0(struct GEO_tdstGeometricObject_ *p_stObj);
void FUN_004870e0(void);
struct tdstFamilyList_;
void FUN_004fb380(struct tdstFamilyList_ *hFamily, void *p_vUnknown, ACP_tdxHandleOfObject *d_hObjects, void **d_pvUnknown, long *p_lNbObjects, long lMaxObjects);
void FUN_004fb410(struct HIE_tdstSuperObject_ *hSprObj, ACP_tdxHandleOfObject *d_hObjects, void **d_hRadiosities, void **d_pvUnknown, long *p_lNbObjects, long lMaxObjects);

void GLI_vDraw2DSpriteWithUVWithOptimization(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xRight, float xTop, float xBottom, float xU0, float xU1, float xV0, float xV1, struct GLI_tdstMaterial_ *hMaterial);

struct GLI_tdst2DUVValues_;
struct GLI_tdstDrawSpriteList_;
void FUN_004867e0(void);
void FUN_00472ba0(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *a3_stPoint, struct GLI_tdst2DUVValues_ *a3_stUV, struct GLI_tdstMaterial_ *hMaterial);
void GLI_vDrawDelayedSprite(GLI_tdstSpriteToDraw *p_stSprite);
void GLI_vDrawSpriteList(struct GLI_tdstDrawSpriteList_ *p_stList);

long FUN_00486a30(struct GEO_tdstGeometricObject_ **d_hObjects, void **d_hRadiosities, void **d_pvUnknown, long lNbObjects, void *pvUnknown, long lUnknown);
extern unsigned char GLI_g_bLightingIsOff;
extern long GLI_g_lCurrentVertexBuffer;
extern IDirect3DVertexBuffer8 * GLI_g_p_stDynamicVertexBuffer;
extern unsigned long DAT_007eb1f0;
extern unsigned long DAT_005f5dec;

#endif
