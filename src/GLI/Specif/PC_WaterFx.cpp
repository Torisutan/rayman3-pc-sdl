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
#include "GLI/Specif/GLI_Drivers.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_WaterFx.h"
}

class CEffectClock
{
public:
    CEffectClock(void);
    void SetPeriod(float fPeriod);
    ACP_tdxBool IsPeriodElapsed(float fTime);

    float m_fPeriod;
    float m_fLast;
    float m_fNotUsed;
};

struct tdstWaterVertex
{
    MTH3D_tdstVector_ stPosition;
    unsigned long     ulColor;
};

class CWaterFx
{
public:
    CWaterFx(void);
    ~CWaterFx();
    unsigned long ComputeColorOfPoint(MTH3D_tdstVector_ *p_stPosition, MTH3D_tdstVector_ *d_stPoints, ISI_tdstColor_ *d_stRLI, unsigned long ulNbPoints);
    void GenerateWave(MTH3D_tdstVector_ *p_stPosition, float fForce);
    ACP_tdxBool SetRain(MTH3D_tdstVector_ *p_stPosition, ACP_tdxBool bRain, float fForce);
    void MoveWater(MTH3D_tdstVector_ *p_stPosition, MTH3D_tdstVector_ *p_stMove);
    void CreateWater(void);
    void GenerateTrail(MTH3D_tdstVector_ *p_stPosition, float fForce);
    void ComputeWaves(struct GLI_tdstMatrix_ *p_stMatrix);
    void DrawWaves(struct GLI_tdstMatrix_ *p_stMatrix);
    void TreatWaitingRain(void);

    short                            *m_a2_p_xBlock[2];
    short                            *m_a2_p_xHeight[2];
    MTH3D_tdstVector_                 m_stMin;
    MTH3D_tdstVector_                 m_stMax;
    MTH3D_tdstVector_                 m_stLocalMin;
    MTH3D_tdstVector_                 m_stLocalMax;
    float                             m_fStepX;
    float                             m_fStepY;
    unsigned long                     m_ulNbColumns;
    unsigned long                     m_ulNbLines;
    unsigned long                     m_ulNbCellsX;
    unsigned long                     m_ulNbCellsY;
    unsigned long                     m_ulCurrent;
    GLI_tdstMaterial_                *m_hMaterial;
    GEO_tdstElementIndexedTriangles_ *m_hKey;
    GEO_tdstGeometricObject_         *m_p_stObject;
    void                             *m_hRLI;
    ACP_tdxBool                              m_bRain;
    float                             m_fRainForce;
    struct GLI_tdstMatrix_                         m_stMatrix;
    ACP_tdxBool                              m_bPlaced;
    ACP_tdxBool                              m_bWaiting;
    MTH3D_tdstVector_                 m_stMove;
    MTH3D_tdstVector_                 m_stWaitingPosition;
    float                             m_fWaitingForce;
    ACP_tdxBool                              m_bWaitingRain;
    unsigned long                     m_ulNbVertices;
    unsigned long                     m_ulNbPrimitives;
    unsigned long                     m_ulNbIndices;
    struct GLI_tdstDriverBuffer_ *m_p_stVertices;
    struct GLI_tdstDriverBuffer_ *m_p_stWaves;
    struct GLI_tdstDriverBuffer_ *m_p_stIndices;
    tdstWaterVertex                  *m_p_stLockedVertices;
    MTH2D_tdstVector_                *m_p_stLockedWaves;
    CEffectClock                     m_stClock;
};

class CWaterFxList
{
public:
    struct Node
    {
        CWaterFx *m_pItem;
        Node          *m_pNext;
    };

    CWaterFxList(void);
    ~CWaterFxList();
    void Clear(void);
    void Add(CWaterFx *pItem);
    CWaterFx *Find(GEO_tdstElementIndexedTriangles_ *hKey);

    Node *m_pFirst;
};

unsigned long GLI_g_ulWaterFxVertexShader;
ACP_tdxBool  GLI_g_bWaterFxIsWaiting;

CEffectClock::CEffectClock(void)
{
    m_fPeriod = 1.0f;
    m_fLast = 0.0f;
    m_fNotUsed = 0.0f;
}

ACP_tdxBool CEffectClock::IsPeriodElapsed(float fTime)
{
    ACP_tdxBool bResult = fTime >= m_fLast;

    if (bResult)
    {
        m_fLast += m_fPeriod;
        if (m_fLast < fTime)
            m_fLast = fTime + m_fPeriod;
    }
    return bResult;
}

void CEffectClock::SetPeriod(float fPeriod)
{
    m_fPeriod = fPeriod;
}

CWaterFx::CWaterFx(void)
{
    m_a2_p_xBlock[0] = NULL;
    m_a2_p_xBlock[1] = NULL;
    m_ulCurrent = 0;
    m_bRain = FALSE;
    m_p_stVertices = NULL;
    m_p_stWaves = NULL;
    m_p_stLockedWaves = NULL;
    m_p_stIndices = NULL;
    m_p_stLockedVertices = NULL;
    m_ulNbIndices = 0;
    m_fRainForce = 10.0f;
    m_stMatrix.a4_a4_x[3][3] = m_stMatrix.a4_a4_x[2][2] = m_stMatrix.a4_a4_x[1][1] = m_stMatrix.a4_a4_x[0][0] = 1.0f;
    m_stMatrix.a4_a4_x[3][2] = m_stMatrix.a4_a4_x[3][1] = m_stMatrix.a4_a4_x[3][0] = m_stMatrix.a4_a4_x[0][3] = m_stMatrix.a4_a4_x[1][3] = m_stMatrix.a4_a4_x[2][3] =
        m_stMatrix.a4_a4_x[1][2] = m_stMatrix.a4_a4_x[0][2] = m_stMatrix.a4_a4_x[2][1] = m_stMatrix.a4_a4_x[0][1] = m_stMatrix.a4_a4_x[1][0] = m_stMatrix.a4_a4_x[2][0] = 0.0f;
    m_bPlaced = FALSE;
    m_bWaiting = FALSE;
    m_stMove.xX = m_stMove.xY = m_stMove.xZ = 0.0f;
    m_stClock.SetPeriod(1.0f / 30.0f);
}

