#ifndef SND_SPECIF_PC_FILES_HPP
#define SND_SPECIF_PC_FILES_HPP

#include <stdio.h>

/* While a transition is played, its thread and this one must not read files at the same time.
 * FIX(BUGS.md#85): leaves the section exactly if it has entered it */
class COneTrameUser
{
public:
    COneTrameUser(void);
    ~COneTrameUser();
    bool m_bEntered;
};

extern "C"
{
bool SND_fn_bIsFileInDirectory(const char *czDir, const char *czName);
bool SND_fn_bGetCurrentDirectory(char *czDir, int iMaxChar);

FILE *SND_fn_pOpenFile(const char *czName, const char *czMode);
int SND_fn_iCloseFile(FILE *p_File);
int SND_fn_iSetFilePos(FILE *p_File, const fpos_t *p_stPos);
int SND_fn_iSeekFile(FILE *p_File, long lOffset, int iFrom);
int SND_fn_iGetFilePos(FILE *p_File);
unsigned int SND_fn_uiReadFile(void *pv_Data, unsigned int uiSize, unsigned int uiCount, FILE *p_File);
int SND_fn_iIsEndOfFile(FILE *p_File);
}

#endif
