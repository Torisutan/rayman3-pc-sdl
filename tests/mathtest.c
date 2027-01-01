/* mathtest.c : the arithmetic functions of the engine on made numbers, for the comparison with the machine code of the retail program
 * (tools/mathtest.py builds it with each compiler of the port, and with RETAIL, where every function is a jump into the loaded retail
 * program).
 *
 *   mathtest                 for each function its name and a sum over the bits of every record's results
 *   mathtest FUNCTION        the sum of each record
 *   mathtest FUNCTION NUMBER one record: the words before and after the call
 *
 * The numbers come from integers only, so that every build gets the same ones. No header of the engine is used: the
 * reference has other declarations. C89, for VC6.
 *
 * acos and pow are the original's C library against MTH_fn_dACos and MTH_fn_dPow, the arc after one more multiplication: its
 * digits beyond the float matter there, those beyond the double do not.
 *
 * Not compared: a division by zero in the two functions that round to a multiple, whose
 * infinite quotient the FPU makes 0 and SSE the smallest whole number. */
#ifdef _WIN32
#include <excpt.h>
#else
#define __try
#define __except(iFilter) if (0)
#endif
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(_MSC_VER) && _MSC_VER < 1300
#define M_dACos acos
#define M_dPow pow
#else
#include "MTH/MTH_Real.h"
#define M_dACos MTH_fn_dACos
#define M_dPow MTH_fn_dPow
#endif

#define NB_RECORDS 20000
#define NB_WORDS 128

typedef float F;
/* what the functions return that give a float: on the FPU of 32-bit x86 it has all its digits, elsewhere it is one */
#if defined(_M_IX86) || defined(__i386__)
typedef double R;
#else
typedef float R;
#endif
typedef unsigned char B;

void MTH_fn_vInit(void);
void fn_v_InitSinTab(void);
#ifdef RETAIL
void fn_vLoadRetail(void);
extern F *g_pInverse, *g_pSquareRoot, *g_pInvSquareRoot;
extern F *g_pCosTable, *g_pCaps;
#define AGO2_g_pfCosTable g_pCosTable
#define GLI_g_stCaps g_pCaps
#define MTH_g_a1024_fInverse g_pInverse
#define MTH_g_a2048_fSquareRootTable g_pSquareRoot
#define MTH_g_a2048_fInvSquareRootTable g_pInvSquareRoot
#else
extern F MTH_g_a1024_fInverse[1024], MTH_g_a2048_fSquareRootTable[2048], MTH_g_a2048_fInvSquareRootTable[2048];
extern F AGO2_g_pfCosTable[512], GLI_g_stCaps[];
#endif

