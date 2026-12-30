#include "GLI.h"
#include "AI.h"
#include "TXT.h"
#include "HMU.h"
#include "SPO.h"
#include <string.h>
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GEO.h"
#include "GLI/Specif/d3d8.h"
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


long FUN_00488260(ACP_tdxHandleOfObject hObject, void *hRLI, short xElement, long lNbPoints, unsigned char bShared);
void FUN_00489850(ACP_tdxHandleOfObject hObject, unsigned char bUnknown);

long FUN_00489020(ACP_tdxHandleOfObject hObject, short xElement);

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
long GLI_g_lNbVertexBuffers;
unsigned long GLI_g_a2_ulMaxObjectVertices[2];
unsigned long GLI_g_ulNbObjectVertices;
long GLI_g_lNbObjectColors;
long GLI_g_lNbObjectFloats;
long GLI_g_lNbFloatsPerVertex;
IDirect3DVertexBuffer8 *GLI_g_a2_p_stVertexBuffers[5][2];
void *GLI_g_a2_p_vVertexCopies[2];
IDirect3DVertexBuffer8 *GLI_g_a2_p_stObjectVertexBuffers[2];

long FUN_00487170(ACP_tdxHandleOfObject hObject, void *hRLI, short xElement, void *p_vUnknown2, void *p_vUnknown3)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    unsigned long *d_ulColor = NULL;
    unsigned long *d_ulLightMapColor = NULL;
    float *d_xLightMapU = NULL;
    struct GLI_tdstElementBuffers_ *p_stBuffers;
    IDirect3DIndexBuffer8 *p_stIndexBuffer;
    unsigned long *a5_p_ulColor[5];
    float *p_xVertex;
    short *p_xIndex;
    short *p_xBufferIndex;
    short *p_xPoint;
    short *p_xUV;
    short *p_xColor;
    unsigned long ulUsage;
    short xNbMax, xNbVertices;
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
            GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]->lpVtbl->Release(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]);
        GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers] = NULL;
        HMU_fn_vFree(&GLI_g_a2_p_vVertexCopies[GLI_g_cCurrentVertexBuffers], 1);
        return 0;
    }
    if (p_stElement->hVisualMaterial->ulMultiTextureType == 2)
        return 0;
    xNbMax = p_stElement->xNbOptimizedVertices == 0 ? (short)GLI_ulComputeNbVerticesOfElement(p_stElement) : p_stElement->xNbOptimizedVertices;
    ulUsage = D3DUSAGE_DYNAMIC;
    if (!GLI_bIsTnL())
        ulUsage = D3DUSAGE_DYNAMIC | D3DUSAGE_SOFTWAREPROCESSING;
    if (p_stElement->xNbOptimizedVertices == 0)
    {
        HRESULT hr = GLI_g_p_stD3DDevice->lpVtbl->CreateIndexBuffer(GLI_g_p_stD3DDevice, p_stElement->xNbFaces * 3 * sizeof(short), ulUsage, D3DFMT_INDEX16, D3DPOOL_SYSTEMMEM, &p_stIndexBuffer);
        if (FAILED(hr))
        {
            GLI_g_ucVertexBufferLockFlags &= ~2;
            GLI_vReportD3DError(hr);
            return 0;
        }
    }
    else
    {
        HRESULT hr = GLI_g_p_stD3DDevice->lpVtbl->CreateIndexBuffer(GLI_g_p_stD3DDevice, (p_stElement->xNbListTriangles * 3 + p_stElement->xNbStripIndices) * sizeof(short), ulUsage, D3DFMT_INDEX16, D3DPOOL_SYSTEMMEM, &p_stIndexBuffer);
        if (FAILED(hr))
        {
            GLI_g_ucVertexBufferLockFlags &= ~2;
            GLI_vReportD3DError(hr);
            return 0;
        }
    }
    if (GLI_g_ulNbObjectVertices >= GLI_g_a2_ulMaxObjectVertices[GLI_g_cCurrentVertexBuffers])
    {
        GLI_g_cCurrentVertexBuffers++;
        GLI_g_lNbObjectFloats = 0;
        GLI_g_lNbObjectColors = 0;
        GLI_g_ulNbObjectVertices = 0;
    }
    if (FAILED(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]->lpVtbl->Lock(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers], 0, 0, (BYTE **)&p_xVertex, D3DLOCK_DISCARD)))
    {
        GLI_vReleaseColorBuffers();
        GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]->lpVtbl->Release(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]);
        p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
        GLI_g_ucVertexBufferLockFlags &= ~2;
        return 0;
    }
    p_xVertex += GLI_g_lNbObjectFloats;
    if (GLI_g_lColorsHaveOwnStream)
    {
        for (i = 0; i < GLI_g_lNbColorBuffers; i++)
        {
            if (FAILED(GLI_g_a2_p_stVertexBuffers[i][GLI_g_cCurrentVertexBuffers]->lpVtbl->Lock(GLI_g_a2_p_stVertexBuffers[i][GLI_g_cCurrentVertexBuffers], 0, 0, (BYTE **)&a5_p_ulColor[i], D3DLOCK_DISCARD)))
            {
                GLI_vReleaseColorBuffers();
                GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]->lpVtbl->Release(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]);
                p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
                GLI_g_ucVertexBufferLockFlags &= ~2;
                return 0;
            }
            a5_p_ulColor[i] += GLI_g_lNbObjectColors;
        }
    }
    if (fn_bLevelHasTransitionMemory() && p_vUnknown2)
        GAM_fn_vSetEngineInTransitionMode();
    lNbVertices = xNbMax;
    p_stBuffers = (struct GLI_tdstElementBuffers_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstElementBuffers_) + (p_stElement->xNbUVStages + 1) * lNbVertices * sizeof(short), 1);
    if (fn_bLevelHasTransitionMemory() && p_vUnknown2)
        GAM_fn_vSetEngineInLevelMode();
    if (p_stBuffers == NULL)
    {
        GLI_vReleaseColorBuffers();
        GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]->lpVtbl->Release(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]);
        p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
        GLI_g_ucVertexBufferLockFlags &= ~2;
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
            p_stBuffers->a5_p_stUVBuffer[i] = GLI_g_a2_p_stVertexBuffers[i][GLI_g_cCurrentVertexBuffers];
        else
            p_stBuffers->a5_p_stUVBuffer[i] = NULL;
    }
    for (i = (short)GLI_g_lNbColorBuffers; i < 5; i++)
        p_stBuffers->a5_p_stUVBuffer[i] = NULL;
    if (FAILED(p_stIndexBuffer->lpVtbl->Lock(p_stIndexBuffer, 0, 0, (BYTE **)&p_xIndex, D3DLOCK_DISCARD)))
    {
        p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
        GLI_g_ucVertexBufferLockFlags &= ~2;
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
        if (p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Operator != 3
            && (!hObject->d_dfVertexTransparency || hObject->ucTransparencyIsDeformed || !hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulSetMaterialFunction]))
        {
            if (p_stElement->ulMultiTextureFunction == 3 || p_stElement->ulMultiTextureFunction == 4 || p_stElement->ulMultiTextureFunction == 6)
            {
                d_ulLightMapColor = (unsigned long *)HMU_fn_p_vMalloc(ISI_fn_xGetNbVertexRLI(hRLI) * sizeof(unsigned long), 1);
                FUN_00587860(d_ulLightMapColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), NULL);
            }
            FUN_00587b40(d_ulColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), NULL);
        }
        else
            FUN_00587b40(d_ulColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), GLI_g_a_xLightMap);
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
                    if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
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
                        if ((p_stElement->ulMultiTextureFunction == 3 || p_stElement->ulMultiTextureFunction == 4 || p_stElement->ulMultiTextureFunction == 6) && l < 2 && d_ulLightMapColor)
                        {
                            if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint] | 0xFF000000;
                            else
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint];
                            if (hObject->d_dfVertexTransparency && hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction])
                                *a5_p_ulColor[l] = (*a5_p_ulColor[l] & 0xFFFFFF) | ((unsigned long)(long)(hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction][*p_xPoint] * 255.0f) << 24);
                        }
                        else
                        {
                            if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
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
                        if ((p_stElement->ulMultiTextureFunction == 3 || p_stElement->ulMultiTextureFunction == 4 || p_stElement->ulMultiTextureFunction == 6) && d_ulLightMapColor)
                        {
                            if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint] | 0xFF000000;
                            else
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint];
                        }
                        else
                        {
                            if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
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
                for (; k < GLI_g_lNbVertexBuffers; k++)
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
                        if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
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
                if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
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
                    if ((p_stElement->ulMultiTextureFunction == 3 || p_stElement->ulMultiTextureFunction == 4 || p_stElement->ulMultiTextureFunction == 6) && j < 2 && d_ulLightMapColor)
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xOptimizedVertices[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xOptimizedVertices[0][xFace]];
                        if (hObject->d_dfVertexTransparency && !hObject->ucTransparencyIsDeformed && hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction])
                            *a5_p_ulColor[j] = (*a5_p_ulColor[j] & 0xFFFFFF) | ((unsigned long)(long)(hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction][p_stElement->a2_d_xOptimizedVertices[0][xFace]] * 255.0f) << 24);
                    }
                    else
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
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
                if (GLI_g_lColorsHaveOwnStream && p_stElement->ulMultiTextureFunction != 6)
                {
                    if ((p_stElement->ulMultiTextureFunction == 3 || p_stElement->ulMultiTextureFunction == 4) && d_ulLightMapColor)
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xOptimizedVertices[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xOptimizedVertices[0][xFace]];
                    }
                    else
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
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
            for (; k < GLI_g_lNbVertexBuffers; k++)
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
    if ((p_stElement->ulMultiTextureFunction == 3 || p_stElement->ulMultiTextureFunction == 4 || p_stElement->ulMultiTextureFunction == 6) && d_ulLightMapColor)
        HMU_fn_vFree((void **)&d_ulLightMapColor, 1);
    if (p_vUnknown3)
        p_stBuffers->p_vUnknown0C = GLI_g_a2_p_vVertexCopies[GLI_g_cCurrentVertexBuffers];
    else
        p_stBuffers->p_vUnknown0C = NULL;
    if (FAILED(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]->lpVtbl->Unlock(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers])))
    {
        GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]->lpVtbl->Release(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]);
        HMU_fn_vFree((void **)&p_stBuffers, 1);
        GLI_g_ucVertexBufferLockFlags &= ~2;
        return 0;
    }
    if (GLI_g_lColorsHaveOwnStream)
    {
        for (i = 0; i < GLI_g_lNbColorBuffers; i++)
        {
            if (FAILED(GLI_g_a2_p_stVertexBuffers[i][GLI_g_cCurrentVertexBuffers]->lpVtbl->Unlock(GLI_g_a2_p_stVertexBuffers[i][GLI_g_cCurrentVertexBuffers])))
            {
                GLI_g_a2_p_stVertexBuffers[i][GLI_g_cCurrentVertexBuffers]->lpVtbl->Release(GLI_g_a2_p_stVertexBuffers[i][GLI_g_cCurrentVertexBuffers]);
                HMU_fn_vFree((void **)&p_stBuffers, 1);
                GLI_g_ucVertexBufferLockFlags &= ~2;
                return 0;
            }
        }
    }
    if (FAILED(p_stIndexBuffer->lpVtbl->Unlock(p_stIndexBuffer)))
    {
        GLI_vReleaseColorBuffers();
        GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]->lpVtbl->Release(GLI_g_a2_p_stObjectVertexBuffers[GLI_g_cCurrentVertexBuffers]);
        p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
        HMU_fn_vFree((void **)&p_stBuffers, 1);
        GLI_g_ucVertexBufferLockFlags &= ~2;
        return 0;
    }
    GLI_g_ucVertexBufferLockFlags &= ~2;
    p_stBuffers->lUnknown3C = 0;
    p_stElement->p_xSpecialValue = (int)p_stBuffers;
    return 1;
}

