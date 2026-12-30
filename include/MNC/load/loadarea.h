#ifndef __MNC_LOAD_LOADAREA_H__
#define __MNC_LOAD_LOADAREA_H__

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

extern char* g_a_pcAreaBasePointers[MNC_C_NbMaxAreas];
extern char* g_a_pcEndOfArea[MNC_C_NbMaxAreas];

char* MNC_fn_pcLoadArea(char* _szAreaName, unsigned int _u32AreaId);
char* MNC_fn_pcLoadAreaWithAllocator(char* _szAreaName, unsigned int _u32AreaId, MNC_tfnAllocator_ _pfnAllocator);
void MNC_fn_pcUnLoadArea(unsigned int _u32AreaId);
void* MNC_fn_pvDefaultAllocator(unsigned int u32Size);
void MNC_fn_vDefaultDeallocator(void* pvPointer);
void MNC_fn_vUnLoadAreaWithDeallocator(unsigned int _u32AreaId, void (*_fn_vDeallocator)(void*));

#endif
