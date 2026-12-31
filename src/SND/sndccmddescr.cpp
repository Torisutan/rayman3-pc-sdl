#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CCmdDescr::CCmdDescr(unsigned int uiId, const char *sz_Declaration)
    : m_uiId(uiId), m_szDeclaration(sz_Declaration)
{
}

usnd::CCmdDescr::CCmdDescr(const CCmdDescr &ro_Command)
    : m_uiId(ro_Command.m_uiId), m_szDeclaration(ro_Command.m_szDeclaration)
{
}
