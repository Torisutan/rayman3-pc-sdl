#ifndef SND_SNDPATH_HPP
#define SND_SNDPATH_HPP

namespace usnd
{
int usnd_uiComputeAbsolutePath(const char *czFrom, const char *czRelative, char *czResult, unsigned int uiSize);
}

#endif
