#ifndef __MTH_MTH3D_H__
#define __MTH_MTH3D_H__

#include "Erm/CpaError.h"
#include "MTH/MTH_Real.h"

struct MTH3D_tdstVector_ {
    MTH_tdxReal xX;
    MTH_tdxReal xY;
    MTH_tdxReal xZ;
};

struct MTH3D_tdstMatrix_ {
    struct MTH3D_tdstVector_ stCol_0;
    struct MTH3D_tdstVector_ stCol_1;
    struct MTH3D_tdstVector_ stCol_2;
};

#define MTH3D_M_vSetVectorElements(_d, _x, _y, _z) { (_d)->xX = (_x); (_d)->xY = (_y); (_d)->xZ = (_z); }

#include "MTH/MTH_Real.h"

#define MTH3D_M_vCopyVector( VectDest, VectA) \
    { ((unsigned long *) (VectDest))[0] = ((unsigned long *) (VectA))[0]; \
      ((unsigned long *) (VectDest))[1] = ((unsigned long *) (VectA))[1]; \
      ((unsigned long *) (VectDest))[2] = ((unsigned long *) (VectA))[2]; \
    }

#define MTH3D_M_vNullVector( VectDest)    { (VectDest)->xZ=(VectDest)->xY=(VectDest)->xX=MTH_C_ZERO; }

/* VectDest = VectA + VectB */
static __inline void MTH3D_M_vAddVector(struct MTH3D_tdstVector_ *VectDest, struct MTH3D_tdstVector_ *VectA, struct MTH3D_tdstVector_ *VectB)
{
    VectDest->xX = VectA->xX + VectB->xX;
    VectDest->xY = VectA->xY + VectB->xY;
    VectDest->xZ = VectA->xZ + VectB->xZ;
}

/* VectDest = VectA - VectB */
static __inline void MTH3D_M_vSubVector(struct MTH3D_tdstVector_ *VectDest, struct MTH3D_tdstVector_ *VectA, struct MTH3D_tdstVector_ *VectB)
{
    VectDest->xX = VectA->xX - VectB->xX;
    VectDest->xY = VectA->xY - VectB->xY;
    VectDest->xZ = VectA->xZ - VectB->xZ;
}


/* VectDest = VectA ^ VectB (VectDest may be one of them) */
static __inline void MTH3D_M_vCrossProductVector(struct MTH3D_tdstVector_ *VectDest, struct MTH3D_tdstVector_ *VectA, struct MTH3D_tdstVector_ *VectB)
{
    MTH_tdxReal xX = VectA->xY * VectB->xZ - VectA->xZ * VectB->xY;
    MTH_tdxReal xY = VectA->xZ * VectB->xX - VectA->xX * VectB->xZ;
    MTH_tdxReal xZ = VectA->xX * VectB->xY - VectA->xY * VectB->xX;

    VectDest->xX = xX;
    VectDest->xY = xY;
    VectDest->xZ = xZ;
}

#define MTH3D_M_vCrossProductVectorWithoutBuffer( VectDest, VectA, VectB)    MTH3D_M_vCrossProductVector( VectDest, VectA, VectB)

/* VectDest = VectA + t * (VectB - VectA) */
static __inline void MTH3D_M_vLinearInterpolVector(struct MTH3D_tdstVector_ *VectDest, struct MTH3D_tdstVector_ *VectA, struct MTH3D_tdstVector_ *VectB, MTH_tdxReal t)
{
    VectDest->xX = (VectB->xX - VectA->xX) * t + VectA->xX;
    VectDest->xY = (VectB->xY - VectA->xY) * t + VectA->xY;
    VectDest->xZ = (VectB->xZ - VectA->xZ) * t + VectA->xZ;
}


