#include <malloc.h>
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
#include "GAM.h"
#include "MTH.h"
#include "GLI/Specif/VisuS_st.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/PC_ShadowVol.h"
#include "GLI/Specif/PC_Stencil.h"
#include "GLI/Specif/PC_Device.h"

ACP_tdxHandleOfMaterial  GLI_g_hShadowMaterial;

unsigned long            GLI_g_ulDynShadowCpt;
unsigned long            GLI_g_ulNbShadowVolumes;
unsigned long            GLI_g_ulNbShadowFaces;
unsigned long            GLI_g_ulNbShadowPoints;
unsigned long            GLI_g_ulShadowNotUsed;

ACP_tdxBool            GLI_g_bDynShadowClosed;
ACP_tdxBool            GLI_g_bDynShadowIsOn;
long GLI_g_lModifierIntensity = 100;
struct MTH3D_tdstVector_ GLI_g_stDynShadowDirection = { 0.0f, 0.0f, -1.0f };
float                    GLI_g_fDynShadowLenght = 10.0f;

#define C_ShadowVolumes 100
#define C_ShadowFaces   15000  /* of the elements that throw shadows */
/* FIX(BUGS.md#50): what so many faces can make */
#define C_ShadowVolumeFaces  (C_ShadowFaces * 8)
#define C_ShadowVolumePoints (C_ShadowFaces * 6)
GLI_tdstShadowVolume     GLI_g_a_stShadowVolumes[C_ShadowVolumes];
struct MTH3D_tdstVector_ GLI_g_a_stShadowPoints[C_ShadowVolumePoints];
struct GEO_tdstTripledIndex_ GLI_g_a_stShadowFaces[C_ShadowVolumeFaces];
long                     GLI_g_lShadowElementIsClosed;
struct MTH3D_tdstVector_ GLI_g_stLocalShadowDirection;
float                    GLI_g_fDynShadowStart;
struct MTH3D_tdstVector_ GLI_g_stMoveToShadowEnd;
struct MTH3D_tdstVector_ GLI_g_stMoveToShadowStart;
void GLI_vCloseShadowVolumeAtNearPlane(GLI_tdstShadowVolume *p_stVolume);
void GLI_vComputeShadowVolumeOfObject(void);

unsigned short GLI_uwGetIndexOfEdge(short xPoint1, short xPoint2, unsigned long *p_ulNbEdges, struct GEO_tdstDoubledIndex_ *p_stEdge);

ACP_tdxBool GLI_g_bDynShadowsAreHidden = 0;
unsigned long GLI_g_ulNbHatchTextures = 0;
int GLI_g_AnimatedTextureToUse = 0;
ACP_tdxBool GLI_g_bDeviceHasStencil = 0;

void GLI_vSetModifierIntensity(long lIntensity1, long lIntensity2)
{
    if (GLI_BIG_GLOBALS->lModifierIntensity1 != lIntensity1 || GLI_BIG_GLOBALS->lModifierIntensity2 != lIntensity2)
    {
        GLI_BIG_GLOBALS->lModifierIntensity1 = lIntensity1;
        GLI_g_lModifierIntensity = lIntensity1;
        GLI_BIG_GLOBALS->lModifierIntensity2 = lIntensity2;
    }
}

unsigned char GLI_ucAddShadowVolume(void *p_vElement, long lNotUsed)
{
    if (GLI_g_ulNbShadowVolumes < C_ShadowVolumes)
    {
        GLI_g_a_stShadowVolumes[GLI_g_ulNbShadowVolumes].lNotUsed = lNotUsed;
        GLI_g_a_stShadowVolumes[GLI_g_ulNbShadowVolumes].p_vElement = p_vElement;
        GLI_g_a_stShadowVolumes[GLI_g_ulNbShadowVolumes].p_stMatrix = &GLI_BIG_GLOBALS->gs_st_CurrentMatrix->stTransformMatrix;
        GLI_g_a_stShadowVolumes[GLI_g_ulNbShadowVolumes].p_stObj = GLI_BIG_GLOBALS->p_stObj;
        GLI_g_a_stShadowVolumes[GLI_g_ulNbShadowVolumes].p_stTransformation = GLI_BIG_GLOBALS->gs_st_CurrentMatrix;
        GLI_g_ulNbShadowVolumes++;
        return TRUE;
    }
    return FALSE;
}

