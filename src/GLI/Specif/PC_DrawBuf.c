#include "GLI.h"
#include "AI.h"
#include "TXT.h"
#include "HMU.h"
#include "SPO.h"
#include <string.h>
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GEO.h"
#include "GLI/Specif/GLI_Drivers.h"
#include "GLI/Specif/PC_DrawBuf.h"
#include "GAM.h"
#include "MTH.h"
#include "GLI/Specif/PC_DeviceCaps.h"
#include "Erm/Specif/ErmBreak.h"

#include "ISI.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_HeatFx.h"
#include "GLI/Specif/PC_WaterEffect.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/PC_FireFx.h"
#include "GLI/Specif/PC_GrassFx.h"
#include "GLI/Specif/PC_WaterFx.h"


long GLI_lCreateElementBuffers(ACP_tdxHandleOfObject hObject, void *hRLI, short xElement, long lNbPoints, ACP_tdxBool bWithLightMap);
void GLI_vUpdateObjectVertices(ACP_tdxHandleOfObject hObject, ACP_tdxBool bWithNormals);

long GLI_lCreateEmptyElementBuffers(ACP_tdxHandleOfObject hObject, short xElement);

signed char GLI_g_cCurrentVertexBuffers = 0;
unsigned long GLI_g_ulVertexShader = 0;
ACP_tdxHandleOfObject *GLI_g_d_hObjectsWithBuffers = NULL;
long GLI_g_lNbObjectsWithBuffers = 0;
void **GLI_g_d_hRLIsOfObjectsWithBuffers = NULL;
unsigned long GLI_g_ulNumberOfVisualMaterials = 0;
unsigned char *GLI_g_d_ucObjectIsInTransition = NULL;
unsigned char GLI_g_ucVertexBufferLockFlags;
unsigned long GLI_g_ulObjectFVF;
long GLI_g_lColorsHaveOwnStream;
long GLI_g_lNbColorBuffers;
long GLI_g_lNbObjectUVLayers;
unsigned long GLI_g_a2_ulMaxObjectVertices[2];
unsigned long GLI_g_ulNbObjectVertices;
long GLI_g_lNbObjectColors;
long GLI_g_lNbObjectFloats;
long GLI_g_lNbFloatsPerVertex;
struct GLI_tdstDriverBuffer_ *GLI_g_a5_a2_p_stColorBuffers[5][2];
void *GLI_g_a2_p_vVertexCopies[2];
struct GLI_tdstDriverBuffer_ *GLI_g_a2_p_stObjectVertexBuffers[2];