#define MTH3D_M_vMulScalarVector( VectDest, a, VectA) \
                { double xTempMTH3D_M_vMulScalarVectorC=(a); /* a sine or cosine is not rounded before the product */ \
                (VectDest)->xX = (float)MTH_M_xMul(xTempMTH3D_M_vMulScalarVectorC, (VectA)->xX); \
                (VectDest)->xY = (float)MTH_M_xMul(xTempMTH3D_M_vMulScalarVectorC, (VectA)->xY); \
                (VectDest)->xZ = (float)MTH_M_xMul(xTempMTH3D_M_vMulScalarVectorC, (VectA)->xZ); }

#define MTH3D_M_xDotProductVector( VectA, VectB) \
        MTH_M_xAdd( \
                MTH_M_xAdd( \
                MTH_M_xMul((VectA)->xX, (VectB)->xX), \
                MTH_M_xMul((VectA)->xY, (VectB)->xY) \
                ), \
                MTH_M_xMul((VectA)->xZ, (VectB)->xZ) )

#define MTH3D_M_xGetXofVector( VectA )          (VectA)->xX
#define MTH3D_M_xGetYofVector( VectA )          (VectA)->xY
#define MTH3D_M_xGetZofVector( VectA )          (VectA)->xZ
#define MTH3D_M_vSetXofVector( VectDest, Vx)    { (VectDest)->xX = (Vx); }
#define MTH3D_M_vSetYofVector( VectDest, Vy)    { (VectDest)->xY = (Vy); }
#define MTH3D_M_vSetZofVector( VectDest, Vz)    { (VectDest)->xZ = (Vz); }

/* VectDest = VectA * VectB, component by component */
static __inline void MTH3D_M_vScaleVector(struct MTH3D_tdstVector_ *VectDest, struct MTH3D_tdstVector_ *VectA, struct MTH3D_tdstVector_ *VectB)
{
    VectDest->xX = VectA->xX * VectB->xX;
    VectDest->xY = VectA->xY * VectB->xY;
    VectDest->xZ = VectA->xZ * VectB->xZ;
}

/* VectDest = MatA * VectA (VectDest may be VectA) */
static __inline void MTH3D_M_vMulMatrixVector(struct MTH3D_tdstVector_ *VectDest, struct MTH3D_tdstMatrix_ *MatA, struct MTH3D_tdstVector_ *VectA)
{
    MTH_tdxReal xX = VectA->xX * MatA->stCol_0.xX + VectA->xY * MatA->stCol_1.xX + VectA->xZ * MatA->stCol_2.xX;
    MTH_tdxReal xY = VectA->xX * MatA->stCol_0.xY + VectA->xY * MatA->stCol_1.xY + VectA->xZ * MatA->stCol_2.xY;
    MTH_tdxReal xZ = VectA->xX * MatA->stCol_0.xZ + VectA->xY * MatA->stCol_1.xZ + VectA->xZ * MatA->stCol_2.xZ;

    VectDest->xX = xX;
    VectDest->xY = xY;
    VectDest->xZ = xZ;
}
#define MTH3D_M_vMulMatrixVectorWithoutBuffer( VectDest, MatA, VectA)    MTH3D_M_vMulMatrixVector( VectDest, MatA, VectA)

#define MTH3D_M_xQuickInvNormVector( VectA )                                         \
                        MTH_M_xInvSqrtLow( MTH3D_M_xSqrVector( VectA ) )
#define MTH3D_M_vQuickNormalizeVector(VectDest, VectA)                                  \
         { \
            MTH_tdxReal inv_norm= MTH3D_M_xQuickInvNormVector( VectA);         \
            MTH3D_M_vMulScalarVector(VectDest, (inv_norm), VectA );                     \
         }

#define MTH3D_M_vCopyMatrix( MatDest, MatA)                             \
     {  MTH3D_M_vCopyVector(&((MatDest)->stCol_0),&((MatA)->stCol_0) ); \
        MTH3D_M_vCopyVector(&((MatDest)->stCol_1),&((MatA)->stCol_1) ); \
        MTH3D_M_vCopyVector(&((MatDest)->stCol_2),&((MatA)->stCol_2) ); \
     }

