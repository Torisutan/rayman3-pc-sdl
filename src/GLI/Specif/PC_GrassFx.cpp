#include <stdlib.h>
#include <string.h>
#include <math.h>
extern "C" {
#include "GLI.h"
#include "GEO.h"
#include "HMU/Scr/HMU_Mem.h"
#include "HMU/Scr/HMU_Public.h"
#include "GAM.h"
#include "ISI.h"
#include "MTH.h"
#include "ago.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DeviceState.h"
}

#define GLI_C_lNbGrassLayers     4
#define GLI_C_fGrassHeight       0.25f
#define GLI_C_fGrassLayerHeight  0.05f
#define GLI_C_ulUsualAlphaRef    0xC0

class CGrassFx
{
public:
    CGrassFx(void);
    ~CGrassFx();
    void SetElement(GEO_tdstElementIndexedTriangles_ *hKey);
    void BeginGrassLayers(D3DMATRIX *p_stMatrix);
    BOOL NextGrassLayer(void);
    void EndGrassLayers(void);

    GEO_tdstElementIndexedTriangles_ *m_hKey;
    long                              m_lLayer;
    D3DMATRIX                         m_stMatrix;
    D3DMATRIX                         m_stLayerMatrix;
    BOOL                              m_bLast;
    unsigned long                     m_ulZWrite;
};

class CGrassFxList
{
public:
    struct Node
    {
        CGrassFx *m_pItem;
        Node          *m_pNext;
    };

    CGrassFxList(void);
    ~CGrassFxList();
    void Clear(void);
    void Add(CGrassFx *pItem);
    CGrassFx *Find(GEO_tdstElementIndexedTriangles_ *hKey);

    Node *m_pFirst;
};

CGrassFx::CGrassFx(void)
{
    m_hKey = NULL;
    m_bLast = FALSE;
}

CGrassFx::~CGrassFx()
{
    m_hKey = NULL;
}

void CGrassFx::SetElement(GEO_tdstElementIndexedTriangles_ *hKey)
{
    m_hKey = hKey;
}

void CGrassFx::BeginGrassLayers(D3DMATRIX *p_stMatrix)
{
    if (m_bLast)
    {
        m_ulZWrite = GLI_g_stRenderStates.ulZWriteEnable;
        if (GLI_g_stRenderStates.ulZWriteEnable != FALSE)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, FALSE);
            GLI_g_stRenderStates.ulZWriteEnable = FALSE;
        }
    }
    else
    {
        m_lLayer = GLI_C_lNbGrassLayers;
        m_stMatrix = *p_stMatrix;
        m_stLayerMatrix = *p_stMatrix;
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHAREF, 0);
    }
}

BOOL CGrassFx::NextGrassLayer(void)
{
    BOOL bMore;

    if (m_bLast)
    {
        if (GLI_g_stRenderStates.ulZWriteEnable != m_ulZWrite)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, m_ulZWrite);
            GLI_g_stRenderStates.ulZWriteEnable = m_ulZWrite;
        }
        return FALSE;
    }
    bMore = m_lLayer > 0;
    if (m_lLayer == GLI_C_lNbGrassLayers)
        m_stLayerMatrix.m[3][2] += GLI_C_fGrassHeight;
    m_lLayer--;
    if (bMore)
    {
        m_stLayerMatrix.m[3][2] -= GLI_C_fGrassLayerHeight;
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &m_stLayerMatrix);
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHAREF, (unsigned long)(MTH_tdllInteger)(m_lLayer * 57.5f + 10.0f));
    }
    else
    {
        m_stLayerMatrix.m[3][2] = m_stMatrix.m[3][2] + GLI_C_fGrassHeight;
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &m_stLayerMatrix);
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHAREF, GLI_C_ulUsualAlphaRef);
        m_bLast = TRUE;
    }
    return bMore;
}

void CGrassFx::EndGrassLayers(void)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &m_stMatrix);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHAREF, GLI_C_ulUsualAlphaRef);
    m_bLast = FALSE;
}

CGrassFxList::CGrassFxList(void)
{
    m_pFirst = NULL;
}

CGrassFxList::~CGrassFxList()
{
    Clear();
}

