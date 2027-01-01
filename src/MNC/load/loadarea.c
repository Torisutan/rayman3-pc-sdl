#include <stdlib.h>
#include "ERM.h"
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "AI.h"
#include "FMN.h"
#include "GAM.h"
#include "HMU.h"
#include "MNC.h"
#include "PLD.h"
#include "FIL/Specif/path.h"
#include "RM3/exitcode.h"

struct MNC_tdstOldLinks_ g_a_stOldLinkPointers[MNC_C_NbMaxAreas];

char* g_a_pcAreaBasePointers[MNC_C_NbMaxAreas];
char* g_a_pcEndOfArea[MNC_C_NbMaxAreas];

void* MNC_fn_pvDefaultAllocator(unsigned int u32Size)
{
    return HMU_fn_p_vMalloc(u32Size, 0);
}

void MNC_fn_vDefaultDeallocator(void* pvPointer)
{
    HMU_fn_vFree(&pvPointer, 0);
}

static unsigned int MNC_fn_u32GetSizeOfFile(FILE *_pFile)
{
    unsigned int u32Size;

    fseek(_pFile, 0, SEEK_END);
    u32Size = ftell(_pFile);
    fseek(_pFile, 0, SEEK_SET);
    return u32Size;
}

/* the files name one area for the transition, but there are two in turn */
static unsigned int MNC_fn_u32GetRealAreaId(unsigned int _u32AreaId)
{
    if (_u32AreaId == E_TransitionAreaOdd || _u32AreaId == E_TransitionAreaEven)
        return _u32AreaId + 2 - fn_lGetTransitionBloc();
    return _u32AreaId;
}

/* NAME.lvl: the number of links and the area itself.
 * NAME.ptr: the number of pointers, the pointers of this area and the links, which are pointers of other areas into any area. */
/* _szName with _szExtension; asks until it is there */
static FILE *MNC_fn_pOpenFile(char *_szName, char *_szExtension)
{
    char szFileName[256];
    FILE *pFile;

    sprintf(szFileName, "%s%s", _szName, _szExtension);
    while ((pFile = FIL_fn_p_stOpen(szFileName, "rb")) == NULL)
    {
        /* FIX(BUGS.md#83) */
        if (Erm_fn_iMessageBox("Please insert the CD", "Please insert the CD", Erm_C_uiMessageExclamation | Erm_C_uiMessageRetryCancel) == Erm_C_iMessageCancel)
            exit(GAM_E_ExitNoFile);
    }
    return pFile;
}

char* MNC_fn_pcLoadAreaWithAllocator(char* _szAreaName, unsigned int _u32AreaId, MNC_tfnAllocator_ _pfnAllocator)
{
    FILE* pFile;
#ifndef MNC_WIDE
    unsigned int* pu32Adr;
#endif
    unsigned int u32FileSize;
    unsigned int u32NbRead;
    unsigned int i;
    unsigned int u32NbPointers;
    unsigned int u32NbLinks;
    char* pcPtrFile;
    struct MNC_tdstPointer_* pstPtrTable;
    struct MNC_tdstLink_* pstLinksTable;
#ifndef MNC_WIDE
    struct MNC_tdstOldLink_* pstOldLinkPointers;
#endif

    g_a_pcEndOfArea[_u32AreaId] = NULL;
    pFile = MNC_fn_pOpenFile(_szAreaName, ".lvl");
    u32FileSize = MNC_fn_u32GetSizeOfFile(pFile);
    if (u32FileSize <= sizeof(u32NbLinks) || fread(&u32NbLinks, 1, sizeof(u32NbLinks), pFile) != sizeof(u32NbLinks))
    {
        fclose(pFile);
        return NULL;
    }

    u32FileSize -= sizeof(u32NbLinks);
    HMU_fn_vSetMemoriesInBinaryMode();
    g_a_pcAreaBasePointers[_u32AreaId] = (char*)_pfnAllocator(u32FileSize);
    g_a_pcEndOfArea[_u32AreaId] = g_a_pcAreaBasePointers[_u32AreaId] + u32FileSize;
#ifndef MNC_WIDE
    if (u32NbLinks == 0)
        g_a_stOldLinkPointers[_u32AreaId].pstOldLinks = NULL;
    else
        g_a_stOldLinkPointers[_u32AreaId].pstOldLinks = (struct MNC_tdstOldLink_*)_pfnAllocator(u32NbLinks * sizeof(struct MNC_tdstOldLink_));
    g_a_stOldLinkPointers[_u32AreaId].u32NbLinks = u32NbLinks;
#endif

    u32NbRead = fread(g_a_pcAreaBasePointers[_u32AreaId], 1, u32FileSize, pFile);
    fclose(pFile);
    if (u32NbRead != u32FileSize)
        return NULL;

    pFile = MNC_fn_pOpenFile(_szAreaName, ".ptr");
    u32FileSize = MNC_fn_u32GetSizeOfFile(pFile);
    pcPtrFile = (char*)HMU_fn_p_vMalloc(u32FileSize, 0);
    u32NbRead = fread(pcPtrFile, 1, u32FileSize, pFile);
    fclose(pFile);
    if (u32NbRead != u32FileSize)
        return NULL;

    u32NbPointers = *(unsigned int*)pcPtrFile;
    pstPtrTable = (struct MNC_tdstPointer_*)(pcPtrFile + sizeof(u32NbPointers));
    pstLinksTable = (struct MNC_tdstLink_*)(pstPtrTable + u32NbPointers);

#ifdef MNC_WIDE
    for (i = 0; i < u32NbPointers; i++)
        pstPtrTable[i].u32AreaId = MNC_fn_u32GetRealAreaId(pstPtrTable[i].u32AreaId);
    for (i = 0; i < u32NbLinks; i++)
    {
        pstLinksTable[i].u32AreaId = MNC_fn_u32GetRealAreaId(pstLinksTable[i].u32AreaId);
        pstLinksTable[i].u32CMBAreaId = MNC_fn_u32GetRealAreaId(pstLinksTable[i].u32CMBAreaId);
    }
    MNC_fn_vWideOpenArea(_u32AreaId, pstPtrTable, u32NbPointers, pstLinksTable, u32NbLinks);
#else
    pstOldLinkPointers = g_a_stOldLinkPointers[_u32AreaId].pstOldLinks;
    for (i = 0; i < u32NbPointers; i++)
    {
        pu32Adr = (unsigned int*)(g_a_pcAreaBasePointers[_u32AreaId] + pstPtrTable[i].u32Offset);
        *pu32Adr += (unsigned int)g_a_pcAreaBasePointers[MNC_fn_u32GetRealAreaId(pstPtrTable[i].u32AreaId)];
    }

    for (i = 0; i < u32NbLinks; i++)
    {
        pu32Adr = (unsigned int*)(g_a_pcAreaBasePointers[MNC_fn_u32GetRealAreaId(pstLinksTable[i].u32AreaId)] + pstLinksTable[i].u32AreaOffset);
        pstOldLinkPointers->pPtrAddress = (int)pu32Adr;
        pstOldLinkPointers->pPtrOldValue = *pu32Adr;
        pstOldLinkPointers++;
        *pu32Adr = (unsigned int)(g_a_pcAreaBasePointers[MNC_fn_u32GetRealAreaId(pstLinksTable[i].u32CMBAreaId)] + pstLinksTable[i].u32CMBOffset);
    }
#endif

    HMU_fn_vFree((void **)&pcPtrFile, 0);
    return g_a_pcAreaBasePointers[_u32AreaId];
}