long FUN_00488210(ACP_tdxHandleOfObject hObject, void* p_vUnknown1, void* p_vUnknown2, void* p_vUnknown3)
{
    short xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00487170(hObject, p_vUnknown1, xElement, p_vUnknown2, p_vUnknown3);
            break;
        }
    }
    return 1;
}

#include "ISI.h"

long FUN_00488260(ACP_tdxHandleOfObject hObject, void *hRLI, short xElement, long lNbPoints, unsigned char bUnknown)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    unsigned long *d_ulColor;
    float *d_xLightMapU;
    struct GLI_tdstElementBuffers_ *p_stBuffers;
    IDirect3DVertexBuffer8 *p_stVertexBuffer;
    IDirect3DIndexBuffer8 *p_stIndexBuffer;
    float *p_xVertex;
    float *d_xVertex;
    short *p_xIndex;
    unsigned short *p_xBufferIndex;
    short *p_xPoint;
    short *p_xUV;
    short *p_xColor;
    unsigned long ulVertexSize, ulSize;
    D3DVERTEXBUFFER_DESC stDesc;
    short xNbMax, xNbVertices;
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
        p_stElement->ulMultiTextureFunction = 0;
    }
    stDesc.Usage = D3DUSAGE_DYNAMIC;
    if (!GLI_bIsTnL())
        stDesc.Usage |= D3DUSAGE_SOFTWAREPROCESSING;
    if (hRLI != NULL)
    {
        stDesc.FVF = D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_DIFFUSE;
        ulVertexSize = 7;
    }
    else
    {
        stDesc.FVF = D3DFVF_XYZ | D3DFVF_NORMAL;
        ulVertexSize = 6;
    }
    lStage = -1;
    do
    {
        lStage++;
    } while (p_stElement->hVisualMaterial->a_stMultiMaterial[lStage].c_Flags & 0x40);
    if (hRLI == NULL || bUnknown)
        p_stElement->xNbUVStages++;
    if (p_stElement->hVisualMaterial->ulMultiTextureType == 2)
        stDesc.FVF |= D3DFVF_TEX2;
    else
    {
        switch (p_stElement->xNbUVStages)
        {
        case 0:
            stDesc.FVF |= D3DFVF_TEX0;
            break;
        case 1:
            stDesc.FVF |= D3DFVF_TEX1;
            break;
        case 2:
            stDesc.FVF |= D3DFVF_TEX2;
            break;
        case 3:
            stDesc.FVF |= D3DFVF_TEX3;
            break;
        case 4:
            stDesc.FVF |= D3DFVF_TEX4;
            break;
        case 5:
            stDesc.FVF |= D3DFVF_TEX5;
            break;
        }
        for (i = 0; i < p_stElement->xNbUVStages; i++)
            ulVertexSize += 2;
    }
    if (hRLI == NULL || bUnknown)
        p_stElement->xNbUVStages--;
    if (p_stElement->xNumberOfIndexsUsed == 0)
        p_stElement->xNumberOfIndexsUsed = hObject->xNbPoints;
    xNbMax = (short)GLI_ulComputeNbVerticesOfElement(p_stElement);
    lNbVertices = xNbMax;
    ulSize = lNbVertices * ulVertexSize * 4;
    while (GLI_g_ucVertexBufferLockFlags & 1)
        ;
    GLI_g_ucVertexBufferLockFlags |= 2;
    {
        HRESULT hr = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, ulSize, stDesc.Usage, stDesc.FVF, D3DPOOL_DEFAULT, &p_stVertexBuffer);
        if (FAILED(hr))
        {
            GLI_g_ucVertexBufferLockFlags &= ~2;
            GLI_vReportD3DError(hr);
            return 0;
        }
    }
    {
        HRESULT hr = GLI_g_p_stD3DDevice->lpVtbl->CreateIndexBuffer(GLI_g_p_stD3DDevice, p_stElement->xNbFaces * 3 * 2, stDesc.Usage, D3DFMT_INDEX16, D3DPOOL_SYSTEMMEM, &p_stIndexBuffer);
        if (FAILED(hr))
        {
            GLI_g_ucVertexBufferLockFlags &= ~2;
            GLI_vReportD3DError(hr);
            return 0;
        }
    }
    d_ulColor = NULL;
    d_xLightMapU = NULL;
    if (FAILED(p_stVertexBuffer->lpVtbl->Lock(p_stVertexBuffer, 0, 0, (BYTE **)&p_xVertex, D3DLOCK_DISCARD)))
    {
        p_stVertexBuffer->lpVtbl->Release(p_stVertexBuffer);
        GLI_g_ucVertexBufferLockFlags &= ~2;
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
        p_stVertexBuffer->lpVtbl->Release(p_stVertexBuffer);
        p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
        GLI_g_ucVertexBufferLockFlags &= ~2;
        return 0;
    }
    p_stBuffers->ulLastCoefChangeCounter = 2;
    p_stBuffers->p_stVertexBuffer = p_stVertexBuffer;
    p_stBuffers->p_stIndexBuffer = p_stIndexBuffer;
    p_stBuffers->ulVertexSize = ulVertexSize * 4;
    p_stBuffers->ulFVF = stDesc.FVF;
    p_stBuffers->lUnknown3C = 0;
    p_stBuffers->ulFirstVertex = 0;
    p_stBuffers->ulFirstPoint = 0;
    p_stBuffers->p_vUnknown0C = NULL;
    for (i = 0; i < 5; i++)
        p_stBuffers->a5_p_stUVBuffer[i] = NULL;
    if (FAILED(p_stIndexBuffer->lpVtbl->Lock(p_stIndexBuffer, 0, 0, (BYTE **)&p_xIndex, D3DLOCK_DISCARD)))
    {
        p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
        GLI_g_ucVertexBufferLockFlags &= ~2;
        return 0;
    }
    p_xBufferIndex = (unsigned short *)p_stBuffers->a_xIndex;
    p_xPoint = (short *)p_stElement->d_stListOfFacesTripled;
    p_xUV = (short *)p_stElement->d_stListOfFacesTripledIndexUV;
    if (hRLI != NULL)
    {
        d_ulColor = (unsigned long *)HMU_fn_p_vMalloc(ISI_fn_xGetNbVertexRLI(hRLI) * sizeof(unsigned long), 1);
        p_xColor = (short *)ISI_fn_dGetVertexRLI(hRLI);
        if (bUnknown)
            d_xLightMapU = (float *)ISI_fn_dGetVertexRLILODLightMapU(hRLI, 0);
        if (p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Operator != 3
            && (!hObject->d_dfVertexTransparency || hObject->ucTransparencyIsDeformed || hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulSetMaterialFunction] == NULL))
        {
            if (GLI_g_stCaps.ulMaxStreams && bUnknown)
                FUN_00587730(d_ulColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), d_xLightMapU);
            else
                FUN_00587b40(d_ulColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), d_xLightMapU);
        }
        else
            FUN_00587b40(d_ulColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), GLI_g_a_xLightMap);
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
                if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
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
            if (p_stElement->hVisualMaterial->ulMultiTextureType != 2 && hRLI != NULL && bUnknown)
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
            if (p_stElement->hVisualMaterial->ulMultiTextureType == 2 && p_stElement->xNbUVStages == 1)
                p_xVertex += 2;
            xNbVertices++;
        }
        p_xIndex++;
        p_xPoint++;
        p_xUV++;
    }
    if (GLI_M_bIsEffectActive(GLI_C_lEffectWaterCircles) && FUN_00492580(p_stElement))
    {
        FUN_004914f0(p_stElement->hVisualMaterial->a_stMultiMaterial[DAT_007e639c].pst_Texture->uwRealWidth);
        FUN_004918b0(stDesc.FVF, d_xVertex, 4, lNbVertices, p_stElement->xNbFaces, (unsigned long)p_stIndexBuffer);
        if (DAT_007e639c == 0)
            p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties |= 0x200;
        else
            p_stElement->hVisualMaterial->a_stMultiMaterial[DAT_007e639c].c_Operator = 10;
    }
    if (GLI_M_bIsEffectActive(GLI_C_lEffectHeat) && FUN_0049a3d0(p_stElement))
    {
        FUN_00499fd0(p_stElement->hVisualMaterial->a_stMultiMaterial[DAT_007e3a80].pst_Texture->uwRealWidth);
        FUN_0049a010((unsigned long)p_stElement->hVisualMaterial);
    }
    if (hRLI != NULL && bUnknown)
        p_stBuffers->ulLightMapUVStage = p_stElement->xNbUVStages;
    else
        p_stBuffers->ulLightMapUVStage = (unsigned long)-1;
    if (d_ulColor != NULL)
        HMU_fn_vFree((void **)&d_ulColor, 1);
    if (FAILED(p_stVertexBuffer->lpVtbl->Unlock(p_stVertexBuffer)))
    {
        p_stVertexBuffer->lpVtbl->Release(p_stVertexBuffer);
        HMU_fn_vFree((void **)&p_stBuffers, 1);
        GLI_g_ucVertexBufferLockFlags &= ~2;
        return 0;
    }
    if (FAILED(p_stIndexBuffer->lpVtbl->Unlock(p_stIndexBuffer)))
    {
        p_stVertexBuffer->lpVtbl->Release(p_stVertexBuffer);
        p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
        HMU_fn_vFree((void **)&p_stBuffers, 1);
        GLI_g_ucVertexBufferLockFlags &= ~2;
        return 0;
    }
    GLI_g_ucVertexBufferLockFlags &= ~2;
    p_stElement->p_xSpecialValue = (int)p_stBuffers;
    return 1;
}

