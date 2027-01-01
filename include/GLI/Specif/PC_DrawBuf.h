#ifndef __GLI_SPECIF_PC_DRAWBUF_H__
#define __GLI_SPECIF_PC_DRAWBUF_H__

#include "MTH/MTH_Real.h"
#include "GLI/Specif/GLI_Drivers.h"
#include "HDL.h"

typedef struct GLI_tdstElementBuffers_ {
    unsigned int ulLastCoefChangeCounter;
    unsigned int ulLightMapUVStage;
    struct GLI_tdstDriverBuffer_ *p_stVertexBuffer;
    void* p_vVertexCopy;
    struct GLI_tdstDriverBuffer_ *a5_p_stColorBuffer[5];
    unsigned int ulNbPoints;
    unsigned int ulVertexSize;
    unsigned int ulFVF;
    struct GLI_tdstDriverBuffer_ *p_stIndexBuffer;
    unsigned int ulFirstVertex;
    unsigned int ulFirstPoint;
    int lNotUsed;
    ACP_tdxIndex a_xIndex[1];
} GLI_tdstElementBuffers;

/* GLI_g_ucVertexBufferLockFlags */
#define GLI_C_ucBuffersWait  1  /* never set */
#define GLI_C_ucBuffersInUse 2

struct GEO_tdstGeometricObject_;

extern ACP_tdxHandleOfObject *GLI_g_d_hObjectsWithBuffers;
extern int GLI_g_lNbObjectsWithBuffers;
extern void **GLI_g_d_hRLIsOfObjectsWithBuffers;
extern unsigned char *GLI_g_d_ucObjectIsInTransition;
extern void *GLI_g_a2_p_vVertexCopies[2];
extern struct GLI_tdstDriverBuffer_ *GLI_g_a2_p_stObjectVertexBuffers[2];
extern struct GLI_tdstDriverBuffer_ *GLI_g_a5_a2_p_stColorBuffers[][2];
extern signed char GLI_g_cCurrentVertexBuffers;
extern int GLI_g_lNbObjectUVLayers;
extern MTH_tdxReal GLI_g_a_xLightMap[512];
extern unsigned char GLI_g_ucVertexBufferLockFlags;

int GLI_lReleaseElementBuffers(ACP_tdxHandleOfObject hObject, short xElement);
int GLI_lAddObjectToVertexBuffers(ACP_tdxHandleOfObject hObject, void *hRLI, void *pvTransition, int bKeepVertexCopy);
int GLI_lCreateObjectBuffers(ACP_tdxHandleOfObject hObject, void *hRLI);
void GLI_DRV_vFreeVertexBuffersForElementsInObject(ACP_tdxHandleOfObject hObject, int lDrawMask);
void GLI_vApplyChangesToObjectVertices(ACP_tdxHandleOfObject hObject, ACP_tdxBool bWithNormals);
void GLI_vApplySinusEffect(struct GEO_tdstGeometricObject_ *p_stObj);
void GLI_vReleaseBuffer(struct GLI_tdstDriverBuffer_ *p_stVertexBuffer);

struct IPO_tdstInstanciatedPhysicalObject_;
void GLI_vResetVertexColorsForIPO(struct IPO_tdstInstanciatedPhysicalObject_ *p_stIPO);

struct MTH3D_tdstVector_;
struct GLI_tdstDriverBuffer_ *GLI_p_stCreatePointBuffer(int lNbVertices);
void GLI_vFillPointBuffer(struct GLI_tdstDriverBuffer_ *p_stVertexBuffer, struct MTH3D_tdstVector_ *d_stVertices, unsigned int ulNbVertices);
struct GLI_tdstDriverBuffer_ *GLI_p_stCreateFaceBuffer(int lNbFaces);
void GLI_vFillFaceBuffer(struct GLI_tdstDriverBuffer_ *p_stIndexBuffer, ACP_tdxIndex *d_xIndex, int lNbFaces);
int GLI_lCopyObjectBuffers(ACP_tdxHandleOfObject hDestObject, ACP_tdxHandleOfObject hObject);
int GLI_lReleaseShadowObjectBuffers(ACP_tdxHandleOfObject hObject);
void GLI_vFillObjectBuffers(ACP_tdxHandleOfObject hObject);
int GLI_lCreateShadowObjectBuffers(ACP_tdxHandleOfObject hObject);

extern unsigned int GLI_g_ulObjectFVF;
extern int GLI_g_lColorsHaveOwnStream;
extern int GLI_g_lNbColorBuffers;
extern unsigned int GLI_g_a2_ulMaxObjectVertices[2];
extern unsigned int GLI_g_ulNbObjectVertices;
extern int GLI_g_lNbObjectColors;
extern int GLI_g_lNbObjectFloats;
extern int GLI_g_lNbFloatsPerVertex;
extern unsigned int GLI_g_ulNumberOfVisualMaterials;

#endif
