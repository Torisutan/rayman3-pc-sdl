#include "acp_base.h"
#include "MTH.h"

unsigned long MTH_g_a2048_fSquareRootTable[1024*2];
unsigned long MTH_g_a2048_fInvSquareRootTable[2048];

unsigned long MTH_g_a1024_fInverse[1024];
ACP_tdxBool MTH_g_bTablesInitialised = 0;
double MTH_gs_dDecal;

void MTH_PC_vBuildSquareRootTable(void)
{
    MTH_tdxReal xTmp;
    MTH_tdxReal xSqrt2 = (float)sqrt(2.0);
    MTH_tdxReal xSqrt;
    int   i;
    for (i = 0; i < 1024; i++) {
        xTmp = xSqrt = (float)sqrt(i * (1.0f / 1024.0f) + 1.0f);
        MTH_g_a2048_fSquareRootTable[i + 1024] = *(long *)&xTmp & MTH_C_ulMantissaOfFloat;
        xTmp = xSqrt2 * xSqrt;
        MTH_g_a2048_fSquareRootTable[i] = *(long *)&xTmp & MTH_C_ulMantissaOfFloat;
    }
}

void MTH_PC_vBuildInverseTable(void)
{
    long  i;
    MTH_tdxReal xValue;
    MTH_tdxReal xInverse;

    for (i = 0; i < 1024; i++) {
        xValue = i / 1024.0f;
        xInverse = 1.0f / (xValue + 1.0f);
        MTH_g_a1024_fInverse[i] = *(unsigned long *)&xInverse & MTH_C_ulMantissaOfFloat;
    }
    MTH_g_a1024_fInverse[0] = 0x800000;
}

void MTH_PC_vBuildInvSquareRootTable(void)
{
    MTH_tdxReal xTmp;
    MTH_tdxReal xSqrt2 = (float)sqrt(2.0);
    MTH_tdxReal xSqrt;
    int   i;
    for (i = 0; i < 1024; i++) {
        xSqrt = (float)sqrt(i * (1.0f / 1024.0f) + 1.0f);
        xTmp = 2.0f / xSqrt;
        MTH_g_a2048_fInvSquareRootTable[i + 1024] = *(unsigned long *)&xTmp & MTH_C_ulMantissaOfFloat;
        xTmp = xSqrt2 / xSqrt;
        MTH_g_a2048_fInvSquareRootTable[i] = (*(unsigned long *)&xTmp & MTH_C_ulMantissaOfFloat) + 0x800000;
    }
    MTH_g_a2048_fInvSquareRootTable[1024] = 0x800000;
}

void MTH_fn_vInit(void)
{

    MTH_gs_dDecal = pow(2.0, 51.0) * 3.0;

    if (MTH_g_bTablesInitialised == 0) {
        MTH_PC_vBuildSquareRootTable();
        MTH_PC_vBuildInverseTable();
        MTH_PC_vBuildInvSquareRootTable();
        MTH_g_bTablesInitialised = 1;
    }
}
