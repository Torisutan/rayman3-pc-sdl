#ifndef __MMG_CPAMMG_H__
#define __MMG_CPAMMG_H__

#include "acp_base.h"
#include <stddef.h>
#include <stdlib.h>

struct tdstBlockInfo_ {
    char *p_cBeginBlock;
    int p_cEndBlock;
    int p_cFirstFree;
    int p_cMaxMem;
};

struct tdstCurrentModeInfo_{
        unsigned char ucModuleId;
        unsigned char ucMode;
        void *p_vTdstBlockInfoOrTdstDynInfo;
};

struct tdstBlockInfoPriv_{
        char * p_cBeginBlock;
        char * p_cEndBlock;
        char * p_cFirstFree;
        char * p_cMaxMem;
};

extern unsigned char g_ucMmgModuleId;
extern unsigned char g_ucErmNbOfModule;
extern struct tdstBlockInfoPriv_* g_a_p_stMmgModuleBlocksInfo[255];
extern ACP_tdxBool Mmg_g_bAllocationError;
extern unsigned char g_a_ucBlocksNbInModule[255];
extern struct tdstCurrentModeInfo_* g_d_stCurrentModeInfo;

void Mmg_fn_cCheckAlignmentValidity(void);
void Mmg_fn_vDeleteBlock(unsigned char ucBlockId, unsigned char ucMode, struct tdstBlockInfoPriv_* p_stMyBlocksInfo);
void Mmg_fn_vDisableAllocationError(void);
void Mmg_fn_vEnableAllocationError(void);
void Mmg_fn_vFirstInitMmgModule(unsigned char ucMaxNbChannel);
/* the sizes of the blocks were measured with pointers of 32 bits */
#define Mmg_M_ulBlockSize(ulSize) ((unsigned int)((ulSize) * (sizeof(void *) / 4)))

void Mmg_fn_vInitSpecificBlock(unsigned char _ucBlockId, unsigned char _ucModuleId, struct tdstBlockInfoPriv_ *_p_stMyBlocksInfo, unsigned int _ulSize, unsigned int _ulMaxNbStaticMalloc, unsigned char _ucAlignment, unsigned char _ucMode);
void Mmg_fn_vWhereIs(void* p_vPtr, unsigned short* p_uwModuleBlockId, void** pp_vBeginAdr);
void Mmg_fn_v_InitMmg(unsigned char ucModuleId, unsigned char ucMaxBlocksNb, unsigned int ulMaxNbDynamicMalloc);
void Mmg_fn_v_SetModeAlloc(unsigned char ucModuleId, unsigned char ucNewMode, unsigned char ucChannel);
void* fn_p_vDynAlloc(unsigned int ulSize, unsigned char ucChannel);
void* fn_p_vGenAlloc(unsigned int ulSize, unsigned char ucChannel);
void *fn_p_vStaAlloc(unsigned int ulSize, unsigned char ucChannel);
void fn_vGenFree(void* p_vMemBlock, unsigned char ucChannel);
void fn_vStaFree(void* p_vMemBlock, unsigned char ucChannel);

/* Specif */
void MMG_fn_vCreateCriticalSection(void);
void MMG_fn_vEnterCriticalSection(void);
void MMG_fn_vLeaveCriticalSection(void);
unsigned int MMG_fn_ulGetCurrentThreadId(void);

