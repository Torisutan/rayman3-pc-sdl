#ifndef __GLI_SPECIF_PC_DRAWLIST_H__
#define __GLI_SPECIF_PC_DRAWLIST_H__

#include "HDL.h"
#include "acp_base.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/light.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/GLI_Drivers.h"

#define GLI_C_lNbDrawElementsPerBlock	1024
#define GLI_C_lNbDrawMatricesPerBlock	256
#define GLI_C_lNbDrawStatesPerBlock	256
#define GLI_C_lNbLightsPerDrawState	8

/* type of a drawn element that is none of the types in GEO */
#define GLI_C_lElementDelayedSprite	0x80

/* whose object is being drawn */
#define GLI_C_ucNoActor	0
#define GLI_C_ucActorOfLevel	1
#define GLI_C_ucActorOfFix	2

struct GLI_tdstLight_;
struct IPO_tdstInstanciatedPhysicalObject_;

typedef struct GLI_tdstDrawState_
{
    unsigned char ucNbLights;
    struct GLI_tdstLight_ *a8_p_stLight[GLI_C_lNbLightsPerDrawState];
    unsigned long ulAmbientColor;
    MTH_tdxReal xGlobalAlpha;
    long lDrawModeMask;
} GLI_tdstDrawState;

typedef struct GLI_tdstDrawElement_
{
    long lType;
    IPO_tdxHandleToInstanciatedPhysicalObject hIPO;
    void *p_vElement;
    struct GEO_tdstGeometricObject_ *p_stObj;
    struct GLI_tdstMatrix_ *p_stMatrix;
    struct MAT_tdstTransformation_ stMatrix;
    GLI_tdstDrawState *p_stState;
    struct tdstFogParams_ stFog;
    struct ISI_tdstColor_ *p_stRLI;
    long lCurrentDrawMask;
    long xSkinIndex;
    long hSkinMaterial;
    long lActorIsDrawn;
    struct GLI_tdstDrawElement_ *p_stNext;
    long lPriority;
} GLI_tdstDrawElement;

typedef struct GLI_tdstDrawSpriteList_
{
    struct GEO_tdstIndexedSprite_ *d_stSprite;
    ACP_tdxIndex xNbSprites;
    unsigned long ulNotUsed;
    struct GEO_tdstGeometricObject_ *p_stObj;
} GLI_tdstDrawSpriteList;

typedef struct GLI_tdstDrawElementBlock_
{
    GLI_tdstDrawElement a_stElement[GLI_C_lNbDrawElementsPerBlock];
    struct GLI_tdstDrawElementBlock_ *p_stNext;
} GLI_tdstDrawElementBlock;

typedef struct GLI_tdstDrawMatrixBlock_
{
    struct GLI_tdstMatrix_ a_stMatrix[GLI_C_lNbDrawMatricesPerBlock];
    struct GLI_tdstDrawMatrixBlock_ *p_stNext;
} GLI_tdstDrawMatrixBlock;

typedef struct GLI_tdstDrawStateBlock_
{
    GLI_tdstDrawState a_stState[GLI_C_lNbDrawStatesPerBlock];
    struct GLI_tdstDrawStateBlock_ *p_stNext;
} GLI_tdstDrawStateBlock;

typedef struct GLI_tdstDrawElementList_
{
    GLI_tdstDrawElementBlock stFirstBlock;
    GLI_tdstDrawElementBlock *p_stCurrentBlock;
    GLI_tdstDrawElement *p_stCurrent;
    long lNbBlocks;
    long lCurrentBlock;
    long lNbInBlock;
} GLI_tdstDrawElementList;

typedef struct GLI_tdstDrawMatrixList_
{
    GLI_tdstDrawMatrixBlock stFirstBlock;
    GLI_tdstDrawMatrixBlock *p_stCurrentBlock;
    struct GLI_tdstMatrix_ *p_stCurrent;
    long lNbBlocks;
    long lCurrentBlock;
    long lNbInBlock;
} GLI_tdstDrawMatrixList;

typedef struct GLI_tdstDrawStateList_
{
    GLI_tdstDrawStateBlock stFirstBlock;
    GLI_tdstDrawStateBlock *p_stCurrentBlock;
    GLI_tdstDrawState *p_stCurrent;
    long lNbBlocks;
    long lCurrentBlock;
    long lNbInBlock;
    long lFlags;
    long lNbLightsEnabled;
} GLI_tdstDrawStateList;

typedef struct GLI_tdstDrawList_
{
    GLI_tdstDrawElementList stElements;
    GLI_tdstDrawMatrixList stMatrices;
    GLI_tdstDrawStateList stStates;
    GLI_tdstDrawElement *p_stFirstSorted;
} GLI_tdstDrawList;

