#ifndef __GAM_LOCALE_FONFONT_H__
#define __GAM_LOCALE_FONFONT_H__

/* texts from this number on are the same in all languages */
#define FON_C_FirstCommonText 20000

struct FON_tdstGeneral_ {
    unsigned int ulElapsedTime;
    unsigned int hRandomHandle;
    unsigned short uwNumberOfLanguages;
    struct stLanguage_* d_sLanguageArray;
    struct stLanguage_* p_stCommonLanguage;
};

struct stLanguage_ {
    char **d_pTextsArray;
    unsigned short uwMaxNumberOfTexts;
    unsigned short uwNumberOfTexts;
};

extern struct FON_tdstGeneral_ FON_g_stGeneral;

#endif
