#include "SND/sndcwavresdata.hpp"

using namespace usnd;

CObjPool<CPCStaticSound> usnd::CPCStaticSound::ms_oPool;

bool usnd::CPCStaticSound::fv_bUpdate(bool bFirst)
{
    if (!fn_bIsPlaying(m_p_stBuffer) && !bFirst)
        return false;
    if (fn_bSetPan(m_p_stBuffer, m_fPan) && CPCSound::fv_bUpdate(bFirst))
        return true;
    return false;
}
