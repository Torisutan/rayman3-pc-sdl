#include <math.h>
#include "AI.h"
#include "GAM.h"
#include "MAT.h"

#include "MTH.h"

short ax_SinTab[8192];

void fn_v_InitSinTab(void)
{
    long slCnt1;

    for (slCnt1 = 0; slCnt1 < 4096; slCnt1++)
        ax_SinTab[slCnt1] = (short)(32767.0 * sin((6.28318530718f * slCnt1) / 8192) + 0.5);
    for (slCnt1 = 4096; slCnt1 < 8192; slCnt1++)
        ax_SinTab[slCnt1] = (short)(32767.0 * sin((6.28318530718f * slCnt1) / 8192) - 0.5);
}

void fn_v_ExpandQuat(MTH_tdxReal * _a4_xQuatD, short* _a4_xQuatS)
{
    MTH_tdxReal xCoef = 1.0f / 32767.0f;
    _a4_xQuatD[0] = _a4_xQuatS[0] * xCoef;
    _a4_xQuatD[1] = _a4_xQuatS[1] * xCoef;
    _a4_xQuatD[2] = _a4_xQuatS[2] * xCoef;
    _a4_xQuatD[3] = _a4_xQuatS[3] * xCoef;
}

void fn_v_QuatToMatrix(float (*_a3a3_xMtx)[3], MTH_tdxReal * _a4_xQuat)
{
    MTH_tdxReal xXS;
    MTH_tdxReal xYS;
    MTH_tdxReal xZS;
    static MTH_tdxReal xWX;
    static MTH_tdxReal xWY;
    static MTH_tdxReal xWZ;
    static MTH_tdxReal xXX;
    static MTH_tdxReal xXY;
    static MTH_tdxReal xXZ;
    static MTH_tdxReal xYY;
    static MTH_tdxReal xYZ;
    static MTH_tdxReal xZZ;

    xXS = _a4_xQuat[0] + _a4_xQuat[0];
    xYS = _a4_xQuat[1] + _a4_xQuat[1];
    xZS = _a4_xQuat[2] + _a4_xQuat[2];
    xWX = _a4_xQuat[3] * xXS;
    xWY = _a4_xQuat[3] * xYS;
    xWZ = _a4_xQuat[3] * xZS;
    xXX = _a4_xQuat[0] * xXS;
    xXY = _a4_xQuat[0] * xYS;
    xXZ = _a4_xQuat[0] * xZS;
    xYY = _a4_xQuat[1] * xYS;
    xYZ = _a4_xQuat[1] * xZS;
    xZZ = _a4_xQuat[2] * xZS;

    _a3a3_xMtx[0][0] = 1.0f - (xYY + xZZ);
    _a3a3_xMtx[1][0] = xXY + xWZ;
    _a3a3_xMtx[2][0] = xXZ - xWY;
    _a3a3_xMtx[0][1] = xXY - xWZ;
    _a3a3_xMtx[1][1] = 1.0f - (xXX + xZZ);
    _a3a3_xMtx[2][1] = xYZ + xWX;
    _a3a3_xMtx[0][2] = xXZ + xWY;
    _a3a3_xMtx[1][2] = xYZ - xWX;
    _a3a3_xMtx[2][2] = 1.0f - (xXX + xYY);
}

MTH_tdxReal fn_xRModulus(MTH_tdxReal xValue, MTH_tdxReal xModulus)
{
    MTH_tdxReal xTempo;

    xTempo = xModulus;
    if (xModulus <= xValue)
    {
        do
        {
            xTempo = xTempo + xModulus;
        } while (xTempo <= xValue);
    }
    return xValue - (xTempo - xModulus);
}

void fn_v_QuatSlerp(MTH_tdxReal * _a4_xQuatD, MTH_tdxReal * _a4_xQuatS1, MTH_tdxReal * _a4_xQuatS2, MTH_tdxReal _xT)
{
    double dOmega, dSinOmega;     /* not rounded: docs/PLAN.md, "Arithmetic" */
    MTH_tdxReal xCosOmega;
    MTH_tdxReal xSinOmega;
    MTH_tdxReal xTbyOmega;
    MTH_tdxReal xCoef1;
    MTH_tdxReal xCoef2;
    MTH_tdxReal xCoef3;

    xCosOmega = _a4_xQuatS1[0] * _a4_xQuatS2[0] + _a4_xQuatS1[2] * _a4_xQuatS2[2] + _a4_xQuatS1[1] * _a4_xQuatS2[1] + _a4_xQuatS1[3] * _a4_xQuatS2[3];     /* order: MTH_M_xAdd3 */

    if (xCosOmega < 0.0f)
    {
        xCoef3 = -1.0f;
        xCosOmega = -xCosOmega;
    }
    else
    {
        xCoef3 = 1.0f;
    }

    if (xCosOmega < 0.999f)
    {
        dOmega = MTH_fn_dACos(xCosOmega);
        dSinOmega = MTH_M_xSin(dOmega);
        if (dSinOmega != 0.0)
        {
            xSinOmega = (float)(1.0 / dSinOmega);
            xTbyOmega = (float)(_xT * dOmega);
            xCoef1 = (float)(MTH_M_xSin((float)(dOmega - xTbyOmega)) * xSinOmega);
            xCoef2 = (float)(MTH_M_xSin(xTbyOmega) * xSinOmega);
        }
        else
        {
            xCoef1 = 1.0f - _xT;
            xCoef2 = _xT;
        }
    }
    else
    {
        xCoef1 = 1.0f - _xT;
        xCoef2 = _xT;
    }

    xCoef2 *= xCoef3;
    _a4_xQuatD[0] = xCoef1 * _a4_xQuatS1[0] + xCoef2 * _a4_xQuatS2[0];
    _a4_xQuatD[1] = xCoef1 * _a4_xQuatS1[1] + xCoef2 * _a4_xQuatS2[1];
    _a4_xQuatD[2] = xCoef1 * _a4_xQuatS1[2] + xCoef2 * _a4_xQuatS2[2];
    _a4_xQuatD[3] = xCoef1 * _a4_xQuatS1[3] + xCoef2 * _a4_xQuatS2[3];
}

struct tdstA3dGENERAL_* fn_p_GetA3dGENERAL(unsigned short _uwNumOfA3dGENERAL, int _lFrame)
{
    return gp_stA3dGENERAL + _uwNumOfA3dGENERAL;
}