long GLI_lAddElementToObjectVertexBuffers(ACP_tdxHandleOfObject hObject, void *hRLI, short xElement, void *pvTransition, long bKeepVertexCopy)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    unsigned long *d_ulColor = NULL;
    unsigned long *d_ulLightMapColor = NULL;
    MTH_tdxReal *d_xLightMapU = NULL;
    struct GLI_tdstElementBuffers_ *p_stBuffers;
    struct GLI_tdstDriverBuffer_ *p_stIndexBuffer;
    unsigned long *a5_p_ulColor[5];
    MTH_tdxReal *p_xVertex;
    ACP_tdxIndex *p_xIndex;
    ACP_tdxIndex *p_xBufferIndex;
    short *p_xPoint;
    short *p_xUV;
    short *p_xColor;
    ACP_tdxIndex xNbMax, xNbVertices;
    short i, j, k, l, xFace;
    long lNbVertices;
    long bFound;
    long lNbStages;

    if (!GLI_g_stCaps.ulMaxStreams)
        return 0;
    if (!GLI_lHasObjectOnlyTriangles(hObject))
        return 0;
    if (GLI_lIsHatchedMaterial(p_stElement->hVisualMaterial))
        return 0;
    if (p_stElement->p_xSpecialValue)
    {
        if (GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers])
            GLI_g_p_stDriver->vReleaseBuffer(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]);
        GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers] = NULL;
        HMU_fn_vFree(&GLI_g_a2_p_vVertexCopies[GLI_g_cCurrentVertexBuffers], 1);
        return 0;
    }
    if (p_stElement->hVisualMaterial->ulMultiTextureType == GLI_C_ulMultiTextureTypeNotDrawn)
        return 0;
    xNbMax = p_stElement->xNbOptimizedVertices == 0 ? (short)GLI_ulComputeNbVerticesOfElement(p_stElement) : p_stElement->xNbOptimizedVertices;
    if (p_stElement->xNbOptimizedVertices == 0)
        p_stIndexBuffer = GLI_g_p_stDriver->p_stCreateIndexBuffer(p_stElement->xNbFaces * 3 * sizeof(short), TRUE);
    else
        p_stIndexBuffer = GLI_g_p_stDriver->p_stCreateIndexBuffer((p_stElement->xNbListTriangles * 3 + p_stElement->xNbStripIndices) * sizeof(short), TRUE);
    if (p_stIndexBuffer == NULL)
    {
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
        return 0;
    }
    if (GLI_g_ulNbObjectVertices >= GLI_g_a2_ulMaxObjectVertices[GLI_g_cCurrentVertexBuffers])
    {
        GLI_g_cCurrentVertexBuffers++;
        GLI_g_lNbObjectFloats = 0;
        GLI_g_lNbObjectColors = 0;
        GLI_g_ulNbObjectVertices = 0;
    }
    if ((p_xVertex = GLI_g_p_stDriver->p_vLockBuffer(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers], 0, 0, GLI_E_LockDiscard)) == NULL)
    {
        GLI_vReleaseColorBuffers();
        GLI_g_p_stDriver->vReleaseBuffer(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]);
        GLI_g_p_stDriver->vReleaseBuffer(p_stIndexBuffer);
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
        return 0;
    }
    p_xVertex += GLI_g_lNbObjectFloats;
    if (GLI_g_lColorsHaveOwnStream)
    {
        for (i = 0; i < GLI_g_lNbColorBuffers; i++)
        {
            if ((a5_p_ulColor[i] = GLI_g_p_stDriver->p_vLockBuffer(GLI_g_a5_a2_p_stColorBuffers[i][GLI_g_cCurrentVertexBuffers], 0, 0, GLI_E_LockDiscard)) == NULL)
            {
                GLI_vReleaseColorBuffers();
                GLI_g_p_stDriver->vReleaseBuffer(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]);
                GLI_g_p_stDriver->vReleaseBuffer(p_stIndexBuffer);
                GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
                return 0;
            }
            a5_p_ulColor[i] += GLI_g_lNbObjectColors;
        }
    }
    if (fn_bLevelHasTransitionMemory() && pvTransition)
        GAM_fn_vSetEngineInTransitionMode();
    lNbVertices = xNbMax;
    p_stBuffers = (struct GLI_tdstElementBuffers_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstElementBuffers_) + (p_stElement->xNbUVStages + 1) * lNbVertices * sizeof(short), 1);
    if (fn_bLevelHasTransitionMemory() && pvTransition)
        GAM_fn_vSetEngineInLevelMode();
    if (p_stBuffers == NULL)
    {
        GLI_vReleaseColorBuffers();
        GLI_g_p_stDriver->vReleaseBuffer(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]);
        GLI_g_p_stDriver->vReleaseBuffer(p_stIndexBuffer);
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
        return 0;
    }
    p_stBuffers->ulFVF = GLI_g_ulObjectFVF;
    p_stBuffers->ulFirstVertex = GLI_g_ulNbObjectVertices;
    p_stBuffers->ulFirstPoint = GLI_g_ulNbObjectVertices;
    p_stBuffers->ulLastCoefChangeCounter = 2;
    p_stBuffers->p_stVertexBuffer = GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers];
    p_stBuffers->p_stIndexBuffer = p_stIndexBuffer;
    p_stBuffers->ulVertexSize = GLI_g_lNbFloatsPerVertex * sizeof(float);
    for (i = 0; i < GLI_g_lNbColorBuffers; i++)
    {
        if (GLI_g_lColorsHaveOwnStream)
            p_stBuffers->a5_p_stColorBuffer[i] = GLI_g_a5_a2_p_stColorBuffers[i][GLI_g_cCurrentVertexBuffers];
        else
            p_stBuffers->a5_p_stColorBuffer[i] = NULL;
    }
    for (i = (short)GLI_g_lNbColorBuffers; i < 5; i++)
        p_stBuffers->a5_p_stColorBuffer[i] = NULL;
    if ((p_xIndex = GLI_g_p_stDriver->p_vLockBuffer(p_stIndexBuffer, 0, 0, GLI_E_LockDiscard)) == NULL)
    {
        GLI_g_p_stDriver->vReleaseBuffer(p_stIndexBuffer);
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
        return 0;
    }
    p_xBufferIndex = p_stBuffers->a_xIndex;
    p_xPoint = (short *)p_stElement->d_stListOfFacesTripled;
    p_xUV = (short *)p_stElement->d_stListOfFacesTripledIndexUV;
    if (hRLI)
    {
        d_ulColor = (unsigned long *)HMU_fn_p_vMalloc(ISI_fn_xGetNbVertexRLI(hRLI) * sizeof(unsigned long), 1);
        p_xColor = (short *)ISI_fn_dGetVertexRLI(hRLI);
        d_xLightMapU = (float *)ISI_fn_dGetVertexRLILODLightMapU(hRLI, 0);
        if (p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Operator != GLI_C_ucOperatorTransparent
            && (!hObject->d_dfVertexTransparency || hObject->ucTransparencyIsDeformed || !hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulSetMaterialFunction]))
        {
            if (p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureBlend || p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureAdd || p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureLightMap)
            {
                d_ulLightMapColor = (unsigned long *)HMU_fn_p_vMalloc(ISI_fn_xGetNbVertexRLI(hRLI) * sizeof(unsigned long), 1);
                ISI_fn_vConvertSquaredColors(d_ulLightMapColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), NULL);
            }
            ISI_fn_vConvertColors(d_ulColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), NULL);
        }
        else
            ISI_fn_vConvertColors(d_ulColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), GLI_g_a_xLightMap);
    }
    p_stBuffers->ulNbPoints = lNbVertices;
    if (p_stElement->xNbOptimizedVertices == 0)
    {
        xNbVertices = 0;
        for (xFace = 0; xFace < p_stElement->xNbFaces * 3; xFace++)
        {
            bFound = 0;
            for (i = 0; i < xNbVertices; i++)
            {
                if (p_xBufferIndex[i * (p_stElement->xNbUVStages + 1)] == *p_xPoint)
                {
                    bFound = 1;
                    for (j = 0; j < p_stElement->xNbUVStages; j++)
                    {
                        if (p_xBufferIndex[i * (p_stElement->xNbUVStages + 1) + j + 1] != p_xUV[j * p_stElement->xNbFaces * 3])
                            bFound = 0;
                    }
                    if (bFound == 1)
                    {
                        *p_xIndex = i;
                        break;
                    }
                }
            }
            if (!bFound)
            {
                if (xNbVertices >= xNbMax)
                {
                    Erm_M_vBreak();
                }
                p_xBufferIndex[xNbVertices * (p_stElement->xNbUVStages + 1)] = *p_xPoint;
                *p_xIndex = xNbVertices;
                *(struct MTH3D_tdstVector_ *)p_xVertex = hObject->d_stListOfPoints[*p_xPoint];
                p_xVertex += 3;
                GLI_g_lNbObjectFloats += 3;
                *(struct MTH3D_tdstVector_ *)p_xVertex = hObject->d_stListOfPointsNormals[*p_xPoint];
                p_xVertex += 3;
                GLI_g_lNbObjectFloats += 3;
                if (hRLI && !GLI_g_lColorsHaveOwnStream)
                {
                    if (p_stElement->hVisualMaterial->ulMaterialType & GLI_C_lIsNotLightAlphaSensitive)
                        *(unsigned long *)p_xVertex = d_ulColor[*p_xPoint] | 0xFF000000;
                    else
                        *(unsigned long *)p_xVertex = d_ulColor[*p_xPoint];
                    p_xVertex++;
                    GLI_g_lNbObjectFloats++;
                }
                for (l = 0; l < p_stElement->xNbUVStages; l++)
                {
                    p_xBufferIndex[xNbVertices * (p_stElement->xNbUVStages + 1) + l + 1] = p_xUV[l * p_stElement->xNbFaces * 3];
                    *(struct ACP_tdst2DUVValues_ *)p_xVertex = p_stElement->d_stListOfElementUV[p_xUV[l * p_stElement->xNbFaces * 3]];
                    p_xVertex += 2;
                    GLI_g_lNbObjectFloats += 2;
                }
                for (l = 0; l < (long)p_stElement->hVisualMaterial->ulNbTextureStages; l++)
                {
                    if (GLI_g_lColorsHaveOwnStream && hRLI)
                    {
                        if ((p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureBlend || p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureAdd || p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureLightMap) && l < 2 && d_ulLightMapColor)
                        {
                            if (p_stElement->hVisualMaterial->ulMaterialType & GLI_C_lIsNotLightAlphaSensitive)
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint] | 0xFF000000;
                            else
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint];
                            if (hObject->d_dfVertexTransparency && hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction])
                                *a5_p_ulColor[l] = (*a5_p_ulColor[l] & 0xFFFFFF) | ((unsigned long)(long)(hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction][*p_xPoint] * 255.0f) << 24);
                        }
                        else
                        {
                            if (p_stElement->hVisualMaterial->ulMaterialType & GLI_C_lIsNotLightAlphaSensitive)
                                *a5_p_ulColor[l] = d_ulColor[*p_xPoint] | 0xFF000000;
                            else
                                *a5_p_ulColor[l] = d_ulColor[*p_xPoint];
                            if (hObject->d_dfVertexTransparency && hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction] && !hObject->ucTransparencyIsDeformed)
                                *a5_p_ulColor[l] = (*a5_p_ulColor[l] & 0xFFFFFF) | ((unsigned long)(long)(hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction][*p_xPoint] * 255.0f) << 24);
                        }
                        a5_p_ulColor[l]++;
                    }
                }
                if (hRLI)
                {
                    p_xVertex[0] = 0.5f;
                    p_xVertex[1] = d_xLightMapU[*p_xPoint];
                    p_xVertex += 2;
                    GLI_g_lNbObjectFloats += 2;
                    if (GLI_g_lColorsHaveOwnStream)
                    {
                        if ((p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureBlend || p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureAdd || p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureLightMap) && d_ulLightMapColor)
                        {
                            if (p_stElement->hVisualMaterial->ulMaterialType & GLI_C_lIsNotLightAlphaSensitive)
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint] | 0xFF000000;
                            else
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint];
                        }
                        else
                        {
                            if (p_stElement->hVisualMaterial->ulMaterialType & GLI_C_lIsNotLightAlphaSensitive)
                                *a5_p_ulColor[l] = d_ulColor[*p_xPoint] | 0xFF000000;
                            else
                                *a5_p_ulColor[l] = d_ulColor[*p_xPoint];
                        }
                        a5_p_ulColor[l]++;
                    }
                }
                if (!hRLI)
                    k = p_stElement->xNbUVStages;
                else
                    k = p_stElement->xNbUVStages + 1;
                for (; k < GLI_g_lNbObjectUVLayers; k++)
                {
                    p_xVertex += 2;
                    GLI_g_lNbObjectFloats += 2;
                }
                if (!hRLI)
                    l = (short)p_stElement->hVisualMaterial->ulNbTextureStages;
                else
                    l = (short)p_stElement->hVisualMaterial->ulNbTextureStages + 1;
                for (; l < GLI_g_lNbColorBuffers; l++)
                {
                    if (GLI_g_lColorsHaveOwnStream && hRLI)
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & GLI_C_lIsNotLightAlphaSensitive)
                            *a5_p_ulColor[l] = d_ulColor[*p_xPoint] | 0xFF000000;
                        else
                            *a5_p_ulColor[l] = d_ulColor[*p_xPoint];
                        if (hObject->d_dfVertexTransparency && !hObject->ucTransparencyIsDeformed && l < 4 && hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction])
                            *a5_p_ulColor[l] = (*a5_p_ulColor[l] & 0xFFFFFF) | ((unsigned long)(long)(hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction][*p_xPoint] * 255.0f) << 24);
                        a5_p_ulColor[l]++;
                    }
                }
                if (GLI_g_lColorsHaveOwnStream)
                    GLI_g_lNbObjectColors++;
                xNbVertices++;
                GLI_g_ulNbObjectVertices++;
            }
            p_xIndex++;
            p_xPoint++;
            p_xUV++;
        }
    }
    else
    {
        for (xFace = 0; xFace < p_stElement->xNbOptimizedVertices; xFace++)
        {
            p_xBufferIndex[xFace * (p_stElement->xNbUVStages + 1)] = p_stElement->a2_d_xOptimizedVertices[0][xFace];
            *(struct MTH3D_tdstVector_ *)p_xVertex = hObject->d_stListOfPoints[p_stElement->a2_d_xOptimizedVertices[0][xFace]];
            p_xVertex += 3;
            GLI_g_lNbObjectFloats += 3;
            *(struct MTH3D_tdstVector_ *)p_xVertex = hObject->d_stListOfPointsNormals[p_stElement->a2_d_xOptimizedVertices[0][xFace]];
            p_xVertex += 3;
            GLI_g_lNbObjectFloats += 3;
            if (hRLI && !GLI_g_lColorsHaveOwnStream)
            {
                if (p_stElement->hVisualMaterial->ulMaterialType & GLI_C_lIsNotLightAlphaSensitive)
                    *(unsigned long *)p_xVertex = d_ulColor[p_stElement->a2_d_xOptimizedVertices[0][xFace]] | 0xFF000000;
                else
                    *(unsigned long *)p_xVertex = d_ulColor[p_stElement->a2_d_xOptimizedVertices[0][xFace]];
                p_xVertex++;
                GLI_g_lNbObjectFloats++;
            }
            for (j = 0; j < p_stElement->xNbUVStages; j++)
            {
                p_xBufferIndex[xFace * (p_stElement->xNbUVStages + 1) + j + 1] = p_stElement->a2_d_xOptimizedVertices[1][xFace * p_stElement->xNbUVStages + j];
                *(struct ACP_tdst2DUVValues_ *)p_xVertex = p_stElement->d_stListOfElementUV[p_stElement->a2_d_xOptimizedVertices[1][xFace * p_stElement->xNbUVStages + j]];
                p_xVertex += 2;
                GLI_g_lNbObjectFloats += 2;
            }
            lNbStages = p_stElement->hVisualMaterial->ulNbTextureStages ? p_stElement->hVisualMaterial->ulNbTextureStages : 1;
            for (j = 0; j < lNbStages; j++)
            {
                if (GLI_g_lColorsHaveOwnStream && hRLI)
                {
                    if ((p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureBlend || p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureAdd || p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureLightMap) && j < 2 && d_ulLightMapColor)
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & GLI_C_lIsNotLightAlphaSensitive)
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xOptimizedVertices[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xOptimizedVertices[0][xFace]];
                        if (hObject->d_dfVertexTransparency && !hObject->ucTransparencyIsDeformed && hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction])
                            *a5_p_ulColor[j] = (*a5_p_ulColor[j] & 0xFFFFFF) | ((unsigned long)(long)(hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction][p_stElement->a2_d_xOptimizedVertices[0][xFace]] * 255.0f) << 24);
                    }
                    else
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & GLI_C_lIsNotLightAlphaSensitive)
                            *a5_p_ulColor[j] = d_ulColor[p_stElement->a2_d_xOptimizedVertices[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulColor[p_stElement->a2_d_xOptimizedVertices[0][xFace]];
                        if (hObject->d_dfVertexTransparency && !hObject->ucTransparencyIsDeformed && hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction])
                            *a5_p_ulColor[j] = (*a5_p_ulColor[j] & 0xFFFFFF) | ((unsigned long)(long)(hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction][p_stElement->a2_d_xOptimizedVertices[0][xFace]] * 255.0f) << 24);
                    }
                    a5_p_ulColor[j]++;
                }
            }
            if (hRLI)
            {
                p_xVertex[0] = 0.5f;
                p_xVertex[1] = d_xLightMapU[p_stElement->a2_d_xOptimizedVertices[0][xFace]];
                p_xVertex += 2;
                GLI_g_lNbObjectFloats += 2;
                if (GLI_g_lColorsHaveOwnStream && p_stElement->ulMultiTextureFunction != GLI_C_ulMultiTextureLightMap)
                {
                    if ((p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureBlend || p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureAdd) && d_ulLightMapColor)
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & GLI_C_lIsNotLightAlphaSensitive)
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xOptimizedVertices[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xOptimizedVertices[0][xFace]];
                    }
                    else
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & GLI_C_lIsNotLightAlphaSensitive)
                            *a5_p_ulColor[j] = d_ulColor[p_stElement->a2_d_xOptimizedVertices[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulColor[p_stElement->a2_d_xOptimizedVertices[0][xFace]];
                    }
                    if (hObject->d_dfVertexTransparency && !hObject->ucTransparencyIsDeformed && hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction])
                        *a5_p_ulColor[j] = (*a5_p_ulColor[j] & 0xFFFFFF) | ((unsigned long)(long)(hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction][p_stElement->a2_d_xOptimizedVertices[0][xFace]] * 255.0f) << 24);
                    a5_p_ulColor[j]++;
                }
            }
            if (!hRLI)
                k = p_stElement->xNbUVStages;
            else
                k = p_stElement->xNbUVStages + 1;
            for (; k < GLI_g_lNbObjectUVLayers; k++)
            {
                p_xVertex += 2;
                GLI_g_lNbObjectFloats += 2;
            }
            j = (short)lNbStages;
            if (hRLI)
                j = lNbStages + 1;
            for (; j < GLI_g_lNbColorBuffers; j++)
            {
                if (GLI_g_lColorsHaveOwnStream && hRLI)
                    a5_p_ulColor[j]++;
            }
            if (GLI_g_lColorsHaveOwnStream)
                GLI_g_lNbObjectColors++;
            GLI_g_ulNbObjectVertices++;
        }
        for (i = 0; i < p_stElement->xNbStripIndices; i++)
        {
            *p_xIndex = p_stElement->a2_d_xOptimizedIndices[0][i];
            p_xIndex++;
        }
        for (i = 0; i < p_stElement->xNbListTriangles * 3; i++)
        {
            *p_xIndex = p_stElement->a2_d_xOptimizedIndices[1][i];
            p_xIndex++;
        }
    }
    if (hRLI)
        p_stBuffers->ulLightMapUVStage = p_stElement->xNbUVStages;
    else
        p_stBuffers->ulLightMapUVStage = (unsigned long)-1;
    if (d_ulColor)
        HMU_fn_vFree((void **)&d_ulColor, 1);
    if ((p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureBlend || p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureAdd || p_stElement->ulMultiTextureFunction == GLI_C_ulMultiTextureLightMap) && d_ulLightMapColor)
        HMU_fn_vFree((void **)&d_ulLightMapColor, 1);
    if (bKeepVertexCopy)
        p_stBuffers->p_vVertexCopy = GLI_g_a2_p_vVertexCopies[GLI_g_cCurrentVertexBuffers];
    else
        p_stBuffers->p_vVertexCopy = NULL;
    if (!GLI_g_p_stDriver->bUnlockBuffer(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]))
    {
        GLI_g_p_stDriver->vReleaseBuffer(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]);
        HMU_fn_vFree((void **)&p_stBuffers, 1);
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
        return 0;
    }
    if (GLI_g_lColorsHaveOwnStream)
    {
        for (i = 0; i < GLI_g_lNbColorBuffers; i++)
        {
            if (!GLI_g_p_stDriver->bUnlockBuffer(GLI_g_a5_a2_p_stColorBuffers[i][GLI_g_cCurrentVertexBuffers]))
            {
                GLI_g_p_stDriver->vReleaseBuffer(GLI_g_a5_a2_p_stColorBuffers[i][GLI_g_cCurrentVertexBuffers]);
                HMU_fn_vFree((void **)&p_stBuffers, 1);
                GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
                return 0;
            }
        }
    }
    if (!GLI_g_p_stDriver->bUnlockBuffer(p_stIndexBuffer))
    {
        GLI_vReleaseColorBuffers();
        GLI_g_p_stDriver->vReleaseBuffer(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]);
        GLI_g_p_stDriver->vReleaseBuffer(p_stIndexBuffer);
        HMU_fn_vFree((void **)&p_stBuffers, 1);
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
        return 0;
    }
    GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
    p_stBuffers->lNotUsed = 0;
    p_stElement->p_xSpecialValue = (int)p_stBuffers;
    return 1;
}

