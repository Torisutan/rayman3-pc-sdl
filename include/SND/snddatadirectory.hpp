#ifndef SND_SNDDATADIRECTORY_HPP
#define SND_SNDDATADIRECTORY_HPP

#include "SND/slist.hpp"
#include "SND/sstring.hpp"
#include "SND/sndcflowcontext.hpp"
#include "SND/sndtype.h"

extern "C"
{
SndBool SND_CALL SND_fn_bAddDataDirectory(const char *czDir);
SndBool SND_CALL SND_fn_bResolveFileName(const char *czName, char *czPath);
void SND_CALL SND_fn_vPurgeDataDirectory(void);
}

/* the name of a folder, with a backslash at its end */
class CDataDirectory : public usnd::sstring
{
public:
    SND_M_UsndNewDelete
    CDataDirectory(const usnd::sstring &ro_Name) : usnd::sstring(ro_Name) {}

    bool f_bHasFile(const CDataDirectory &ro_Name, CDataDirectory &ro_Path) const;
};

/* the folders in which the sound module looks for its files */
class CDataDirectories
{
public:
    typedef bool (*tdpfnTest)(const CDataDirectory *po_Directory, const CDataDirectory &ro_Name, CDataDirectory &ro_Path);
    typedef usnd::slist<CDataDirectory *> tdoList;

    CDataDirectories(void);
    ~CDataDirectories() { f_vRemoveAll(); }
    bool f_bSearch(CDataDirectory &ro_Path, const CDataDirectory &ro_Name, tdpfnTest pfn_Test);
    bool f_bAdd(const char *czName);
    void f_vAddCurrentDirectory(void);
    void f_vRemoveAll(void);
    bool f_bFindFile(const CDataDirectory &ro_Name, CDataDirectory &ro_Path);
    bool f_bIsDirectory(const CDataDirectory &ro_Name);
    bool f_bResolveFileName(char *czPath, const char *czName);

    tdoList           m_o_poDirectories;
    CDataDirectory m_oCurrent;
};

#endif
