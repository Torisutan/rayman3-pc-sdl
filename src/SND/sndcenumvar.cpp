#include "SND/sndcobjectvartypes.hpp"

using namespace usnd;

usnd::CEnumVar::CEnumVar(const char *sz_Name) : CVar(sz_Name)
{
}

void usnd::CEnumVar::f_vSetValue(unsigned short uwValue)
{
    m_uwValue = uwValue;
}

usnd::CEnumVarData::CEnumVarData(const CSndVarType *po_Type) : CVarData(po_Type)
{
}

unsigned short usnd::CEnumVarData::f_uwGetValue(void) const
{
    return m_uwValue;
}