void GLI_vCloseShadowVolumeAtNearPlane(GLI_tdstShadowVolume *p_stVolume)
{
    struct MAT_tdstTransformation_ stInvCamera, stInvObject;
    struct MTH3D_tdstVector_ stCenter, stNormal, stVector;
    struct MTH3D_tdstVector_ *p_stPoint, *p_stNewPoint, *p_stPoint1;
    struct GEO_tdstTripledIndex_ *p_stFace, *p_stNewFace;
    struct GEO_tdstElementIndexedTriangles_ *p_stElement;
    MTH_tdxReal *a_xDist;
    MTH_tdxReal *p_xDist;
    MTH_tdxReal xDist, xDist1, xDist2, xDist3, xRatio;
    ACP_tdxIndex xIndex1, xIndex2, xIndex3;
    short xAlone, xOther1, xOther2;

    p_stVolume->ulNbPoints = 0;
    p_stVolume->ulNbFaces = 0;
    p_stVolume->d_stFaces = &GLI_g_a_stShadowFaces[GLI_g_ulNbShadowFaces];
    p_stVolume->d_stPoints = &GLI_g_a_stShadowPoints[GLI_g_ulNbShadowPoints];
    p_stNewFace = p_stVolume->d_stFaces;
    p_stNewPoint = p_stVolume->d_stPoints + 1;

    MAT_fn_vInvert(&stInvCamera, GLI_BIG_GLOBALS->gs_st_CameraMatrix);
    MAT_fn_vInvert(&stInvObject, p_stVolume->p_stTransformation);
    MAT_fn_vApplyOnVector(&stNormal, &stInvObject, (struct MTH3D_tdstVector_ *)&stInvCamera.stTransformMatrix.stCol_2);
    MTH4D_M_vMulMatrixVertexWithoutBuffer(&stCenter, &stInvObject.stTransformMatrix, (struct MTH3D_tdstVector_ *)&stInvCamera.stTransformMatrix.stCol_3);
    xDist = GLI_BIG_GLOBALS->p_stCurrentCamera->xNear + 0.005f;
    MTH3D_M_vMulAddVector(&stCenter, xDist, &stNormal, &stCenter);
    xDist = -MTH3D_M_xDotProductVector(&stNormal, &stCenter);

    a_xDist = (float *)_alloca(p_stVolume->p_stObj->xNbPoints * sizeof(float));      /* FIX(BUGS.md#33) */
    p_xDist = a_xDist;
    for (p_stPoint = p_stVolume->p_stObj->d_stListOfPoints; p_stPoint < p_stVolume->p_stObj->d_stListOfPoints + p_stVolume->p_stObj->xNbPoints; p_stPoint++)
        *p_xDist++ = MTH3D_M_xDotProductVector(p_stPoint, &stNormal) + xDist;

    p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)p_stVolume->p_vElement;
    for (p_stFace = p_stElement->d_stListOfFacesTripled; p_stFace < p_stElement->d_stListOfFacesTripled + p_stElement->xNbFaces; p_stFace++)
    {
        if (GLI_g_ulNbShadowFaces >= C_ShadowVolumeFaces || GLI_g_ulNbShadowPoints + 3 > C_ShadowVolumePoints)        /* FIX(BUGS.md#50) */
            break;
        xIndex1 = p_stFace->a3_xIndex[0];
        xIndex2 = p_stFace->a3_xIndex[1];
        xIndex3 = p_stFace->a3_xIndex[2];
        if (a_xDist[xIndex1] * a_xDist[xIndex2] < 0.0f)
        {
            if (a_xDist[xIndex1] * a_xDist[xIndex3] < 0.0f)
            {
                xAlone = xIndex1;
                xOther1 = xIndex2;
                xOther2 = xIndex3;
            }
            else
            {
                xAlone = xIndex2;
                xOther1 = xIndex3;
                xOther2 = xIndex1;
            }
        }
        else if (a_xDist[xIndex1] * a_xDist[xIndex3] < 0.0f)
        {
            xAlone = xIndex3;
            xOther1 = xIndex1;
            xOther2 = xIndex2;
        }
        else
            continue;

        xDist1 = MTH_M_xAbs(a_xDist[xAlone]);
        xDist2 = MTH_M_xAbs(a_xDist[xOther1]);
        xDist3 = MTH_M_xAbs(a_xDist[xOther2]);
        p_stPoint1 = &p_stVolume->p_stObj->d_stListOfPoints[xAlone];
        MTH3D_M_vSubVector(&stVector, &p_stVolume->p_stObj->d_stListOfPoints[xOther1], p_stPoint1);
        xRatio = xDist1 / (xDist1 + xDist2);
        MTH3D_M_vMulAddVector(p_stNewPoint, xRatio, &stVector, p_stPoint1);
        p_stNewPoint++;
        MTH3D_M_vSubVector(&stVector, &p_stVolume->p_stObj->d_stListOfPoints[xOther2], p_stPoint1);
        xRatio = xDist1 / (xDist1 + xDist3);
        MTH3D_M_vMulAddVector(p_stNewPoint, xRatio, &stVector, p_stPoint1);
        p_stNewPoint++;

        p_stNewFace->a3_xIndex[0] = (short)(p_stVolume->ulNbPoints + 1);
        if (a_xDist[xAlone] < 0.0f)
        {
            p_stNewFace->a3_xIndex[1] = (short)(p_stVolume->ulNbPoints + 2);
            p_stNewFace->a3_xIndex[2] = 0;
        }
        else
        {
            p_stNewFace->a3_xIndex[1] = 0;
            p_stNewFace->a3_xIndex[2] = (short)(p_stVolume->ulNbPoints + 2);
        }
        p_stNewFace++;
        p_stVolume->ulNbFaces++;
        p_stVolume->ulNbPoints += 2;
        GLI_g_ulNbShadowFaces++;
        GLI_g_ulNbShadowPoints += 2;
    }
    if (p_stVolume->ulNbPoints != 0)
    {
        MTH3D_M_vCopyVector(p_stVolume->d_stPoints, &stCenter);
        p_stVolume->ulNbPoints++;
        GLI_g_ulNbShadowPoints++;
    }
}