long GLI_lAddObjectToVertexBuffers(ACP_tdxHandleOfObject hObject, void *hRLI, void *pvTransition, long bKeepVertexCopy)
{
    short xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            GLI_lAddElementToObjectVertexBuffers(hObject, hRLI, xElement, pvTransition, bKeepVertexCopy);
            break;
        }
    }
    return 1;
}

#include "ISI.h"

long GLI_lCreateElementBuffers(ACP_tdxHandleOfObject hObject, void *hRLI, short xElement, long lNbPoints, ACP_tdxBool bWithLightMap)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    unsigned long *d_ulColor;
    MTH_tdxReal *d_xLightMapU;
    struct GLI_tdstElementBuffers_ *p_stBuffers;
    struct GLI_tdstDriverBuffer_ *p_stVertexBuffer;
    struct GLI_tdstDriverBuffer_ *p_stIndexBuffer;
    MTH_tdxReal *p_xVertex;
    MTH_tdxReal *d_xVertex;
    ACP_tdxIndex *p_xIndex;
    unsigned short *p_xBufferIndex;
    short *p_xPoint;
    short *p_xUV;
    short *p_xColor;
    unsigned long ulFVF, ulVertexSize, ulSize;
    ACP_tdxIndex xNbMax, xNbVertices;
    short i, j, l, xFace;
    long lNbVertices;
    long bFound;
    long lStage;

    if (p_stElement->p_xSpecialValue)
        return 1;
    if (GLI_lIsHatchedMaterial(p_stElement->hVisualMaterial))
        return 1;
    if (!GLI_g_stCaps.ulMaxStreams)
    {
        p_stElement->xNbOptimizedVertices = 0;
        p_stElement->ulMultiTextureFunction = GLI_C_ulMultiTextureNone;
    }
    if (hRLI != NULL)
    {
        ulFVF = GLI_E_VertexPosition | GLI_E_VertexNormal | GLI_E_VertexColor;
        ulVertexSize = 7;
    }
    else
    {
        ulFVF = GLI_E_VertexPosition | GLI_E_VertexNormal;
        ulVertexSize = 6;
    }
    lStage = -1;
    do
    {
        lStage++;
    } while (p_stElement->hVisualMaterial->a_stMultiMaterial[lStage].c_Flags & GLI_C_ucLayerIsFollowed);
    if (hRLI == NULL || bWithLightMap)
        p_stElement->xNbUVStages++;
    if (p_stElement->hVisualMaterial->ulMultiTextureType == GLI_C_ulMultiTextureTypeNotDrawn)
        ulFVF |= GLI_E_VertexTex2;
    else
    {
        ulFVF |= p_stElement->xNbUVStages << GLI_C_ulVertexTexCountShift;
        for (i = 0; i < p_stElement->xNbUVStages; i++)
            ulVertexSize += 2;
    }
    if (hRLI == NULL || bWithLightMap)
        p_stElement->xNbUVStages--;
    if (p_stElement->xNumberOfIndexsUsed == 0)
        p_stElement->xNumberOfIndexsUsed = hObject->xNbPoints;
    xNbMax = (short)GLI_ulComputeNbVerticesOfElement(p_stElement);
    lNbVertices = xNbMax;
    ulSize = lNbVertices * ulVertexSize * 4;
    while (GLI_g_ucVertexBufferLockFlags & GLI_C_ucBuffersWait)
        ;
    GLI_g_ucVertexBufferLockFlags |= GLI_C_ucBuffersInUse;
    p_stVertexBuffer = GLI_g_p_stDriver->p_stCreateVertexBuffer(ulSize, ulFVF, TRUE);
    if (p_stVertexBuffer == NULL)
    {
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
        return 0;
    }
    p_stIndexBuffer = GLI_g_p_stDriver->p_stCreateIndexBuffer(p_stElement->xNbFaces * 3 * 2, TRUE);
    if (p_stIndexBuffer == NULL)
    {
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
        return 0;
    }
    d_ulColor = NULL;
    d_xLightMapU = NULL;
    if ((p_xVertex = GLI_g_p_stDriver->p_vLockBuffer(p_stVertexBuffer, 0, 0, GLI_E_LockDiscard)) == NULL)
    {
        GLI_g_p_stDriver->vReleaseBuffer(p_stVertexBuffer);
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
        return 0;
    }
    d_xVertex = p_xVertex;
    if (fn_bLevelHasTransitionMemory())
    {
        if (fn_lGetTransitionBloc() == 2)
            HMU_fn_vSetMemoriesInTransition1Mode();
        else
            HMU_fn_vSetMemoriesInTransition2Mode();
    }
    p_stBuffers = (struct GLI_tdstElementBuffers_ *)HMU_fn_p_vMalloc((p_stElement->xNbUVStages + 1) * lNbVertices * sizeof(short) + sizeof(struct GLI_tdstElementBuffers_), 1);
    if (fn_bLevelHasTransitionMemory())
        GAM_fn_vSetEngineInLevelMode();
    if (p_stBuffers == NULL)
    {
        GLI_g_p_stDriver->vReleaseBuffer(p_stVertexBuffer);
        GLI_g_p_stDriver->vReleaseBuffer(p_stIndexBuffer);
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
        return 0;
    }
    p_stBuffers->ulLastCoefChangeCounter = 2;
    p_stBuffers->p_stVertexBuffer = p_stVertexBuffer;
    p_stBuffers->p_stIndexBuffer = p_stIndexBuffer;
    p_stBuffers->ulVertexSize = ulVertexSize * 4;
    p_stBuffers->ulFVF = ulFVF;
    p_stBuffers->lNotUsed = 0;
    p_stBuffers->ulFirstVertex = 0;
    p_stBuffers->ulFirstPoint = 0;
    p_stBuffers->p_vVertexCopy = NULL;
    for (i = 0; i < 5; i++)
        p_stBuffers->a5_p_stColorBuffer[i] = NULL;
    if ((p_xIndex = GLI_g_p_stDriver->p_vLockBuffer(p_stIndexBuffer, 0, 0, GLI_E_LockDiscard)) == NULL)
    {
        GLI_g_p_stDriver->vReleaseBuffer(p_stIndexBuffer);
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
        return 0;
    }
    p_xBufferIndex = (unsigned short *)p_stBuffers->a_xIndex;
    p_xPoint = (short *)p_stElement->d_stListOfFacesTripled;
    p_xUV = (short *)p_stElement->d_stListOfFacesTripledIndexUV;
    if (hRLI != NULL)
    {
        d_ulColor = (unsigned long *)HMU_fn_p_vMalloc(ISI_fn_xGetNbVertexRLI(hRLI) * sizeof(unsigned long), 1);
        p_xColor = (short *)ISI_fn_dGetVertexRLI(hRLI);
        if (bWithLightMap)
            d_xLightMapU = (float *)ISI_fn_dGetVertexRLILODLightMapU(hRLI, 0);
        if (p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Operator != GLI_C_ucOperatorTransparent
            && (!hObject->d_dfVertexTransparency || hObject->ucTransparencyIsDeformed || hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulSetMaterialFunction] == NULL))
        {
            if (GLI_g_stCaps.ulMaxStreams && bWithLightMap)
                ISI_fn_vConvertColorsWithLightMap(d_ulColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), d_xLightMapU);
            else
                ISI_fn_vConvertColors(d_ulColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), d_xLightMapU);
        }
        else
            ISI_fn_vConvertColors(d_ulColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), GLI_g_a_xLightMap);
    }
    p_stBuffers->ulNbPoints = lNbVertices;
    xNbVertices = 0;
    for (xFace = 0; xFace < p_stElement->xNbFaces * 3; xFace++)
    {
        bFound = FALSE;
        for (i = 0; i < xNbVertices; i++)
        {
            if (p_xBufferIndex[i * (p_stElement->xNbUVStages + 1)] == *p_xPoint)
            {
                bFound = TRUE;
                for (j = 0; j < p_stElement->xNbUVStages; j++)
                {
                    if (p_xBufferIndex[i * (p_stElement->xNbUVStages + 1) + j + 1] != p_xUV[j * p_stElement->xNbFaces * 3])
                        bFound = FALSE;
                }
                if (bFound == TRUE)
                {
                    *p_xIndex = i;
                    break;
                }
            }
        }
        if (!bFound)
        {
            if (xNbVertices >= xNbMax)
            {
                Erm_M_vBreak();
            }
            p_xBufferIndex[xNbVertices * (p_stElement->xNbUVStages + 1)] = *p_xPoint;
            *p_xIndex = xNbVertices;
            *(struct MTH3D_tdstVector_ *)p_xVertex = hObject->d_stListOfPoints[*p_xPoint];
            p_xVertex += 3;
            *(struct MTH3D_tdstVector_ *)p_xVertex = hObject->d_stListOfPointsNormals[*p_xPoint];
            p_xVertex += 3;
            if (hRLI != NULL)
            {
                if (p_stElement->hVisualMaterial->ulMaterialType & GLI_C_lIsNotLightAlphaSensitive)
                    *(unsigned long *)p_xVertex = d_ulColor[*p_xPoint] | 0xFF000000;
                else
                    *(unsigned long *)p_xVertex = d_ulColor[*p_xPoint];
                p_xVertex++;
            }
            for (l = 0; l < p_stElement->xNbUVStages; l++)
            {
                p_xBufferIndex[xNbVertices * (p_stElement->xNbUVStages + 1) + l + 1] = p_xUV[l * p_stElement->xNbFaces * 3];
                *(struct ACP_tdst2DUVValues_ *)p_xVertex = p_stElement->d_stListOfElementUV[p_xUV[l * p_stElement->xNbFaces * 3]];
                p_xVertex += 2;
            }
            if (p_stElement->hVisualMaterial->ulMultiTextureType != GLI_C_ulMultiTextureTypeNotDrawn && hRLI != NULL && bWithLightMap)
            {
                p_xVertex[0] = 0.5f;
                p_xVertex[1] = d_xLightMapU[*p_xPoint];
                p_xVertex += 2;
            }
            if (hRLI == NULL)
            {
                p_xVertex[0] = 0.5f;
                p_xVertex[1] = 0.5f;
                p_xVertex += 2;
            }
            if (p_stElement->hVisualMaterial->ulMultiTextureType == GLI_C_ulMultiTextureTypeNotDrawn && p_stElement->xNbUVStages == 1)
                p_xVertex += 2;
            xNbVertices++;
        }
        p_xIndex++;
        p_xPoint++;
        p_xUV++;
    }
    if (GLI_M_bIsEffectActive(GLI_C_lEffectWaterCircles) && GLI_lIsWaterEffectElement(p_stElement))
    {
        GLI_vSetWaterEffectSize(p_stElement->hVisualMaterial->a_stMultiMaterial[GLI_g_ulWaterEffectStage].pst_Texture->uwRealWidth);
        GLI_vCreateWaterEffect(ulFVF, d_xVertex, GLI_E_TriangleList, lNbVertices, p_stElement->xNbFaces, p_stIndexBuffer);
        if (GLI_g_ulWaterEffectStage == 0)
            p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties |= GLI_C_ulTextureWaterEffect;
        else
            p_stElement->hVisualMaterial->a_stMultiMaterial[GLI_g_ulWaterEffectStage].c_Operator = GLI_C_ucOperatorWaterCircles;
    }
    if (GLI_M_bIsEffectActive(GLI_C_lEffectHeat) && GLI_lIsHeatFxElement(p_stElement))
    {
        GLI_vSetHeatFxSize(p_stElement->hVisualMaterial->a_stMultiMaterial[GLI_g_ulHeatFxStage].pst_Texture->uwRealWidth);
        GLI_bCreateHeatFx(p_stElement->hVisualMaterial);
    }
    if (hRLI != NULL && bWithLightMap)
        p_stBuffers->ulLightMapUVStage = p_stElement->xNbUVStages;
    else
        p_stBuffers->ulLightMapUVStage = (unsigned long)-1;
    if (d_ulColor != NULL)
        HMU_fn_vFree((void **)&d_ulColor, 1);
    if (!GLI_g_p_stDriver->bUnlockBuffer(p_stVertexBuffer))
    {
        GLI_g_p_stDriver->vReleaseBuffer(p_stVertexBuffer);
        HMU_fn_vFree((void **)&p_stBuffers, 1);
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
        return 0;
    }
    if (!GLI_g_p_stDriver->bUnlockBuffer(p_stIndexBuffer))
    {
        GLI_g_p_stDriver->vReleaseBuffer(p_stVertexBuffer);
        GLI_g_p_stDriver->vReleaseBuffer(p_stIndexBuffer);
        HMU_fn_vFree((void **)&p_stBuffers, 1);
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
        return 0;
    }
    GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
    p_stElement->p_xSpecialValue = (int)p_stBuffers;
    return 1;
}

