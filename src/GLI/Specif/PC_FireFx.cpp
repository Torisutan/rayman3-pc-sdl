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
}
#include "ago/C_Vector.h"

struct tdstFireParticle
{
    C_Vector stPosition;
    C_Vector stSpeed;
    float    fAlpha;
    float    fAlphaSpeed;
    float    fSize;
    float    fNotUsed;
};

class CFireFxBase
{
public:
    virtual ~CFireFxBase() {}
};

class CFireFx : public CFireFxBase
{
public:
    CFireFx(GEO_tdstElementIndexedTriangles_ *hKey);
    virtual ~CFireFx();
    void StartFire(MTH3D_tdstVector_ *p_stPosition, GLI_tdstMaterial_ *p_stMaterial);
    void InitFireParticle(tdstFireParticle *p_stParticle);
    void MoveFireParticles(float fTime);
    void DrawFireParticles(GLD_tdstViewportAttributes_ *p_stViewport, GLI_tdstMaterial_ *p_stMaterial);

    GEO_tdstElementIndexedTriangles_ *m_hKey;
    C_Vector                          m_stPosition;
    float                             m_fNotUsed;
    tdstFireParticle                 *m_d_stParticles;
    unsigned long                     m_ulNbParticles;
    BOOL                              m_bFirst;
    float                             m_fLastTime;
};

class CFireFxList
{
public:
    struct Node
    {
        CFireFx *m_pItem;
        Node         *m_pNext;
    };

    CFireFxList(void);
    ~CFireFxList();
    void Clear(void);
    void Add(CFireFx *pItem);
    CFireFx *Find(GEO_tdstElementIndexedTriangles_ *hKey);

    Node *m_pFirst;
};

CFireFx::CFireFx(GEO_tdstElementIndexedTriangles_ *hKey)
{
    m_ulNbParticles = 30;
    m_hKey = hKey;
    m_d_stParticles = (tdstFireParticle *)HMU_fn_p_vMalloc(m_ulNbParticles * sizeof(tdstFireParticle), 1);
    m_bFirst = TRUE;
    m_fLastTime = (float)g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
}

CFireFx::~CFireFx()
{
    if (m_d_stParticles != NULL)
    {
        HMU_fn_vFree((void **)&m_d_stParticles, 1);
        m_d_stParticles = NULL;
    }
}

void CFireFx::StartFire(MTH3D_tdstVector_ *p_stPosition, GLI_tdstMaterial_ *p_stMaterial)
{
    unsigned long i, ulNb;

    m_stPosition = *p_stPosition;
    p_stMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0] = p_stMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1] =
        p_stMaterial->a_stMultiMaterial[0].a2_fDynamicTrans[0] = p_stMaterial->a_stMultiMaterial[0].a2_fDynamicTrans[1] = 0.0f;
    ulNb = m_ulNbParticles;
    for (i = 0; i != ulNb; i++)
        InitFireParticle(&m_d_stParticles[i]);
    for (i = 0; i < 100; i++)
        MoveFireParticles(0.016f);
    m_bFirst = FALSE;
}

void CFireFx::InitFireParticle(tdstFireParticle *p_stParticle)
{
    C_Vector *p_stSpeed = &p_stParticle->stSpeed;

    p_stSpeed->Vector[0] = FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
    p_stSpeed->Vector[1] = FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
    p_stSpeed->Vector[2] = FLOAT_RANGED_RANDOM(4.3f, 7.2f);
    p_stSpeed->Vector[3] = 0.0f;
    p_stParticle->stPosition = m_stPosition;
    p_stParticle->stPosition.Vector[0] += FLOAT_RANGED_RANDOM(-0.2f, 0.2f);
    p_stParticle->stPosition.Vector[1] += FLOAT_RANGED_RANDOM(-0.2f, 0.2f);
    p_stParticle->fAlpha = FLOAT_RANGED_RANDOM(50.0f, 80.0f);
    p_stParticle->fAlphaSpeed = FLOAT_RANGED_RANDOM(50.0f, 100.0f);
    p_stParticle->fSize = FLOAT_RANGED_RANDOM(0.6f, 0.85f);
}