/* MatDest = MatA * MatB (MatDest may be MatB, not MatA) */
static __inline void MTH3D_M_vMulMatrixMatrixWithoutBuffer(struct MTH3D_tdstMatrix_ *MatDest, struct MTH3D_tdstMatrix_ *MatA, struct MTH3D_tdstMatrix_ *MatB)
{
    MTH3D_M_vMulMatrixVector(&MatDest->stCol_0, MatA, &MatB->stCol_0);
    MTH3D_M_vMulMatrixVector(&MatDest->stCol_1, MatA, &MatB->stCol_1);
    MTH3D_M_vMulMatrixVector(&MatDest->stCol_2, MatA, &MatB->stCol_2);
}

#define MTH3D_M_vMulMatrixMatrix(Mat_Dest, Mat_A, Mat_B)             \
    {       if (Mat_Dest==Mat_A)                                        \
            {                                                           \
              struct MTH3D_tdstMatrix_ Mtemp;                                   \
                                                                        \
              MTH3D_M_vMulMatrixMatrixWithoutBuffer(                    \
                                        &Mtemp, Mat_A, Mat_B);          \
              MTH3D_M_vCopyMatrix( Mat_Dest, &Mtemp);                   \
            }                                                           \
            else                                                        \
            {                                                           \
             MTH3D_M_vMulMatrixMatrixWithoutBuffer(Mat_Dest,            \
                                              Mat_A,  Mat_B);           \
             }                                                          \
    }

#define MTH3D_M_bEqualVector( VectA, VectB)                                     \
                (                                                               \
                (MTH_M_bEqual((VectA)->xX, (VectB)->xX)) &&                     \
				(MTH_M_bEqual((VectA)->xY, (VectB)->xY)) &&                     \
				(MTH_M_bEqual((VectA)->xZ, (VectB)->xZ))                        \
        )
#define MTH3D_M_bIsNullVector( VectA )          ( MTH_M_bEqualZero((VectA)->xX) && MTH_M_bEqualZero((VectA)->xY) && MTH_M_bEqualZero((VectA)->xZ) )
#define MTH3D_M_vAddScalarVector( VectDest, a, VectA)   \
  {                                                     \
    (VectDest)->xX = MTH_M_xAdd((VectA)->xX, (a));      \
    (VectDest)->xY = MTH_M_xAdd((VectA)->xY, (a));      \
    (VectDest)->xZ = MTH_M_xAdd((VectA)->xZ, (a));      \
  }
#define MTH3D_M_vDivScalarVector( VectDest, VectA ,a)		MTH3D_M_vDivScalarVectorC( VectDest, VectA, a)
#define MTH3D_M_vFillVector( VectDest, a) { (VectDest)->xX=(a); (VectDest)->xY=(a); (VectDest)->xZ=(a); }
#define MTH3D_M_vGetVectorElements( Vx, Vy, Vz, VectA)                  \
        {   *Vx = (VectA)->xX;                                          \
            *Vy = (VectA)->xY;                                          \
            *Vz = (VectA)->xZ; }
#define MTH3D_M_vNegVector( VectDest, VectA)		MTH3D_M_vNegVectorC( VectDest, VectA)
#define MTH3D_M_vNormalizeVector(VectDest, VectA)                                  \
         { \
            MTH_tdxReal inv_norm= MTH3D_M_xInvNormVector( VectA);              \
            MTH3D_M_vMulScalarVector(VectDest, (inv_norm), VectA );                     \
         }
