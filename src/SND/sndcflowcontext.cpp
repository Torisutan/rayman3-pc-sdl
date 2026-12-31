#include "SND/sndcflowcontext.hpp"

using namespace usnd;

usnd::CFlowContext::CFlowContext(const char *cz_Name, CFlow &ro_Flow, unsigned int uiPosInFile)
    : m_oName(cz_Name), m_roFlow(ro_Flow), m_uiPosInFile(uiPosInFile)
{
    CFlowContextManager::fs_roGetInst().fv_vRegisterFlowContext(*this);
}

usnd::CFlowContext::~CFlowContext()
{
    CFlowContextManager::fs_roGetInst().fv_bUnregisterContext(m_roFlow);
}

CFlowContext *usnd::CFlowContext::fs_poGetFlowContext(CFlow &ro_Flow)
{
    return CFlowContextManager::fs_roGetInst().fv_poGetFlowContext(ro_Flow);
}

bool usnd::CFlowContext::f_bInEditor(void)
{
    return CFlowContextManager::fs_roGetInst().fv_bInEditor();
}
