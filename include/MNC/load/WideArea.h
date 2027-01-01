#ifndef WIDEAREA_H
#define WIDEAREA_H

#include "MNC/load/loadarea.h"
#include "MNC/load/WideTab.h"

/* what WideArea.c knows about the loaded files of 32-bit structures */

/* the memory of the script variables, whose layout stands in a table of the model, and this table */
enum tdeWideDsgType_ {
    E_Wide_DsgMem = MNC_E_Wide_NbTypes,
    E_Wide_DsgVarInfo
};

/* a structure of a file that is rebuilt */
struct tdstFound_ {
    unsigned int ulPlace;
    unsigned int uiSize32;
    unsigned int uiType;
    unsigned int ulModel;       /* script variables: the tdstDsgVar_ that describes them */
    char *pcRebuilt;
};

/* a pointer of one area that another area sets while it is loaded */
struct tdstWideLink_ {
    unsigned int ulPlace;
    unsigned int ulOld, ulNew;
    ACP_tdxBool bOldIsPointer;
    void **p_p_vRebuilt;
    void *p_vOld;
};

struct tdstWideArea_ {
    unsigned char *d_ucIsPointer;       /* a bit for every four bytes */
    struct tdstFound_ *d_stRebuilt;     /* by their place */
    unsigned int uiNbRebuilt;
    char *a_pcBlock[4];                 /* their memory; more than one when a later area leads to new ones */
    unsigned int a_uiBlockSize[4];
    unsigned int uiNbBlocks;
    struct tdstWideLink_ *d_stLinks;
    unsigned int uiNbLinks;
    ACP_tdxBool bLinksPending;
};

/* where the script variables of a model stand */
struct tdstDsgLayout_ {
    unsigned int ulModel;
    unsigned int uiNb;
    unsigned int uiSize;
    struct { unsigned int uiType, uiOffset32, uiSize32, uiOffset; } a_stVar[256];   /* by their offset in the file */
};

#endif
