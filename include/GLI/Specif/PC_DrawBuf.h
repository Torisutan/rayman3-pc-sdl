#ifndef __GLI_SPECIF_PC_DRAWBUF_H__
#define __GLI_SPECIF_PC_DRAWBUF_H__

#include "MTH/MTH_Real.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/GLI_Drivers.h"
#include "HDL.h"

typedef struct GLI_tdstElementBuffers_ {
    unsigned long ulLastCoefChangeCounter;
    unsigned long ulLightMapUVStage;
    struct GLI_tdstDriverBuffer_ *p_stVertexBuffer;
    void* p_vVertexCopy;
    struct GLI_tdstDriverBuffer_ *a5_p_stColorBuffer[5];
    unsigned long ulNbPoints;
    unsigned long ulVertexSize;
    unsigned long ulFVF;
    struct GLI_tdstDriverBuffer_ *p_stIndexBuffer;
    unsigned long ulFirstVertex;
    unsigned long ulFirstPoint;
    long lNotUsed;
    ACP_tdxIndex a_xIndex[1];
} GLI_tdstElementBuffers;

/* GLI_g_ucVertexBufferLockFlags */
#define GLI_C_ucBuffersWait  1  /* never set */
#define GLI_C_ucBuffersInUse 2

struct GEO_tdstGeometricObject_;

extern ACP_tdxHandleOfObject *GLI_g_d_hObjectsWithBuffers;
extern long GLI_g_lNbObjectsWithBuffers;
extern void **GLI_g_d_hRLIsOfObjectsWithBuffers;
extern unsigned char *GLI_g_d_ucObjectIsInTransition;
extern void *GLI_g_a2_p_vVertexCopies[2];
extern struct GLI_tdstDriverBuffer_ *GLI_g_a2_p_stObjectVertexBuffers[2];
extern struct GLI_tdstDriverBuffer_ *GLI_g_a5_a2_p_stColorBuffers[][2];
extern signed char GLI_g_cCurrentVertexBuffers;
extern long GLI_g_lNbObjectUVLayers;
extern MTH_tdxReal GLI_g_a_xLightMap[512];
extern unsigned char GLI_g_ucVertexBufferLockFlags;

long GLI_lReleaseElementBuffers(ACP_tdxHandleOfObject hObject, short xElement);
long GLI_lAddObjectToVertexBuffers(ACP_tdxHandleOfObject hObject, void *hRLI, void *pvTransition, long bKeepVertexCopy);
long GLI_lCreateObjectBuffers(ACP_tdxHandleOfObject hObject, void *hRLI);
void GLI_DRV_vFreeVertexBuffersForElementsInObject(ACP_tdxHandleOfObject hObject, long lDrawMask);
void GLI_vApplyChangesToObjectVertices(ACP_tdxHandleOfObject hObject, ACP_tdxBool bWithNormals);
void GLI_vApplySinusEffect(struct GEO_tdstGeometricObject_ *p_stObj);
void GLI_vReleaseBuffer(struct GLI_tdstDriverBuffer_ *p_stVertexBuffer);

struct IPO_tdstInstanciatedPhysicalObject_;
void GLI_vResetVertexColorsForIPO(struct IPO_tdstInstanciatedPhysicalObject_ *p_stIPO);

struct MTH3D_tdstVector_;
struct GLI_tdstDriverBuffer_ *GLI_p_stCreatePointBuffer(long lNbVertices);
void GLI_vFillPointBuffer(struct GLI_tdstDriverBuffer_ *p_stVertexBuffer, struct MTH3D_tdstVector_ *d_stVertices, unsigned long ulNbVertices);
struct GLI_tdstDriverBuffer_ *GLI_p_stCreateFaceBuffer(long lNbFaces);
void GLI_vFillFaceBuffer(struct GLI_tdstDriverBuffer_ *p_stIndexBuffer, ACP_tdxIndex *d_xIndex, long lNbFaces);
long GLI_lCopyObjectBuffers(ACP_tdxHandleOfObject hDestObject, ACP_tdxHandleOfObject hObject);
long GLI_lReleaseShadowObjectBuffers(ACP_tdxHandleOfObject hObject);
void GLI_vFillObjectBuffers(ACP_tdxHandleOfObject hObject);
long GLI_lCreateShadowObjectBuffers(ACP_tdxHandleOfObject hObject);

extern unsigned long GLI_g_ulObjectFVF;
extern long GLI_g_lColorsHaveOwnStream;
extern long GLI_g_lNbColorBuffers;
extern unsigned long GLI_g_a2_ulMaxObjectVertices[2];
extern unsigned long GLI_g_ulNbObjectVertices;
extern long GLI_g_lNbObjectColors;
extern long GLI_g_lNbObjectFloats;
extern long GLI_g_lNbFloatsPerVertex;
extern unsigned long GLI_g_ulNumberOfVisualMaterials;

#endif