ACP_tdxBool GLI_bCreateCopyVertexBuffer(ACP_tdxHandleOfObject hObject, struct GLI_tdstDriverBuffer_ **p_p_stVertexBuffer, void** p_p_vVertex)
{
    short                    xElement;
    long                     bFirst = TRUE;
    unsigned long            ulVertexSize = 0;
    unsigned long            ulSize = 0, ulFVF = 0;
    struct GLI_tdstElementBuffers_  *p_stBuffers;

    *p_p_stVertexBuffer = NULL;
    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        if (hObject->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
        {
            p_stBuffers = (struct GLI_tdstElementBuffers_ *)((struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement])->p_xSpecialValue;
            if (p_stBuffers == NULL)
                return FALSE;
            if (bFirst)
            {
                ulVertexSize = p_stBuffers->ulVertexSize;
                bFirst = FALSE;
            }
            else if (p_stBuffers->ulVertexSize != ulVertexSize)
                return FALSE;
        }
    }
    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        if (hObject->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
        {
            p_stBuffers = (struct GLI_tdstElementBuffers_ *)((struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement])->p_xSpecialValue;
            if (p_stBuffers == NULL)
                return FALSE;
            ulSize += p_stBuffers->ulVertexSize * p_stBuffers->ulNbPoints;
            ulFVF = p_stBuffers->ulFVF;
        }
    }
    while (GLI_g_ucVertexBufferLockFlags & GLI_C_ucBuffersWait)
        ;
    GLI_g_ucVertexBufferLockFlags |= GLI_C_ucBuffersInUse;
    *p_p_stVertexBuffer = GLI_g_p_stDriver->p_stCreateVertexBuffer(ulSize, ulFVF, TRUE);
    if (*p_p_stVertexBuffer == NULL)
    {
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
        return FALSE;
    }
    if ((*p_p_vVertex = GLI_g_p_stDriver->p_vLockBuffer(*p_p_stVertexBuffer, 0, 0, GLI_E_LockDiscard)) == NULL)
    {
        GLI_g_p_stDriver->vReleaseBuffer(*p_p_stVertexBuffer);
        GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
        return FALSE;
    }
    GLI_g_ucVertexBufferLockFlags &= ~GLI_C_ucBuffersInUse;
    return TRUE;
}

