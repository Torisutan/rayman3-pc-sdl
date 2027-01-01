#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "ActParam.h"
#include "IPT.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GAM.h"
#include "SCT.h"

#define M_ActionTableNewActionReturn(p_stInt, N) (M_ActionTableEntryN(p_stInt, N).ucNewActionReturn)
#define M_ActionTableNumNode(p_stInt, N)      (M_ActionTableEntryN(p_stInt, N).p_stNode)
#define M_ActionTableNumRule(p_stInt, N)      (M_ActionTableEntryN(p_stInt, N).ucNumRule)
#define M_ActionTableParam(p_stInt, N)        (M_ActionTableEntryN(p_stInt, N).stActionParam)
#define M_ActionTableUseActionReturn(p_stInt, N) (M_ActionTableEntryN(p_stInt, N).bUseDefaultActionReturn)
#define M_ActionTableUseFlag(p_stInt, N)      (M_ActionTableEntryN(p_stInt, N).bUsed)
#define M_ActionTableEntryN(p_stInt, N)       (M_TableEntry(M_ActionTable(p_stInt))[(N)])
#define M_ActionTable(p_stInt)                ((p_stInt)->p_stActionTable)
#define M_TableEntry(p_stTable)               ((p_stTable)->p_stEntry)

#define M_ActionTableCurrentEntry(p_stInt)    (M_ActionTable(p_stInt)->ucCurrentEntry)
#define M_ActionTableNbEntriesUsed(p_stInt)   (M_ActionTable(p_stInt)->ucNbEntriesUsed)
#define M_ActionTableNbEntries(p_stInt)       (M_TableNbEntries(M_ActionTable(p_stInt)))
#define M_IsActionTableUsed(p_stInt)          ((M_ActionTableNbEntriesUsed(p_stInt)!=0)?TRUE:FALSE)
#define M_TableNbEntries(p_stTable)           ((p_stTable)->ucNbEntries)

void __cdecl fn_vInitActionTableEntry(struct tdstIntelligence_ *p_stIntelligence, unsigned char ucNEntry, unsigned char ucNumRule, struct tdstNodeInterpret_ *p_stNode, unsigned char bfUsed);

unsigned char g_ucUseDefaultActionReturn;
unsigned char g_ucNewActionReturn;

unsigned char fn_ucIsRuleAndNodeInActionTable(struct tdstIntelligence_* p_stIntelligence, unsigned char ucNumRule, struct tdstNodeInterpret_* p_stNode)
{
    unsigned char ucNbEntries;
    unsigned char ucCurrentEntry;
    struct tdstActionTableEntry_* p_stEntry;

    ucNbEntries = p_stIntelligence->p_stActionTable->ucNbEntries;
    if (p_stIntelligence->p_stActionTable->ucNbEntriesUsed ? 1 : 0)
    {
        p_stEntry = p_stIntelligence->p_stActionTable->p_stEntry;
        for (ucCurrentEntry = 0; ucCurrentEntry < ucNbEntries; ucCurrentEntry++, p_stEntry++)
        {
            if (p_stEntry->bUsed)
            {
                if (p_stEntry->ucNumRule == ucNumRule)
                {
                    if (p_stEntry->p_stNode == p_stNode)
                    {
                        return ucCurrentEntry;
                    }
                }
            }
        }
    }
    return ucNbEntries;
}

unsigned char fn_ucFindPlaceInActionTable(struct tdstIntelligence_* p_stIntelligence)
{
    unsigned char ucCurrentEntry;
    unsigned char ucNbEntries;

    ucNbEntries = p_stIntelligence->p_stActionTable->ucNbEntries;
    if (p_stIntelligence->p_stActionTable->ucNbEntriesUsed < ucNbEntries)
    {
        struct tdstActionTableEntry_* p_stEntry;

        p_stEntry = &p_stIntelligence->p_stActionTable->p_stEntry[0];
        for (ucCurrentEntry = 0; ucCurrentEntry < ucNbEntries; ucCurrentEntry++, p_stEntry++)
        {
            if (!p_stEntry->bUsed)
            {
                return ucCurrentEntry;
            }
        }
    }
    return ucNbEntries;
}

void __cdecl fn_vUseCurrentActionTableEntry(struct tdstIntelligence_ *p_stIntelligence, unsigned char ucNRule,
                                            struct tdstNodeInterpret_ *p_stNode)
{
    unsigned char ucCurrentEntry = M_ActionTableCurrentEntry(p_stIntelligence);
    if (!M_ActionTableUseFlag(p_stIntelligence, ucCurrentEntry))
    {
        fn_vInitActionTableEntry(p_stIntelligence, ucCurrentEntry, ucNRule, p_stNode, 1);
        M_ActionTableNbEntriesUsed(p_stIntelligence)++;
    }
}

