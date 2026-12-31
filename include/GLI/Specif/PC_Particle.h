#ifndef __GLI_SPECIF_PC_PARTICLE_H__
#define __GLI_SPECIF_PC_PARTICLE_H__

#include <windows.h>
#include "MTH/MTH_Real.h"
#include "HDL.h"

/* a segment is made of bands along it, each of three crossed quads... */
typedef struct TOBY_tdstBand_
{
    MTH_tdxReal xSpeed;       /* of the texture */
    MTH_tdxReal xRadius;
    MTH_tdxReal xV;           /* the band has a quarter of the texture's height */
} TOBY_tdstBand;

/* ...and of sprites that move along it */
typedef struct TOBY_tdstSprites_
{
    MTH_tdxReal xSpeed;
    MTH_tdxReal xOffset;
    MTH_tdxReal xStep;        /* between two sprites */
    MTH_tdxReal xSize;
    MTH_tdxReal xRadius;      /* of the spiral, 0: on the axis and across it, not facing the camera */
    MTH_tdxReal xTurn;
    BOOL bFromSide;     /* the spiral starts a quarter of a turn further */
    MTH_tdxReal xU;
    unsigned long ulColor;
} TOBY_tdstSprites;

#endif
