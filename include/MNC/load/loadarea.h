#ifndef __MNC_LOAD_LOADAREA_H__
#define __MNC_LOAD_LOADAREA_H__

#include "acp_base.h"
#include "MNC/load/WideTab.h"

/* The files hold the structures of a 32-bit program. Where a pointer is wider, WideArea.c rebuilds those with pointers inside; MNC_WIDEN does
 * it in a 32-bit program, too, to test it. */
#if defined(_WIN64) || defined(__LP64__) || defined(MNC_WIDEN)
#define MNC_WIDE
#endif

typedef void* (*MNC_tfnAllocator_)(unsigned int);

#define MNC_C_NbMaxAreas 250

/* a pointer in an area: the area it points into, which has to be added, and its own place */
struct MNC_tdstPointer_ {
    unsigned int u32AreaId;
    unsigned int u32Offset;
};

/* a pointer at u32AreaOffset of an area, which gets the address u32CMBOffset of another */
struct MNC_tdstLink_ {
    unsigned int u32AreaOffset;
    unsigned int u32AreaId;
    unsigned int u32CMBOffset;
    unsigned int u32CMBAreaId;
};

/* what stood there before, for the unloading */
struct MNC_tdstOldLink_ {
    int pPtrAddress;
    int pPtrOldValue;
};

struct MNC_tdstOldLinks_ {
    struct MNC_tdstOldLink_* pstOldLinks;
    unsigned int u32NbLinks;
};

/* a type of WideTab.h, or a pointer to one, a pointer to a pointer to one, ... */
#define MNC_M_PointerTo(eType, n)   ((eType) + ((n) << 12))
#define MNC_M_TypeOf(uwType)        ((uwType) & 0xfff)
#define MNC_C_uwPointer             0x1000

enum MNC_tdeWideKind_ {
    MNC_E_WideData,                 /* uwNb bytes without a pointer */
    MNC_E_WidePointer,              /* uwNb pointers to uwType */
    MNC_E_WideUnion,                /* uwNb bytes, a pointer (and what follows it) or something else */
    MNC_E_WideStruct                /* uwNb structures uwType */
};

/* width of the number of elements a pointer leads to: 1, 2 or 4 bytes at uwCountOffset, or one of these */
#define MNC_C_WidthConstant         0       /* uwCountOffset itself */
#define MNC_C_WidthRLITables        255

struct MNC_tdstWideField_ {
    unsigned char ucKind;
    unsigned char ucCountWidth;
    unsigned short uwCountOffset;
    unsigned short uwOffset32;      /* in the files */
    unsigned short uwNb;
    unsigned short uwType;
    unsigned short uwOffset;        /* in this program */
};

struct MNC_tdstWideType_ {
    unsigned short uwSize32;
    unsigned short uwSize;
    unsigned int uiNbFields;
    const struct MNC_tdstWideField_ *d_stFields;
};

extern const struct MNC_tdstWideType_ MNC_g_a_stWideTypes[MNC_E_Wide_NbTypes];

#ifdef MNC_WIDE
/* loading: the area as it is in the file, its pointers and links ... */
void MNC_fn_vWideOpenArea(unsigned int _u32AreaId, const struct MNC_tdstPointer_ *_d_stPointers, unsigned int _u32NbPointers, const struct MNC_tdstLink_ *_d_stLinks, unsigned int _u32NbLinks);
/* ... then the structures and pointers its header begins with ... */
void MNC_fn_vWideAddRoot(const char *_pcHeader, unsigned int _uiType, unsigned int _uiNb, unsigned int _uiSize32);
void MNC_fn_vWideAddPointerRoot(const char *_pcHeader, unsigned int _uiTarget, unsigned int _uiNbTargets);
void MNC_fn_vWideSetNumberOfRLITables(unsigned int _uiNb);
/* ... then everything they lead to is rebuilt */
void MNC_fn_vWideCloseArea(void);
void MNC_fn_vWideUnloadArea(unsigned int _u32AreaId, ACP_tdxBool _bOnlyOwnLinks);
/* where the program has what stands at this place of a loaded file */
void *MNC_fn_p_vWideAddress(const void *_pvInFile);
/* where a pointer of a loaded file leads, still in a file */
char *MNC_fn_pcWideTarget(const char *_pcPointer);
/* copies a structure of the header, rebuilt or not; returns its size in the program */
unsigned int MNC_fn_uiWideRead(const char *_pcHeader, unsigned int _uiSize32, void *_p_vDest);
#endif

extern char* g_a_pcAreaBasePointers[MNC_C_NbMaxAreas];
extern char* g_a_pcEndOfArea[MNC_C_NbMaxAreas];

char* MNC_fn_pcLoadArea(char* _szAreaName, unsigned int _u32AreaId);
char* MNC_fn_pcLoadAreaWithAllocator(char* _szAreaName, unsigned int _u32AreaId, MNC_tfnAllocator_ _pfnAllocator);
void MNC_fn_pcUnLoadArea(unsigned int _u32AreaId);
void* MNC_fn_pvDefaultAllocator(unsigned int u32Size);
void MNC_fn_vDefaultDeallocator(void* pvPointer);
void MNC_fn_vUnLoadAreaWithDeallocator(unsigned int _u32AreaId, void (*_fn_vDeallocator)(void*));

#endif
