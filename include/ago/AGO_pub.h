#ifndef __AGO_AGO_PUB_H__
#define __AGO_AGO_PUB_H__

struct GLD_tdstViewportAttributes_;
struct MTH3D_tdstVector_;

extern float g_AGO_AnimTimeScale;
extern float g_fTimeDifference;
extern float g_ffFrameTime;
extern float g_ffLastFrameTime;

/* The scripts of the levels give an effect its number, the code knows it by nothing else (CreateType13AGO). Only the
   numbers that are treated apart have a name. */
#define AGO_C_ulFrame             110
#define AGO_C_ulGauge             120
#define AGO_C_ulIcon              125
#define AGO_C_ulNothing4600       4600    /* nothing on the PC */
#define AGO_C_ulNothing4601       4601
#define AGO_C_ulFirstAGO3         10000   /* from here on AGO3_vAddPart */

void AGO_vAddParticle(unsigned int PartType, struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void AGO_vDisplayGAUGES(struct GLD_tdstViewportAttributes_* p_stVpt);
void AGO_vInit(void);
void AGO_vProcessAllParts(struct GLD_tdstViewportAttributes_* _p_stViewport);
void AGO_vProcessPart(unsigned int ulPartNumber, struct GLD_tdstViewportAttributes_* _p_stViewport);
void JFFTXT_vAddText(int StringNumber, struct MTH3D_tdstVector_* p_stPosition, unsigned char* pszString, unsigned char ucParameter);
void JFFTXT_vExtendText(int StringNumber, int ID, float xParameter);
void JFFTXT_vModifyCaracter(int StringNumber, int Position, unsigned char newcar);

#endif
