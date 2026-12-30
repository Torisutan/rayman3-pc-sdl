#ifndef __GLI_SPECIF_PC_DRAWBUF_H__
#define __GLI_SPECIF_PC_DRAWBUF_H__

#include "GLI/Specif/d3d8.h"
#include "HDL.h"

typedef struct GLI_tdstElementBuffers_ {
    unsigned long ulLastCoefChangeCounter;
    unsigned long ulLightMapUVStage;
    IDirect3DVertexBuffer8* p_stVertexBuffer;
    void* p_vVertexCopy;
    IDirect3DVertexBuffer8* a5_p_stColorBuffer[5];
    unsigned long ulNbPoints;
    unsigned long ulVertexSize;
    unsigned long ulFVF;
    IDirect3DIndexBuffer8* p_stIndexBuffer;
    unsigned long ulFirstVertex;
    unsigned long ulFirstPoint;
    long lNotUsed;
    short a_xIndex[1];
} GLI_tdstElementBuffers;

/* GLI_g_ucVertexBufferLockFlags */
#define GLI_C_ucBuffersWait  1  /* never set */
#define GLI_C_ucBuffersInUse 2

struct GEO_tdstGeometricObject_;

extern ACP_tdxHandleOfObject *GLI_g_d_hObjectsWithBuffers;
extern long GLI_g_lNbObjectsWithBuffers;
extern void **GLI_g_d_hRLIsOfObjectsWithBuffers;
extern unsigned char *GLI_g_d_ucObjectIsInTransition;
extern unsigned char *GLI_g_d_ucLastObjectIsInTransition;
extern long GLI_g_lNbLastObjectsWithBuffers;
extern ACP_tdxHandleOfObject *GLI_g_d_hLastObjectsWithBuffers;
extern void *GLI_g_a2_p_vVertexCopies[2];
extern IDirect3DVertexBuffer8 *GLI_g_a2_p_stObjectVertexBuffers[2];
extern IDirect3DVertexBuffer8 *GLI_g_a5_a2_p_stColorBuffers[][2];
extern signed char GLI_g_cCurrentVertexBuffers;
extern long GLI_g_lNbObjectUVLayers;
extern float GLI_g_a_xLightMap[512];
extern unsigned char GLI_g_ucVertexBufferLockFlags;

long GLI_lReleaseElementBuffers(ACP_tdxHandleOfObject hObject, short xElement);
long GLI_lAddObjectToVertexBuffers(ACP_tdxHandleOfObject hObject, void *hRLI, void *pvTransition, long bKeepVertexCopy);
long GLI_lCreateObjectBuffers(ACP_tdxHandleOfObject hObject, void *hRLI);
void GLI_DRV_vFreeVertexBuffersForElementsInObject(ACP_tdxHandleOfObject hObject, long lDrawMask);
void GLI_vApplyChangesToObjectVertices(ACP_tdxHandleOfObject hObject, unsigned char bWithNormals);
void GLI_vApplySinusEffect(struct GEO_tdstGeometricObject_ *p_stObj);
void GLI_vReleaseBuffer(IDirect3DVertexBuffer8 *p_stVertexBuffer);

struct IPO_tdstInstanciatedPhysicalObject_;
void GLI_vResetVertexColorsForIPO(struct IPO_tdstInstanciatedPhysicalObject_ *p_stIPO);

struct MTH3D_tdstVector_;
IDirect3DVertexBuffer8 *GLI_p_stCreatePointBuffer(long lNbVertices);
void GLI_vFillPointBuffer(IDirect3DVertexBuffer8 *p_stVertexBuffer, struct MTH3D_tdstVector_ *d_stVertices, unsigned long ulNbVertices);
IDirect3DIndexBuffer8 *GLI_p_stCreateFaceBuffer(long lNbFaces);
void GLI_vFillFaceBuffer(IDirect3DIndexBuffer8 *p_stIndexBuffer, short *d_xIndex, long lNbFaces);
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