BOOL FUN_00488b30(ACP_tdxHandleOfObject hObject, IDirect3DVertexBuffer8** p_p_stVertexBuffer, void** p_p_vVertex)
{
    short                    xElement;
    long                     bFirst = TRUE;
    unsigned long            ulVertexSize = 0;
    struct _D3DVERTEXBUFFER_DESC     stDesc;
    struct GLI_tdstElementBuffers_  *p_stBuffers;

    *p_p_stVertexBuffer = NULL;
    stDesc.Usage = D3DUSAGE_DYNAMIC;
    if (!GLI_bIsTnL())
        stDesc.Usage |= D3DUSAGE_SOFTWAREPROCESSING;
    stDesc.Size = 0;
    stDesc.FVF = 0;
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
            stDesc.Size += p_stBuffers->ulVertexSize * p_stBuffers->ulNbPoints;
            stDesc.FVF = p_stBuffers->ulFVF;
        }
    }
    while (GLI_g_ucVertexBufferLockFlags & 1)
        ;
    GLI_g_ucVertexBufferLockFlags |= 2;
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, stDesc.Size, stDesc.Usage, stDesc.FVF, D3DPOOL_DEFAULT, p_p_stVertexBuffer)))
    {
        GLI_g_ucVertexBufferLockFlags &= ~2;
        return FALSE;
    }
    if (FAILED((*p_p_stVertexBuffer)->lpVtbl->Lock(*p_p_stVertexBuffer, 0, 0, (BYTE **)p_p_vVertex, D3DLOCK_DISCARD)))
    {
        (*p_p_stVertexBuffer)->lpVtbl->Release(*p_p_stVertexBuffer);
        GLI_g_ucVertexBufferLockFlags &= ~2;
        return FALSE;
    }
    GLI_g_ucVertexBufferLockFlags &= ~2;
    return TRUE;
}

