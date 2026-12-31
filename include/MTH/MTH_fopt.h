#ifndef __MTH_MTH_FOPT_H__
#define __MTH_MTH_FOPT_H__

extern unsigned long MTH_g_a2048_fSquareRootTable[1024*2];

#define MTH_M_xSqrtLow( A )             \
 ( MTH_fn_fSquareRootOpt( A ) )
#define MTH_M_xQuickSqrt MTH_M_xSqrtLow

static __inline float MTH_fn_fSquareRootOpt(float f)
{
    unsigned int ulBits = *(unsigned int *)&f;

    ulBits = ((((ulBits & 0x7F800000) + 0x3F800000) >> 1) & 0x7F800000) + MTH_g_a2048_fSquareRootTable[(ulBits & 0x00FFE000) >> 13];
    return *(float *)&ulBits;
}

extern unsigned long MTH_g_a1024_fInverse[1024];

#define MTH_M_xInvLow( A )              \
 ( MTH_fn_fInverseOpt( A ) )

static __inline float MTH_fn_fInverseOpt(float f)
{
    unsigned int ulBits = *(unsigned int *)&f;

    ulBits = 0x7E800000 - (ulBits & 0xFF800000) + MTH_g_a1024_fInverse[(ulBits & 0x007FE000) >> 13];
    return *(float *)&ulBits;
}

extern unsigned long MTH_g_a2048_fInvSquareRootTable[1024*2];

#define MTH_M_xInvSqrtLow( A )          \
 ( MTH_fn_fInvSquareRootOpt( A ) )
#define MTH_M_xQuickInvSqrt MTH_M_xInvSqrtLow

static __inline float MTH_fn_fInvSquareRootOpt(float f)
{
    unsigned int ulBits = *(unsigned int *)&f;

    ulBits = (((0xBD800000 - (ulBits & 0x7F800000)) >> 1) & 0x7F800000) + MTH_g_a2048_fInvSquareRootTable[(ulBits & 0x00FFE000) >> 13];
    return *(float *)&ulBits;
}

#define MTH_M_xDivOpt MTH_M_xDivLow
#define MTH_M_xInvMedium( A )           \
                (  MTH_C_ONE / (A) )
#define MTH_M_xInvOpt MTH_M_xInvMedium
#define MTH_M_xInvSqrtMedium( A )           \
                ( MTH_C_ONE / (float) sqrt((double) (A)) )
#define MTH_M_xInvSqrtOpt MTH_M_xInvSqrtMedium
#define MTH_M_xSqrtMedium( A )           \
                ( (float) sqrt((double) (A)) )
#define MTH_M_xSqrtOpt MTH_M_xSqrtMedium

void MTH_fn_vInit(void);

#endif
