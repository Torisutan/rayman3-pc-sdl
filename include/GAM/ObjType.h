#ifndef __GAM_OBJTYPE_H__
#define __GAM_OBJTYPE_H__
#include "HDL.h"

struct LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn {
    tdhHandleToObjectTypeElement hFirstElementDyn;
    tdhHandleToObjectTypeElement hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct tdstObjectTypeElement_ {
    tdhHandleToObjectTypeElement hNextBrotherDyn;
    tdhHandleToObjectTypeElement hPrevBrotherDyn;
    struct LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn* hFatherDyn;
    int szName;
    unsigned char ucElementPriority;
    unsigned char ucPermanentId;
};

struct tdstObjectType_ {
    struct LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn hFamilyType;
    struct LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn hModelType;
    struct LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn hPersonalType;
};

extern struct tdstObjectType_ g_stObjectTypes;

char* fn_szFindModelTypeNameOfModelType(int otType);
char* fn_szFindPersonalTypeNameOfPersonalType(int otType);
unsigned char fn_ucFindFamilyIdOfFamilyType(int otType);
unsigned char fn_ucFindPersonalIdOfPersonalType(int otType);
void fn_vFirstInitObjectTypeStructure(void);

#endif