BOOL FUN_00488ca0(ACP_tdxHandleOfObject hDestObject, ACP_tdxHandleOfObject hObject, short xElement, IDirect3DVertexBuffer8* p_stVertexBuffer, void* p_vVertex, long* p_lOffset)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stDestElement = (struct GEO_tdstElementIndexedTriangles_ *)hDestObject->d_stListOfElements[xElement];
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    struct GLI_tdstElementBuffers_ *p_stBuffers = (struct GLI_tdstElementBuffers_ *)p_stElement->p_xSpecialValue;
    struct GLI_tdstElementBuffers_ *p_stNewBuffers;
    IDirect3DIndexBuffer8  *p_stNewIndexBuffer;
    unsigned long           ulUsage;
    float                  *p_fSource, *p_fDest;
    short                  *p_xNewIndex, *p_xIndex;
    long                    i;

    ulUsage = D3DUSAGE_DYNAMIC;
    if (!GLI_bIsTnL())
        ulUsage |= D3DUSAGE_SOFTWAREPROCESSING;
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateIndexBuffer(GLI_g_p_stD3DDevice, p_stElement->xNbFaces * 3 * 2, ulUsage, D3DFMT_INDEX16, D3DPOOL_SYSTEMMEM, &p_stNewIndexBuffer)))
        return FALSE;
    GAM_fn_vPushAllocMode(0);
    p_stNewBuffers = (struct GLI_tdstElementBuffers_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstElementBuffers_) + (p_stElement->xNbUVStages + 1) * p_stBuffers->ulNbPoints * sizeof(short), 1);
    GAM_fn_vPopAllocMode();
    if (p_stNewBuffers == NULL)
    {
        p_stNewIndexBuffer->lpVtbl->Release(p_stNewIndexBuffer);
        return FALSE;
    }
    p_stNewBuffers->ulLastCoefChangeCounter = p_stBuffers->ulLastCoefChangeCounter;
    p_stNewBuffers->p_stVertexBuffer = p_stVertexBuffer;
    p_stNewBuffers->p_vUnknown0C = p_stBuffers->p_vUnknown0C;
    p_stNewBuffers->p_stIndexBuffer = p_stNewIndexBuffer;
    p_stNewBuffers->ulVertexSize = p_stBuffers->ulVertexSize;
    p_stNewBuffers->ulFVF = p_stBuffers->ulFVF;
    p_stNewBuffers->lUnknown3C = p_stBuffers->lUnknown3C;
    p_stNewBuffers->ulFirstVertex = *p_lOffset;
    p_stNewBuffers->ulFirstPoint = p_stBuffers->ulFirstVertex;
    p_stNewBuffers->ulNbPoints = p_stBuffers->ulNbPoints;
    p_stNewBuffers->ulLightMapUVStage = p_stBuffers->ulLightMapUVStage;
    for (i = 0; i < 5; i++)
        p_stNewBuffers->a5_p_stUVBuffer[i] = NULL;
    memcpy(p_stNewBuffers->a_xIndex, p_stBuffers->a_xIndex, (p_stElement->xNbUVStages + 1) * p_stBuffers->ulNbPoints * sizeof(short));
    if (FAILED(p_stNewIndexBuffer->lpVtbl->Lock(p_stNewIndexBuffer, 0, 0, (BYTE **)&p_xNewIndex, D3DLOCK_DISCARD)))
    {
        p_stNewIndexBuffer->lpVtbl->Release(p_stNewIndexBuffer);
        HMU_fn_vFree((void **)&p_stNewBuffers, 1);
        return FALSE;
    }
    if (FAILED(p_stBuffers->p_stVertexBuffer->lpVtbl->Lock(p_stBuffers->p_stVertexBuffer, 0, 0, (BYTE **)&p_fSource, D3DLOCK_READONLY)))
    {
        p_stNewIndexBuffer->lpVtbl->Release(p_stNewIndexBuffer);
        HMU_fn_vFree((void **)&p_stNewBuffers, 1);
        return FALSE;
    }
    p_fSource += (p_stBuffers->ulVertexSize >> 2) * p_stBuffers->ulFirstVertex;
    p_fDest = (float *)p_vVertex + (p_stBuffers->ulVertexSize >> 2) * *p_lOffset;
    *p_lOffset += p_stBuffers->ulNbPoints;
    if (FAILED(p_stBuffers->p_stIndexBuffer->lpVtbl->Lock(p_stBuffers->p_stIndexBuffer, 0, 0, (BYTE **)&p_xIndex, D3DLOCK_READONLY)))
    {
        p_stNewIndexBuffer->lpVtbl->Release(p_stNewIndexBuffer);
        HMU_fn_vFree((void **)&p_stNewBuffers, 1);
        return FALSE;
    }
    memcpy(p_fDest, p_fSource, p_stBuffers->ulVertexSize * p_stBuffers->ulNbPoints);
    memcpy(p_xNewIndex, p_xIndex, p_stElement->xNbFaces * 3 * sizeof(short));
    if (FAILED(p_stNewIndexBuffer->lpVtbl->Unlock(p_stNewIndexBuffer)))
    {
        p_stNewIndexBuffer->lpVtbl->Release(p_stNewIndexBuffer);
        HMU_fn_vFree((void **)&p_stNewBuffers, 1);
        return FALSE;
    }
    if (FAILED(p_stBuffers->p_stVertexBuffer->lpVtbl->Unlock(p_stBuffers->p_stVertexBuffer)))
    {
        p_stNewIndexBuffer->lpVtbl->Release(p_stNewIndexBuffer);
        HMU_fn_vFree((void **)&p_stNewBuffers, 1);
        return FALSE;
    }
    if (FAILED(p_stBuffers->p_stIndexBuffer->lpVtbl->Unlock(p_stBuffers->p_stIndexBuffer)))
    {
        p_stNewIndexBuffer->lpVtbl->Release(p_stNewIndexBuffer);
        HMU_fn_vFree((void **)&p_stNewBuffers, 1);
        return FALSE;
    }
    p_stDestElement->p_xSpecialValue = (int)p_stNewBuffers;
    return TRUE;
}