void AGO_Define_OrthogonalVectors(F *, F *, F *);
F fn_xAngleVectorXOY(F *, F *);
F fn_xAngleVectorVertical(F *, F *);
void fn_RotateVectorByAngle(F *, F, F *);
void CAM_fn_vComputeProjection(F *, F *, F *);
void COL_fn_vComputeBoundingBoxOfSphereAndBox(F *, F *, F *, F, F *, F *);
B INT_fn_bFastRejectIntersectSemiaxeWithSphere(F *, F *, F *, F);
B INT_fn_bIntersectSemiAxeWithSphere(F *, F *, F *, F, B *, F *, F *, F *);
void fn_v_QuatToMatrix(F *, F *);
void fn_v_QuatSlerp(F *, F *, F *, F);
short INT_fn_xTrinomeResolution(F, F, F, F *, F *);
B INT_fn_bIntersectSphereWithBox(F *, F, F *, F *);
B INT_fn_bIntersectSphereWithSphere(F *, F, F *, F);
B INT_fn_bIntersectSegmentWithBox(F *, F *, F *, F *, F *, F *, F *, F *);
B INT_fn_bDetectIntersectSegmentWithBox(F *, F *, F *, F *, F *);
B INT_fn_bGetPointInTriangle(F *, F *, F *, F *, F *);
B INT_fn_bIntersectSegmentWithTriangle(F *, F *, F *, F *, F *, F *, F, F *, F *);
B INT_fn_bIntersectSegmentWithTriangle2(F *, F *, F *, F *, F *, F *, F, F, F *, F *);
B INT_fn_bDetectIntersectSegmentWithTriangle(F *, F *, F *, F *, F *, F *, F);
B INT_fn_bGetInclusionPointInSphere(F *, F *, F);
B INT_fn_bIntersectSegmentWithSphere(F *, F *, F *, F, F *, F *, F *);
B INT_fn_bDetectIntersectSegmentWithSphere(F *, F *, F *, F);
B INT_fn_bIntersectSegmentWithCylinder(F *, F *, F *, F *, F, F *, F *, F *);
F CAM_fn_xComputeHorizontalAngle(F *, F *, F *);
void DNM_fn_vDynamicsTakeCareOfLastMove(F *, F *, F);
void DNM_fn_vDynamicsCameraPositionParsing(F, F, F, F, char, char, F *, F *, F *, F *);
F DNM_fn_xDynamicsCameraAngleParsing(F, F, F, F, F, char, char);
void MTH_fn_vVectorPlaneProjection(F *, F *, F *, F *);
void *MTH_p_stRotationComputeRotationWith2Vectors(F *, F *, F *);
void *MTH_p_stRotationMulVector(F *, F *, F *);
void MEC_fn_vRoundVector(F *, F);
void MAT_fn_vApplyOnVector(F *, F *, F *);
void MAT_fn_vRotateVector(F *, F *, F *);
void MAT_fn_vInvert(F *, F *);
void MAT_fn_vFastInvert(F *, F *);
void MAT_fn_vCompose(F *, F *, F *);
void MAT_fn_vInitTransformationWithNonDiagonalScale(F *, F *, F *);
void MAT_fn_vInvertRotation(F *, F *);
void MAT_fn_vRotateAroundAxis(F *, F *, F);
void MAT_fn_vRotateAroundAxisNoTranslation(F *, F *, F);
void MAT_fn_vGetRotationMatrix(F *, F *);
void MAT_fn_vSetRotationMatrix(F *, F *);
void MAT_fn_vSetZoom(F *, F);
void MAT_fn_vRemoveScale(F *, F *);
void MAT_fn_vSetScale(F *, F *);
void MAT_fn_v_MatrixToQuat(F *, F *, F *, F *, F *);
void MAT_fn_vQuatToMatrix(F *, F, F, F, F);
void MAT_fn_vNormQuatToMatrix(F *, F, F, F, F);
void MAT_fn_vApplyOnVertex(F *, F *, F *);
void MAT_fn_vComposeWithoutTranslation(F *, F *, F *);
void MAT_fn_vNormalize(F *);
B MAT_fn_bAreRotationEquivalent(F *, F *);
void POS_fn_vMulMatrixVertex(F *, F *, F *);
void POS_fn_vMulMatrixVector(F *, F *, F *);
void POS_fn_vRotateVector(F *, F *, F *);
void POS_fn_vInvertMatrix(F *, F *);
void POS_fn_vInvertIsoMatrix(F *, F *);
void POS_fn_vMulMatrixMatrix(F *, F *, F *);
void POS_fn_vRotatePositionAroundAxis(F *, F *, F);
typedef struct { F a[3]; } tdstVec;
void AI_vComputeNewRotationMatrix(F *, tdstVec, tdstVec, unsigned short);
void SCT_fn_vGetSymMatrixOfCameraInMirror(F *, F *, F *, F *, F *);
void MAT_fn_vSetXRotation(F *, F);
void MAT_fn_vSetZRotation(F *, F);
void fn_vComputeRotationMatrix(int, F, F *, F *);
void fn_vTurnMatrixX(F *, F);
void fn_vTurnMatrixY(F *, F);
void fn_vTurnMatrixZ(F *, F);
void MEC_vTurnAroundZAxis(F *, F);
#if defined(_WIN64) || defined(__LP64__)     /* mathwide.c */
#define MEC_vTurnAroundZAxis fn_vTurnAroundZAxis
#define GLI_vInitMaterialAnimation fn_vInitMaterialAnimation
void fn_vTurnAroundZAxis(F *, F);
void fn_vInitMaterialAnimation(F *);
#endif
void GLI_vSetLightAlphas(F *, F, F);
void GLI_xAdjustCameraToViewport2(F *, F *, F *);
void GLI_vInitMaterialAnimation(F *);         /* the animated texture stages of a material */
void AGO2_vInitCosTable(void);        /* builds AGO2_g_pfCosTable */
/* retail returns these on the FPU stack without rounding them */
R POS_fn_xGetMaxScale(F *);
R fn_xComputeBestEcartDirectionAngle(F, F);
R fn_xComputeDirectionAngle(F *);
R fn_xRealModuloAround(F, F, F);
double CAM_fn_xComputeRotation(F *, F *, F *);
R CAM_fn_xSetAngleInInterval02Pi(F);
R CAM_fn_xSetAngleInIntervalPiPi(F);
R fn_xRModulus(F, F);
R INT_fn_xDistancePointToLine(F *, F *, F *, F *, F *);
R CAM_fn_xComputeVerticalAngle(F *, F *, F *);
R MEC_fn_vRoundReal(F, F);
R SHW_fn_vComputeZofShadowPoint(F *, F *, F, F, F);

