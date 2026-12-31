#ifndef __GLI_SPECIF_PC_PARTICLE_H__
#define __GLI_SPECIF_PC_PARTICLE_H__

#include "HDL.h"

/* a segment is made of bands along it, each of three crossed quads... */
typedef struct TOBY_tdstBand_
{
    float xSpeed;       /* of the texture */
    float xRadius;
    float xV;           /* the band has a quarter of the texture's height */
} TOBY_tdstBand;

/* ...and of sprites that move along it */
typedef struct TOBY_tdstSprites_
{
    float xSpeed;
    float xOffset;
    float xStep;        /* between two sprites */
    float xSize;
    float xRadius;      /* of the spiral, 0: on the axis and across it, not facing the camera */
    float xTurn;
    BOOL bFromSide;     /* the spiral starts a quarter of a turn further */
    float xU;
    unsigned long ulColor;
} TOBY_tdstSprites;

#endif
