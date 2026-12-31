#ifndef SND_SNDCMARKERNOTIFTARGET_HPP
#define SND_SNDCMARKERNOTIFTARGET_HPP

#include "SND/sndcprogramresobj.hpp"

/* the markers of a music, told by a variable */
class CMusicMarkerNotifTarget : public CVarNotifTarget
{
public:
    virtual void fv_vVarChanged(CVar &roVar);
    virtual void fv_vVarDestroyed(CVar &roVar);
    virtual void fv_vVarAccessed(CVar &roVar);
};

/* the markers of a voice, for the lips */
class CMarkerNotifTarget : public CNotifTarget
{
public:
    virtual void fv_vNotify(void *pvParams, void *pvValue);
};

#endif