/* What the words of a record are: c coordinate, u component of a direction (-1..1), n three words of a vector of length about 1,
 * p size (positive), t 0..1, a angle, m a transformation (type, matrix by columns, scale: 21 words), r the same with a rotation in it,
 * i whole number 1..1024, b byte 0 or 1, o the angle between two quaternions, . not used before the call */
typedef struct { const char *szName, *szWords; } tdstForm;
static F v[NB_WORDS];
static unsigned int uiSeed;

#define FORMS \
    X(AGO_Define_OrthogonalVectors, "ccc......", AGO_Define_OrthogonalVectors(v, v + 3, v + 6)) \
    X(fn_xAngleVectorXOY, "cccccc", f = fn_xAngleVectorXOY(v, v + 3)) \
    X(fn_xAngleVectorVertical, "cccccc", f = fn_xAngleVectorVertical(v, v + 3)) \
    X(fn_RotateVectorByAngle, "cccaccc", fn_RotateVectorByAngle(v, v[3], v + 4)) \
    X(fn_xComputeBestEcartDirectionAngle, "aa", d = fn_xComputeBestEcartDirectionAngle(v[0], v[1])) \
    X(fn_xRealModuloAround, "cpc", d = fn_xRealModuloAround(v[0], v[1], v[2])) \
    X(CAM_fn_vComputeProjection, "...cccn", CAM_fn_vComputeProjection(v, v + 3, v + 6)) \
    X(CAM_fn_xComputeRotation, "nn...", v[16] = (F)CAM_fn_xComputeRotation(v, v + 3, v + 6)) \
    X(CAM_fn_xSetAngleInInterval02Pi, "a", d = CAM_fn_xSetAngleInInterval02Pi(v[0])) \
    X(CAM_fn_xSetAngleInIntervalPiPi, "a", d = CAM_fn_xSetAngleInIntervalPiPi(v[0])) \
    X(CAM_fn_xComputeHorizontalAngle, "nnn", f = CAM_fn_xComputeHorizontalAngle(v, v + 3, v + 6)) \
    X(CAM_fn_xComputeVerticalAngle, "nnn", d = CAM_fn_xComputeVerticalAngle(v, v + 3, v + 6)) \
    X(COL_fn_vComputeBoundingBoxOfSphereAndBox, "......cccpcccccc", COL_fn_vComputeBoundingBoxOfSphereAndBox(v, v + 3, v + 6, v[9], v + 10, v + 13)) \
    X(INT_fn_bFastRejectIntersectSemiaxeWithSphere, "uuuuuuuuup", l = INT_fn_bFastRejectIntersectSemiaxeWithSphere(v, v + 3, v + 6, v[9])) \
    X(INT_fn_bIntersectSemiAxeWithSphere, "uuuuuuuuup........", l = INT_fn_bIntersectSemiAxeWithSphere(v, v + 3, v + 6, v[9], (B *)(v + 10), v + 11, v + 12, v + 15)) \
    X(INT_fn_xTrinomeResolution, "ccc..", l = INT_fn_xTrinomeResolution(v[0], v[1], v[2], v + 3, v + 4)) \
    X(INT_fn_bIntersectSphereWithBox, "uuupuuuuuu", l = INT_fn_bIntersectSphereWithBox(v, v[3], v + 4, v + 7)) \
    X(INT_fn_bIntersectSphereWithSphere, "uuutuuut", l = INT_fn_bIntersectSphereWithSphere(v, v[3], v + 4, v[7])) \
    X(INT_fn_bIntersectSegmentWithBox, "uuuuuuuuuuuuuuu.......", l = INT_fn_bIntersectSegmentWithBox(v, v + 3, v + 6, v + 9, v + 12, v + 15, v + 16, v + 19)) \
    X(INT_fn_bDetectIntersectSegmentWithBox, "uuuuuuuuuuuu.", l = INT_fn_bDetectIntersectSegmentWithBox(v, v + 3, v + 6, v + 9, v + 12)) \
    X(INT_fn_bGetPointInTriangle, "uuuuuuuuuuuun", l = INT_fn_bGetPointInTriangle(v, v + 3, v + 6, v + 9, v + 12)) \
    X(INT_fn_bIntersectSegmentWithTriangle, "uuuuuuuuuuuuuuunu....", l = INT_fn_bIntersectSegmentWithTriangle(v, v + 3, v + 6, v + 9, v + 12, v + 15, v[18], v + 19, v + 20)) \
    X(INT_fn_bIntersectSegmentWithTriangle2, "uuuuuuuuuuuuuuunuu....", l = INT_fn_bIntersectSegmentWithTriangle2(v, v + 3, v + 6, v + 9, v + 12, v + 15, v[18], v[19], v + 20, v + 21)) \
    X(INT_fn_bDetectIntersectSegmentWithTriangle, "uuuuuuuuuuuuuuunu", l = INT_fn_bDetectIntersectSegmentWithTriangle(v, v + 3, v + 6, v + 9, v + 12, v + 15, v[18])) \
    X(INT_fn_bGetInclusionPointInSphere, "uuuuuut", l = INT_fn_bGetInclusionPointInSphere(v, v + 3, v[6])) \
    X(INT_fn_bIntersectSegmentWithSphere, "uuuuuuuuut.......", l = INT_fn_bIntersectSegmentWithSphere(v, v + 3, v + 6, v[9], v + 10, v + 11, v + 14)) \
    X(INT_fn_bDetectIntersectSegmentWithSphere, "uuuuuuuuut", l = INT_fn_bDetectIntersectSegmentWithSphere(v, v + 3, v + 6, v[9])) \
    X(INT_fn_bIntersectSegmentWithCylinder, "uuuuuuuuuuuut.......", l = INT_fn_bIntersectSegmentWithCylinder(v, v + 3, v + 6, v + 9, v[12], v + 13, v + 14, v + 17)) \
    X(INT_fn_xDistancePointToLine, "ccccccccc....", d = INT_fn_xDistancePointToLine(v, v + 3, v + 6, v + 9, v + 10)) \
    X(fn_xRModulus, "cp", d = fn_xRModulus(v[0], v[1])) \
    X(fn_v_QuatToMatrix, ".........uuuu", fn_v_QuatToMatrix(v, v + 9)) \
    X(fn_v_QuatSlerp, "....qt", fn_v_QuatSlerp(v, v + 4, v + 8, v[12])) \
    X(DNM_fn_vDynamicsTakeCareOfLastMove, "ccccccu", DNM_fn_vDynamicsTakeCareOfLastMove(v, v + 3, v[6])) \
    X(DNM_fn_vDynamicsCameraPositionParsing, "ppppbbcccccc......", DNM_fn_vDynamicsCameraPositionParsing(v[0], v[1], v[2], v[3], *(char *)(v + 4), *(char *)(v + 5), v + 6, v + 9, v + 12, v + 15)) \
    X(DNM_fn_xDynamicsCameraAngleParsing, "tttttbb", f = DNM_fn_xDynamicsCameraAngleParsing(v[0], v[1], v[2], v[3], v[4], *(char *)(v + 5), *(char *)(v + 6))) \
    X(MTH_fn_vVectorPlaneProjection, "...cccnn", MTH_fn_vVectorPlaneProjection(v, v + 3, v + 6, v + 9)) \
    X(MTH_p_stRotationComputeRotationWith2Vectors, "....nn", MTH_p_stRotationComputeRotationWith2Vectors(v, v + 4, v + 7)) \
    X(MTH_p_stRotationMulVector, "naccc...", MTH_p_stRotationMulVector(v, v + 4, v + 7)) \
    X(MEC_fn_vRoundReal, "ct", d = MEC_fn_vRoundReal(v[0], v[1] ? v[1] : 1)) \
    X(MEC_fn_vRoundVector, "ccct", MEC_fn_vRoundVector(v, v[3] ? v[3] : 1)) \
    X(MAT_fn_vApplyOnVector, "...mccc", MAT_fn_vApplyOnVector(v, v + 3, v + 24)) \
    X(MAT_fn_vRotateVector, "...mccc", MAT_fn_vRotateVector(v, v + 3, v + 24)) \
    X(MAT_fn_vInvert, "rr", MAT_fn_vInvert(v, v + 21)) \
    X(MAT_fn_vFastInvert, "rr", MAT_fn_vFastInvert(v, v + 21)) \
    X(MAT_fn_vCompose, "rrr", MAT_fn_vCompose(v, v + 21, v + 42)) \
    X(MAT_fn_vInitTransformationWithNonDiagonalScale, "mpppuuuu", MAT_fn_vInitTransformationWithNonDiagonalScale(v, v + 21, v + 24)) \
    X(MAT_fn_vInvertRotation, "rr", MAT_fn_vInvertRotation(v, v + 21)) \
    X(MAT_fn_vRotateAroundAxis, "rna", MAT_fn_vRotateAroundAxis(v, v + 21, v[24])) \
    X(MAT_fn_vRotateAroundAxisNoTranslation, "rna", MAT_fn_vRotateAroundAxisNoTranslation(v, v + 21, v[24])) \
    X(MAT_fn_vGetRotationMatrix, "r.........", MAT_fn_vGetRotationMatrix(v, v + 21)) \
    X(MAT_fn_vSetRotationMatrix, "rnnn", MAT_fn_vSetRotationMatrix(v, v + 21)) \
    X(MAT_fn_vSetZoom, "rp", MAT_fn_vSetZoom(v, v[21])) \
    X(MAT_fn_vRemoveScale, "rr", (fn_vAvoidBug99(), MAT_fn_vRemoveScale(v, v + 21))) \
    X(MAT_fn_vSetScale, "rppp", MAT_fn_vSetScale(v, v + 21)) \
    X(MAT_fn_v_MatrixToQuat, "r....", MAT_fn_v_MatrixToQuat(v + 1, v + 21, v + 22, v + 23, v + 24)) \
    X(MAT_fn_vQuatToMatrix, "................uuuu", MAT_fn_vQuatToMatrix(v, v[16], v[17], v[18], v[19])) \
    X(MAT_fn_vNormQuatToMatrix, "................uuuu", MAT_fn_vNormQuatToMatrix(v, v[16], v[17], v[18], v[19])) \
    X(MAT_fn_vApplyOnVertex, "...mccc", MAT_fn_vApplyOnVertex(v, v + 3, v + 24)) \
    X(MAT_fn_vComposeWithoutTranslation, "rrr", MAT_fn_vComposeWithoutTranslation(v, v + 21, v + 42)) \
    X(MAT_fn_vNormalize, "r", MAT_fn_vNormalize(v)) \
    X(MAT_fn_bAreRotationEquivalent, "rr", (fn_vAvoidBug98(lRecord), l = MAT_fn_bAreRotationEquivalent(v, v + 21))) \
    X(POS_fn_vMulMatrixVertex, "...rccc", POS_fn_vMulMatrixVertex(v, v + 3, v + 24)) \
    X(POS_fn_vMulMatrixVector, "...rccc", POS_fn_vMulMatrixVector(v, v + 3, v + 24)) \
    X(POS_fn_vRotateVector, "...rccc", POS_fn_vRotateVector(v, v + 3, v + 24)) \
    X(POS_fn_vInvertMatrix, "rr", POS_fn_vInvertMatrix(v, v + 21)) \
    X(POS_fn_vInvertIsoMatrix, "rr", POS_fn_vInvertIsoMatrix(v, v + 21)) \
    X(POS_fn_vMulMatrixMatrix, "rrr", POS_fn_vMulMatrixMatrix(v, v + 21, v + 42)) \
    X(POS_fn_vRotatePositionAroundAxis, "rna", POS_fn_vRotatePositionAroundAxis(v, v + 21, v[24])) \
    X(POS_fn_xGetMaxScale, "r", d = POS_fn_xGetMaxScale(v)) \
    X(AI_vComputeNewRotationMatrix, "rccccccb", AI_vComputeNewRotationMatrix(v, *(tdstVec *)(v + 21), *(tdstVec *)(v + 24), (unsigned short)(lRecord % 6))) \
    X(SCT_fn_vGetSymMatrixOfCameraInMirror, "rr...nccc", SCT_fn_vGetSymMatrixOfCameraInMirror(v, v + 21, v + 42, v + 45, v + 48)) \
    X(SHW_fn_vComputeZofShadowPoint, "cccnccc", d = SHW_fn_vComputeZofShadowPoint(v, v + 3, v[6], v[7], v[8])) \
    X(MAT_fn_vSetXRotation, ".....................a", MAT_fn_vSetXRotation(v, v[21])) \
    X(MAT_fn_vSetZRotation, ".....................a", MAT_fn_vSetZRotation(v, v[21])) \
    X(fn_xComputeDirectionAngle, "ccc", d = fn_xComputeDirectionAngle(v)) \
    X(fn_vComputeRotationMatrix, "mna", fn_vComputeRotationMatrix(494 + (int)(lRecord % 20), v[24], v + 21, v)) \
    X(fn_vTurnMatrixX, "ra", fn_vTurnMatrixX(v, v[21])) \
    X(fn_vTurnMatrixY, "ra", fn_vTurnMatrixY(v, v[21])) \
    X(fn_vTurnMatrixZ, "ra", fn_vTurnMatrixZ(v, v[21])) \
    /* the current matrix of a dynamics is at word 51, its flags are words 2 (8: may tilt) and 3 */ \
    X(MEC_vTurnAroundZAxis, "...................................................ra", (((int *)v)[2] = lRecord & 8, MEC_vTurnAroundZAxis(v, v[72]))) \
    X(GLI_vSetLightAlphas, ".........tt", GLI_vSetLightAlphas(v, v[9], v[10])) \
    /* a device, at word 4 a viewport, at 32 a camera of mode 103 */ \
    X(GLI_xAdjustCameraToViewport2, "..tt..ii..........iiii....ii..........................tt", \
        (((int *)v)[32] = 103, v[2] = v[2] ? v[2] : 1, v[3] = v[3] ? v[3] : 1, GLI_xAdjustCameraToViewport2(v, v + 4, v + 32))) \
    /* a material, its four texture stages of 18 words from word 26 */ \
    X(GLI_vInitMaterialAnimation, "...............................cctt..tt.........cctt..tt.........cctt..tt.........cctt..tt", (GLI_g_stCaps[14] = 60.0f, GLI_vInitMaterialAnimation(v))) \
    X(acos, "u", f = (F)(M_dACos(v[0]) * 57.29578f)) \
    X(pow, "pc", f = (F)M_dPow(v[0], v[1]))