ACP_tdxBool GLI_bCopyElementBuffers(ACP_tdxHandleOfObject hDestObject, ACP_tdxHandleOfObject hObject, short xElement, struct GLI_tdstDriverBuffer_ *p_stVertexBuffer, void* p_vVertex, long* p_lOffset)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stDestElement = (struct GEO_tdstElementIndexedTriangles_ *)hDestObject->d_stListOfElements[xElement];
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    struct GLI_tdstElementBuffers_ *p_stBuffers = (struct GLI_tdstElementBuffers_ *)p_stElement->p_xSpecialValue;
    struct GLI_tdstElementBuffers_ *p_stNewBuffers;
    struct GLI_tdstDriverBuffer_ *p_stNewIndexBuffer;
    float                  *p_fSource, *p_fDest;
    ACP_tdxIndex                  *p_xNewIndex, *p_xIndex;
    long                    i;

    p_stNewIndexBuffer = GLI_g_p_stDriver->p_stCreateIndexBuffer(p_stElement->xNbFaces * 3 * 2, TRUE);
    if (p_stNewIndexBuffer == NULL)
        return FALSE;
    GAM_fn_vPushAllocMode(0);
    p_stNewBuffers = (struct GLI_tdstElementBuffers_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstElementBuffers_) + (p_stElement->xNbUVStages + 1) * p_stBuffers->ulNbPoints * sizeof(short), 1);
    GAM_fn_vPopAllocMode();
    if (p_stNewBuffers == NULL)
    {
        GLI_g_p_stDriver->vReleaseBuffer(p_stNewIndexBuffer);
        return FALSE;
    }
    p_stNewBuffers->ulLastCoefChangeCounter = p_stBuffers->ulLastCoefChangeCounter;
    p_stNewBuffers->p_stVertexBuffer = p_stVertexBuffer;
    p_stNewBuffers->p_vVertexCopy = p_stBuffers->p_vVertexCopy;
    p_stNewBuffers->p_stIndexBuffer = p_stNewIndexBuffer;
    p_stNewBuffers->ulVertexSize = p_stBuffers->ulVertexSize;
    p_stNewBuffers->ulFVF = p_stBuffers->ulFVF;
    p_stNewBuffers->lNotUsed = p_stBuffers->lNotUsed;
    p_stNewBuffers->ulFirstVertex = *p_lOffset;
    p_stNewBuffers->ulFirstPoint = p_stBuffers->ulFirstVertex;
    p_stNewBuffers->ulNbPoints = p_stBuffers->ulNbPoints;
    p_stNewBuffers->ulLightMapUVStage = p_stBuffers->ulLightMapUVStage;
    for (i = 0; i < 5; i++)
        p_stNewBuffers->a5_p_stColorBuffer[i] = NULL;
    memcpy(p_stNewBuffers->a_xIndex, p_stBuffers->a_xIndex, (p_stElement->xNbUVStages + 1) * p_stBuffers->ulNbPoints * sizeof(short));
    if ((p_xNewIndex = GLI_g_p_stDriver->p_vLockBuffer(p_stNewIndexBuffer, 0, 0, GLI_E_LockDiscard)) == NULL)
    {
        GLI_g_p_stDriver->vReleaseBuffer(p_stNewIndexBuffer);
        HMU_fn_vFree((void **)&p_stNewBuffers, 1);
        return FALSE;
    }
    if ((p_fSource = GLI_g_p_stDriver->p_vLockBuffer(p_stBuffers->p_stVertexBuffer, 0, 0, GLI_E_LockReadOnly)) == NULL)
    {
        GLI_g_p_stDriver->vReleaseBuffer(p_stNewIndexBuffer);
        HMU_fn_vFree((void **)&p_stNewBuffers, 1);
        return FALSE;
    }
    p_fSource += (p_stBuffers->ulVertexSize >> 2) * p_stBuffers->ulFirstVertex;
    p_fDest = (float *)p_vVertex + (p_stBuffers->ulVertexSize >> 2) * *p_lOffset;
    *p_lOffset += p_stBuffers->ulNbPoints;
    if ((p_xIndex = GLI_g_p_stDriver->p_vLockBuffer(p_stBuffers->p_stIndexBuffer, 0, 0, GLI_E_LockReadOnly)) == NULL)
    {
        GLI_g_p_stDriver->vReleaseBuffer(p_stNewIndexBuffer);
        HMU_fn_vFree((void **)&p_stNewBuffers, 1);
        return FALSE;
    }
    memcpy(p_fDest, p_fSource, p_stBuffers->ulVertexSize * p_stBuffers->ulNbPoints);
    memcpy(p_xNewIndex, p_xIndex, p_stElement->xNbFaces * 3 * sizeof(short));
    if (!GLI_g_p_stDriver->bUnlockBuffer(p_stNewIndexBuffer))
    {
        GLI_g_p_stDriver->vReleaseBuffer(p_stNewIndexBuffer);
        HMU_fn_vFree((void **)&p_stNewBuffers, 1);
        return FALSE;
    }
    if (!GLI_g_p_stDriver->bUnlockBuffer(p_stBuffers->p_stVertexBuffer))
    {
        GLI_g_p_stDriver->vReleaseBuffer(p_stNewIndexBuffer);
        HMU_fn_vFree((void **)&p_stNewBuffers, 1);
        return FALSE;
    }
    if (!GLI_g_p_stDriver->bUnlockBuffer(p_stBuffers->p_stIndexBuffer))
    {
        GLI_g_p_stDriver->vReleaseBuffer(p_stNewIndexBuffer);
        HMU_fn_vFree((void **)&p_stNewBuffers, 1);
        return FALSE;
    }
    p_stDestElement->p_xSpecialValue = (int)p_stNewBuffers;
    return TRUE;
}

