#ifndef __AGO_TOBIES_H__
#define __AGO_TOBIES_H__

#include "MTH/MTH3d.h"

struct GLI_tdstMaterial_;

#define TOBY_C_ulNbTobies 5

struct _Toby_ {
    unsigned int NbAllocatedSegments;
    unsigned int NbActualSegments;
    float fTransparency;
    struct _Toby_Part_* pSegments;
};

struct _TobyContainer_ {
    struct _Toby_ pTobies[TOBY_C_ulNbTobies];
};

struct _Toby_Part_ {
    struct MTH3D_tdstVector_ stStart;
    struct MTH3D_tdstVector_ stEnd;
};

extern float AGO2_g_pfCosTable[512];
extern struct GLI_tdstMaterial_* AGO_g_TobyMaterial;
extern struct _TobyContainer_* Toby_g_Container;
extern unsigned char bIsInitAllDone;

void AGO2_vReInit(void);
void Toby_AddSegment(unsigned int IDNumber, struct MTH3D_tdstVector_* pPos1, struct MTH3D_tdstVector_* pPos2);
void Toby_Allocate(unsigned int IDNumber, unsigned int NumberOfSegments);
void Toby_Destroy(unsigned int IDNumber);
void Toby_SetMaterial(unsigned int IDNumber, struct GLI_tdstMaterial_* hVisualMaterial);
void Toby_SetTransparency(unsigned int IDNumber, float fAlphaValue);

void Toby_DestroyAll(void);

#endif