CWaterFx::~CWaterFx()
{
    if (m_a2_p_xBlock[0] != NULL)
        HMU_fn_vFree((void **)&m_a2_p_xBlock[0], 1);
    if (m_a2_p_xBlock[1] != NULL)
        HMU_fn_vFree((void **)&m_a2_p_xBlock[1], 1);
    if (m_p_stVertices != NULL)
    {
        GLI_g_p_stDriver->vReleaseBuffer(m_p_stVertices);
        m_p_stVertices = NULL;
    }
    if (m_p_stWaves != NULL)
    {
        GLI_g_p_stDriver->vReleaseBuffer(m_p_stWaves);
        m_p_stWaves = NULL;
    }
    if (GLI_g_ulWaterFxVertexShader != 0)
    {
        GLI_g_p_stDriver->vDeleteVertexFormat(GLI_g_ulWaterFxVertexShader);
        GLI_g_ulWaterFxVertexShader = 0;
    }
    if (m_p_stIndices != NULL)
    {
        GLI_g_p_stDriver->vReleaseBuffer(m_p_stIndices);
        m_p_stIndices = NULL;
    }
}

#define M_bSameSide(fNormal, fSide) (((fNormal) > 0.0f && (fSide) >= 0.0f) || ((fNormal) < 0.0f && (fSide) <= 0.0f))

ACP_tdxBool GLI_bIsNearlyEqual(float fA, float fB)
{
    return fabs(fA - fB) < 1e-6f;
}

void GLI_vComputeWeightsInTriangle(MTH3D_tdstVector_ *p_stA, MTH3D_tdstVector_ *p_stB, MTH3D_tdstVector_ *p_stC, MTH3D_tdstVector_ *p_stPoint, MTH3D_tdstVector_ *p_stWeights)
{
    float a3_fAC[3], a3_fAB[3], a3_fPA[3];
    const float *a3_fA = &p_stA->xX, *a3_fB = &p_stB->xX, *a3_fC = &p_stC->xX, *a3_fPoint = &p_stPoint->xX;
    ACP_tdxBool  bAB = FALSE, bAC = FALSE, bBC = FALSE;
    long  i, j, k, lNb;
    float fDet, fT, fLength, fTotal;

    for (k = 0; k < 3; k++)
    {
        if (!GLI_bIsNearlyEqual(a3_fA[k], a3_fB[k]))
            bAB = TRUE;
        if (!GLI_bIsNearlyEqual(a3_fA[k], a3_fC[k]))
            bAC = TRUE;
        if (!GLI_bIsNearlyEqual(a3_fC[k], a3_fB[k]))
            bBC = TRUE;
        a3_fAC[k] = a3_fC[k] - a3_fA[k];
        a3_fPA[k] = a3_fA[k] - a3_fPoint[k];
        a3_fAB[k] = a3_fA[k] - a3_fB[k];
    }
    lNb = bBC + bAC + bAB;
    if (lNb != 3)
    {
        if (lNb == 0)
        {
            p_stWeights->xX = p_stWeights->xY = p_stWeights->xZ = 1.0f / 3.0f;
            return;
        }
        if (lNb == 2)
        {
            if (bAB)
            {
                fLength = (float)sqrt(a3_fPA[0] * a3_fPA[0] + a3_fPA[1] * a3_fPA[1] + a3_fPA[2] + a3_fPA[2]);
                fTotal = (float)sqrt(a3_fAB[0] * a3_fAB[0] + a3_fAB[1] * a3_fAB[1] + a3_fAB[2] + a3_fAB[2]);
                fT = fLength / fTotal;
                p_stWeights->xX = fT;
                p_stWeights->xY = 1.0f - fT;
                p_stWeights->xZ = 0.0f;
                return;
            }
            if (bAC)
            {
                fLength = (float)sqrt(a3_fPA[0] * a3_fPA[0] + a3_fPA[1] * a3_fPA[1] + a3_fPA[2] + a3_fPA[2]);
                fTotal = (float)sqrt(a3_fAC[0] * a3_fAC[0] + a3_fAC[1] * a3_fAC[1] + a3_fAC[2] + a3_fAC[2]);
                fT = fLength / fTotal;
                p_stWeights->xX = fT;
                p_stWeights->xZ = 1.0f - fT;
                p_stWeights->xY = 0.0f;
            }
        }
        return;
    }
#define M_vSolve() \
    fT = (a3_fPA[i] * a3_fAB[j] - a3_fPA[j] * a3_fAB[i]) / fDet; \
    p_stWeights->xZ = fT; \
    p_stWeights->xY = (fT * a3_fAC[i] + a3_fPA[i]) / a3_fAB[i]; \
    p_stWeights->xX = 1.0f - p_stWeights->xY - p_stWeights->xZ; \
    return;
    i = 0;
    j = 0;
    while (i < 3 && GLI_bIsNearlyEqual(a3_fAB[i], 0.0f))
        i++;
    if (i != 3)
    {
        while (j < 3 && (GLI_bIsNearlyEqual(a3_fAC[j], 0.0f) || j == i))
            j++;
        if (j != 3)
        {
            fDet = a3_fAC[j] * a3_fAB[i] - a3_fAC[i] * a3_fAB[j];
            if (!GLI_bIsNearlyEqual(fDet, 0.0f))
            {
                M_vSolve()
            }
            j++;
            if (j != 3)
            {
                fDet = a3_fAC[j] * a3_fAB[i] - a3_fAC[i] * a3_fAB[j];
                if (!GLI_bIsNearlyEqual(fDet, 0.0f))
                {
                    M_vSolve()
                }
            }
        }
    }
    i = 0;
    j = 0;
    while (j < 3 && GLI_bIsNearlyEqual(a3_fAC[j], 0.0f))
        j++;
    if (j != 3)
    {
        while (i < 3 && (GLI_bIsNearlyEqual(a3_fAB[i], 0.0f) || j == i))
            i++;
        if (i != 3)
        {
            fDet = a3_fAC[j] * a3_fAB[i] - a3_fAC[i] * a3_fAB[j];
            if (!GLI_bIsNearlyEqual(fDet, 0.0f))
            {
                M_vSolve()
            }
            i++;
            if (i != 3)
            {
                fDet = a3_fAC[j] * a3_fAB[i] - a3_fAC[i] * a3_fAB[j];
                if (!GLI_bIsNearlyEqual(fDet, 0.0f))
                {
                    M_vSolve()
                }
            }
        }
    }
    p_stWeights->xX = 1.0f;
    p_stWeights->xY = 0.0f;
    p_stWeights->xZ = 0.0f;
}