#define X(name, words, call) { #name, words },
static const tdstForm a_stForms[] = { FORMS };
#undef X
#define NB_FORMS (int)(sizeof(a_stForms) / sizeof(a_stForms[0]))

static unsigned int fn_uiRandom(void)
{
    uiSeed = (uiSeed * 1664525U + 1013904223U) & 0xFFFFFFFFU;
    return (uiSeed >> 8 ^ uiSeed << 13) & 0xFFFFFFFFU;
}

/* a float with an exponent of lMin to lMax - 1, now and then 0 or 1 */
static unsigned int fn_uiFloat(int lMin, int lMax, int bSign)
{
    unsigned int uiBits = (unsigned int)(127 + lMin + (int)((fn_uiRandom() >> 4) % (unsigned int)(lMax - lMin))) << 23;
    unsigned int uiKind = (fn_uiRandom() >> 5) & 63;

    uiBits |= fn_uiRandom() & 0x7FFFFF;
    if (uiKind == 0)
        uiBits = 0;
    else if (uiKind == 1)
        uiBits = 0x3F800000;
    if (bSign && uiBits != 0 && (fn_uiRandom() & 0x100))
        uiBits |= 0x80000000;
    return uiBits;
}

/* columns of a rotation, in thirds */
static void fn_vRotation(unsigned int *p_ui)
{
    static const signed char a_cTurn[4][9] = { { 1, 2, 2, 2, 1, -2, -2, 2, -1 }, { 3, 0, 0, 0, 3, 0, 0, 0, 3 },
        { 0, 3, 0, -3, 0, 0, 0, 0, 3 }, { 2, -1, 2, 2, 2, -1, -1, 2, 2 } };
    static const unsigned int a_uiThird[4] = { 0, 0x3EAAAAAB, 0x3F2AAAAB, 0x3F800000 };
    const signed char *p_c = a_cTurn[(fn_uiRandom() >> 9) & 3];
    int i;

    for (i = 0; i < 9; i++)
    {
        int l = p_c[i];
        p_ui[i / 3 * 4 + i % 3] = l < 0 ? a_uiThird[-l] | 0x80000000 : a_uiThird[l];
    }
}