#define MTH3D_M_vSetBaseIVector( VectDest )     { (VectDest)->xX = MTH_C_ONE; (VectDest)->xZ = (VectDest)->xY = MTH_C_ZERO; }
#define MTH3D_M_vSetBaseJVector( VectDest )     { (VectDest)->xX = MTH_C_ZERO; (VectDest)->xY = MTH_C_ONE; (VectDest)->xZ = MTH_C_ZERO; }
#define MTH3D_M_vSetBaseKVector( VectDest )     { (VectDest)->xY = (VectDest)->xX = MTH_C_ZERO; (VectDest)->xZ = MTH_C_ONE; }
#define MTH3D_M_vSetVectorsInMatrix( MatDest, VectA, VectB, VectC)              \
  {          (MatDest)->stCol_0.xX=(VectA)->xX;                                 \
             (MatDest)->stCol_0.xY=(VectA)->xY;                                 \
             (MatDest)->stCol_0.xZ=(VectA)->xZ;                                 \
             (MatDest)->stCol_1.xX=(VectB)->xX;                                 \
             (MatDest)->stCol_1.xY=(VectB)->xY;                                 \
             (MatDest)->stCol_1.xZ=(VectB)->xZ;                                 \
             (MatDest)->stCol_2.xX=(VectC)->xX;                                 \
             (MatDest)->stCol_2.xY=(VectC)->xY;                                 \
             (MatDest)->stCol_2.xZ=(VectC)->xZ; }
#define MTH3D_M_vSubScalarVector( VectDest, a, VectA)   \
  {                                                     \
    (VectDest)->xX = MTH_M_xSub((VectA)->xX, (a));      \
    (VectDest)->xY = MTH_M_xSub((VectA)->xY, (a));      \
    (VectDest)->xZ = MTH_M_xSub((VectA)->xZ, (a));      \
  }
#define MTH3D_M_xDetXYVector( VectA, VectB )    MTH_M_xMulSubMul( (VectA)->xX, (VectB)->xY, (VectA)->xY, (VectB)->xX)
#define MTH3D_M_xDetYZVector( VectA, VectB )    MTH_M_xMulSubMul( (VectA)->xY, (VectB)->xZ, (VectA)->xZ, (VectB)->xY)
#define MTH3D_M_xDetZXVector( VectA, VectB )    MTH_M_xMulSubMul( (VectA)->xZ, (VectB)->xX, (VectA)->xX, (VectB)->xZ)
#define MTH3D_M_xInvNormVector( VectA )                                         \
                        MTH_M_xInvSqrt( MTH3D_M_xSqrVector( VectA ) )
#define MTH3D_M_xNorm1Vector( VectA )     MTH_M_xAdd3( MTH_M_xAbs((VectA)->xX) , MTH_M_xAbs((VectA)->xY) , MTH_M_xAbs((VectA)->xZ) )
#define MTH3D_M_xNormVector( VectA )                                            \
                        MTH_M_xSqrt( MTH3D_M_xSqrVector( VectA ) )
#define MTH3D_M_xQuickNormVector( VectA )                                            \
                        MTH_M_xSqrtLow( MTH3D_M_xSqrVector( VectA ) )
#define MTH3D_M_xSqrVector( VectA)                                              \
                MTH_M_xAdd(                                                     \
                 MTH_M_xAdd(                                                    \
                        MTH_M_xSqr((VectA)->xX),                                \
                        MTH_M_xSqr((VectA)->xY)                                 \
                           ),                                                   \
                MTH_M_xSqr((VectA)->xZ) )
#define MTH3D_M_xVectorGap(VectA, VectB)                                                \
                        (MTH_M_xSqrt( MTH3D_M_xVectorGapSqr(VectA, VectB) ))
/* summed from z to x, as the original compiler ordered it */
#define MTH3D_M_xVectorGapSqr(VectA, VectB)                                     \
                        (MTH_M_xSqrAddSqrAddSqr(                                \
             MTH_M_xSub( (VectA)->xZ, (VectB)->xZ),                             \
             MTH_M_xSub( (VectA)->xY, (VectB)->xY),                             \
             MTH_M_xSub( (VectA)->xX, (VectB)->xX) ) )

/* VectDest = x * VectA + VectB */
static __inline void MTH3D_M_vMulAddVector(struct MTH3D_tdstVector_ *VectDest, MTH_tdxReal x, struct MTH3D_tdstVector_ *VectA, struct MTH3D_tdstVector_ *VectB)
{
    VectDest->xX = VectA->xX * x + VectB->xX;
    VectDest->xY = VectA->xY * x + VectB->xY;
    VectDest->xZ = VectA->xZ * x + VectB->xZ;
}

#endif