void __cdecl fn_vInitActionTableEntry(struct tdstIntelligence_ *p_stIntelligence, unsigned char ucNEntry,
                                      unsigned char ucNumRule, struct tdstNodeInterpret_ *p_stNode,
                                      unsigned char bfUsed)
{
    M_ActionTableUseActionReturn(p_stIntelligence, ucNEntry) = g_ucUseDefaultActionReturn;
    M_ActionTableNewActionReturn(p_stIntelligence, ucNEntry) = g_ucNewActionReturn;
    M_ActionTableUseFlag(p_stIntelligence, ucNEntry)         = bfUsed;
    M_ActionTableNumNode(p_stIntelligence, ucNEntry)         = p_stNode;
    M_ActionTableNumRule(p_stIntelligence, ucNEntry)         = ucNumRule;
    memset(&(M_ActionTableParam(p_stIntelligence,ucNEntry)),0,sizeof(M_ActionTableParam(p_stIntelligence,ucNEntry)));
}

void __cdecl fn_vUnuseCurrentActionTableEntry(struct tdstIntelligence_ *p_stIntelligence)
{
    unsigned char ucCurrentEntry = M_ActionTableCurrentEntry(p_stIntelligence);
    if (M_ActionTableUseFlag(p_stIntelligence, ucCurrentEntry))
    {
        fn_vInitActionTableEntry(p_stIntelligence, ucCurrentEntry, 0, NULL, 0);
        M_ActionTableNbEntriesUsed(p_stIntelligence)--;
    }
}

void __cdecl fn_vUnuseAllRulesWhichHaveGreaterNumRule(struct tdstIntelligence_ *p_stIntelligence,
                                                      unsigned char ucNumRule)
{
    unsigned char ucNbEntries = M_ActionTableNbEntries(p_stIntelligence);

    if (M_IsActionTableUsed(p_stIntelligence))
    {
        unsigned char            ucCurrentEntry;
        struct tdstActionTableEntry_ *p_stEntry = &M_ActionTableEntryN(p_stIntelligence, 0);

        for (ucCurrentEntry = 0; ucCurrentEntry < ucNbEntries; ucCurrentEntry++, p_stEntry++)
        {
            if (p_stEntry->bUsed)
            {
                if (p_stEntry->ucNumRule > ucNumRule)
                {
                    fn_vInitActionTableEntry(p_stIntelligence, ucCurrentEntry, 0, NULL, 0);
                    M_ActionTableNbEntriesUsed(p_stIntelligence)--;
                }
            }
        }
    }
}

void __cdecl fn_vUnuseAllRulesFromSchedule(struct tdstIntelligence_ *p_stIntelligence)
{
    unsigned char ucNbEntries;

    if (M_IsActionTableUsed(p_stIntelligence))
    {
        unsigned char            ucCurrentEntry;
        struct tdstActionTableEntry_ *p_stEntry;

        ucNbEntries = M_ActionTableNbEntries(p_stIntelligence);
        p_stEntry   = &M_ActionTableEntryN(p_stIntelligence, 0);

        for (ucCurrentEntry = 0; ucCurrentEntry < ucNbEntries; ucCurrentEntry++, p_stEntry++)
        {
            if (p_stEntry->bUsed)
            {
                if (p_stEntry->ucNumRule == 0)
                {
                    fn_vInitActionTableEntry(p_stIntelligence, ucCurrentEntry, 0, NULL, 0);
                    ucNbEntries--;
                }
            }
        }
        M_ActionTableNbEntriesUsed(p_stIntelligence) = ucNbEntries;
    }
}

void fn_vInitActionTable(struct tdstIntelligence_ *p_stIntelligence)
{
    unsigned char ucNEntry;
    unsigned char ucNbEntries;

    M_ActionTableNbEntriesUsed(p_stIntelligence) = 0;
    M_ActionTableCurrentEntry(p_stIntelligence) = 0;
    ucNbEntries = M_ActionTableNbEntries(p_stIntelligence);
    for (ucNEntry = 0; ucNEntry < ucNbEntries; ucNEntry++)
    {
        fn_vInitActionTableEntry(p_stIntelligence, ucNEntry, 0, NULL, 0);
    }
}

struct tdstNodeInterpret_* fn_p_stGetTableAction(struct tdstIntelligence_* p_stIntelligence, unsigned char ucNEntry)
{
    struct tdstActionTableEntry_* p_stEntry = &p_stIntelligence->p_stActionTable->p_stEntry[ucNEntry];

    g_ucUseDefaultActionReturn = p_stEntry->bUseDefaultActionReturn;
    g_ucNewActionReturn = p_stEntry->ucNewActionReturn;
    return p_stEntry->p_stNode;
}

void fn_vSetActionParamxValue(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso, MTH_tdxReal xValue)
{
    struct AI_tdstMind_* p_stMind = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
    struct tdstActionTable_* p_stActionTable = (p_stMind->bDoingIntel ? p_stMind->p_stIntelligence : p_stMind->p_stReflex)->p_stActionTable;

    p_stActionTable->p_stEntry[p_stActionTable->ucCurrentEntry].stActionParam.a_uParam[ucN].xValue = xValue;
}