static void fn_vFill(const char *szWords)
{
    unsigned int *p_ui = (unsigned int *)v;
    int i;

    memset(v, 0, sizeof(v));
    for (; *szWords; szWords++)
    {
        switch (*szWords)
        {
        case 'c': *p_ui++ = fn_uiFloat(-6, 8, 1); break;
        case 'u': *p_ui++ = fn_uiFloat(-6, 0, 1); break;
        case 'p': *p_ui++ = fn_uiFloat(-4, 4, 0) | 0x3C000000; break;
        case 't': *p_ui++ = fn_uiFloat(-6, 0, 0); break;
        case 'a': *p_ui++ = fn_uiFloat(-6, 4, 1); break;
        case 'n':
            for (i = 0; i < 3; i++)
                *p_ui++ = fn_uiFloat(i == 0 ? -1 : -5, i == 0 ? 0 : -1, 1);
            break;
        case 'q':       /* two rotations of an animation, 16 bits a part: as a rule nearly the same */
        {
            int a6_i[6], k, lNear = 1 << (fn_uiRandom() >> 6) % 14;

            for (i = 0; i < 3; i++)
            {
                a6_i[i] = (int)((fn_uiRandom() >> 6) % 20000) - 10000;
                a6_i[i + 3] = a6_i[i] + (int)((fn_uiRandom() >> 6) % (2 * lNear + 1)) - lNear;
            }
            for (k = 0; k < 6; k += 3)
            {
                for (i = 0; i < 3; i++)
                    *(F *)p_ui++ = (F)a6_i[k + i] / 32768.0f;
                *(F *)p_ui++ = (F)(32766 - (a6_i[k] * a6_i[k] + a6_i[k + 1] * a6_i[k + 1] + a6_i[k + 2] * a6_i[k + 2]) / 65536) / 32768.0f;
            }
            break;
        }
        case 'i': *p_ui++ = 1 + ((fn_uiRandom() >> 6) & 1023); break;
        case 'b': *p_ui++ = (fn_uiRandom() >> 6) & 1; break;
        case 'o': *p_ui++ = (fn_uiRandom() >> 6) & 4095; break;
        case 'm':
        case 'r':
            *p_ui = 1 + (fn_uiRandom() >> 7) % 8;
            for (i = 1; i < 21; i++)
                p_ui[i] = fn_uiFloat(-3, i >= 13 && i < 16 ? 7 : 1, i < 17);
            if (*szWords == 'r' && (fn_uiRandom() & 0x200))
                fn_vRotation(p_ui + 1);
            p_ui[4] = p_ui[8] = p_ui[12] = 0;
            p_ui[16] = p_ui[20] = 0x3F800000;
            p_ui += 21;
            break;
        default: *p_ui++ = 0; break;
        }
    }
}