long FUN_00488f40(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00488f80(hObject, xElement);
            break;
        }
    }
    return 1;
}

long FUN_00488f80(ACP_tdxHandleOfObject hObject, short xElement)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    GLI_tdstElementBuffers *p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->p_xSpecialValue;

    while (p_stBuffers->p_stVertexBuffer->lpVtbl->Release(p_stBuffers->p_stVertexBuffer) != 0)
        ;
    while (p_stBuffers->p_stIndexBuffer->lpVtbl->Release(p_stBuffers->p_stIndexBuffer) != 0)
        ;
    HMU_fn_vFree((void **)&p_stBuffers, 1);
    p_stElement->p_xSpecialValue = 0;
    return 1;
}

long FUN_00488fe0(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00489020(hObject, xElement);
            break;
        }
    }
    return 1;
}

long FUN_00489020(ACP_tdxHandleOfObject hObject, short xElement)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    struct GLI_tdstElementBuffers_ *p_stBuffers;
    IDirect3DVertexBuffer8 *p_stVertexBuffer;
    IDirect3DIndexBuffer8  *p_stIndexBuffer;
    unsigned long           ulFVF, ulVertexSize, ulSize;
    HRESULT                 hr;
    short                   i;
    struct _D3DVERTEXBUFFER_DESC    stDesc;

    stDesc.Usage = D3DUSAGE_DYNAMIC;
    if (!GLI_bIsTnL())
        stDesc.Usage |= D3DUSAGE_SOFTWAREPROCESSING;
    ulFVF = D3DFVF_XYZ | D3DFVF_NORMAL;
    ulVertexSize = 6;
    switch (p_stElement->xNbUVStages)
    {
    case 0:
        ulFVF |= D3DFVF_TEX0;
        break;
    case 1:
        ulFVF |= D3DFVF_TEX1;
        break;
    case 2:
        ulFVF |= D3DFVF_TEX2;
        break;
    case 3:
        ulFVF |= D3DFVF_TEX3;
        break;
    case 4:
        ulFVF |= D3DFVF_TEX4;
        break;
    case 5:
        ulFVF |= D3DFVF_TEX5;
        break;
    }
    for (i = 0; i < p_stElement->xNbUVStages; i++)
        ulVertexSize += 2;
    p_stElement->xNumberOfIndexsUsed = hObject->xNbPoints;
    ulSize = hObject->xNbPoints * ulVertexSize * 4;
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, ulSize, stDesc.Usage, ulFVF, D3DPOOL_DEFAULT, &p_stVertexBuffer);
    if (FAILED(hr))
    {
        GLI_vReportD3DError(hr);
        return 0;
    }
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateIndexBuffer(GLI_g_p_stD3DDevice, p_stElement->xNbFaces * 3 * 2, stDesc.Usage, D3DFMT_INDEX16, D3DPOOL_SYSTEMMEM, &p_stIndexBuffer);
    if (FAILED(hr))
    {
        GLI_vReportD3DError(hr);
        return 0;
    }
    p_stBuffers = (struct GLI_tdstElementBuffers_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstElementBuffers_) + (p_stElement->xNbUVStages + 1) * hObject->xNbPoints * sizeof(short), 1);
    if (p_stBuffers == NULL)
    {
        p_stVertexBuffer->lpVtbl->Release(p_stVertexBuffer);
        return 0;
    }
    p_stBuffers->ulNbPoints = hObject->xNbPoints;
    p_stBuffers->p_stVertexBuffer = p_stVertexBuffer;
    p_stBuffers->p_stIndexBuffer = p_stIndexBuffer;
    p_stBuffers->ulFVF = ulFVF;
    p_stBuffers->ulFirstVertex = 0;
    p_stBuffers->ulVertexSize = ulVertexSize * 4;
    p_stBuffers->ulFirstPoint = 0;
    p_stBuffers->p_vUnknown0C = NULL;
    p_stBuffers->lUnknown3C = 0;
    for (i = 0; i < 5; i++)
        p_stBuffers->a5_p_stUVBuffer[i] = NULL;
    p_stElement->p_xSpecialValue = (int)p_stBuffers;
    return 1;
}

