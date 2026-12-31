#ifndef __GAM_FAMILY_H__
#define __GAM_FAMILY_H__

#include "HDL.h"
#include "MTH/MTH_Real.h"
#include "acp_base.h"

struct COL_tdstBoundingSphere_;
struct tdstObjectsTablesList_;
struct tdstState_;
struct tdstSubAnim_;

struct LST2_tdstAnchorTotdxHandleToFamilyListDyn {
    tdxHandleToFamilyList hFirstElementDyn;
    tdxHandleToFamilyList hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct LST2_tdstAnchorTotdxHandleToObjectsTablesListOpt {
    tdxHandleToObjectsTablesList hFirstElementSLk;
    tdxHandleToObjectsTablesList hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorTotdxHandleToStateOpt {
    tdxHandleToState hFirstElementSLk;
    tdxHandleToState hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorTotdxHandleToSubAnimOpt {
    tdxHandleToSubAnim hFirstElementSLk;
    tdxHandleToSubAnim hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct tdstFamilyList_ {
    tdxHandleToFamilyList hNextBrotherDyn;
    tdxHandleToFamilyList hPrevBrotherDyn;
    struct LST2_tdstAnchorTotdxHandleToFamilyListDyn* hFatherDyn;
    int otObjectFamilyType;
    struct LST2_tdstAnchorTotdxHandleToStateOpt hForStateArray;
    struct LST2_tdstAnchorTotdxHandleToSubAnimOpt hForSubAnimArray;
    tdxHandleToObjectsTablesList h_DefaultObjectsTable;
    struct LST2_tdstAnchorTotdxHandleToObjectsTablesListOpt hForObjectsTablesList;
    struct COL_tdstBoundingSphere_* hBoundingSphere;
    struct tdstLipsSynchValue_* ax_stLipsSynchValues;
    unsigned int ulNumberLipSynchValues;
    unsigned int ulLipsChannel;
    unsigned int ulNumberOfChannels;
    unsigned char ucPriority;
    unsigned char ucOptimized;
    unsigned char ucStorageBank;
    unsigned char ucProperties;
};

struct tdstLipsSynchValue_ {
    char cCode;
    MTH_tdxReal xX;
    MTH_tdxReal xY;
    MTH_tdxReal xZ;
};

/* ucProperties: its animations are in a file of their own */
#define GAM_C_ucFamilyOwnsAnimBank 1

ACP_tdxBool fn_bGetFamilyProperty(tdxHandleToFamilyList h_Family, unsigned char ucPropertyMask);
tdxHandleToObjectsTablesList fn_hGetObjectsTableOfFamilyByIndex(tdxHandleToFamilyList _hFamily, ACP_tdxIndex _xIndex);
void fn_vDesinitFamilyStructureForPriority(unsigned char ucPriority);
void fn_vEmptyFunction2(void);
struct COL_tdstBoundingSphere_* fn_vGetBoundingVolumeOfFamily(tdxHandleToFamilyList h_Family);
void fn_vLastDesinitFamilyStructure(void);

#endif