void CFireFx::MoveFireParticles(float fTime)
{
    tdstFireParticle *d_stParticles;
    C_Vector          stMove;
    unsigned long     i, ulNb;
    float             fUp, fShrink, fCentre;

    if (g_stEngineStructure.bEngineFrozen)
        return;
    if (fTime > g_stEngineStructure.stEngineTimer.xFrameLength * 2.0f || fTime < 0.0f)
        fTime = g_stEngineStructure.stEngineTimer.xFrameLength;
    fUp = fTime * 50.0f;
    fShrink = fTime * 1.95f;
    m_fLastTime = (float)g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    fCentre = (fTime * (1.0f / 0.032f)) * 0.6f;
    ulNb = m_ulNbParticles;
    d_stParticles = m_d_stParticles;
    for (i = 0; i != ulNb; i++)
    {
        stMove = d_stParticles[i].stSpeed;
        stMove *= fTime;
        d_stParticles[i].stPosition += stMove;
        d_stParticles[i].stSpeed[2] += fUp;
        stMove = m_stPosition;
        stMove[0] -= d_stParticles[i].stPosition[0];
        stMove[1] -= d_stParticles[i].stPosition[1];
        stMove[2] = 0.0f;
        stMove[0] *= fCentre;
        stMove[1] *= fCentre;
        d_stParticles[i].stSpeed += stMove;
        d_stParticles[i].fAlpha -= d_stParticles[i].fAlphaSpeed * fTime;
        d_stParticles[i].fSize -= fShrink;
        if (d_stParticles[i].fAlpha <= 0.0f || d_stParticles[i].fSize <= 0.0f)
            InitFireParticle(&d_stParticles[i]);
    }
}

void CFireFx::DrawFireParticles(GLD_tdstViewportAttributes_ *p_stViewport, GLI_tdstMaterial_ *p_stMaterial)
{
    tdstFireParticle *d_stParticles = m_d_stParticles, *p = d_stParticles;
    unsigned long     i, ulNb;

    GLI_vSetGlobalAlpha(0.9f);
    ulNb = m_ulNbParticles;
    for (i = 0; i != ulNb; p++, i++)
    {
        GLI_vSetGlobalAlpha(d_stParticles[i].fAlpha);
        GLI_vDrawWorldSpriteOpt((MTH3D_tdstVector_ *)&p->stPosition, p_stMaterial, d_stParticles[i].fSize, d_stParticles[i].fSize * 1.3f, p_stViewport, 1);
    }
    GLI_vEndWorldSprites();
}

CFireFxList::CFireFxList(void)
{
    m_pFirst = NULL;
}

CFireFxList::~CFireFxList()
{
    Clear();
}

void CFireFxList::Clear(void)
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

void CFireFxList::Add(CFireFx *pItem)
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

CFireFx *CFireFxList::Find(GEO_tdstElementIndexedTriangles_ *hKey)
{
    Node *pNode = m_pFirst;

    while (pNode != NULL && pNode->m_pItem->m_hKey != hKey)
        pNode = pNode->m_pNext;
    if (pNode != NULL && pNode->m_pItem->m_hKey == hKey)
        return pNode->m_pItem;
    return NULL;
}

CFireFxList GLI_g_oFireFxList;
CFireFxList GLI_g_oFireFxListNotUsed;

extern "C" void GLI_vDrawFire(GLD_tdstViewportAttributes_ *p_stViewport, MTH3D_tdstVector_ *p_stPosition, GEO_tdstElementIndexedTriangles_ *p_stElement, GLI_tdstMaterial_ *p_stMaterial)
{
    CFireFx *pFire = GLI_g_oFireFxList.Find(p_stElement);

    if (pFire != NULL)
    {
        if (pFire->m_bFirst)
            pFire->StartFire(p_stPosition, p_stMaterial);
        pFire->MoveFireParticles(((float)g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pFire->m_fLastTime) * 0.001f);
        pFire->DrawFireParticles(p_stViewport, p_stMaterial);
        pFire->m_fLastTime = (float)g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    }
}

extern "C" void GLI_vClearFireFx(void)
{
    GLI_g_oFireFxList.Clear();
}

extern "C" void GLI_vAddFireFx(GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    if (GLI_g_oFireFxList.Find(p_stElement) == NULL)
        GLI_g_oFireFxList.Add(new CFireFx(p_stElement));
}

extern "C" long GLI_lIsFireFxElement(struct GEO_tdstElementIndexedTriangles_* p_stElement)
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
            if (p_szName != NULL && *p_szName != 0 && strstr(p_szName, "firefx") != NULL)
                bFound = TRUE;
        }
    }
    return bFound;
}
