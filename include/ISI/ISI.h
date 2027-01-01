#ifndef __ISI_ISI_H__
#define __ISI_ISI_H__

#include "HDL.h"

struct ISI_tdstColor_;

struct ISI_tdstISI_ {
    ACP_tdxIndex xNbISILOD;
    struct ISI_tdstISILOD_* d_stISILOD;
};

struct ISI_tdstISILOD_ {
    ACP_tdxIndex xNbVertexRLI;
    struct ISI_tdstColor_* d_stVertexRLI;
    float *d_fLightMapU;
};

unsigned char IPT_fn_ucGetFirstValidJoystick(void);
struct ISI_tdstColor_* ISI_fn_dGetVertexRLI(void* _hISI);
struct ISI_tdstColor_* ISI_fn_dGetVertexRLILOD(void* _hISI, short _xNumISILOD);
float *ISI_fn_dGetVertexRLILODLightMapU(void* _hISI, short _xNumISILOD);
void ISI_fn_vFreeISI(void* _hISI);
ACP_tdxIndex ISI_fn_xGetNbVertexRLILOD(void* _hISI, short _xNumISILOD);

ACP_tdxIndex ISI_fn_xGetNbVertexRLI(void* _hISI);
float* ISI_fn_dCreateLightMapU(void* _hISI, short _xNumISILOD, ACP_tdxIndex _xNbVertexRLI);

void ISI_fn_vConvertSquaredColors(unsigned int *p_ulDst, short *p_sSrc, int lCount, float *p_fLightMap);
void ISI_fn_vConvertColors(unsigned int *p_ulDst, short *p_sSrc, int lCount, float *p_fTable);
void ISI_fn_vConvertColorsWithLightMap(unsigned int *p_ulDst, short *p_sSrc, int lCount, float *p_fLightMap);
ACP_tdxIndex ISI_fn_xGetNbLOD(ACP_tdxHandleToRadiosity hRLI);
void ISI_ColGEOToISI(short *psDst, const float *pfSrc, int lCount);
void ISI_ColISIToGEO(float *pfDst, const short *psSrc, int lCount);

void* ISI_fn_hCreateISI(ACP_tdxIndex _xNbISILOD);
struct ISI_tdstColor_* ISI_fn_hCreateISILOD(void* _hISI, short _xNumISILOD, ACP_tdxIndex _xNbVertexRLI);

#endif
