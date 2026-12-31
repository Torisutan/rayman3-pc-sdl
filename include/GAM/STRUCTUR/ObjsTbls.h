#ifndef __GAM_STRUCTUR_OBJSTBLS_H__
#define __GAM_STRUCTUR_OBJSTBLS_H__

#include "HDL.h"
#include "acp_base.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct PO_tdstPhysicalObject_;

struct tdstObjectsTableElement_ {
    struct MTH3D_tdstVector_* p_stCustomZoom;
    PO_tdxHandleToPhysicalObject h_Target;
    unsigned int uwChannelNumber;
    unsigned short wTypeOfTarget;
    unsigned char ucPhoneme;
    unsigned char ucIntensity;
    unsigned char ucExpression;
};

struct tdstObjectsTablesList_ {
    tdxHandleToObjectsTablesList hNextBrotherSLk;
    struct tdstObjectsTableElement_* d_stObjectsTable;
    struct tdstObjectsTableElement_* d_stInitObjectsTable;
    unsigned short wNumberOfElement;
    unsigned short wZDxUsed;
};

void fn_vExchangeTwoObjectsInCurrentObjectsTable(struct HIE_tdstSuperObject_* p_stSuperObject, unsigned short w_ObjectA, unsigned short w_ObjectB);
ACP_tdxBool fn_bObjectTableHasZde(tdxHandleToObjectsTablesList _hObjectTableList);
struct tdstObjectsTableElement_* fn_d_hGetInitObjectsTable(tdxHandleToObjectsTablesList h_ObjectsTablesListElement);
unsigned short fn_uwGetObjectTableNumberOfelements(tdxHandleToObjectsTablesList _hTargetTable);
void fn_vCopyObjectFromObjectTabletoAnother(tdxHandleToObjectsTablesList _hTargetTable, tdxHandleToObjectsTablesList _hSourceTable, unsigned short _uwTargetObject, unsigned short _uwSourceObject);
void fn_vReInitObjectTable(struct tdstObjectsTablesList_* param0);

#define C_wTdO_Mirror           4
#define C_wTdO_PhysicalObject   0
#define C_wTdO_None             0xFFFF

#endif