void GLI_vDrawShadowVolumes(ACP_tdxBool bFirstPass)
{
    ACP_tdxBool bSaved = g_cSinusEffectState;
    unsigned long i;

    g_cSinusEffectState = FALSE;
    if (bFirstPass)
    {
        for (i = 0; i < GLI_g_ulNbShadowVolumes; i++)
        {
            if (GLI_g_a_stShadowVolumes[i].p_vElement != NULL)
                GLI_vCloseShadowVolumeAtNearPlane(&GLI_g_a_stShadowVolumes[i]);
        }
    }
    for (i = 0; i < GLI_g_ulNbShadowVolumes; i++)
    {
        if (GLI_g_a_stShadowVolumes[i].ulNbPoints != 0)
            GLI_vDrawShadowVolume(GLI_g_a_stShadowVolumes[i].p_stMatrix, GLI_g_a_stShadowVolumes[i].d_stPoints, GLI_g_a_stShadowVolumes[i].ulNbPoints, GLI_g_a_stShadowVolumes[i].d_stFaces, GLI_g_a_stShadowVolumes[i].ulNbFaces);
        if (GLI_g_a_stShadowVolumes[i].p_vElement != NULL)
            GLI_vDrawIndexedTriangles(GLI_g_a_stShadowVolumes[i].p_vElement);
    }
    g_cSinusEffectState = bSaved;
}

void GLI_vSetDynShadowState(ACP_tdxBool bOnOff)
{
    GLI_g_bDynShadowIsOn = bOnOff;
}

void GLI_vSetDynShadowParam(ACP_tdxBool bOnOff, struct MTH3D_tdstVector_ *p_stLightDir, int lLevel, float fLength, unsigned char ucCloseState)
{
    MTH_tdxReal xInvNorm;

    GLI_g_bDynShadowIsOn = bOnOff;
    xInvNorm = MTH3D_M_xInvNormVector(p_stLightDir);
    MTH3D_M_vMulScalarVector(&GLI_g_stDynShadowDirection, xInvNorm, p_stLightDir);
    GLI_g_fDynShadowLenght = fLength;
    GLI_g_bDynShadowClosed = ucCloseState;
}

long GLI_lIsFaceLit(struct MTH3D_tdstVector_ *p_stPoint1, struct MTH3D_tdstVector_ *p_stPoint2, struct MTH3D_tdstVector_ *p_stPoint3, struct MTH3D_tdstVector_ *p_stDirection)
{
    struct MTH3D_tdstVector_ stNormal, stVector1, stVector2;

    MTH3D_M_vSubVector(&stVector1, p_stPoint2, p_stPoint1);
    MTH3D_M_vSubVector(&stVector2, p_stPoint3, p_stPoint2);
    MTH3D_M_vCrossProductVectorWithoutBuffer(&stNormal, &stVector1, &stVector2);
    return (MTH3D_M_xDotProductVector(&stNormal, p_stDirection) <= 0.0f) ? TRUE : FALSE;
}

