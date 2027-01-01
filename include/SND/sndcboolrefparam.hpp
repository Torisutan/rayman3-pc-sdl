#ifndef SND_SNDCBOOLREFPARAM_HPP
#define SND_SNDCBOOLREFPARAM_HPP

#include "SND/sndprogref.hpp"
#include "SND/sndvar.hpp"

using namespace usnd;

class CBoolRefParam
{
public:
    CBoolRefParam(void);
    bool f_bGetValue(void);
    void f_vSetValue(bool bValue);
    int uiRefType;
    union
    {
        SND_M_ProgRef(int) p_iValue;
        SND_M_ProgRef(TTypedVar<bool>) poVar;
    } m_uValue;
    int m_uiValue;
};

#endif