long FUN_004891c0(ACP_tdxHandleOfObject hObject, void *hRLI)
{
    short                            xElement;
    struct GEO_tdstElementIndexedTriangles_ *p_stElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00488260(hObject, hRLI, xElement, hObject->xNbPoints, 1);
            p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
            if (p_stElement != NULL)
            {
                if (FUN_004997b0(p_stElement))
                {
                    FUN_00499630(hObject, p_stElement, hRLI);
                    p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties |= 0x1000;
                }
                if (FUN_00497ac0(p_stElement))
                {
                    FUN_00497980(p_stElement);
                    p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties |= 0x2000;
                }
                if (FUN_004975e0(p_stElement))
                {
                    FUN_00497590(p_stElement);
                    p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties |= 0x4000;
                }
            }
            break;
        }
    }
    return 1;
}

long FUN_00489280(ACP_tdxHandleOfObject hDestObject, ACP_tdxHandleOfObject hObject)
{
    short xElement;
    BOOL bLocked;
    long lOffset = 0;
    void *p_vVertex;
    IDirect3DVertexBuffer8 *p_stVertexBuffer;

    bLocked = FUN_00488b30(hObject, &p_stVertexBuffer, &p_vVertex);
    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            if (bLocked)
            {
                if (!FUN_00488ca0(hDestObject, hObject, xElement, p_stVertexBuffer, p_vVertex, &lOffset))
                {
                    p_stVertexBuffer->lpVtbl->Unlock(p_stVertexBuffer);
                    p_stVertexBuffer->lpVtbl->Release(p_stVertexBuffer);
                    FUN_00488260(hDestObject, 0, xElement, hDestObject->xNbPoints, 1);
                    return 0;
                }
            }
            else
                FUN_00488260(hDestObject, 0, xElement, hDestObject->xNbPoints, 1);
            break;
        }
    }
    if (bLocked)
        p_stVertexBuffer->lpVtbl->Unlock(p_stVertexBuffer);
    return 1;
}

void FUN_00489350(ACP_tdxHandleOfObject hObject, short xElement, long lDrawMask)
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
            while (p_stBuffers->p_stVertexBuffer->lpVtbl->Release(p_stBuffers->p_stVertexBuffer) != 0)
                ;
            for (i = 0; i < 5; i++)
            {
                if (p_stBuffers->a5_p_stUVBuffer[i] != NULL)
                {
                    while (p_stBuffers->a5_p_stUVBuffer[i]->lpVtbl->Release(p_stBuffers->a5_p_stUVBuffer[i]) != 0)
                        ;
                }
            }
        }
        while (p_stBuffers->p_stIndexBuffer->lpVtbl->Release(p_stBuffers->p_stIndexBuffer) != 0)
            ;
        p_vShared = p_stBuffers->p_vUnknown0C;
        if (p_vShared != NULL && lDrawMask)
        {
            p_hObject = GLI_g_d_hObjectsWithBuffers;
            p_hLastObject = p_hObject + GLI_g_lNbObjectsWithBuffers;
            HMU_fn_vFree(&p_stBuffers->p_vUnknown0C, 1);
            for (; p_hObject < p_hLastObject; p_hObject++)
            {
                for (i = 0; i < (*p_hObject)->xNbElements; i++)
                {
                    if ((*p_hObject)->d_xListOfElementsTypes[i] == GEO_C_xElementIndexedTriangles)
                    {
                        p_stOther = (GLI_tdstElementBuffers *)((struct GEO_tdstElementIndexedTriangles_ *)(*p_hObject)->d_stListOfElements[i])->p_xSpecialValue;
                        if (p_stOther != NULL && p_stOther->p_vUnknown0C == p_vShared)
                            p_stOther->p_vUnknown0C = NULL;
                    }
                }
            }
        }
        HMU_fn_vFree((void **)&p_stBuffers, 1);
    }
    ((struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement])->p_xSpecialValue = 0;
    if (FUN_00492580(p_stElement))
        FUN_00491810();
    if (FUN_0049a3d0(p_stElement))
        FUN_0049a250();
}

void GLI_DRV_vFreeVertexBuffersForElementsInObject(ACP_tdxHandleOfObject hObject, long lDrawMask)
{
    short xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00489350(hObject, xElement, lDrawMask);
            break;
        }
    }
}

long FUN_004894f0(ACP_tdxHandleOfObject hObject)
{
    return FUN_00488fe0(hObject);
}

long FUN_00489500(ACP_tdxHandleOfObject hObject)
{
    return FUN_00488f40(hObject);
}

