#include "SND/snddatadirectory.hpp"
#include "SND/sndfiles.hpp"

#include <string.h>

using namespace usnd;

static CDataDirectories gs_oDirectories;

bool CDataDirectory::f_bHasFile(const CDataDirectory &ro_Name, CDataDirectory &ro_Path) const
{
    if (!SND_fn_bIsFileInDirectory(c_str(), ro_Name.c_str()))
        return false;
    if (SND_fn_bIsWholePath(ro_Name.c_str()))
        ro_Path = ro_Name;
    else if (strstr(c_str(), ro_Name.c_str()))
        ro_Path = *this;
    else if (strstr(ro_Name.c_str(), c_str()))
        ro_Path = ro_Name;
    else
    {
        ro_Path = *this;
        ro_Path += ro_Name.c_str();
    }
    return true;
}

static bool fn_bIsSameDirectory(const CDataDirectory *po_Directory, const CDataDirectory &ro_Name, CDataDirectory &ro_Path)
{
    return *po_Directory == ro_Name;
}

static bool fn_bHasDirectoryFile(const CDataDirectory *po_Directory, const CDataDirectory &ro_Name, CDataDirectory &ro_Path)
{
    return po_Directory->f_bHasFile(ro_Name, ro_Path);
}

CDataDirectories::CDataDirectories(void) : m_oCurrent("")
{
    f_vAddCurrentDirectory();
}

bool CDataDirectories::f_bSearch(CDataDirectory &ro_Path, const CDataDirectory &ro_Name, tdpfnTest pfn_Test)
{
    for (tdoList::iterator it = m_o_poDirectories.begin(); it != m_o_poDirectories.end(); it++)
        if (pfn_Test(*it, ro_Name, ro_Path))
            return true;
    return false;
}

bool CDataDirectories::f_bFindFile(const CDataDirectory &ro_Name, CDataDirectory &ro_Path)
{
    return f_bSearch(ro_Path, ro_Name, fn_bHasDirectoryFile) || m_oCurrent.f_bHasFile(ro_Name, ro_Path);
}

bool CDataDirectories::f_bIsDirectory(const CDataDirectory &ro_Name)
{
    CDataDirectory o_Path("");

    return f_bSearch(o_Path, ro_Name, fn_bIsSameDirectory);
}

/* a folder exists if the file "." is found in it */
bool CDataDirectories::f_bAdd(const char *czName)
{
    CDataDirectory o_Name(czName);
    CDataDirectory o_Path("");
    char              cLast = o_Name.c_str()[o_Name.length() - 1];

    if (cLast != '.')
    {
        if (cLast != '\\')
            o_Name += "\\";
        o_Name += ".";
    }
    if (!f_bFindFile(o_Name, o_Path))
        return false;
    o_Path.m_pcData[o_Path.length() - 1] = 0;
    if (!f_bIsDirectory(o_Path))
        m_o_poDirectories.push_back(new CDataDirectory(o_Path));
    return true;
}

void CDataDirectories::f_vAddCurrentDirectory(void)
{
    char a256_cDir[256];

    if (SND_fn_bGetCurrentDirectory(a256_cDir, sizeof(a256_cDir)))
        f_bAdd(a256_cDir);
}

void CDataDirectories::f_vRemoveAll(void)
{
    for (tdoList::iterator it = m_o_poDirectories.begin(); it != m_o_poDirectories.end(); it++)
        delete *it;
    m_o_poDirectories.clear();
}

bool CDataDirectories::f_bResolveFileName(char *czPath, const char *czName)
{
    CDataDirectory o_Path("");

    if (!f_bFindFile(CDataDirectory(czName), o_Path))
        return false;
    strcpy(czPath, o_Path.c_str());
    return true;
}

SndBool SND_CALL SND_fn_bAddDataDirectory(const char *czDir)
{
    return gs_oDirectories.f_bAdd(czDir);
}

SndBool SND_CALL SND_fn_bResolveFileName(const char *czName, char *czPath)
{
    return gs_oDirectories.f_bResolveFileName(czPath, czName);
}

void SND_CALL SND_fn_vPurgeDataDirectory(void)
{
    gs_oDirectories.f_vRemoveAll();
    gs_oDirectories.f_vAddCurrentDirectory();
}