long GLI_lReleaseObjectBuffers(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            GLI_lReleaseElementBuffers(hObject, xElement);
            break;
        }
    }
    return 1;
}

long GLI_lReleaseElementBuffers(ACP_tdxHandleOfObject hObject, short xElement)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    GLI_tdstElementBuffers *p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->p_xSpecialValue;

    GLI_g_p_stDriver->vReleaseBuffer(p_stBuffers->p_stVertexBuffer);
    GLI_g_p_stDriver->vReleaseBuffer(p_stBuffers->p_stIndexBuffer);
    HMU_fn_vFree((void **)&p_stBuffers, 1);
    p_stElement->p_xSpecialValue = 0;
    return 1;
}

long GLI_lCreateEmptyObjectBuffers(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            GLI_lCreateEmptyElementBuffers(hObject, xElement);
            break;
        }
    }
    return 1;
}

long GLI_lCreateEmptyElementBuffers(ACP_tdxHandleOfObject hObject, short xElement)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    struct GLI_tdstElementBuffers_ *p_stBuffers;
    struct GLI_tdstDriverBuffer_ *p_stVertexBuffer;
    struct GLI_tdstDriverBuffer_ *p_stIndexBuffer;
    unsigned long           ulFVF, ulVertexSize, ulSize;
    short                   i;

    ulFVF = GLI_E_VertexPosition | GLI_E_VertexNormal;
    ulVertexSize = 6;
    ulFVF |= p_stElement->xNbUVStages << GLI_C_ulVertexTexCountShift;
    for (i = 0; i < p_stElement->xNbUVStages; i++)
        ulVertexSize += 2;
    p_stElement->xNumberOfIndexsUsed = hObject->xNbPoints;
    ulSize = hObject->xNbPoints * ulVertexSize * 4;
    p_stVertexBuffer = GLI_g_p_stDriver->p_stCreateVertexBuffer(ulSize, ulFVF, TRUE);
    if (p_stVertexBuffer == NULL)
        return 0;
    p_stIndexBuffer = GLI_g_p_stDriver->p_stCreateIndexBuffer(p_stElement->xNbFaces * 3 * 2, TRUE);
    if (p_stIndexBuffer == NULL)
        return 0;
    p_stBuffers = (struct GLI_tdstElementBuffers_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstElementBuffers_) + (p_stElement->xNbUVStages + 1) * hObject->xNbPoints * sizeof(short), 1);
    if (p_stBuffers == NULL)
    {
        GLI_g_p_stDriver->vReleaseBuffer(p_stVertexBuffer);
        return 0;
    }
    p_stBuffers->ulNbPoints = hObject->xNbPoints;
    p_stBuffers->p_stVertexBuffer = p_stVertexBuffer;
    p_stBuffers->p_stIndexBuffer = p_stIndexBuffer;
    p_stBuffers->ulFVF = ulFVF;
    p_stBuffers->ulFirstVertex = 0;
    p_stBuffers->ulVertexSize = ulVertexSize * 4;
    p_stBuffers->ulFirstPoint = 0;
    p_stBuffers->p_vVertexCopy = NULL;
    p_stBuffers->lNotUsed = 0;
    for (i = 0; i < 5; i++)
        p_stBuffers->a5_p_stColorBuffer[i] = NULL;
    p_stElement->p_xSpecialValue = (int)p_stBuffers;
    return 1;
}

long GLI_lCreateObjectBuffers(ACP_tdxHandleOfObject hObject, void *hRLI)
{
    short                            xElement;
    struct GEO_tdstElementIndexedTriangles_ *p_stElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            GLI_lCreateElementBuffers(hObject, hRLI, xElement, hObject->xNbPoints, 1);
            p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
            if (p_stElement != NULL)
            {
                if (GLI_lIsWaterFxElement(p_stElement))
                {
                    GLI_vAddWaterFx(hObject, p_stElement, hRLI);
                    p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties |= GLI_C_ulTextureWaterFx;
                }
                if (GLI_lIsGrassFxElement(p_stElement))
                {
                    GLI_vAddGrassFx(p_stElement);
                    p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties |= GLI_C_ulTextureGrassFx;
                }
                if (GLI_lIsFireFxElement(p_stElement))
                {
                    GLI_vAddFireFx(p_stElement);
                    p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties |= GLI_C_ulTextureFireFx;
                }
            }
            break;
        }
    }
    return 1;
}

long GLI_lCopyObjectBuffers(ACP_tdxHandleOfObject hDestObject, ACP_tdxHandleOfObject hObject)
{
    short xElement;
    ACP_tdxBool bLocked;
    long lOffset = 0;
    void *p_vVertex;
    struct GLI_tdstDriverBuffer_ *p_stVertexBuffer;

    bLocked = GLI_bCreateCopyVertexBuffer(hObject, &p_stVertexBuffer, &p_vVertex);
    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            if (bLocked)
            {
                if (!GLI_bCopyElementBuffers(hDestObject, hObject, xElement, p_stVertexBuffer, p_vVertex, &lOffset))
                {
                    GLI_g_p_stDriver->bUnlockBuffer(p_stVertexBuffer);
                    GLI_g_p_stDriver->vReleaseBuffer(p_stVertexBuffer);
                    GLI_lCreateElementBuffers(hDestObject, 0, xElement, hDestObject->xNbPoints, 1);
                    return 0;
                }
            }
            else
                GLI_lCreateElementBuffers(hDestObject, 0, xElement, hDestObject->xNbPoints, 1);
            break;
        }
    }
    if (bLocked)
        GLI_g_p_stDriver->bUnlockBuffer(p_stVertexBuffer);
    return 1;
}

void GLI_vFreeElementBuffers(ACP_tdxHandleOfObject hObject, short xElement, long lDrawMask)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    GLI_tdstElementBuffers          *p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->p_xSpecialValue;
    GLI_tdstElementBuffers          *p_stOther;
    ACP_tdxHandleOfObject           *p_hObject;
    ACP_tdxHandleOfObject           *p_hLastObject;
    void                            *p_vShared;
    long                             i;

    if (p_stBuffers != NULL && !GLI_lIsHatchedMaterial(p_stElement->hVisualMaterial))
    {
        if (p_stBuffers->ulFirstVertex == 0)
        {
            GLI_g_p_stDriver->vReleaseBuffer(p_stBuffers->p_stVertexBuffer);
            for (i = 0; i < 5; i++)
            {
                if (p_stBuffers->a5_p_stColorBuffer[i] != NULL)
                {
                    GLI_g_p_stDriver->vReleaseBuffer(p_stBuffers->a5_p_stColorBuffer[i]);
                }
            }
        }
        GLI_g_p_stDriver->vReleaseBuffer(p_stBuffers->p_stIndexBuffer);
        p_vShared = p_stBuffers->p_vVertexCopy;
        if (p_vShared != NULL && lDrawMask)
        {
            p_hObject = GLI_g_d_hObjectsWithBuffers;
            p_hLastObject = p_hObject + GLI_g_lNbObjectsWithBuffers;
            HMU_fn_vFree(&p_stBuffers->p_vVertexCopy, 1);
            for (; p_hObject < p_hLastObject; p_hObject++)
            {
                for (i = 0; i < (*p_hObject)->xNbElements; i++)
                {
                    if ((*p_hObject)->d_xListOfElementsTypes[i] == GEO_C_xElementIndexedTriangles)
                    {
                        p_stOther = (GLI_tdstElementBuffers *)((struct GEO_tdstElementIndexedTriangles_ *)(*p_hObject)->d_stListOfElements[i])->p_xSpecialValue;
                        if (p_stOther != NULL && p_stOther->p_vVertexCopy == p_vShared)
                            p_stOther->p_vVertexCopy = NULL;
                    }
                }
            }
        }
        HMU_fn_vFree((void **)&p_stBuffers, 1);
    }
    ((struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement])->p_xSpecialValue = 0;
    if (GLI_lIsWaterEffectElement(p_stElement))
        GLI_vReleaseWaterEffect();
    if (GLI_lIsHeatFxElement(p_stElement))
        GLI_vReleaseHeatFx();
}