unsigned long CWaterFx::ComputeColorOfPoint(MTH3D_tdstVector_ *p_stPosition, MTH3D_tdstVector_ *d_stPoints, ISI_tdstColor_ *d_stRLI, unsigned long ulNbPoints)
{
    float                  a3_a4_fColor[3][4];
    float                  a4_fResult[4];
    MTH3D_tdstVector_ stWeights;
    float                 *d_fTransparency;
    float                  fNormal, fSide;
    MTH3D_tdstVector_ stEdge1, stEdge2;
    MTH3D_tdstVector_ *p_stA, *p_stB, *p_stC;
    GEO_tdstElementIndexedTriangles_ *p_stElement = m_hKey;
    unsigned long          ulNbFaces = p_stElement->xNbFaces;
    unsigned long          i, j, k;
    long                   lA, lB, lC;

    if (d_stRLI == NULL)
        a3_a4_fColor[0][0] = a3_a4_fColor[0][1] = a3_a4_fColor[0][2] = a3_a4_fColor[0][3] =
            a3_a4_fColor[1][0] = a3_a4_fColor[1][1] = a3_a4_fColor[1][2] = a3_a4_fColor[1][3] =
            a3_a4_fColor[2][0] = a3_a4_fColor[2][1] = a3_a4_fColor[2][2] = a3_a4_fColor[2][3] = 1.0f;
    if (m_p_stObject->d_dfVertexTransparency != 0)
        d_fTransparency = *m_p_stObject->d_dfVertexTransparency;
    else
        d_fTransparency = NULL;
    for (i = 0; i < ulNbFaces; i++)
    {
        lA = p_stElement->d_stListOfFacesTripled[i].a3_xIndex[0];
        lB = p_stElement->d_stListOfFacesTripled[i].a3_xIndex[1];
        lC = p_stElement->d_stListOfFacesTripled[i].a3_xIndex[2];
        p_stB = &d_stPoints[lB];
        p_stA = &d_stPoints[lA];
        p_stC = &d_stPoints[lC];
        MTH3D_M_vSubVector(&stEdge1, p_stB, p_stA);
        MTH3D_M_vSubVector(&stEdge2, p_stC, p_stB);
        fNormal = stEdge1.xX * stEdge2.xY - stEdge1.xY * stEdge2.xX;
        MTH3D_M_vSubVector(&stEdge2, p_stPosition, p_stB);
        fSide = stEdge1.xX * stEdge2.xY - stEdge1.xY * stEdge2.xX;
        if (!M_bSameSide(fNormal, fSide))
            continue;
        MTH3D_M_vSubVector(&stEdge1, p_stB, p_stPosition);
        MTH3D_M_vSubVector(&stEdge2, p_stC, p_stB);
        fSide = stEdge1.xX * stEdge2.xY - stEdge1.xY * stEdge2.xX;
        if (!M_bSameSide(fNormal, fSide))
            continue;
        MTH3D_M_vSubVector(&stEdge1, p_stC, p_stPosition);
        MTH3D_M_vSubVector(&stEdge2, p_stA, p_stC);
        fSide = stEdge1.xX * stEdge2.xY - stEdge1.xY * stEdge2.xX;
        if (!M_bSameSide(fNormal, fSide))
            continue;
        GLI_vComputeWeightsInTriangle(&d_stPoints[lA], &d_stPoints[lB], &d_stPoints[lC], p_stPosition, &stWeights);
        if (d_stRLI != NULL)
        {
            a3_a4_fColor[0][0] = d_stRLI[lA].xRed;
            a3_a4_fColor[0][1] = d_stRLI[lA].xGreen;
            a3_a4_fColor[0][2] = d_stRLI[lA].xBlue;
            a3_a4_fColor[1][0] = d_stRLI[lB].xRed;
            a3_a4_fColor[1][1] = d_stRLI[lB].xGreen;
            a3_a4_fColor[1][2] = d_stRLI[lB].xBlue;
            a3_a4_fColor[2][0] = d_stRLI[lC].xRed;
            a3_a4_fColor[2][1] = d_stRLI[lC].xGreen;
            a3_a4_fColor[2][2] = d_stRLI[lC].xBlue;
        }
        if (d_fTransparency != NULL)
        {
            a3_a4_fColor[0][3] = d_fTransparency[lA] * 255.0f;
            a3_a4_fColor[1][3] = d_fTransparency[lB] * 255.0f;
            a3_a4_fColor[2][3] = d_fTransparency[lC] * 255.0f;
        }
        else
        {
            a3_a4_fColor[0][3] = 255.0f;
            a3_a4_fColor[1][3] = 255.0f;
            a3_a4_fColor[2][3] = 255.0f;
        }
        for (j = 0; j < 3; j++)
        {
            for (k = 0; k < 4; k++)
            {
                if (a3_a4_fColor[j][k] < 0.0f)
                    a3_a4_fColor[j][k] = 0.0f;
                else if (a3_a4_fColor[j][k] > 255.0f)
                    a3_a4_fColor[j][k] = 255.0f;
            }
        }
        a4_fResult[0] = stWeights.xX * a3_a4_fColor[0][0] + stWeights.xY * a3_a4_fColor[1][0] + stWeights.xZ * a3_a4_fColor[2][0];
        a4_fResult[1] = stWeights.xX * a3_a4_fColor[0][1] + stWeights.xY * a3_a4_fColor[1][1] + stWeights.xZ * a3_a4_fColor[2][1];
        a4_fResult[2] = stWeights.xX * a3_a4_fColor[0][2] + stWeights.xY * a3_a4_fColor[1][2] + stWeights.xZ * a3_a4_fColor[2][2];
        a4_fResult[3] = stWeights.xX * a3_a4_fColor[0][3] + stWeights.xY * a3_a4_fColor[1][3] + stWeights.xZ * a3_a4_fColor[2][3];
        return (((((((unsigned long)(MTH_tdllInteger)a4_fResult[3] << 8) | ((unsigned long)(MTH_tdllInteger)a4_fResult[0] & 0xff)) << 8) | ((unsigned long)(MTH_tdllInteger)a4_fResult[1] & 0xff)) << 8) | ((unsigned long)(MTH_tdllInteger)a4_fResult[2] & 0xff));
    }
    return 0;
}