void GLI_vAddShadowVolumeOfClosedElement(struct GEO_tdstElementIndexedTriangles_ *p_stElement, long lNotUsed)
{
    GLI_tdstShadowVolume *p_stVolume;
    struct MTH3D_tdstVector_ *d_stPoints, *p_stPoint, *p_stNewPoint;
    struct GEO_tdstTripledIndex_ *p_stFace, *p_stFaceEdges, *p_stNewFace;
    unsigned char *d_ucEdges;
    ACP_tdxBool bLit;
    short *p_xLitFace, *d_xNewPoints;
    ACP_tdxIndex xNbLitFaces, xNbNewPoints, xFace;
    short xPoint1, xPoint2, xPoint3;
    short xEdge1, xEdge2, xEdge3;

    if (GLI_g_bDeviceHasStencil && GLI_g_ulNbShadowVolumes < C_ShadowVolumes)
    {
        p_stVolume = &GLI_g_a_stShadowVolumes[GLI_g_ulNbShadowVolumes];
        GLI_g_ulNbShadowVolumes++;
        p_stVolume->d_stPoints = &GLI_g_a_stShadowPoints[GLI_g_ulNbShadowPoints];
        p_stVolume->d_stFaces = &GLI_g_a_stShadowFaces[GLI_g_ulNbShadowFaces];
        d_ucEdges = (unsigned char *)GLI_BIG_GLOBALS->GLI_aDEF_stEnvUV;
        p_stVolume->p_stObj = GLI_BIG_GLOBALS->p_stObj;
        p_stVolume->ulNbFaces = 0;
        p_stVolume->ulNbPoints = 0;
        p_stVolume->p_vElement = NULL;
        p_stVolume->p_stMatrix = &GLI_BIG_GLOBALS->gs_st_CurrentMatrix->stTransformMatrix;
        memset(d_ucEdges, 0, GLI_BIG_GLOBALS->p_stObj->xNbEdgesDI * sizeof(short));
        xNbLitFaces = 0;
        p_xLitFace = (short *)GLI_BIG_GLOBALS->GLI_aDEF_stColorsRLIS;
        d_stPoints = GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints;
        d_xNewPoints = (short *)GLI_BIG_GLOBALS->GLI_aDEF_stColorsRLID;
        p_stFace = p_stElement->d_stListOfFacesTripled;
        p_stFaceEdges = p_stElement->d_stListOfFacesEdges;
        memset(d_xNewPoints, 0xFF, GLI_BIG_GLOBALS->p_stObj->xNbPoints * sizeof(short));
        xNbNewPoints = 0;
        for (xFace = 0; xFace < p_stElement->xNbFaces; xFace++, p_stFace++, p_stFaceEdges++)
        {
            xPoint1 = p_stFace->a3_xIndex[0];
            xPoint2 = p_stFace->a3_xIndex[1];
            xPoint3 = p_stFace->a3_xIndex[2];
            bLit = (unsigned char)GLI_lIsFaceLit(&d_stPoints[xPoint1], &d_stPoints[xPoint2], &d_stPoints[xPoint3], &GLI_g_stLocalShadowDirection);
            if (bLit)
            {
                d_ucEdges[p_stFaceEdges->a3_xIndex[0]]++;
                d_ucEdges[p_stFaceEdges->a3_xIndex[1]]++;
                d_ucEdges[p_stFaceEdges->a3_xIndex[2]]++;
                *p_xLitFace++ = xFace;
                xNbLitFaces++;
                if (d_xNewPoints[xPoint1] == -1)
                {
                    d_xNewPoints[xPoint1] = (short)(xNbNewPoints * 2);
                    xNbNewPoints++;
                    p_stPoint = &GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints[xPoint1];
                    p_stNewPoint = &p_stVolume->d_stPoints[d_xNewPoints[xPoint1]];
                    MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &GLI_g_stMoveToShadowStart);
                    p_stNewPoint++;
                    MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &GLI_g_stMoveToShadowEnd);
                }
                if (d_xNewPoints[xPoint2] == -1)
                {
                    d_xNewPoints[xPoint2] = (short)(xNbNewPoints * 2);
                    xNbNewPoints++;
                    p_stPoint = &GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints[xPoint2];
                    p_stNewPoint = &p_stVolume->d_stPoints[d_xNewPoints[xPoint2]];
                    MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &GLI_g_stMoveToShadowStart);
                    p_stNewPoint++;
                    MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &GLI_g_stMoveToShadowEnd);
                }
                if (d_xNewPoints[xPoint3] == -1)
                {
                    d_xNewPoints[xPoint3] = (short)(xNbNewPoints * 2);
                    xNbNewPoints++;
                    p_stPoint = &GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints[xPoint3];
                    p_stNewPoint = &p_stVolume->d_stPoints[d_xNewPoints[xPoint3]];
                    MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &GLI_g_stMoveToShadowStart);
                    p_stNewPoint++;
                    MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &GLI_g_stMoveToShadowEnd);
                }
            }
        }
        p_xLitFace = (short *)GLI_BIG_GLOBALS->GLI_aDEF_stColorsRLIS;
        p_stNewFace = p_stVolume->d_stFaces;
        for (xFace = 0; xFace < xNbLitFaces; xFace++)
        {
            p_stFace = &p_stElement->d_stListOfFacesTripled[*p_xLitFace];
            p_stFaceEdges = &p_stElement->d_stListOfFacesEdges[*p_xLitFace];
            xEdge1 = p_stFaceEdges->a3_xIndex[0];
            xEdge2 = p_stFaceEdges->a3_xIndex[1];
            xEdge3 = p_stFaceEdges->a3_xIndex[2];
            xPoint1 = d_xNewPoints[p_stFace->a3_xIndex[0]];
            xPoint2 = d_xNewPoints[p_stFace->a3_xIndex[1]];
            xPoint3 = d_xNewPoints[p_stFace->a3_xIndex[2]];
            p_stNewFace->a3_xIndex[0] = xPoint1;
            p_stNewFace->a3_xIndex[1] = xPoint2;
            p_stNewFace->a3_xIndex[2] = xPoint3;
            p_stNewFace++;
            if (GLI_g_bDynShadowClosed)
            {
                p_stNewFace->a3_xIndex[0] = xPoint1 + 1;
                p_stNewFace->a3_xIndex[1] = xPoint3 + 1;
                p_stNewFace->a3_xIndex[2] = xPoint2 + 1;
                p_stNewFace++;
            }
            if (d_ucEdges[xEdge1] & 1)
            {
                p_stNewFace->a3_xIndex[0] = xPoint1;
                p_stNewFace->a3_xIndex[1] = xPoint1 + 1;
                p_stNewFace->a3_xIndex[2] = xPoint2 + 1;
                p_stNewFace++;
                p_stNewFace->a3_xIndex[0] = xPoint1;
                p_stNewFace->a3_xIndex[1] = xPoint2 + 1;
                p_stNewFace->a3_xIndex[2] = xPoint2;
                p_stNewFace++;
                d_ucEdges[xEdge1]++;
                GLI_g_ulNbShadowFaces += 2;
                p_stVolume->ulNbFaces += 2;
            }
            if (d_ucEdges[xEdge2] & 1)
            {
                p_stNewFace->a3_xIndex[0] = xPoint2;
                p_stNewFace->a3_xIndex[1] = xPoint2 + 1;
                p_stNewFace->a3_xIndex[2] = xPoint3 + 1;
                p_stNewFace++;
                p_stNewFace->a3_xIndex[0] = xPoint2;
                p_stNewFace->a3_xIndex[1] = xPoint3 + 1;
                p_stNewFace->a3_xIndex[2] = xPoint3;
                p_stNewFace++;
                d_ucEdges[xEdge2]++;
                GLI_g_ulNbShadowFaces += 2;
                p_stVolume->ulNbFaces += 2;
            }
            if (d_ucEdges[xEdge3] & 1)
            {
                p_stNewFace->a3_xIndex[0] = xPoint3;
                p_stNewFace->a3_xIndex[1] = xPoint3 + 1;
                p_stNewFace->a3_xIndex[2] = xPoint1 + 1;
                p_stNewFace++;
                p_stNewFace->a3_xIndex[0] = xPoint3;
                p_stNewFace->a3_xIndex[1] = xPoint1 + 1;
                p_stNewFace->a3_xIndex[2] = xPoint1;
                p_stNewFace++;
                d_ucEdges[xEdge3]++;
                GLI_g_ulNbShadowFaces += 2;
                p_stVolume->ulNbFaces += 2;
            }
            p_xLitFace++;
        }
        GLI_g_ulNbShadowFaces += xNbLitFaces;
        p_stVolume->ulNbFaces += xNbLitFaces;
        if (GLI_g_bDynShadowClosed)
        {
            GLI_g_ulNbShadowFaces += xNbLitFaces;
            p_stVolume->ulNbFaces += xNbLitFaces;
        }
        p_stVolume->ulNbPoints += xNbNewPoints * 2;
        GLI_g_ulNbShadowPoints += xNbNewPoints * 2;
    }
}