void MNC_fn_vUnLoadAreaWithDeallocator(unsigned int _u32AreaId, void (*_fn_vDeallocator)(void*))
{
#ifdef MNC_WIDE
    MNC_fn_vWideUnloadArea(_u32AreaId, _u32AreaId != E_VertexBufferArea && _u32AreaId != E_FixArea && fn_bLevelHasTransitionMemory());
#else
    struct MNC_tdstOldLink_* pstOldLinkPointers;
    unsigned int u32NbLinks;
    unsigned int i;

    pstOldLinkPointers = g_a_stOldLinkPointers[_u32AreaId].pstOldLinks;
    u32NbLinks = g_a_stOldLinkPointers[_u32AreaId].u32NbLinks;

    if (_u32AreaId == E_VertexBufferArea || _u32AreaId == E_FixArea || !fn_bLevelHasTransitionMemory())
    {
        for (i = 0; i < u32NbLinks; i++)
        {
            *(int*)pstOldLinkPointers->pPtrAddress = pstOldLinkPointers->pPtrOldValue;
            pstOldLinkPointers++;
        }
    }
    else
    {
        for (i = 0; i < u32NbLinks; i++)
        {
            if (*(char**)pstOldLinkPointers->pPtrAddress >= g_a_pcAreaBasePointers[_u32AreaId] && *(char**)pstOldLinkPointers->pPtrAddress <= g_a_pcEndOfArea[_u32AreaId])
                *(int*)pstOldLinkPointers->pPtrAddress = pstOldLinkPointers->pPtrOldValue;
            pstOldLinkPointers++;
        }
    }
#endif

    _fn_vDeallocator(g_a_pcAreaBasePointers[_u32AreaId]);
    if (g_a_stOldLinkPointers[_u32AreaId].pstOldLinks != NULL)
        _fn_vDeallocator(g_a_stOldLinkPointers[_u32AreaId].pstOldLinks);
    g_a_pcAreaBasePointers[_u32AreaId] = NULL;
    g_a_stOldLinkPointers[_u32AreaId].pstOldLinks = NULL;
}

char* MNC_fn_pcLoadArea(char* _szAreaName, unsigned int _u32AreaId)
{

    HMU_fn_vSetMemoriesInBinaryMode();

    return MNC_fn_pcLoadAreaWithAllocator(_szAreaName, _u32AreaId, MNC_fn_pvDefaultAllocator);
}

void MNC_fn_pcUnLoadArea(unsigned int _u32AreaId)
{
    HMU_fn_vSetMemoriesInBinaryMode();
    MNC_fn_vUnLoadAreaWithDeallocator(_u32AreaId, MNC_fn_vDefaultDeallocator);
}