void FUN_00489510(short xElement, ACP_tdxHandleOfObject hObject)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    struct GLI_tdstElementBuffers_ *p_stBuffers = (struct GLI_tdstElementBuffers_ *)p_stElement->p_xSpecialValue;
    IDirect3DVertexBuffer8 *p_stVertexBuffer = p_stBuffers->p_stVertexBuffer;
    IDirect3DIndexBuffer8  *p_stIndexBuffer = p_stBuffers->p_stIndexBuffer;
    struct _D3DVERTEXBUFFER_DESC    stDesc;
    unsigned char           ucVertexSize = 6;
    float                  *p_fVertex;
    short                  *p_xIndex;
    struct MTH3D_tdstVector_       *p_stPoint, *p_stNormal;
    struct ACP_tdst2DUVValues_ *p_stUV;
    short                   i, j;

    if (FAILED(p_stVertexBuffer->lpVtbl->GetDesc(p_stVertexBuffer, &stDesc)))
        return;
    if ((stDesc.FVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX1)
        ucVertexSize += 2;
    if ((stDesc.FVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX2)
        ucVertexSize += 4;
    if ((stDesc.FVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX3)
        ucVertexSize += 6;
    if ((stDesc.FVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX4)
        ucVertexSize += 8;
    if ((stDesc.FVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX5)
        ucVertexSize += 10;
    p_stPoint = hObject->d_stListOfPoints;
    p_stNormal = hObject->d_stListOfPointsNormals;
    p_stUV = p_stElement->d_stListOfElementUV;
    if (FAILED(p_stVertexBuffer->lpVtbl->Lock(p_stVertexBuffer, 0, 0, (BYTE **)&p_fVertex, 0)))
        return;
    if (FAILED(p_stIndexBuffer->lpVtbl->Lock(p_stIndexBuffer, 0, 0, (BYTE **)&p_xIndex, 0)))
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
    p_stVertexBuffer->lpVtbl->Unlock(p_stVertexBuffer);
    p_stIndexBuffer->lpVtbl->Unlock(p_stIndexBuffer);
}

void FUN_004896e0(short xElement, ACP_tdxHandleOfObject hObject, unsigned char bNormals)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    struct GLI_tdstElementBuffers_ *p_stBuffers = (struct GLI_tdstElementBuffers_ *)p_stElement->p_xSpecialValue;
    IDirect3DVertexBuffer8 *p_stVertexBuffer = p_stBuffers->p_stVertexBuffer;
    short *p_xIndex = p_stBuffers->a_xIndex;
    float *p_xVertex;
    unsigned char ucSize;
    unsigned short uwNbPoints;

    ucSize = 6;
    if (p_stBuffers->ulFVF & D3DFVF_DIFFUSE)
        ucSize = 7;
    if ((p_stBuffers->ulFVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX1)
        ucSize += 2;
    else if ((p_stBuffers->ulFVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX2)
        ucSize += 4;
    else if ((p_stBuffers->ulFVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX3)
        ucSize += 6;
    else if ((p_stBuffers->ulFVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX4)
        ucSize += 8;
    if (!(p_stBuffers->ulFVF & D3DFVF_NORMAL))
        ucSize -= 3;
    if (FAILED(p_stVertexBuffer->lpVtbl->Lock(p_stVertexBuffer, p_stBuffers->ulFirstVertex * ucSize * sizeof(float), p_stBuffers->ulNbPoints * ucSize * sizeof(float), (BYTE **)&p_xVertex, 0)))
        return;
    uwNbPoints = (unsigned short)p_stBuffers->ulNbPoints;
    do
    {
        ((struct MTH3D_tdstVector_ *)p_xVertex)[0] = hObject->d_stListOfPoints[*p_xIndex];
        if (bNormals)
            ((struct MTH3D_tdstVector_ *)p_xVertex)[1] = hObject->d_stListOfPointsNormals[*p_xIndex];
        p_xVertex += ucSize;
        p_xIndex += p_stElement->xNbUVStages + 1;
    } while (--uwNbPoints);
    p_stVertexBuffer->lpVtbl->Unlock(p_stVertexBuffer);
}

void FUN_00489850(ACP_tdxHandleOfObject hObject, unsigned char bUnknown)
{
    IDirect3DVertexBuffer8 *p_stVertexBuffer = NULL;
    struct GEO_tdstElementIndexedTriangles_ *p_stElement;
    struct GLI_tdstElementBuffers_ *p_stBuffers;
    D3DVERTEXBUFFER_DESC stDesc;
    BYTE *p_ucLocked;
    float *p_xVertex;
    short *p_xIndex;
    unsigned char ucSize;
    unsigned short uwNbPoints;
    long bSeparate = 0;
    short i;

    for (i = 0; i < hObject->xNbElements && !bSeparate; i++)
    {
        if (hObject->d_xListOfElementsTypes[i] == GEO_C_xElementIndexedTriangles)
        {
            p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[i];
            if (!(p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Flags & 0x20))
            {
                p_stBuffers = (struct GLI_tdstElementBuffers_ *)p_stElement->p_xSpecialValue;
                if (p_stVertexBuffer == NULL)
                    p_stVertexBuffer = p_stBuffers->p_stVertexBuffer;
                else if (p_stBuffers->p_stVertexBuffer != p_stVertexBuffer)
                    bSeparate = 1;
                if (p_stBuffers->p_vUnknown0C == NULL)
                    bSeparate = 1;
            }
        }
    }
    if (bSeparate)
    {
        for (i = 0; i < hObject->xNbElements; i++)
        {
            if (hObject->d_xListOfElementsTypes[i] == GEO_C_xElementIndexedTriangles
             && !(((struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[i])->hVisualMaterial->a_stMultiMaterial[0].c_Flags & 0x20))
                FUN_004896e0(i, hObject, bUnknown);
        }
        return;
    }
    for (i = 0; i < hObject->xNbElements; i++)
    {
        if (hObject->d_xListOfElementsTypes[i] != GEO_C_xElementIndexedTriangles)
            continue;
        p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[i];
        if (p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Flags & 0x20)
            continue;
        p_stBuffers = (struct GLI_tdstElementBuffers_ *)p_stElement->p_xSpecialValue;
        ucSize = 6;
        if (p_stBuffers->ulFVF & D3DFVF_DIFFUSE)
            ucSize = 7;
        if ((p_stBuffers->ulFVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX1)
            ucSize += 2;
        else if ((p_stBuffers->ulFVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX2)
            ucSize += 4;
        else if ((p_stBuffers->ulFVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX3)
            ucSize += 6;
        else if ((p_stBuffers->ulFVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX4)
            ucSize += 8;
        if (!(p_stBuffers->ulFVF & D3DFVF_NORMAL))
            ucSize -= 3;
        p_xIndex = p_stBuffers->a_xIndex;
        p_xVertex = (float *)p_stBuffers->p_vUnknown0C + p_stBuffers->ulFirstPoint * ucSize;
        uwNbPoints = (unsigned short)p_stBuffers->ulNbPoints;
        do
        {
            ((struct MTH3D_tdstVector_ *)p_xVertex)[0] = hObject->d_stListOfPoints[*p_xIndex];
            if (bUnknown)
                ((struct MTH3D_tdstVector_ *)p_xVertex)[1] = hObject->d_stListOfPointsNormals[*p_xIndex];
            p_xVertex += ucSize;
            p_xIndex += p_stElement->xNbUVStages + 1;
        } while (--uwNbPoints);
        p_stVertexBuffer->lpVtbl->GetDesc(p_stVertexBuffer, &stDesc);
        if (FAILED(p_stVertexBuffer->lpVtbl->Lock(p_stVertexBuffer, 0, 0, &p_ucLocked, D3DLOCK_DISCARD)))
            return;
        memcpy(p_ucLocked, p_stBuffers->p_vUnknown0C, stDesc.Size);
        p_stVertexBuffer->lpVtbl->Unlock(p_stVertexBuffer);
    }
}

void FUN_00489aa0(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00489510(xElement, hObject);
            break;
        }
    }
}

void GLI_vApplyChangesToObjectVertices(ACP_tdxHandleOfObject hObject, unsigned char bUnknown)
{
    FUN_00489850(hObject, bUnknown);
}

void GLI_vResetVertexColorsForIPO(struct IPO_tdstInstanciatedPhysicalObject_ *p_stIPO)
{
}

void GLI_vApplySinusEffect(struct GEO_tdstGeometricObject_ *p_stObj)
{
    struct MTH3D_tdstVector_ *d_stPoints = p_stObj->d_stListOfPoints;
    float **d_d_xTransparency = p_stObj->d_dfVertexTransparency;
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)p_stObj->d_stListOfElements[0];
    struct GLI_tdstElementBuffers_ *p_stBuffers = (struct GLI_tdstElementBuffers_ *)p_stElement->p_xSpecialValue;
    IDirect3DVertexBuffer8 *p_stVertexBuffer = p_stBuffers->p_stVertexBuffer;
    unsigned char ucVertexSize = 6;
    float *p_xVertices, *p_xVertex, *p_xFirstVertex;
    float *d_xTransparency;
    short *p_xIndex;
    short xElement, xStage, i;
    long bNormals, bNormalsDone;

    if (GLI_M_bIsEffectActive(GLI_C_lEffectSinus))
    {
        if (p_stBuffers->ulFVF & D3DFVF_DIFFUSE)
            ucVertexSize++;
        if ((p_stBuffers->ulFVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX1)
            ucVertexSize += 2;
        else if ((p_stBuffers->ulFVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX2)
            ucVertexSize += 4;
        else if ((p_stBuffers->ulFVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX3)
            ucVertexSize += 6;
        else if ((p_stBuffers->ulFVF & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX4)
            ucVertexSize += 8;
        if (!(p_stBuffers->ulFVF & D3DFVF_NORMAL))
            ucVertexSize -= 3;
        if (FAILED(p_stVertexBuffer->lpVtbl->Lock(p_stVertexBuffer, 0, 0, (BYTE **)&p_xVertices, 0)))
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
                if (p_stElement->hVisualMaterial->a_stMultiMaterial[xStage].c_UVSource == 4)
                    bNormals = TRUE;
            } while (p_stElement->hVisualMaterial->a_stMultiMaterial[xStage].c_Flags & 0x40);

            if (GLI_BIG_GLOBALS->p_stObj != NULL && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency != NULL && GLI_BIG_GLOBALS->p_stObj->ucTransparencyIsDeformed)
            {
                d_xTransparency = d_d_xTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulSetMaterialFunction];
                for (i = 0; i < (short)p_stBuffers->ulNbPoints; i++)
                {
                    FUN_0048abf0((struct MTH3D_tdstVector_ *)p_xVertex, &d_stPoints[*p_xIndex], d_xTransparency[*p_xIndex]);
                    p_xIndex += p_stElement->xNbUVStages + 1;
                    p_xVertex += ucVertexSize;
                }
            }
            else if (bNormals)
            {
                for (i = 0; i < (short)p_stBuffers->ulNbPoints; i++)
                {
                    FUN_0048aaa0((struct MTH3D_tdstVector_ *)p_xVertex, &d_stPoints[*p_xIndex], (struct MTH3D_tdstVector_ *)(p_xVertex + 3));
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
                    FUN_0048adf0((struct MTH3D_tdstVector_ *)p_xVertex, (struct MTH3D_tdstVector_ *)(p_xVertex + 3));
                    p_xVertex += ucVertexSize;
                }
            }
        }
        p_stVertexBuffer->lpVtbl->Unlock(p_stVertexBuffer);
    }
}

IDirect3DVertexBuffer8 *GLI_p_stCreatePointBuffer(long lNbVertices)
{
    IDirect3DVertexBuffer8 *p_stVertexBuffer;
    struct _D3DVERTEXBUFFER_DESC stDesc;
    HRESULT hr;

    stDesc.Usage = D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY;
    if (!GLI_bIsTnL())
        stDesc.Usage = D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY | D3DUSAGE_SOFTWAREPROCESSING;
    stDesc.Size = lNbVertices * sizeof(struct MTH3D_tdstVector_);
    stDesc.FVF = D3DFVF_XYZ;
    stDesc.Pool = D3DPOOL_DEFAULT;
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, stDesc.Size, stDesc.Usage, stDesc.FVF, stDesc.Pool, &p_stVertexBuffer);
    if (FAILED(hr))
    {
        GLI_vReportD3DError(hr);
        return NULL;
    }
    return p_stVertexBuffer;
}

void GLI_vReleaseBuffer(IDirect3DVertexBuffer8 *p_stVertexBuffer)
{
    while (p_stVertexBuffer->lpVtbl->Release(p_stVertexBuffer) != 0)
        ;
}

void GLI_vFillPointBuffer(IDirect3DVertexBuffer8 *p_stVertexBuffer, struct MTH3D_tdstVector_ *d_stVertices, unsigned long ulNbVertices)
{
    float         *p_xVertex;
    unsigned long  i;
    HRESULT        hr;

    hr = p_stVertexBuffer->lpVtbl->Lock(p_stVertexBuffer, 0, 0, (BYTE **)&p_xVertex, D3DLOCK_DISCARD);
    if (FAILED(hr))
    {
        GLI_vReportD3DError(hr);
        return;
    }
    for (i = 0; i < ulNbVertices; i++)
    {
        *p_xVertex++ = d_stVertices[i].xX;
        *p_xVertex++ = d_stVertices[i].xY;
        *p_xVertex++ = d_stVertices[i].xZ;
    }
    p_stVertexBuffer->lpVtbl->Unlock(p_stVertexBuffer);
}

IDirect3DIndexBuffer8 *GLI_p_stCreateFaceBuffer(long lNbFaces)
{
    IDirect3DIndexBuffer8 *p_stIndexBuffer;
    unsigned long          ulUsage = D3DUSAGE_DYNAMIC;
    HRESULT                hr;

    if (!GLI_bIsTnL())
        ulUsage = D3DUSAGE_DYNAMIC | D3DUSAGE_SOFTWAREPROCESSING;
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateIndexBuffer(GLI_g_p_stD3DDevice, lNbFaces * 3 * sizeof(short), ulUsage, D3DFMT_INDEX16, D3DPOOL_SYSTEMMEM, &p_stIndexBuffer);
    if (FAILED(hr))
    {
        GLI_vReportD3DError(hr);
        return NULL;
    }
    return p_stIndexBuffer;
}

void GLI_vFillFaceBuffer(IDirect3DIndexBuffer8 *p_stIndexBuffer, short *d_xIndex, long lNbFaces)
{
    short   *p_xIndex;
    HRESULT  hr;

    hr = p_stIndexBuffer->lpVtbl->Lock(p_stIndexBuffer, 0, 0, (BYTE **)&p_xIndex, D3DLOCK_DISCARD);
    if (SUCCEEDED(hr))
    {
        memcpy(p_xIndex, d_xIndex, lNbFaces * 3 * sizeof(short));
        hr = p_stIndexBuffer->lpVtbl->Unlock(p_stIndexBuffer);
        if (SUCCEEDED(hr))
            return;
    }
    GLI_vReportD3DError(hr);
}