void GLI_vAddShadowVolumeOfOpenElement(struct GEO_tdstElementIndexedTriangles_ *p_stElement, long lNotUsed)
{
    GLI_tdstShadowVolume *p_stVolume;
    struct MTH3D_tdstVector_ *d_stPoints, *p_stPoint, *p_stNewPoint;
    struct GEO_tdstTripledIndex_ *p_stFace, *p_stFaceEdges, *p_stNewFace;
    unsigned char *d_ucEdges;
    short *p_xLitFace, *d_xNewPoints;
    ACP_tdxIndex xNbLitFaces, xNbNewPoints, xFace;
    short xPoint1, xPoint2, xPoint3;
    short xEdge1, xEdge2, xEdge3;

    if (GLI_g_bDeviceHasStencil && GLI_g_ulNbShadowVolumes < C_ShadowVolumes)
    {
        p_stVolume = &GLI_g_a_stShadowVolumes[GLI_g_ulNbShadowVolumes];
        GLI_g_ulNbShadowVolumes++;
        p_stVolume->d_stPoints = &GLI_g_a_stShadowPoints[GLI_g_ulNbShadowPoints];
        p_stVolume->d_stFaces = &GLI_g_a_stShadowFaces[GLI_g_ulNbShadowFaces];
        p_stVolume->p_stObj = GLI_BIG_GLOBALS->p_stObj;
        p_stVolume->ulNbFaces = 0;
        p_stVolume->ulNbPoints = 0;
        p_stVolume->p_vElement = NULL;
        p_stVolume->p_stMatrix = &GLI_BIG_GLOBALS->gs_st_CurrentMatrix->stTransformMatrix;
        d_ucEdges = (unsigned char *)GLI_BIG_GLOBALS->GLI_aDEF_stEnvUV;
        memset(d_ucEdges, 0, GLI_BIG_GLOBALS->p_stObj->xNbEdgesDI * sizeof(short));
        p_xLitFace = (short *)GLI_BIG_GLOBALS->GLI_aDEF_stColorsRLIS;
        xNbLitFaces = 0;
        d_stPoints = GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints;
        p_stFace = p_stElement->d_stListOfFacesTripled;
        p_stFaceEdges = p_stElement->d_stListOfFacesEdges;
        d_xNewPoints = (short *)GLI_BIG_GLOBALS->GLI_aDEF_stColorsRLID;
        memset(d_xNewPoints, 0xFF, GLI_BIG_GLOBALS->p_stObj->xNbPoints * sizeof(short));
        xNbNewPoints = 0;
        for (xFace = 0; xFace < p_stElement->xNbFaces; xFace++, p_stFace++, p_stFaceEdges++)
        {
            xPoint1 = p_stFace->a3_xIndex[0];
            xPoint2 = p_stFace->a3_xIndex[1];
            xPoint3 = p_stFace->a3_xIndex[2];
            p_stPoint = &d_stPoints[xPoint1];
            d_ucEdges[p_stFaceEdges->a3_xIndex[0]]++;
            d_ucEdges[p_stFaceEdges->a3_xIndex[1]]++;
            d_ucEdges[p_stFaceEdges->a3_xIndex[2]]++;
            p_xLitFace[0] = xFace;
            p_xLitFace[1] = GLI_lIsFaceLit(p_stPoint, &d_stPoints[xPoint2], &d_stPoints[xPoint3], &GLI_g_stLocalShadowDirection);
            p_xLitFace += 2;
            xNbLitFaces++;
            if (d_xNewPoints[xPoint1] == -1)
            {
                d_xNewPoints[xPoint1] = (short)(xNbNewPoints * 2);
                xNbNewPoints++;
                p_stPoint = &GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints[xPoint1];
                p_stNewPoint = &p_stVolume->d_stPoints[d_xNewPoints[xPoint1]];
                MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &GLI_g_stMoveToShadowStart);
                p_stNewPoint++;
                MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &GLI_g_stMoveToShadowEnd);
            }
            if (d_xNewPoints[xPoint2] == -1)
            {
                d_xNewPoints[xPoint2] = (short)(xNbNewPoints * 2);
                xNbNewPoints++;
                p_stPoint = &GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints[xPoint2];
                p_stNewPoint = &p_stVolume->d_stPoints[d_xNewPoints[xPoint2]];
                MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &GLI_g_stMoveToShadowStart);
                p_stNewPoint++;
                MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &GLI_g_stMoveToShadowEnd);
            }
            if (d_xNewPoints[xPoint3] == -1)
            {
                d_xNewPoints[xPoint3] = (short)(xNbNewPoints * 2);
                xNbNewPoints++;
                p_stPoint = &GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints[xPoint3];
                p_stNewPoint = &p_stVolume->d_stPoints[d_xNewPoints[xPoint3]];
                MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &GLI_g_stMoveToShadowStart);
                p_stNewPoint++;
                MTH3D_M_vAddVector(p_stNewPoint, p_stPoint, &GLI_g_stMoveToShadowEnd);
            }
        }
        p_xLitFace = (short *)GLI_BIG_GLOBALS->GLI_aDEF_stColorsRLIS;
        p_stNewFace = p_stVolume->d_stFaces;
        for (xFace = 0; xFace < xNbLitFaces; xFace++)
        {
            p_stFace = &p_stElement->d_stListOfFacesTripled[*p_xLitFace];
            p_stFaceEdges = &p_stElement->d_stListOfFacesEdges[*p_xLitFace];
            xEdge1 = p_stFaceEdges->a3_xIndex[0];
            xEdge2 = p_stFaceEdges->a3_xIndex[1];
            xEdge3 = p_stFaceEdges->a3_xIndex[2];
            xPoint1 = d_xNewPoints[p_stFace->a3_xIndex[0]];
            xPoint2 = d_xNewPoints[p_stFace->a3_xIndex[1]];
            xPoint3 = d_xNewPoints[p_stFace->a3_xIndex[2]];
            if (p_xLitFace[1])
            {
                p_stNewFace->a3_xIndex[0] = xPoint1;
                p_stNewFace->a3_xIndex[1] = xPoint2;
                p_stNewFace->a3_xIndex[2] = xPoint3;
                p_stNewFace++;
                if (GLI_g_bDynShadowClosed)
                {
                    p_stNewFace->a3_xIndex[0] = xPoint1 + 1;
                    p_stNewFace->a3_xIndex[1] = xPoint3 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint2 + 1;
                    p_stNewFace++;
                }
                if (d_ucEdges[xEdge1])
                {
                    p_stNewFace->a3_xIndex[0] = xPoint1;
                    p_stNewFace->a3_xIndex[1] = xPoint1 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint2 + 1;
                    p_stNewFace++;
                    p_stNewFace->a3_xIndex[0] = xPoint1;
                    p_stNewFace->a3_xIndex[1] = xPoint2 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint2;
                    p_stNewFace++;
                    GLI_g_ulNbShadowFaces += 2;
                    p_stVolume->ulNbFaces += 2;
                }
                if (d_ucEdges[xEdge2])
                {
                    p_stNewFace->a3_xIndex[0] = xPoint2;
                    p_stNewFace->a3_xIndex[1] = xPoint2 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint3 + 1;
                    p_stNewFace++;
                    p_stNewFace->a3_xIndex[0] = xPoint2;
                    p_stNewFace->a3_xIndex[1] = xPoint3 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint3;
                    p_stNewFace++;
                    GLI_g_ulNbShadowFaces += 2;
                    p_stVolume->ulNbFaces += 2;
                }
                if (d_ucEdges[xEdge3])
                {
                    p_stNewFace->a3_xIndex[0] = xPoint3;
                    p_stNewFace->a3_xIndex[1] = xPoint3 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint1 + 1;
                    p_stNewFace++;
                    p_stNewFace->a3_xIndex[0] = xPoint3;
                    p_stNewFace->a3_xIndex[1] = xPoint1 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint1;
                    p_stNewFace++;
                    GLI_g_ulNbShadowFaces += 2;
                    p_stVolume->ulNbFaces += 2;
                }
            }
            else
            {
                p_stNewFace->a3_xIndex[0] = xPoint1;
                p_stNewFace->a3_xIndex[1] = xPoint3;
                p_stNewFace->a3_xIndex[2] = xPoint2;
                p_stNewFace++;
                if (GLI_g_bDynShadowClosed)
                {
                    p_stNewFace->a3_xIndex[0] = xPoint1 + 1;
                    p_stNewFace->a3_xIndex[1] = xPoint2 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint3 + 1;
                    p_stNewFace++;
                }
                if (d_ucEdges[xEdge1])
                {
                    p_stNewFace->a3_xIndex[0] = xPoint2;
                    p_stNewFace->a3_xIndex[1] = xPoint2 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint1 + 1;
                    p_stNewFace++;
                    p_stNewFace->a3_xIndex[0] = xPoint2;
                    p_stNewFace->a3_xIndex[1] = xPoint1 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint1;
                    p_stNewFace++;
                    GLI_g_ulNbShadowFaces += 2;
                    p_stVolume->ulNbFaces += 2;
                }
                if (d_ucEdges[xEdge2])
                {
                    p_stNewFace->a3_xIndex[0] = xPoint3;
                    p_stNewFace->a3_xIndex[1] = xPoint3 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint2 + 1;
                    p_stNewFace++;
                    p_stNewFace->a3_xIndex[0] = xPoint3;
                    p_stNewFace->a3_xIndex[1] = xPoint2 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint2;
                    p_stNewFace++;
                    GLI_g_ulNbShadowFaces += 2;
                    p_stVolume->ulNbFaces += 2;
                }
                if (d_ucEdges[xEdge3])
                {
                    p_stNewFace->a3_xIndex[0] = xPoint1;
                    p_stNewFace->a3_xIndex[1] = xPoint1 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint3 + 1;
                    p_stNewFace++;
                    p_stNewFace->a3_xIndex[0] = xPoint1;
                    p_stNewFace->a3_xIndex[1] = xPoint3 + 1;
                    p_stNewFace->a3_xIndex[2] = xPoint3;
                    p_stNewFace++;
                    GLI_g_ulNbShadowFaces += 2;
                    p_stVolume->ulNbFaces += 2;
                }
            }
            p_xLitFace += 2;
        }
        GLI_g_ulNbShadowFaces += xNbLitFaces;
        p_stVolume->ulNbFaces += xNbLitFaces;
        if (GLI_g_bDynShadowClosed)
        {
            GLI_g_ulNbShadowFaces += xNbLitFaces;
            p_stVolume->ulNbFaces += xNbLitFaces;
        }
        p_stVolume->ulNbPoints += xNbNewPoints * 2;
        GLI_g_ulNbShadowPoints += xNbNewPoints * 2;
    }
}

