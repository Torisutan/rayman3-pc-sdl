#include "SND/sndclink.hpp"

using namespace usnd;

usnd::CVolumeActorModifier::CVolumeActorModifier(CActorResObj *po_Actor) : CActorModifiers(po_Actor, 0.0f)
{
}

void usnd::CVolumeActorModifier::fv_vRecomputeResult(void)
{
    m_fResultValue = m_fDirectValue;
    for (CModifierMap::iterator it = m_oVariables.begin(); it != m_oVariables.end(); it++)
        m_fResultValue += (*it).second.m_poVar->f_oGetValue();

    tdstValueCmd stValue;

    stValue.m_iSource = E_SourceModifiers;
    stValue.m_fValue = m_fResultValue;
    m_pActor->fv_vExecCmd(E_CmdSetVolumeEx, &stValue);
}