enum {
    GLI_C_lSortedDrawList = 0,
    GLI_C_lReflectionMaskDrawList = 1,
    GLI_C_lReflectionDrawList = 2,
    GLI_C_lNbDrawLists = 3
};

/* lFlags of a list of draw states */
#define GLI_C_lDrawStateIsKept      1   /* an element uses the current one, the next needs a new one */
#define GLI_C_lDrawStateIsApplied   2   /* the device has its lights */
#define GLI_DRAW_LIST (GLI_BIG_GLOBALS->p_stSortedDrawList)

#define GLI_M_ulColorOfBytes(_A, _R, _G, _B) \
    ((((((((unsigned long)(_A) << 8) | (unsigned char)(MTH_tdllInteger)(_R)) << 8) | (unsigned char)(MTH_tdllInteger)(_G)) << 8) | (unsigned char)(MTH_tdllInteger)(_B)))

#define GLI_M_vSetRenderState( _ulCurrent, _eState, _ulValue ) \
    if ((_ulCurrent) != (_ulValue)) \
    { \
        GLI_g_p_stDriver->vSetRenderState((_eState), (_ulValue)); \
        (_ulCurrent) = (_ulValue); \
    }

#define GLI_M_vSetTextureStageState( _ulCurrent, _ulStage, _eState, _ulValue ) \
    if ((_ulCurrent) != (_ulValue)) \
    { \
        GLI_g_p_stDriver->vSetStageState((_ulStage), (_eState), (_ulValue)); \
        (_ulCurrent) = (_ulValue); \
    }

typedef struct GLI_tdstSpriteVertex_ {
    struct MTH3D_tdstVector_ stPosition;
    unsigned long ulColor;
    MTH_tdxReal xU;
    MTH_tdxReal xV;
} GLI_tdstSpriteVertex;
#define GLI_C_ulSpriteVertexFormat (GLI_E_VertexPosition | GLI_E_VertexColor | GLI_E_VertexTex1)

struct GEO_tdstElementIndexedTriangles_;
struct GEO_tdstGeometricObject_;
struct GEO_tdstTripledIndex_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstCamera_;
struct GLI_tdstLight_;
struct ISI_tdstColor_;
struct MTH3D_tdstVector_;
struct MTH4D_tdstMatrix_;

extern struct GLI_tdstMatrix_ GLI_g_stIdentityMatrix;
extern IPO_tdxHandleToInstanciatedPhysicalObject GLI_g_hCurrentIPO;
extern struct ISI_tdstColor_ *GLI_g_p_stCurrentRLI;

void GLI_vDrawIndexedTriangles(struct GEO_tdstElementIndexedTriangles_ *p_stElement);
void GLI_vResetDrawLists(void);
void GLI_vDrawAurasOfCheapCharacters(struct GLD_tdstViewportAttributes_ *p_stVpt);
void GLI_vSetActorIsDrawn(unsigned char ucActor);
unsigned char GLI_ucGetActorIsDrawn(void);
void GLI_vSetViewMatrix(struct GLI_tdstCamera_ *p_stCam);
void GLI_xSetRLIForNextObjectToDraw(struct ISI_tdstColor_ *p_ListOfRLI, struct GEO_tdstGeometricObject_ *p_stObj);
void GLI_vSetLightMapForNextObjectToDraw(void *p_vCoordinates);
void GLI_xSendObjectToViewportWithLightsFlag(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, long lDrawModeMask, unsigned int ulSuperObjectFlag);
void GLI_xSendListToViewport(struct GLD_tdstViewportAttributes_ *p_stVpt);
void GLI_vBeginDrawState(void);
void GLI_vAddLightToDrawState(struct GLI_tdstLight_ *p_stLight);
void GLI_vSetAmbientColorOfDrawState(unsigned long ulColor);
void GLI_vSetScissors(struct GLD_tdstViewportAttributes_ *p_stVpt);
void GLI_vDrawShadowVolume(struct MTH4D_tdstMatrix_ *p_stMatrix, struct MTH3D_tdstVector_ *d_stPoints, unsigned long ulNbPoints, struct GEO_tdstTripledIndex_ *d_stFaces, unsigned long ulNbFaces);

void GLI_vApplyDrawState(void);

void GLI_vResetCurrentElement(void);
void GLI_vReleaseShadowVolumeBuffers(void);

void GLI_vAddElementToSortedDrawList(void *p_vElement, long lType, long lActorIsDrawn);
extern struct MAT_tdstTransformation_ GLI_g_stInvertedCameraMatrix;

#endif