void GLI_DRV_vFreeVertexBuffersForElementsInObject(ACP_tdxHandleOfObject hObject, long lDrawMask)
{
    short xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            GLI_vFreeElementBuffers(hObject, xElement, lDrawMask);
            break;
        }
    }
}

long GLI_lCreateShadowObjectBuffers(ACP_tdxHandleOfObject hObject)
{
    return GLI_lCreateEmptyObjectBuffers(hObject);
}

long GLI_lReleaseShadowObjectBuffers(ACP_tdxHandleOfObject hObject)
{
    return GLI_lReleaseObjectBuffers(hObject);
}

void GLI_vFillElementBuffers(short xElement, ACP_tdxHandleOfObject hObject)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    struct GLI_tdstElementBuffers_ *p_stBuffers = (struct GLI_tdstElementBuffers_ *)p_stElement->p_xSpecialValue;
    struct GLI_tdstDriverBuffer_ *p_stVertexBuffer = p_stBuffers->p_stVertexBuffer;
    struct GLI_tdstDriverBuffer_ *p_stIndexBuffer = p_stBuffers->p_stIndexBuffer;
    unsigned long           ulFVF = p_stBuffers->ulFVF;
    unsigned char           ucVertexSize = 6;
    float                  *p_fVertex;
    ACP_tdxIndex                  *p_xIndex;
    struct MTH3D_tdstVector_       *p_stPoint, *p_stNormal;
    struct ACP_tdst2DUVValues_ *p_stUV;
    short                   i, j;

    if ((ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex1)
        ucVertexSize += 2;
    if ((ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex2)
        ucVertexSize += 4;
    if ((ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex3)
        ucVertexSize += 6;
    if ((ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex4)
        ucVertexSize += 8;
    if ((ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex5)
        ucVertexSize += 10;
    p_stPoint = hObject->d_stListOfPoints;
    p_stNormal = hObject->d_stListOfPointsNormals;
    p_stUV = p_stElement->d_stListOfElementUV;
    if ((p_fVertex = GLI_g_p_stDriver->p_vLockBuffer(p_stVertexBuffer, 0, 0, GLI_E_LockKeep)) == NULL)
        return;
    if ((p_xIndex = GLI_g_p_stDriver->p_vLockBuffer(p_stIndexBuffer, 0, 0, GLI_E_LockKeep)) == NULL)
        return;
    p_fVertex += p_stBuffers->ulFirstVertex * ucVertexSize;
    for (i = 0; i < hObject->xNbPoints; i++)
    {
        *(struct MTH3D_tdstVector_ *)p_fVertex = *p_stPoint;
        *(struct MTH3D_tdstVector_ *)(p_fVertex + 3) = *p_stNormal;
        for (j = 0; j < p_stElement->xNbUVStages; j++)
        {
            ((struct ACP_tdst2DUVValues_ *)(p_fVertex + 6))[j] = *p_stUV++;
        }
        p_stPoint++;
        p_stNormal++;
        p_fVertex += ucVertexSize;
    }
    memcpy(p_xIndex, p_stElement->d_stListOfFacesTripled, p_stElement->xNbFaces * 3 * sizeof(short));
    GLI_g_p_stDriver->bUnlockBuffer(p_stVertexBuffer);
    GLI_g_p_stDriver->bUnlockBuffer(p_stIndexBuffer);
}

void GLI_vUpdateElementVertices(short xElement, ACP_tdxHandleOfObject hObject, ACP_tdxBool bWithNormals)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    struct GLI_tdstElementBuffers_ *p_stBuffers = (struct GLI_tdstElementBuffers_ *)p_stElement->p_xSpecialValue;
    struct GLI_tdstDriverBuffer_ *p_stVertexBuffer = p_stBuffers->p_stVertexBuffer;
    ACP_tdxIndex *p_xIndex = p_stBuffers->a_xIndex;
    MTH_tdxReal *p_xVertex;
    unsigned char ucSize;
    unsigned short uwNbPoints;

    ucSize = 6;
    if (p_stBuffers->ulFVF & GLI_E_VertexColor)
        ucSize = 7;
    if ((p_stBuffers->ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex1)
        ucSize += 2;
    else if ((p_stBuffers->ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex2)
        ucSize += 4;
    else if ((p_stBuffers->ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex3)
        ucSize += 6;
    else if ((p_stBuffers->ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex4)
        ucSize += 8;
    if (!(p_stBuffers->ulFVF & GLI_E_VertexNormal))
        ucSize -= 3;
    if ((p_xVertex = GLI_g_p_stDriver->p_vLockBuffer(p_stVertexBuffer, p_stBuffers->ulFirstVertex * ucSize * sizeof(float), p_stBuffers->ulNbPoints * ucSize * sizeof(float), GLI_E_LockKeep)) == NULL)
        return;
    uwNbPoints = (unsigned short)p_stBuffers->ulNbPoints;
    do
    {
        ((struct MTH3D_tdstVector_ *)p_xVertex)[0] = hObject->d_stListOfPoints[*p_xIndex];
        if (bWithNormals)
            ((struct MTH3D_tdstVector_ *)p_xVertex)[1] = hObject->d_stListOfPointsNormals[*p_xIndex];
        p_xVertex += ucSize;
        p_xIndex += p_stElement->xNbUVStages + 1;
    } while (--uwNbPoints);
    GLI_g_p_stDriver->bUnlockBuffer(p_stVertexBuffer);
}

void GLI_vUpdateObjectVertices(ACP_tdxHandleOfObject hObject, ACP_tdxBool bWithNormals)
{
    struct GLI_tdstDriverBuffer_ *p_stVertexBuffer = NULL;
    struct GEO_tdstElementIndexedTriangles_ *p_stElement;
    struct GLI_tdstElementBuffers_ *p_stBuffers;
    void *p_vLocked;
    MTH_tdxReal *p_xVertex;
    ACP_tdxIndex *p_xIndex;
    unsigned char ucSize;
    unsigned short uwNbPoints;
    long bSeparate = 0;
    short i;

    for (i = 0; i < hObject->xNbElements && !bSeparate; i++)
    {
        if (hObject->d_xListOfElementsTypes[i] == GEO_C_xElementIndexedTriangles)
        {
            p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[i];
            if (!(p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Flags & GLI_C_ucLayerKeepsVertices))
            {
                p_stBuffers = (struct GLI_tdstElementBuffers_ *)p_stElement->p_xSpecialValue;
                if (p_stVertexBuffer == NULL)
                    p_stVertexBuffer = p_stBuffers->p_stVertexBuffer;
                else if (p_stBuffers->p_stVertexBuffer != p_stVertexBuffer)
                    bSeparate = 1;
                if (p_stBuffers->p_vVertexCopy == NULL)
                    bSeparate = 1;
            }
        }
    }
    if (bSeparate)
    {
        for (i = 0; i < hObject->xNbElements; i++)
        {
            if (hObject->d_xListOfElementsTypes[i] == GEO_C_xElementIndexedTriangles
             && !(((struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[i])->hVisualMaterial->a_stMultiMaterial[0].c_Flags & GLI_C_ucLayerKeepsVertices))
                GLI_vUpdateElementVertices(i, hObject, bWithNormals);
        }
        return;
    }
    for (i = 0; i < hObject->xNbElements; i++)
    {
        if (hObject->d_xListOfElementsTypes[i] != GEO_C_xElementIndexedTriangles)
            continue;
        p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[i];
        if (p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Flags & GLI_C_ucLayerKeepsVertices)
            continue;
        p_stBuffers = (struct GLI_tdstElementBuffers_ *)p_stElement->p_xSpecialValue;
        ucSize = 6;
        if (p_stBuffers->ulFVF & GLI_E_VertexColor)
            ucSize = 7;
        if ((p_stBuffers->ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex1)
            ucSize += 2;
        else if ((p_stBuffers->ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex2)
            ucSize += 4;
        else if ((p_stBuffers->ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex3)
            ucSize += 6;
        else if ((p_stBuffers->ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex4)
            ucSize += 8;
        if (!(p_stBuffers->ulFVF & GLI_E_VertexNormal))
            ucSize -= 3;
        p_xIndex = p_stBuffers->a_xIndex;
        p_xVertex = (float *)p_stBuffers->p_vVertexCopy + p_stBuffers->ulFirstPoint * ucSize;
        uwNbPoints = (unsigned short)p_stBuffers->ulNbPoints;
        do
        {
            ((struct MTH3D_tdstVector_ *)p_xVertex)[0] = hObject->d_stListOfPoints[*p_xIndex];
            if (bWithNormals)
                ((struct MTH3D_tdstVector_ *)p_xVertex)[1] = hObject->d_stListOfPointsNormals[*p_xIndex];
            p_xVertex += ucSize;
            p_xIndex += p_stElement->xNbUVStages + 1;
        } while (--uwNbPoints);
        if ((p_vLocked = GLI_g_p_stDriver->p_vLockBuffer(p_stVertexBuffer, 0, 0, GLI_E_LockDiscard)) == NULL)
            return;
        memcpy(p_vLocked, p_stBuffers->p_vVertexCopy, GLI_g_p_stDriver->ulGetBufferSize(p_stVertexBuffer));
        GLI_g_p_stDriver->bUnlockBuffer(p_stVertexBuffer);
    }
}

void GLI_vFillObjectBuffers(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            GLI_vFillElementBuffers(xElement, hObject);
            break;
        }
    }
}

void GLI_vApplyChangesToObjectVertices(ACP_tdxHandleOfObject hObject, ACP_tdxBool bWithNormals)
{
    GLI_vUpdateObjectVertices(hObject, bWithNormals);
}

void GLI_vResetVertexColorsForIPO(struct IPO_tdstInstanciatedPhysicalObject_ *p_stIPO)
{
}

void GLI_vApplySinusEffect(struct GEO_tdstGeometricObject_ *p_stObj)
{
    struct MTH3D_tdstVector_ *d_stPoints = p_stObj->d_stListOfPoints;
    MTH_tdxReal **d_d_xTransparency = p_stObj->d_dfVertexTransparency;
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)p_stObj->d_stListOfElements[0];
    struct GLI_tdstElementBuffers_ *p_stBuffers = (struct GLI_tdstElementBuffers_ *)p_stElement->p_xSpecialValue;
    struct GLI_tdstDriverBuffer_ *p_stVertexBuffer = p_stBuffers->p_stVertexBuffer;
    unsigned char ucVertexSize = 6;
    MTH_tdxReal *p_xVertices, *p_xVertex, *p_xFirstVertex;
    MTH_tdxReal *d_xTransparency;
    ACP_tdxIndex *p_xIndex;
    short xElement, xStage, i;
    long bNormals, bNormalsDone;

    if (GLI_M_bIsEffectActive(GLI_C_lEffectSinus))
    {
        if (p_stBuffers->ulFVF & GLI_E_VertexColor)
            ucVertexSize++;
        if ((p_stBuffers->ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex1)
            ucVertexSize += 2;
        else if ((p_stBuffers->ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex2)
            ucVertexSize += 4;
        else if ((p_stBuffers->ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex3)
            ucVertexSize += 6;
        else if ((p_stBuffers->ulFVF & GLI_C_ulVertexTexCountMask) == GLI_E_VertexTex4)
            ucVertexSize += 8;
        if (!(p_stBuffers->ulFVF & GLI_E_VertexNormal))
            ucVertexSize -= 3;
        if ((p_xVertices = GLI_g_p_stDriver->p_vLockBuffer(p_stVertexBuffer, 0, 0, GLI_E_LockKeep)) == NULL)
            return;
        for (xElement = 0; xElement < p_stObj->xNbElements; xElement++)
        {
            bNormals = FALSE;
            bNormalsDone = FALSE;
            p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)p_stObj->d_stListOfElements[xElement];
            p_stBuffers = (struct GLI_tdstElementBuffers_ *)p_stElement->p_xSpecialValue;
            p_xIndex = p_stBuffers->a_xIndex;
            p_xVertex = p_xVertices + p_stBuffers->ulFirstVertex * ucVertexSize;
            p_xFirstVertex = p_xVertex;
            xStage = -1;
            do
            {
                xStage++;
                if (p_stElement->hVisualMaterial->a_stMultiMaterial[xStage].c_UVSource == GLI_C_ucUVSourceEnvironment)
                    bNormals = TRUE;
            } while (p_stElement->hVisualMaterial->a_stMultiMaterial[xStage].c_Flags & GLI_C_ucLayerIsFollowed);

            if (GLI_BIG_GLOBALS->p_stObj != NULL && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency != NULL && GLI_BIG_GLOBALS->p_stObj->ucTransparencyIsDeformed)
            {
                d_xTransparency = d_d_xTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulSetMaterialFunction];
                for (i = 0; i < (short)p_stBuffers->ulNbPoints; i++)
                {
                    GLI_vApplySinusToVertexWithFactor((struct MTH3D_tdstVector_ *)p_xVertex, &d_stPoints[*p_xIndex], d_xTransparency[*p_xIndex]);
                    p_xIndex += p_stElement->xNbUVStages + 1;
                    p_xVertex += ucVertexSize;
                }
            }
            else if (bNormals)
            {
                for (i = 0; i < (short)p_stBuffers->ulNbPoints; i++)
                {
                    GLI_vApplySinusToVertexAndNormal((struct MTH3D_tdstVector_ *)p_xVertex, &d_stPoints[*p_xIndex], (struct MTH3D_tdstVector_ *)(p_xVertex + 3));
                    p_xIndex += p_stElement->xNbUVStages + 1;
                    p_xVertex += ucVertexSize;
                }
                bNormalsDone = TRUE;
            }
            else
            {
                for (i = 0; i < (short)p_stBuffers->ulNbPoints; i++)
                {
                    GLI_vSinusEffetOn3DVertex((struct MTH3D_tdstVector_ *)p_xVertex, &d_stPoints[*p_xIndex]);
                    p_xIndex += p_stElement->xNbUVStages + 1;
                    p_xVertex += ucVertexSize;
                }
            }
            if (bNormals && !bNormalsDone)
            {
                p_xVertex = p_xFirstVertex;
                for (i = 0; i < (short)p_stBuffers->ulNbPoints; i++)
                {
                    GLI_vComputeSinusNormal((struct MTH3D_tdstVector_ *)p_xVertex, (struct MTH3D_tdstVector_ *)(p_xVertex + 3));
                    p_xVertex += ucVertexSize;
                }
            }
        }
        GLI_g_p_stDriver->bUnlockBuffer(p_stVertexBuffer);
    }
}

struct GLI_tdstDriverBuffer_ *GLI_p_stCreatePointBuffer(long lNbVertices)
{
    return GLI_g_p_stDriver->p_stCreateVertexBuffer(lNbVertices * sizeof(struct MTH3D_tdstVector_), GLI_E_VertexPosition, FALSE);
}

void GLI_vReleaseBuffer(struct GLI_tdstDriverBuffer_ *p_stVertexBuffer)
{
    GLI_g_p_stDriver->vReleaseBuffer(p_stVertexBuffer);
}

void GLI_vFillPointBuffer(struct GLI_tdstDriverBuffer_ *p_stVertexBuffer, struct MTH3D_tdstVector_ *d_stVertices, unsigned long ulNbVertices)
{
    MTH_tdxReal         *p_xVertex;
    unsigned long  i;

    if ((p_xVertex = GLI_g_p_stDriver->p_vLockBuffer(p_stVertexBuffer, 0, 0, GLI_E_LockDiscard)) == NULL)
        return;
    for (i = 0; i < ulNbVertices; i++)
    {
        *p_xVertex++ = d_stVertices[i].xX;
        *p_xVertex++ = d_stVertices[i].xY;
        *p_xVertex++ = d_stVertices[i].xZ;
    }
    GLI_g_p_stDriver->bUnlockBuffer(p_stVertexBuffer);
}

struct GLI_tdstDriverBuffer_ *GLI_p_stCreateFaceBuffer(long lNbFaces)
{
    return GLI_g_p_stDriver->p_stCreateIndexBuffer(lNbFaces * 3 * sizeof(short), TRUE);
}

void GLI_vFillFaceBuffer(struct GLI_tdstDriverBuffer_ *p_stIndexBuffer, ACP_tdxIndex *d_xIndex, long lNbFaces)
{
    ACP_tdxIndex   *p_xIndex;

    if ((p_xIndex = GLI_g_p_stDriver->p_vLockBuffer(p_stIndexBuffer, 0, 0, GLI_E_LockDiscard)) == NULL)
        return;
    memcpy(p_xIndex, d_xIndex, lNbFaces * 3 * sizeof(short));
    GLI_g_p_stDriver->bUnlockBuffer(p_stIndexBuffer);
}