#define C_BlockWithFreeFlag 0
#define C_BlockWithoutFreeFlag 1
#define C_Check_AlignementFlag 4
#define C_Check_OverflowFlag 8
#define C_FillTheBlockWithCleanKeyFlag 2
#define C_p_cBlockNotValidKey ((char *)(size_t)0XFFFFFFFF)
#define C_ucFalse (0)
#define C_ucMmgDefaultChannel (0)
#define C_ucMmgDefaultGroup (0)
#define C_ucTrue (0xFF)
#define C_ulDefaultMaxNbDynamicMalloc (100000)
#define C_uwAllocSize ((int)sizeof(unitAlloc))
#define C_uwShiftAllocSize (sizeof(unitAlloc) == 8 ? 3 : 2)
#define E_ucDynamic (0xFF)
#define Mmg_MCreateCriticalSection() MMG_fn_vCreateCriticalSection()
#define Mmg_MEnterCriticalSection() MMG_fn_vEnterCriticalSection()
#define Mmg_MLeaveCriticalSection() MMG_fn_vLeaveCriticalSection()
#define Mmg_M_BigBoundSize(ulSize, ucAlignment) \
 \
        \
				 \
                if ( (ulSize) & (size_t)(ucAlignment-1)) {\
				 \
                  \
                  \
                (ulSize) = ((ulSize) & (~((size_t)(ucAlignment-1)))) + ucAlignment;\
                }
#define Mmg_M_InitMmg(ModuleName) Mmg_M_InitMmgV5_1_0(ModuleName, C_ulDefaultMaxNbDynamicMalloc)
#define Mmg_M_InitMmgV5_1_0(ModuleName, ulMaxNbDynamicMalloc) Mmg_fn_v_InitMmg(g_uc##ModuleName##ModuleId, E_uc##ModuleName##MaxBlocksNb, ulMaxNbDynamicMalloc)
#define Mmg_M_PrintBlockStatisticWithModuleId(ucModuleId, ucBlockId) \
	Mmg_fn_vPrintBlockStatistic (ucModuleId, g_a_p_stMmgModuleBlocksInfo[ucModuleId], ucBlockId);
#define Mmg_M_SetModeAlloc4Ch(ModuleAbreviation, ucNewMode, C_ucMmgDefaultChannel) Mmg_fn_v_SetModeAlloc(g_uc##ModuleAbreviation##ModuleId, ucNewMode, C_ucMmgDefaultChannel)
#define Mmg_M_UpdateLastError(uwMyErr, szPersonalTxt) Erm_M_UpdateLastError (Mmg, C_ucErmDefaultChannel, uwMyErr, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, szPersonalTxt);
#define Mmg_M_UpdateLastErrorWithCurrentModeInfo(uwMyErr, szPersonalTxt, ucChannel) Erm_M_UpdateLastError (Mmg, C_ucErmDefaultChannel, uwMyErr, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, szPersonalTxt);
#define Mmg_M_UpdateLastErrorWithModuleIdAnducModeReference(ucModuleId, ucMode, uwMyErr, szPersonalTxt) Erm_M_UpdateLastError (Mmg, C_ucErmDefaultChannel, uwMyErr, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, szPersonalTxt);
#define Mmg_M_ucIsStaticMode(ucChannel) ((g_d_stCurrentModeInfo[ucChannel]).ucMode!= E_ucDynamic)
#define Mmg_fn_p_vAlloc4Ch(ulSize, ucChannel) fn_p_vGenAlloc((ulSize), (ucChannel))
#define Mmg_fn_vFree4Ch(p_vMmgBlock, ucChannel) fn_vGenFree (p_vMmgBlock, ucChannel)
#define __CPAMMG_EXTERN extern
#define unitAlloc size_t        /* the size of a piece, or the address of the next free one */

void *__cdecl Mmg_fn_p_vGiveTheBeginingAddress(unsigned short uwModuleBlockId);
unsigned char __cdecl Mmg_fn_ucGiveChannelId(unsigned int ulThreadId, unsigned char ucGroupId);
void* fn_p_vGenRealloc(void* p_vMemBlock, unsigned int ulSize, unsigned char ucChannel);

struct tdstInformationHeaderOfBolckWithoutFree_{
        unsigned char ucBoundededHeaderSize;
        unsigned char ucAlignment;
        unsigned char ucMode;
};

struct tdstGeneralChannelsInfo_{
	unsigned char ucNbchannelUsed;
	unsigned char ucMAxNbChannel;
	struct tdstChannelInfo_ * d_stTabChannelInfo;
};

struct tdstChannelInfo_{
	unsigned int ulThreadId;
	unsigned char ucGroupId;
};

#endif
