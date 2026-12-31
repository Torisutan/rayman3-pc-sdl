#include "SND/sndcobjectvartypes.hpp"

using namespace usnd;

usnd::CEnumVarType::CEnumVarType(const char *cz_EnumName) : CSndVarType(eEnumVar, "Enum"), m_oEnumName(cz_EnumName)
{
}

CVar *usnd::CEnumVarType::fv_poCreateVar(const char *sz_Name, const CVarData *po_Data) const
{
    CEnumVar *po_Var = new CEnumVar(sz_Name);

    po_Var->m_poType = this;
    if (po_Data)
        po_Var->f_vSetValue(((const CEnumVarData *)po_Data)->f_uwGetValue());
    return po_Var;
}

CVarData *usnd::CEnumVarType::fv_poCreateVarData(void) const
{
    return new CEnumVarData(this);
}

void usnd::CEnumVarType::fv_vWriteVarDataToFlow(const CVarData &ro_Data, CDestFlow &ro_Flow) const
{
    CSndVarType::fv_vWriteVarDataToFlow(ro_Data, ro_Flow);
}

void usnd::CEnumVarType::fv_vReadVarDataFromFlow(CVarData &ro_Data, CSrcFlow &ro_Flow) const
{
}

void usnd::CEnumVarType::fv_vWriteVarValueToFlow(const CVar &ro_Var, CDestFlow &ro_Flow) const
{
}

void usnd::CEnumVarType::fv_vWriteToFlow(CDestFlow &ro_Flow) const
{
    CSndVarType::fv_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, m_oEnumName);
}
