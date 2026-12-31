#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CCmdInterface::CCmdInterface(const char *sz_Name) : m_czInterfaceName(sz_Name)
{
}

void usnd::CCmdInterface::f_vAddCommand(unsigned int uiId, const char *sz_Declaration)
{
    CCmdDescr o_Command(uiId, sz_Declaration);

    f_vInsertCommand(o_Command);
}

void usnd::CCmdInterface::f_vInsertInterface(const CCmdInterface &ro_Interface)
{
    for (CCmdDescrMap::iterator it = ro_Interface.m_oCommands.begin(); it != ro_Interface.m_oCommands.end(); it++)
        f_vInsertCommand((*it).second);
    m_oInterfaces[ro_Interface.m_czInterfaceName] = &ro_Interface;
    CCmdInterfacePtrMap::iterator itSub;

    for (itSub = ro_Interface.m_oInterfaces.begin(); itSub != ro_Interface.m_oInterfaces.end(); itSub++)
    {
        const CCmdInterface *po_Interface = (*itSub).second;

        m_oSubInterfaces[po_Interface->m_czInterfaceName] = po_Interface;
    }
}

void usnd::CCmdInterface::f_vInsertCommand(const CCmdDescr &ro_Command)
{
    m_oCommands.insert(CCmdDescrMap::V(ro_Command.f_uiGetId(), ro_Command));
}