void CWaterFx::GenerateWave(MTH3D_tdstVector_ *p_stPosition, float fForce)
{
    MTH_tdxReal         xX, xY;
    unsigned long ulPlace, ulNbColumns, ulNbPlaces;
    float         fMin;

    if (!m_bPlaced)
        return;
    xX = p_stPosition->xX;
    xY = p_stPosition->xY;
    if (xX < m_stMax.xX && xX > m_stMin.xX && xY < m_stMax.xY && xY > m_stMin.xY)
    {
        ulNbColumns = m_ulNbColumns;
        ulNbPlaces = m_ulNbLines * ulNbColumns;
        ulPlace = (unsigned long)(MTH_tdllInteger)((xX - m_stMin.xX) / m_fStepX + (float)((unsigned long)(MTH_tdllInteger)((xY - m_stMin.xY) / m_fStepY) * ulNbColumns));
        if (ulPlace + ulNbColumns > ulNbPlaces)
            ulPlace = ulNbPlaces - ulNbColumns - 1;
        fMin = -fForce;
        m_a2_p_xHeight[0][ulPlace] = (short)FLOAT_RANGED_RANDOM(fMin, fForce);
        m_a2_p_xHeight[0][ulPlace + 1] = (short)FLOAT_RANGED_RANDOM(fMin, fForce);
        m_a2_p_xHeight[0][ulPlace + ulNbColumns] = (short)FLOAT_RANGED_RANDOM(fMin, fForce);
    }
}

ACP_tdxBool CWaterFx::SetRain(MTH3D_tdstVector_ *p_stPosition, ACP_tdxBool bRain, float fForce)
{
    ACP_tdxBool  bResult = FALSE;
    MTH_tdxReal xX, xY;

    if (m_bPlaced)
    {
        xX = p_stPosition->xX;
        xY = p_stPosition->xY;
        if (xX < m_stMax.xX && xX > m_stMin.xX && xY < m_stMax.xY && xY > m_stMin.xY)
        {
            m_bRain = bRain;
            m_fRainForce = fForce;
            if (fForce == 0.0f)
                m_bRain = FALSE;
            m_bWaiting = FALSE;
            GLI_vUpdateWaitingWaterFx();
        }
    }
    else if (!m_bWaiting)
    {
        m_stWaitingPosition.xX = p_stPosition->xX;
        m_stWaitingPosition.xY = p_stPosition->xY;
        m_fWaitingForce = fForce;
        m_bWaiting = TRUE;
        GLI_g_bWaterFxIsWaiting = TRUE;
        m_bWaitingRain = bRain;
        bResult = TRUE;
    }
    return bResult;
}

