#ifndef __FIL_FIL_INI_H__
#define __FIL_FIL_INI_H__

/* text of a settings file being built */
struct FIL_tdstIniText_
{
    char *d_cText;
    int  lLength;
    int  lCapacity;
};

unsigned int FIL_fn_ulGetProfileString(const char *szSection, const char *szKey, const char *szDefault, char *szReturn, unsigned int ulSize, const char *szFileName);
int FIL_fn_lGetProfileInt(const char *szSection, const char *szKey, int lDefault, const char *szFileName);
int FIL_fn_bWriteProfileString(const char *szSection, const char *szKey, const char *szValue, const char *szFileName);

#endif