static unsigned int fn_uiSum(unsigned int uiSum, unsigned int uiWord)
{
    int i;

    if ((uiWord & 0x7F800000) == 0x7F800000 && (uiWord & 0x7FFFFF) != 0)
        uiWord = 0x7FC00000;    /* no number: its other bits have no meaning */
    for (i = 0; i < 4; i++, uiWord >>= 8)
        uiSum = ((uiSum ^ (uiWord & 0xFF)) * 16777619U) & 0xFFFFFFFFU;
    return uiSum;
}

/* The port has corrected two functions (docs/BUGS.md, 98 and 99). They get numbers with which the bug of retail makes no difference:
 * a transformation is its type, four columns of 4 words, the last one the position, and the scale. */
static void fn_vAvoidBug99(void)
{
    if (((int *)v)[21] == 8)       /* the scale along other axes: read from the destination, whose position stays */
        memcpy(v + 13, v + 34, 8 * sizeof(F));
}

/* three of four records compare a transformation with itself, a third of these with another z */
static void fn_vAvoidBug98(int lRecord)
{
    if (((int *)v)[0] == 8)        /* 99 again, by way of the stack */
        ((int *)v)[0] = 7;
    if (((int *)v)[21] == 8)
        ((int *)v)[21] = 7;
    v[15] = v[13];                  /* z is compared with x */
    v[36] = v[34];
    if (lRecord & 3)
        memcpy(v + 21, v, 21 * sizeof(F));
    if ((lRecord & 3) == 3)
        v[36] += 1.0f;
}