void CWaterFx::MoveWater(MTH3D_tdstVector_ *p_stPosition, MTH3D_tdstVector_ *p_stMove)
{
    if (p_stPosition->xX < m_stLocalMax.xX && p_stPosition->xX > m_stLocalMin.xX && p_stPosition->xY < m_stLocalMax.xY && p_stPosition->xY > m_stLocalMin.xY)
    {
        m_stMin.xX = m_stLocalMin.xX + p_stMove->xX;
        m_stMin.xY = m_stLocalMin.xY + p_stMove->xY;
        m_stMin.xZ = m_stLocalMin.xZ + p_stMove->xZ;
        m_stMax.xX = m_stLocalMax.xX + p_stMove->xX;
        m_stMax.xY = m_stLocalMax.xY + p_stMove->xY;
        m_stMax.xZ = m_stLocalMax.xZ + p_stMove->xZ;
        m_stMove.xX = p_stMove->xX;
        m_stMove.xY = p_stMove->xY;
        m_stMove.xZ = p_stMove->xZ;
    }
}

void CWaterFx::CreateWater(void)
{
    ACP_tdxBool               bIndicesDone = FALSE;
    MTH3D_tdstVector_ *p_stPoint;
    MTH3D_tdstVector_ *d_stPoints;
    ISI_tdstColor_    *d_stRLI;
    tdstWaterVertex   *p_stVertex;
    unsigned short    *p_uwIndex;
    unsigned short     uwLow, uwHigh, uwLast;
    unsigned long      ulNbPoints, ulNbIndices, i, j;

    m_hMaterial = m_hKey->hVisualMaterial;
    ulNbPoints = m_p_stObject->xNbPoints;
    d_stPoints = (MTH3D_tdstVector_ *)m_p_stObject->d_stListOfPoints;
    p_stPoint = d_stPoints;
    m_stMax.xX = m_stMin.xX = p_stPoint->xX;
    m_stMax.xY = m_stMin.xY = p_stPoint->xY;
    m_stMax.xZ = m_stMin.xZ = p_stPoint->xZ;
    for (i = 0; i < ulNbPoints; i++)
    {
        if (p_stPoint->xX < m_stMin.xX)
            m_stMin.xX = p_stPoint->xX;
        if (p_stPoint->xX > m_stMax.xX)
            m_stMax.xX = p_stPoint->xX;
        if (p_stPoint->xY < m_stMin.xY)
            m_stMin.xY = p_stPoint->xY;
        if (p_stPoint->xY > m_stMax.xY)
            m_stMax.xY = p_stPoint->xY;
        p_stPoint++;
    }
    m_stLocalMin.xX = m_stMin.xX;
    m_stLocalMin.xY = m_stMin.xY;
    m_stLocalMin.xZ = m_stMin.xZ;
    m_stLocalMax.xX = m_stMax.xX;
    m_stLocalMax.xY = m_stMax.xY;
    m_stLocalMax.xZ = m_stMax.xZ;
    m_ulNbCellsX = (unsigned long)(MTH_tdllInteger)((m_stMax.xX - m_stMin.xX) * (1.0f / 0.65f));
    m_ulNbCellsY = (unsigned long)(MTH_tdllInteger)((m_stMax.xY - m_stMin.xY) * (1.0f / 0.65f));
    m_ulNbCellsX = (m_ulNbCellsX + 15) & ~15;
    m_ulNbColumns = m_ulNbCellsX + 1;
    m_ulNbLines = m_ulNbCellsY + 1;
    m_fStepX = (m_stMax.xX - m_stMin.xX) / m_ulNbCellsX;
    m_fStepY = (m_stMax.xY - m_stMin.xY) / m_ulNbCellsY;
    m_a2_p_xBlock[0] = (short *)HMU_fn_p_vMalloc(m_ulNbColumns * m_ulNbLines * sizeof(short) + 4, 1);
    m_a2_p_xBlock[1] = (short *)HMU_fn_p_vMalloc(m_ulNbLines * m_ulNbColumns * sizeof(short) + 4, 1);
    m_a2_p_xHeight[0] = (short *)(((unsigned long)m_a2_p_xBlock[0] + 4) & ~7);
    m_a2_p_xHeight[1] = (short *)(((unsigned long)m_a2_p_xBlock[1] + 4) & ~7);
    m_ulNbVertices = m_ulNbColumns * m_ulNbLines;
    m_ulNbPrimitives = 2 * ((m_ulNbLines - 3) * (m_ulNbColumns + 2) + 2 * m_ulNbColumns);
    if (m_p_stVertices == NULL)
    {
        m_p_stVertices = GLI_g_p_stDriver->p_stCreateVertexBuffer(m_ulNbVertices * sizeof(tdstWaterVertex), GLI_E_VertexPosition | GLI_E_VertexColor, FALSE);
        if (m_p_stVertices == NULL)
            return;
    }
    else
        bIndicesDone = TRUE;
    if (m_p_stWaves == NULL)
    {
        m_p_stWaves = GLI_g_p_stDriver->p_stCreateVertexBuffer(m_ulNbVertices * sizeof(MTH2D_tdstVector_), GLI_E_VertexTex1, FALSE);
        if (m_p_stWaves == NULL)
            return;
    }
    ulNbIndices = 2 * (m_ulNbLines + 2 * (m_ulNbLines - 1) * m_ulNbColumns - 2);
    if (m_p_stIndices == NULL)
    {
        m_p_stIndices = GLI_g_p_stDriver->p_stCreateIndexBuffer(ulNbIndices * sizeof(unsigned short), FALSE);
        if (m_p_stIndices == NULL)
        {
            GLI_g_p_stDriver->vReleaseBuffer(m_p_stVertices);
            m_p_stVertices = NULL;
            GLI_g_p_stDriver->vReleaseBuffer(m_p_stWaves);
            m_p_stWaves = NULL;
            return;
        }
    }
    if (!bIndicesDone)
    {
        if ((p_uwIndex = (unsigned short *)GLI_g_p_stDriver->p_vLockBuffer(m_p_stIndices, 0, ulNbIndices * sizeof(unsigned short), GLI_E_LockKeep)) == NULL)
            return;
        uwLast = (unsigned short)(m_ulNbLines - 2);
        uwLow = 0;
        uwHigh = (unsigned short)m_ulNbColumns;
        m_ulNbIndices = 0;
        for (j = 0; j < m_ulNbLines - 1; j++)
        {
            for (i = 0; i < m_ulNbColumns; i++)
            {
                *p_uwIndex++ = uwHigh++;
                *p_uwIndex++ = uwLow++;
                m_ulNbIndices += 2;
            }
            if (j != uwLast)
            {
                *p_uwIndex++ = uwLow - 1;
                *p_uwIndex++ = (unsigned short)(uwLow - m_ulNbColumns);
                *p_uwIndex++ = (unsigned short)(uwLow - m_ulNbColumns);
                *p_uwIndex++ = (unsigned short)(uwLow + m_ulNbColumns);
                m_ulNbIndices += 4;
            }
        }
        GLI_g_p_stDriver->bUnlockBuffer(m_p_stIndices);
    }
    if ((m_p_stLockedVertices = (tdstWaterVertex *)GLI_g_p_stDriver->p_vLockBuffer(m_p_stVertices, 0, m_ulNbVertices * sizeof(tdstWaterVertex), GLI_E_LockKeep)) != NULL)
    {
        MTH3D_tdstVector_ stPosition;

        p_stVertex = m_p_stLockedVertices;
        stPosition.xX = m_stMin.xX;
        stPosition.xY = m_stMin.xY;
        stPosition.xZ = m_stMin.xZ;
        d_stRLI = m_hRLI != NULL ? ISI_fn_dGetVertexRLI(m_hRLI) : NULL;
        for (j = 0; j < m_ulNbLines; j++)
        {
            stPosition.xX = m_stMin.xX;
            for (i = 0; i < m_ulNbColumns; i++)
            {
                unsigned long ulColor = ComputeColorOfPoint(&stPosition, d_stPoints, d_stRLI, ulNbPoints);
                MTH3D_M_vSetVectorElements(&p_stVertex->stPosition, stPosition.xX, stPosition.xY, stPosition.xZ);
                p_stVertex->ulColor = ulColor;
                p_stVertex++;
                stPosition.xX += m_fStepX;
            }
            stPosition.xY += m_fStepY;
        }
        GLI_g_p_stDriver->bUnlockBuffer(m_p_stVertices);
        for (i = 0; i < m_ulNbLines * m_ulNbColumns; i++)
        {
            m_a2_p_xHeight[0][i] = 0;
            m_a2_p_xHeight[1][i] = 0;
        }
    }
}