void CGrassFxList::Clear(void)
{
    Node *pNode = m_pFirst;
    Node *pNext;

    while (pNode != NULL)
    {
        pNext = pNode->m_pNext;
        delete pNode->m_pItem;
        HMU_fn_vFree((void **)&pNode, 1);
        pNode = pNext;
    }
    m_pFirst = NULL;
}

void CGrassFxList::Add(CGrassFx *pItem)
{
    Node *pNode = (Node *)HMU_fn_p_vMalloc(sizeof(Node), 1);
    Node *pLast;

    pNode->m_pNext = NULL;
    pNode->m_pItem = pItem;
    if (m_pFirst == NULL)
        m_pFirst = pNode;
    else
    {
        pLast = m_pFirst;
        while (pLast->m_pNext != NULL)
            pLast = pLast->m_pNext;
        pLast->m_pNext = pNode;
    }
}

CGrassFx *CGrassFxList::Find(GEO_tdstElementIndexedTriangles_ *hKey)
{
    Node *pNode = m_pFirst;

    while (pNode != NULL && pNode->m_pItem->m_hKey != hKey)
        pNode = pNode->m_pNext;
    if (pNode != NULL && pNode->m_pItem->m_hKey == hKey)
        return pNode->m_pItem;
    return NULL;
}

CGrassFxList GLI_g_oGrassFxList;
CGrassFxList GLI_g_oGrassFxListNotUsed;
CGrassFx    *GLI_g_p_oCurrentGrass;
BOOL              GLI_g_bGrassIsDrawn;
BOOL              GLI_g_bGrassLayersAreDone;
BOOL              GLI_g_bGrassFxIsActive = TRUE;

extern "C" void GLI_vAddGrassFx(GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    CGrassFx *pGrass;

    if (GLI_g_oGrassFxList.Find(p_stElement) == NULL)
    {
        pGrass = new CGrassFx;
        pGrass->SetElement(p_stElement);
        GLI_g_oGrassFxList.Add(pGrass);
    }
}

extern "C" void GLI_vSelectGrass(GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    CGrassFx *pGrass;

    if (GLI_g_bGrassFxIsActive)
    {
        pGrass = GLI_g_oGrassFxList.Find(p_stElement);
        if (pGrass != NULL)
            GLI_g_p_oCurrentGrass = pGrass;
    }
}

extern "C" void GLI_vBeginGrass(D3DMATRIX *p_stMatrix)
{
    if (GLI_g_p_oCurrentGrass != NULL)
    {
        GLI_g_p_oCurrentGrass->BeginGrassLayers(p_stMatrix);
        GLI_g_bGrassIsDrawn = TRUE;
        GLI_g_bGrassLayersAreDone = FALSE;
    }
}

extern "C" BOOL GLI_bNextGrassPass(void)
{
    if (GLI_g_p_oCurrentGrass != NULL)
    {
        if (GLI_g_p_oCurrentGrass->NextGrassLayer())
            return TRUE;
        GLI_g_bGrassLayersAreDone = TRUE;
    }
    return FALSE;
}

extern "C" void GLI_vEndGrass(void)
{
    if (GLI_g_p_oCurrentGrass != NULL)
    {
        GLI_g_p_oCurrentGrass->EndGrassLayers();
        GLI_g_p_oCurrentGrass = NULL;
        GLI_g_bGrassLayersAreDone = FALSE;
        GLI_g_bGrassIsDrawn = FALSE;
    }
}

extern "C" BOOL GLI_bIsGrassDrawn(void)
{
    return GLI_g_bGrassIsDrawn;
}

extern "C" void GLI_vClearGrassFx(void)
{
    GLI_g_oGrassFxList.Clear();
}

extern "C" long GLI_lIsGrassFxElement(struct GEO_tdstElementIndexedTriangles_* p_stElement)
{
    struct GLI_tdstMaterial_* p_stMaterial = p_stElement->hVisualMaterial;
    long bFound = FALSE;
    unsigned long i;
    char *p_szName;

    for (i = 0; i < 4; i++)
    {
        if (p_stMaterial->a_stMultiMaterial[i].pst_Texture != NULL)
        {
            p_szName = p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName;
            if (p_szName != NULL && *p_szName != 0 && strstr(p_szName, "grassfx") != NULL)
                bFound = TRUE;
        }
    }
    return bFound;
}