void GLI_vComputeEdgesOfObject(void)
{
    ACP_tdxIndex xElement;
    unsigned long ulNbEdges = 0;
    struct GEO_tdstDoubledIndex_ *d_stEdges = (struct GEO_tdstDoubledIndex_ *)GLI_BIG_GLOBALS->GLI_aDEF_stColorsRLID;
    unsigned long i;

    for (xElement = 0; xElement < GLI_BIG_GLOBALS->p_stObj->xNbElements; xElement++)
    {
        if (GLI_BIG_GLOBALS->p_stObj->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
        {
            struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)GLI_BIG_GLOBALS->p_stObj->d_stListOfElements[xElement];
            struct GEO_tdstTripledIndex_ *p_stFace = p_stElement->d_stListOfFacesTripled;
            struct GEO_tdstTripledIndex_ *p_stFaceEdges;

            if (GLI_ucGetActorIsDrawn() == GLI_C_ucActorOfFix)
            {
                GAM_fn_vPushAllocMode(0);
                p_stElement->d_stListOfFacesEdges = p_stFaceEdges = (struct GEO_tdstTripledIndex_ *)HMU_fn_p_vMalloc(p_stElement->xNbFaces * sizeof(struct GEO_tdstTripledIndex_), 1);
                GAM_fn_vPopAllocMode();
            }
            else
                p_stElement->d_stListOfFacesEdges = p_stFaceEdges = (struct GEO_tdstTripledIndex_ *)HMU_fn_p_vMalloc(p_stElement->xNbFaces * sizeof(struct GEO_tdstTripledIndex_), 1);
            for (i = 0; i < (unsigned long)p_stElement->xNbFaces; p_stFace++, p_stFaceEdges++, i++)
            {
                p_stFaceEdges->a3_xIndex[0] = GLI_uwGetIndexOfEdge(p_stFace->a3_xIndex[0], p_stFace->a3_xIndex[1], &ulNbEdges, d_stEdges);
                p_stFaceEdges->a3_xIndex[1] = GLI_uwGetIndexOfEdge(p_stFace->a3_xIndex[1], p_stFace->a3_xIndex[2], &ulNbEdges, d_stEdges);
                p_stFaceEdges->a3_xIndex[2] = GLI_uwGetIndexOfEdge(p_stFace->a3_xIndex[2], p_stFace->a3_xIndex[0], &ulNbEdges, d_stEdges);
            }
        }
    }
    GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI = (struct GEO_tdstDoubledIndex_ *)HMU_fn_p_vMalloc(ulNbEdges * sizeof(struct GEO_tdstDoubledIndex_), 1);
    memcpy(GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI, d_stEdges, ulNbEdges * sizeof(struct GEO_tdstDoubledIndex_));
    GLI_BIG_GLOBALS->p_stObj->xNbEdgesDI = (ACP_tdxIndex)ulNbEdges;
}