void CWaterFx::GenerateTrail(MTH3D_tdstVector_ *p_stPosition, float fForce)
{
    unsigned long ulNbColumns = m_ulNbColumns;
    unsigned long ulNbPlaces = m_ulNbLines * ulNbColumns;
    MTH_tdxReal         xX = p_stPosition->xX;
    MTH_tdxReal         xY = p_stPosition->xY;
    unsigned long ulPlace;
    float         fMin;

    if (xX < m_stMax.xX && xX > m_stMin.xX && xY < m_stMax.xY && xY > m_stMin.xY && p_stPosition->xZ <= m_stMax.xZ)
    {
        ulPlace = (unsigned long)(MTH_tdllInteger)((xX - m_stMin.xX) / m_fStepX + (float)((unsigned long)(MTH_tdllInteger)((xY - m_stMin.xY) / m_fStepY) * ulNbColumns));
        if (ulPlace + ulNbColumns > ulNbPlaces)
            ulPlace = ulNbPlaces - ulNbColumns - 1;
        if (m_p_stLockedVertices[ulPlace].ulColor & 0xff000000)
        {
            fMin = fForce * 0.5f;
            m_a2_p_xHeight[0][ulPlace] = (short)FLOAT_RANGED_RANDOM(fMin, fForce);
            m_a2_p_xHeight[0][ulPlace + 1] = (short)FLOAT_RANGED_RANDOM(fMin, fForce);
            m_a2_p_xHeight[0][ulPlace + ulNbColumns] = (short)FLOAT_RANGED_RANDOM(fMin, fForce);
        }
    }
}

#define WATER_C_xScale (1.0f / 1024.0f)

static short fn_wSaturate(long lValue)
{
    return (short)(lValue < -32768 ? -32768 : lValue > 32767 ? 32767 : lValue);
}

