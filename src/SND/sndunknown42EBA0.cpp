#include "SND/sndcobjectvartypes.hpp"

using namespace usnd;

usnd::CEnumVarTypes::CEnumVarTypes(void)
{
}

usnd::CEnumVarTypes::~CEnumVarTypes()
{
    for (iterator it = begin(); it != end(); it++)
        delete (*it).second;
}

CEnumVarTypes &usnd::CEnumVarTypes::fs_roGetInst(void)
{
    static CEnumVarTypes o_Inst;

    return o_Inst;
}

const CEnumVarType &usnd::CEnumVarTypes::f_roGetEnumVarType(const char *cz_Name)
{
    iterator it;

    it = find(cz_Name);
    if (it != end())
        return *(*it).second;

    CEnumVarType *po_Type = new CEnumVarType(cz_Name);

    return *(*insert(po_Type->f_czGetEnumName(), po_Type).first).second;
}
