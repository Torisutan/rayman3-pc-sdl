#include "SND/sndclink.hpp"
#include "SND/sndproginstrs.hpp"

CBoolRefParam::CBoolRefParam(void)
{
    uiRefType = usnd::eOutParamPointer;
    m_uValue.p_iValue = &m_uiValue;
    m_uiValue = 0;
}

void CBoolRefParam::f_vSetValue(bool bValue)
{
    switch (uiRefType)
    {
    case usnd::eOutParamPointer:
        *m_uValue.p_iValue = bValue;
        break;
    case usnd::eOutParamVar:
        m_uValue.poVar->f_vSetValue(bValue);
        break;
    }
}

bool CBoolRefParam::f_bGetValue(void)
{
    switch (uiRefType)
    {
    case usnd::eOutParamPointer:
        return *m_uValue.p_iValue != 0;
    case usnd::eOutParamVar:
        return m_uValue.poVar->f_oGetValue();
    }
    return 0;
}