void CWaterFx::ComputeWaves(struct GLI_tdstMatrix_ *p_stMatrix)
{
    unsigned long     ulNbColumns, ulNbInside, ulX, ulPlace, i;
    short            *p_xNew, *p_xOld;
    MTH3D_tdstVector_ stPosition;
    long              lHeight;

    if (EngineIsFrozen() || fn_bIsEngineInPause())
        return;
    if (!m_stClock.IsPeriodElapsed((float)g_stEngineStructure.stEngineTimer.ulCurrentTimerCount))
        return;
    ulNbColumns = m_ulNbColumns;
    p_xNew = m_a2_p_xHeight[m_ulCurrent];
    p_xOld = m_a2_p_xHeight[m_ulCurrent ^ 1];
    if (m_p_stVertices == NULL)
        return;
    if ((m_p_stLockedWaves = (MTH2D_tdstVector_ *)GLI_g_p_stDriver->p_vLockBuffer(m_p_stWaves, 0, m_ulNbVertices * sizeof(MTH2D_tdstVector_), GLI_E_LockDiscard)) == NULL)
        return;

    if (!m_bPlaced)
    {
        m_stMatrix.a4_a4_x[3][0] = p_stMatrix->a4_a4_x[3][0];
        m_stMatrix.a4_a4_x[3][1] = p_stMatrix->a4_a4_x[3][1];
        m_stMatrix.a4_a4_x[3][2] = p_stMatrix->a4_a4_x[3][2];
        m_stMax.xX += p_stMatrix->a4_a4_x[3][0];
        m_stMax.xY += p_stMatrix->a4_a4_x[3][1];
        m_stMax.xZ += p_stMatrix->a4_a4_x[3][2];
        m_stMin.xX += p_stMatrix->a4_a4_x[3][0];
        m_stMin.xY += p_stMatrix->a4_a4_x[3][1];
        m_stMin.xZ += p_stMatrix->a4_a4_x[3][2];
        m_bPlaced = TRUE;
        if (GLI_g_bWaterFxIsWaiting)
            TreatWaitingRain();
    }

    if (!((float)fabs(AGO_g_stMainCharacterPreviousPosition.xX - AGO_g_stMainCharacterCurrentPosition.xX) < 0.001f
       && (float)fabs(AGO_g_stMainCharacterPreviousPosition.xY - AGO_g_stMainCharacterCurrentPosition.xY) < 0.001f
       && (float)fabs(AGO_g_stMainCharacterPreviousPosition.xZ - AGO_g_stMainCharacterCurrentPosition.xZ) < 0.001f))
    {
        stPosition = AGO_g_stMainCharacterFinalPosition;
        GenerateTrail(&stPosition, 400.0f);
    }

    p_xNew += ulNbColumns;
    p_xOld += ulNbColumns;
    if (m_bRain)
    {
        for (i = (unsigned long)(MTH_tdllInteger)(ulNbColumns * 0.2f); i; i--)
        {
            ulX = (unsigned long)(MTH_tdllInteger)FLOAT_RANGED_RANDOM(1.0f, (float)(ulNbColumns - 2) + 1.0f);
            ulPlace = (unsigned long)(MTH_tdllInteger)FLOAT_RANGED_RANDOM(1.0f, (float)(m_ulNbLines - 2) + 1.0f) * ulNbColumns + ulX;
            m_a2_p_xHeight[0][ulPlace] = (short)(m_a2_p_xHeight[0][ulPlace] + FLOAT_RANGED_RANDOM(-m_fRainForce, m_fRainForce));
            m_a2_p_xHeight[0][ulPlace + 1] = (short)(m_a2_p_xHeight[0][ulPlace + 1] + FLOAT_RANGED_RANDOM(-m_fRainForce, m_fRainForce));
            m_a2_p_xHeight[0][ulPlace + ulNbColumns] = (short)(m_a2_p_xHeight[0][ulPlace + ulNbColumns] + FLOAT_RANGED_RANDOM(-m_fRainForce, m_fRainForce));
        }
    }

    ulNbInside = (m_ulNbLines - 2) * m_ulNbColumns;
    for (i = 0; i < (ulNbInside & ~3); i++)
    {
        lHeight = fn_wSaturate((long)p_xOld[i - ulNbColumns] + p_xOld[(long)i - 1]);
        lHeight = fn_wSaturate(lHeight + p_xOld[i + 1]);
        lHeight = fn_wSaturate(lHeight + p_xOld[i + ulNbColumns]);
        lHeight = fn_wSaturate(((short)(lHeight * 3) >> 3) + (p_xOld[i] >> 1));
        lHeight = fn_wSaturate(lHeight - p_xNew[i]);
        p_xNew[i] = fn_wSaturate(lHeight - (lHeight >> 5));
    }

    for (i = 0; i < ulNbColumns; i++, m_p_stLockedWaves++)
    {
        m_p_stLockedWaves->xX = 0.0f;
        m_p_stLockedWaves->xY = 0.0f;
    }
    for (i = 0; i < ulNbInside; i++, m_p_stLockedWaves++)
    {
        m_p_stLockedWaves->xX = (p_xNew[i] + p_xNew[(long)i - 1]) * WATER_C_xScale;
        m_p_stLockedWaves->xY = (p_xNew[i] + p_xNew[(long)i - (long)ulNbColumns]) * WATER_C_xScale;
    }
    for (i = 0; i < ulNbColumns; i++, m_p_stLockedWaves++)
    {
        m_p_stLockedWaves->xX = 0.0f;
        m_p_stLockedWaves->xY = 0.0f;
    }
    GLI_g_p_stDriver->bUnlockBuffer(m_p_stWaves);

    p_xNew = m_a2_p_xHeight[m_ulCurrent];
    for (i = 0; i < m_ulNbLines; i++, p_xNew += ulNbColumns)
    {
        p_xNew[0] = 0;
        p_xNew[ulNbColumns - 1] = 0;
    }
}

