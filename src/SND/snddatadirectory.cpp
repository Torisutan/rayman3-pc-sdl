#include "SND/snddatadirectory.hpp"

#include <windows.h>
#include <string.h>

using namespace usnd;

extern "C"
{
extern int g_bOneTrameThreadIsIdle;
unsigned char fn_bIsTransitionRunning(void);
void fn_vEnterOneTrameCriticalSection(void);
void fn_vLeaveOneTrameCriticalSection(void);
}

static CUnknownDirectories gs_oDirectories;

bool CUnknownDirectory::FUN_00410d40(const CUnknownDirectory &ro_Name, CUnknownDirectory &ro_Path) const
{
    bool bFound;

    if (!g_bOneTrameThreadIsIdle && fn_bIsTransitionRunning())
        fn_vEnterOneTrameCriticalSection();
    bFound = SearchPath(c_str(), ro_Name.c_str(), NULL, 0, NULL, NULL) > 0;
    if (!g_bOneTrameThreadIsIdle && fn_bIsTransitionRunning())
        fn_vLeaveOneTrameCriticalSection();
    if (bFound)
    {
        if (strstr(c_str(), ro_Name.c_str()))
            ro_Path = *this;
        else if (strstr(ro_Name.c_str(), c_str()))
            ro_Path = ro_Name;
        else
        {
            ro_Path = *this;
            ro_Path += ro_Name.c_str();
        }
    }
    return bFound;
}

SndBool SND_CALL SND_fn_bAddDataDirectory(const char *czDir)
{
    SndBool bReturn = FALSE;

    if (gs_oDirectories.FUN_004110e0(czDir))
        bReturn = TRUE;
    return bReturn;
}

SndBool SND_CALL SND_fn_bRemoveDataDirectory(const char *czDir)
{
    SndBool bReturn = FALSE;

    if (gs_oDirectories.FUN_00411200(czDir))
        bReturn = TRUE;
    return bReturn;
}

bool CUnknownDirectories::FUN_00411200(const char *czName)
{
    return FUN_00419a10(CUnknownDirectory(czName));
}

SndBool SND_CALL SND_fn_bResolveFileName(const char *czName, char *czPath)
{
    SndBool bReturn = FALSE;

    if (gs_oDirectories.FUN_00411320(czPath, czName))
        bReturn = TRUE;
    return bReturn;
}

bool CUnknownDirectories::FUN_00411320(char *czPath, const char *czName)
{
    CUnknownDirectory o_Path("");

    return f_bFindFile(CUnknownDirectory(czName), o_Path) && strcpy(czPath, o_Path.c_str());
}

void SND_CALL SND_fn_vResolveFileName(const char *czName, char *czPath)
{
    SND_fn_bResolveFileName(czName, czPath);
}

void SND_CALL SND_fn_vPurgeDataDirectory(void)
{
    gs_oDirectories.FUN_004199a0();
    gs_oDirectories.f_vAddCurrentDirectory();
}

int SND_CALL SND_fn_iGetNumberOfDataDirectory(void)
{
    return gs_oDirectories.m_o_poDirectories.size();
}

int SND_CALL SND_fn_iGetIdDataDirectory(const char *czDir)
{
    return -1;
}

SndBool SND_CALL SND_fn_bIsDataDirectory(const char *czDir)
{
    SndBool bReturn = FALSE;

    if (gs_oDirectories.FUN_00411580(czDir))
        bReturn = TRUE;
    return bReturn;
}

bool CUnknownDirectories::FUN_00411580(const char *czName)
{
    return f_bIsDirectory(CUnknownDirectory(czName));
}

SndBool SND_CALL SND_fn_bGetCurrentDirectory(char *czDir, int iMaxChar)
{
    return GetCurrentDirectory(iMaxChar, czDir);
}