unsigned short GLI_uwGetIndexOfEdge(short xPoint1, short xPoint2, unsigned long *p_ulNbEdges, struct GEO_tdstDoubledIndex_ *p_stEdge)
{
    unsigned long i;
    unsigned long ulNbEdges = *p_ulNbEdges;

    for (i = 0; i < ulNbEdges; i++)
    {
        if ((p_stEdge->a2_xIndex[0] == xPoint1 && p_stEdge->a2_xIndex[1] == xPoint2) || (p_stEdge->a2_xIndex[0] == xPoint2 && p_stEdge->a2_xIndex[1] == xPoint1))
            return (unsigned short)i;
        p_stEdge++;
    }
    p_stEdge->a2_xIndex[0] = xPoint1;
    p_stEdge->a2_xIndex[1] = xPoint2;
    (*p_ulNbEdges)++;
    return (unsigned short)ulNbEdges;
}

void GLI_vComputeShadowVolumeOfObject(void)
{
    struct MAT_tdstTransformation_ stInverted;
    struct GEO_tdstElementIndexedTriangles_ *p_stElement;
    ACP_tdxIndex xElement;

    if (GLI_g_bDeviceHasStencil)
    {
        if (GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI == NULL)
            GLI_vComputeEdgesOfObject();
        GLI_g_stMoveToShadowStart = GLI_g_stDynShadowDirection;
        MAT_fn_vInvert(&stInverted, GLI_BIG_GLOBALS->gs_st_CurrentMatrix);
        MAT_fn_vApplyOnVector(&GLI_g_stMoveToShadowStart, &stInverted, &GLI_g_stDynShadowDirection);
        MTH3D_M_vCopyVector(&GLI_g_stLocalShadowDirection, &GLI_g_stMoveToShadowStart);
        MTH3D_M_vMulScalarVectorORG(&GLI_g_stMoveToShadowEnd, GLI_g_fDynShadowLenght, &GLI_g_stMoveToShadowStart);
        GLI_g_fDynShadowStart = 0.0f;
        MTH3D_M_vMulScalarVector(&GLI_g_stMoveToShadowStart, 0.0f, &GLI_g_stMoveToShadowStart);
        for (xElement = 0; xElement < GLI_BIG_GLOBALS->p_stObj->xNbElements; xElement++)
        {
            if (GLI_BIG_GLOBALS->p_stObj->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
            {
                p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)GLI_BIG_GLOBALS->p_stObj->d_stListOfElements[xElement];
                if ((p_stElement->hVisualMaterial->uwFlags & GLI_C_uwMaterialOnlyShadow) && (p_stElement->hVisualMaterial->ulMaterialType & GLI_C_lHasDynShadow) && GLI_g_ulDynShadowCpt + p_stElement->xNbFaces < C_ShadowFaces)
                {
                    GLI_g_ulDynShadowCpt += p_stElement->xNbFaces;
                    GLI_g_lShadowElementIsClosed = p_stElement->hVisualMaterial->ulMaterialType & GLI_C_lIsTestingBackface;
                    if (GLI_g_lShadowElementIsClosed)
                        GLI_vAddShadowVolumeOfClosedElement(p_stElement, 0);
                    else
                        GLI_vAddShadowVolumeOfOpenElement(p_stElement, 0);
                    return;
                }
            }
        }
        for (xElement = 0; xElement < GLI_BIG_GLOBALS->p_stObj->xNbElements; xElement++)
        {
            if (GLI_BIG_GLOBALS->p_stObj->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
            {
                p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)GLI_BIG_GLOBALS->p_stObj->d_stListOfElements[xElement];
                if ((p_stElement->hVisualMaterial->ulMaterialType & GLI_C_lHasDynShadow) && GLI_g_ulDynShadowCpt + p_stElement->xNbFaces < C_ShadowFaces)
                {
                    GLI_g_ulDynShadowCpt += p_stElement->xNbFaces;
                    GLI_g_lShadowElementIsClosed = p_stElement->hVisualMaterial->ulMaterialType & GLI_C_lIsTestingBackface;
                    if (GLI_g_lShadowElementIsClosed)
                        GLI_vAddShadowVolumeOfClosedElement(p_stElement, 0);
                    else
                        GLI_vAddShadowVolumeOfOpenElement(p_stElement, 0);
                }
            }
        }
    }
}

