#ifndef __AI_AIGAME_DATARAY2_H__
#define __AI_AIGAME_DATARAY2_H__
#include "MTH/MTH_Real.h"

typedef struct tdstExtendDatas4Ray_ {
    int iMagicPoints4Ray;
    int iMagicPointsMax4Ray;
    MTH_tdxReal xAirPoints4Ray;
    MTH_tdxReal xAirPointsMax4Ray;
} tdstExtendDatas4Ray;

extern tdstExtendDatas4Ray stExtendDatas4Ray;

#endif