/* runs one record; a double result goes into the last words but one, a whole number or a float into the last */
static unsigned int fn_uiRun(int iForm, int lRecord, int bPrint)
{
    unsigned int *p_ui = (unsigned int *)v, uiSum = 2166136261U, a2_ui[2];
    double d = 0.0;
    F f = 0.0f;
    int l = 0;
    int i, k = 0;

    uiSeed = ((unsigned int)(iForm + 1) * 7919U + (unsigned int)lRecord * 104729U) & 0xFFFFFFFFU;
    fn_uiRandom();
    fn_vFill(a_stForms[iForm].szWords);
    for (i = 0; bPrint && i < NB_WORDS; i++)
        printf("%08x%s", p_ui[i], i % 8 == 7 ? "\n" : " ");
#define X(name, words, call) if (iForm == k++) call;
    FORMS
#undef X
    memcpy(a2_ui, &d, 8);
    if (d != d)
        a2_ui[0] = 0, a2_ui[1] = 0x7FF80000;
    for (i = 0; i < NB_WORDS; i++)
        uiSum = fn_uiSum(uiSum, p_ui[i]);
    uiSum = fn_uiSum(fn_uiSum(fn_uiSum(uiSum, a2_ui[0]), a2_ui[1]), (unsigned int)l);
    memcpy(&i, &f, 4);
    uiSum = fn_uiSum(uiSum, (unsigned int)(unsigned int)i);
    if (bPrint)
    {
        printf("after, returns %08x%08x %d %08x\n", a2_ui[1], a2_ui[0], l, i);
        for (i = 0; i < NB_WORDS; i++)
            printf("%08x%s", p_ui[i], i % 8 == 7 ? "\n" : " ");
    }
    return uiSum;
}