void GLI_vComputeDynamicShadowOfObject(struct GEO_tdstGeometricObject_ *p_stObj)
{
    GLI_BIG_GLOBALS->gs_st_CameraMatrix = &GLI_BIG_GLOBALS->p_stCurrentCamera->stMatrix;
    GLI_BIG_GLOBALS->lClippingModeMask = 0;
    GLI_BIG_GLOBALS->p_stObj = p_stObj;
    GLI_vComputeShadowVolumeOfObject();
}

void GLI_vDrawVisualSetDynamicShadow(struct GEO_tdstVisualSet_ *hVisualSet)
{
    GLI_BIG_GLOBALS->gs_st_CurrentMatrix = HIE_g_hCurrentMatrix;
    if (hVisualSet->xType == 0)
        GLI_vComputeDynamicShadowOfObject(hVisualSet->d_p_stLodDefinitions->p_stGeometricObject);
}

void GLI_vCreateShadowMaterial(void)
{
    struct GEO_tdstColor_ stColor;

    stColor.xA = 0.7f;
    stColor.xG = stColor.xB = stColor.xR = 0.0f;
    GLI_xCreateMaterial(&GLI_g_hShadowMaterial);
    GLI_xSetMaterialAmbientCoef(GLI_g_hShadowMaterial, &stColor);
    GLI_xSetMaterialDiffuseCoef(GLI_g_hShadowMaterial, &stColor);
    GLI_g_hShadowMaterial->a_stMultiMaterial[0].c_Operator = GLI_C_ucOperatorTransparent;
}

void GLI_vResetShadowVolumes(void)
{
    if (GLI_g_bDeviceHasStencil)
    {
        GLI_vClearStencil();
        GLI_g_ulDynShadowCpt = 0;
        GLI_g_ulNbShadowPoints = 0;
        GLI_g_ulShadowNotUsed = 0;
        GLI_g_ulNbShadowFaces = 0;
        GLI_g_ulNbShadowVolumes = 0;
    }
}

void GLI_vDrawDynamicShadows(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    struct GLI_tdstSpecificAttributesFor3D_ *p_stSpecific = (struct GLI_tdstSpecificAttributesFor3D_ *)p_stVpt->p_vSpecificToXD;

    if (GLI_g_bDeviceHasStencil && !GLI_g_bDynShadowsAreHidden)
    {
        GLI_vBeginFrontOfShadowVolumes(p_stVpt);
        GLI_vDrawShadowVolumes(TRUE);
        GLI_vBeginBackOfShadowVolumes(p_stVpt);
        GLI_vDrawShadowVolumes(FALSE);
        GLI_vSelectShadowedPixels(p_stVpt);
        GLI_g_p_stCurrentRLI = (struct ISI_tdstColor_ *)TRUE;
        GLI_vSetActorIsDrawn(GLI_C_ucNoActor);
        GLI_BIG_GLOBALS->p_stCurrentCamera = p_stSpecific->p_stCam;
        GLI_vDraw2DRectangleWithColor(0.0f, (float)p_stVpt->dwWidth, 0.0f, (float)p_stVpt->dwInitialHeight, GLI_g_hShadowMaterial, 0x55000000);
        GLI_vEndShadowVolumes(p_stVpt);
    }
}