void CWaterFx::DrawWaves(struct GLI_tdstMatrix_ *p_stMatrix)
{
    m_stMatrix.a4_a4_x[3][0] = m_stMove.xX + p_stMatrix->a4_a4_x[3][0];
    m_stMatrix.a4_a4_x[3][1] = m_stMove.xY + p_stMatrix->a4_a4_x[3][1];
    m_stMatrix.a4_a4_x[3][2] = m_stMove.xZ + p_stMatrix->a4_a4_x[3][2];
    GLI_g_p_stDriver->vSetTransform(GLI_E_TransformWorld, &m_stMatrix);
    if (GLI_g_ulWaterFxVertexShader == 0)
        GLI_g_ulWaterFxVertexShader = GLI_g_p_stDriver->ulCreateVertexFormat(GLI_E_VertexPosition | GLI_E_VertexColor | GLI_E_VertexTex1 | GLI_E_VertexTexInStream1);
    GLI_g_p_stDriver->vSetVertexFormat(GLI_g_ulWaterFxVertexShader);
    GLI_g_p_stDriver->vSetVertexStream(0, m_p_stVertices, sizeof(tdstWaterVertex));
    GLI_g_p_stDriver->vSetVertexStream(1, m_p_stWaves, sizeof(MTH2D_tdstVector_));
    GLI_g_p_stDriver->vSetIndices(m_p_stIndices, 0);
    GLI_g_p_stDriver->vDrawIndexedPrimitives(GLI_E_TriangleStrip, m_ulNbVertices, 0, m_ulNbPrimitives);
    m_ulCurrent ^= 1;
}

CWaterFxList::CWaterFxList(void)
{
    m_pFirst = NULL;
}

CWaterFxList::~CWaterFxList()
{
    Clear();
}

void CWaterFxList::Clear(void)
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

void CWaterFxList::Add(CWaterFx *pItem)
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

CWaterFx *CWaterFxList::Find(GEO_tdstElementIndexedTriangles_ *hKey)
{
    Node *pNode = m_pFirst;

    while (pNode != NULL && pNode->m_pItem->m_hKey != hKey)
        pNode = pNode->m_pNext;
    if (pNode != NULL && pNode->m_pItem->m_hKey == hKey)
        return pNode->m_pItem;
    return NULL;
}

CWaterFxList GLI_g_oWaterFxList;
CWaterFxList GLI_g_oWaterFxListNotUsed;

extern "C" void GLI_vDrawWater(GEO_tdstElementIndexedTriangles_ *p_stElement, struct GLI_tdstMatrix_ *p_stMatrix)
{
    CWaterFx *pWater = GLI_g_oWaterFxList.Find(p_stElement);

    if (pWater != NULL)
    {
        pWater->ComputeWaves(p_stMatrix);
        pWater->DrawWaves(p_stMatrix);
    }
}

extern "C" void GLI_vClearWaterFx(void)
{
    GLI_g_oWaterFxList.Clear();
}

extern "C" void GLI_vAddWaterFx(void *hObject, GEO_tdstElementIndexedTriangles_ *p_stElement, void *hRLI)
{
    CWaterFx *pWater;

    if (GLI_g_oWaterFxList.Find(p_stElement) == NULL)
    {
        pWater = new CWaterFx;
        pWater->m_hKey = p_stElement;
        pWater->m_p_stObject = (GEO_tdstGeometricObject_ *)hObject;
        pWater->m_hRLI = hRLI;
        pWater->CreateWater();
        GLI_g_oWaterFxList.Add(pWater);
    }
}

extern "C" void GLI_vGenerateWaterFxWave(MTH3D_tdstVector_ *p_stPosition, float fForce)
{
    CWaterFxList::Node *pNode;

    for (pNode = GLI_g_oWaterFxList.m_pFirst; pNode != NULL; pNode = pNode->m_pNext)
        pNode->m_pItem->GenerateWave(p_stPosition, fForce);
}

extern "C" void GLI_vSetWaterFxRain(MTH3D_tdstVector_ *p_stPosition, int bRain, float fForce)
{
    CWaterFxList::Node *pNode;

    for (pNode = GLI_g_oWaterFxList.m_pFirst; pNode != NULL; pNode = pNode->m_pNext)
        if (pNode->m_pItem->SetRain(p_stPosition, bRain != 0, fForce))
            break;
}

extern "C" void GLI_vMoveWaterFx(MTH3D_tdstVector_ *p_stPosition, MTH3D_tdstVector_ *p_stMove)
{
    CWaterFxList::Node *pNode;

    for (pNode = GLI_g_oWaterFxList.m_pFirst; pNode != NULL; pNode = pNode->m_pNext)
        pNode->m_pItem->MoveWater(p_stPosition, p_stMove);
}

void CWaterFx::TreatWaitingRain(void)
{
    CWaterFxList::Node *pNode;

    for (pNode = GLI_g_oWaterFxList.m_pFirst; pNode != NULL && GLI_g_bWaterFxIsWaiting; pNode = pNode->m_pNext)
        SetRain(&pNode->m_pItem->m_stWaitingPosition, pNode->m_pItem->m_bWaitingRain, (pNode->m_pItem->m_fWaitingForce));
}

extern "C" void GLI_vUpdateWaitingWaterFx(void)
{
    CWaterFxList::Node *pNode;

    GLI_g_bWaterFxIsWaiting = FALSE;
    for (pNode = GLI_g_oWaterFxList.m_pFirst; pNode != NULL; pNode = pNode->m_pNext)
        GLI_g_bWaterFxIsWaiting |= pNode->m_pItem->m_bWaiting;
}

extern "C" long GLI_lIsWaterFxElement(GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    GLI_tdstMaterial_ *p_stMaterial = p_stElement->hVisualMaterial;
    long               bFound = FALSE;
    unsigned long      i;
    char              *p_szName;

    for (i = 0; i < 4; i++)
    {
        if (p_stMaterial->a_stMultiMaterial[i].pst_Texture != NULL)
        {
            p_szName = p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName;
            if (p_szName != NULL && *p_szName != 0 && strstr(p_szName, "waterfx") != NULL)
                bFound = TRUE;
        }
    }
    return bFound;
}