static void fn_vTable(const char *szName, const F *p_x, int iNb)
{
    unsigned int uiSum = 2166136261U;
    int i;

    for (i = 0; i < iNb; i++)
        uiSum = fn_uiSum(uiSum, ((const unsigned int *)p_x)[i]);
    printf("%s %08x\n", szName, uiSum);
}

int main(int argc, char **argv)
{
    int i;
    int l;

#ifdef RETAIL
    fn_vLoadRetail();
#endif
#ifdef _WIN32
    if (getenv("MATHTEST_FPU"))     /* precision of the FPU in bits */
        _controlfp(atoi(getenv("MATHTEST_FPU")) == 24 ? _PC_24 : _PC_53, _MCW_PC);
#endif
    MTH_fn_vInit();
    fn_v_InitSinTab();
    AGO2_vInitCosTable();
    if (argc == 1)
    {
        fn_vTable("MTH_g_a1024_fInverse", MTH_g_a1024_fInverse, 1024);
        fn_vTable("MTH_g_a2048_fSquareRootTable", MTH_g_a2048_fSquareRootTable, 2048);
        fn_vTable("MTH_g_a2048_fInvSquareRootTable", MTH_g_a2048_fInvSquareRootTable, 2048);
        fn_vTable("AGO2_g_pfCosTable", AGO2_g_pfCosTable, 512);
    }
    for (i = 0; i < NB_FORMS; i++)
    {
        unsigned int uiSum = 2166136261U;

        if (argc > 1 && strcmp(argv[1], a_stForms[i].szName))
            continue;
        if (argc > 2)
        {
            fn_uiRun(i, atol(argv[2]), 1);
            continue;
        }
        __try
        {
            for (l = 0; l < NB_RECORDS; l++)
            {
                unsigned int ui = fn_uiRun(i, l, 0);
                if (argc > 1)
                    printf("%08x\n", ui);
                uiSum = fn_uiSum(uiSum, ui);
            }
        }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
            printf("%s crash\n", a_stForms[i].szName);     /* it needs a function that the source does not have yet */
            fflush(stdout);
            continue;
        }
        if (argc == 1)
            printf("%s %08x\n", a_stForms[i].szName, uiSum);
        fflush(stdout);
    }
    return 0;
}
