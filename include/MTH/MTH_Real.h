#ifndef __MTH_MTH_REAL_H__
#define __MTH_MTH_REAL_H__

__inline int MTH_M_xRealToLong(float _xValue);

typedef float MTH_tdxReal;

#define MTH_C_Pi                (float)  3.141592653589793
#define MTH_C_2Pi               (float)  6.283185307179586
#define MTH_C_PiBy2             (float)  1.570796326794896
#define MTH_C_ONE               (float)  1.0
#define MTH_C_ZERO              (float)  0.0
#define MTH_C_MinusONE          (float) -1.0
#define MTH_M_bGreater( A, B)           \
                ( (A)>(B) )
#define MTH_M_bLess( A, B)                      \
                ( (A)<(B) )
#define MTH_M_bGreaterEqual( A, B)      \
                ( (A)>=(B) )
#define MTH_M_bLessEqual( A, B)         \
                ( (A)<=(B) )
#define MTH_M_bEqual( A, B)                     \
                ( (A)==(B) )
#define MTH_M_bDifferent( A, B )        \
                ( (A)!=(B) )
#define MTH_M_xAdd( A, B) \
                ((A) + (B))
#define MTH_M_xSub( A, B) \
                ((A) - (B))
#define MTH_M_xMul( A, B) \
                ((A) * (B))

#define MTH_M_xInterpretLongAsFloat(a) (*((float*)&(a)))

__inline float MTH_M_xNegOpt(float xA)
{
    unsigned long xNeg;
    unsigned long* pA = (unsigned long*)&xA;

    xNeg = (*pA) + 0x80000000;

    return MTH_M_xInterpretLongAsFloat(xNeg);
}

#define MTH_M_xNeg(a) (MTH_M_xNegOpt(a))

static __inline unsigned char MTH_M_bEqualZero( float A)
{
    return (*(unsigned int *)&A & 0x7FFFFFFF) == 0;
}

static __inline unsigned char MTH_M_bDifferentZero( float A)
{
    return (*(unsigned int *)&A & 0x7FFFFFFF) != 0;
}

static __inline unsigned char MTH_M_bGreaterZero( float A)
{
    return *(unsigned int *)&A - 1 < 0x7FFFFFFF;
}

static __inline unsigned char MTH_M_bLessEqualZero( float A)
{
    return *(unsigned int *)&A - 1 >= 0x7FFFFFFF;
}

static __inline unsigned char MTH_M_bLessZero( float A)
{
    return *(unsigned int *)&A >= 0x80000001;
}

static __inline unsigned char MTH_M_bGreaterEqualZero( float A)
{
    return *(unsigned int *)&A < 0x80000001;
}



__inline MTH_tdxReal MTH_M_xSign( MTH_tdxReal x)
{
    register long*  px=(long*)&x;
    long            xSign;
    if (((*px)&0x7FFFFFFF)==0) return MTH_C_ZERO;
    else
        {
            xSign=*px;
            xSign&=0x80000000;
            xSign|=0x3f800000;
            return  MTH_M_xInterpretLongAsFloat(xSign) ;
        }
}

__inline MTH_tdxReal MTH_M_xAbs( MTH_tdxReal x)
{
    register long*  px=(long*)&x;
    long            xAbs;
    xAbs=(*px)&0x7FFFFFFF;
    return MTH_M_xInterpretLongAsFloat(xAbs);
}

__inline MTH_tdxReal MTH_M_xNegAbs( MTH_tdxReal x)
{
    register long*  px=(long*)&x;
    long            xNegAbs;
    xNegAbs=(*px)|0x80000000;
    return MTH_M_xInterpretLongAsFloat(xNegAbs);
}

#include <math.h>
#define MTH_M_xATan(X) atan(X)
#define MTH_M_xACos( X )                       \
                MTH_fn_dACos(X)

/* acos as the original's C library computes it: the steps before the arc tangent are rounded to float, because the FPU stands
 * at 24 bits, and the arc is not (docs/PLAN.md, "Arithmetic") */
__inline double MTH_fn_dACos( float x )
{
    float xSin = (float)sqrt((1.0f - x) * (1.0f + x));

    return atan2(xSin, x);
}

/* pow as the original's C library computes it at 24 bits: the exponent of two is split into whole and rest, and the rest and
 * its power are rounded to float */
__inline double MTH_fn_dPow( double x, double y )
{
    double dExponent, dWhole;
    float xRest, xPower;

    if (x <= 0.0)
        return pow(x, y);
    dExponent = y * (log(x) / 0.69314718055994530942);
    dWhole = floor(dExponent + 0.5);
    xRest = (float)(dExponent - dWhole);
    xPower = (float)exp(xRest * 0.69314718055994530942);
    return ldexp(xPower, (int)dWhole);
}

__inline MTH_tdxReal MTH_M_xSqrOpt( MTH_tdxReal xA )
{
    return (xA*xA);
}

#define MTH_M_xConstFloatToReal(_x) ((MTH_tdxReal)(_x))
#define MTH_M_xDoubleToFloat( X )           (float) (X)
#define MTH_M_xDoubleToReal             MTH_M_xDoubleToFloat
#define MTH_M_xFloatToDouble( X )           (double) (X)
#define MTH_M_xFloatToFixed16_16( X )       (long)( (X) * 65536.0F )
#define MTH_M_xFloatToFloat( X )            (X)
#define MTH_M_xFloatToLong( X )             (long) ( X )
#define MTH_M_xFloatToReal              MTH_M_xFloatToFloat
#define MTH_M_xLongToFloat( X )             (float) (X)
#define MTH_M_xLongToReal               MTH_M_xLongToFloat
#define MTH_M_xRealToDouble             MTH_M_xFloatToDouble
#define MTH_M_xRealToFixed16_16         MTH_M_xFloatToFixed16_16
#define MTH_M_xRealToLong               MTH_M_xFloatToLong

#endif
