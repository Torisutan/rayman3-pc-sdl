#undef _DLL
#include <stdio.h>
#include <string.h>
#include "SND/sndldbin.hpp"
#include "SND/sndcbankdesc.hpp"
#include "SND/sndctextfilesrc.hpp"
#include "SND/snddatadirectory.hpp"
#include "SND/sndclink.hpp"

using namespace usnd;

typedef sset<CUUID, CLesser> tdoIdSet;
typedef sset<sstring>        tdoNameSet;

static tdoNameSet gs_oBankNames;
static tdoIdSet   gs_oListToLoad;
static bool       gs_bLoadWholeBanks = false;     /* the .hxc files instead of the ids of the .bnh files */

SndBool SND_CALL SND_fn_bInitDataLoadSnd(char *szName)
{
    SndBool b_Answer = true;
    char    ch_Name[1024];
    char    ch_Path[1024];

    fn_bSetLanguage();

    sprintf(ch_Name, "%s.def", szName);
    if (SND_fn_bResolveFileName(ch_Name, ch_Path))
    {
        CTextFileSrc o_File(ch_Path);

        gs_bLoadWholeBanks = false;
        sstring o_Sentence("");

        while (b_Answer)
            b_Answer = o_File.mfn_bRead(o_Sentence) && SND_fn_bResolveFileName(o_Sentence.c_str(), ch_Name)
                && g_oIdObjLoader.f_bLoadBank(ch_Name);
    }
    else
        gs_bLoadWholeBanks = true;
    return b_Answer;
}

SndBool SND_CALL SND_fn_bDesInitDataLoadSnd(void)
{
    g_oIdObjLoader.fv_FlushCache();
    g_oIdObjLoader.f_vClearIndex();
    return true;
}

static inline unsigned char fn_s8Digit(unsigned char s8_Digit)
{
    unsigned char s8_Answer;

    if (s8_Digit >= '0' && s8_Digit <= '9')
        s8_Answer = s8_Digit - '0';
    else if (s8_Digit >= 'A' && s8_Digit <= 'F')
        s8_Answer = s8_Digit - 'A' + 10;
    else if (s8_Digit >= 'a' && s8_Digit <= 'f')
        s8_Answer = s8_Digit - 'a' + 10;
    else
        s8_Answer = 0;
    return s8_Answer;
}

static unsigned int fn_uiReadHexa8(const char *pch)
{
    return (((((((((((((fn_s8Digit(pch[0]) << 4) | fn_s8Digit(pch[1])) << 4) | fn_s8Digit(pch[2])) << 4) | fn_s8Digit(pch[3])) << 4)
        | fn_s8Digit(pch[4])) << 4) | fn_s8Digit(pch[5])) << 4) | fn_s8Digit(pch[6])) << 4) | fn_s8Digit(pch[7]);
}

SndBool SND_CALL SND_fn_bLoadBank(char *pch_NameWithoutExt)
{
    SndBool b_Answer = true;
    char    ch_Name[1024];
    char    ch_Path[1024];

    if (gs_bLoadWholeBanks)
    {
        sprintf(ch_Name, "%s.hxc", pch_NameWithoutExt);
        if (SND_fn_bResolveFileName(ch_Name, ch_Path))
            gs_oBankNames.insert(sstring(ch_Path));
        else
            b_Answer = false;
    }
    else
    {
        sprintf(ch_Name, "%s.bnh", pch_NameWithoutExt);
        if (SND_fn_bResolveFileName(ch_Name, ch_Path))
        {
            CTextFileSrc o_File(ch_Path);
            sstring      o_Sentence("");

            while (true)
            {
                if (!o_File.mfn_bRead(o_Sentence))
                    break;
                const char *pch = o_Sentence.c_str();

                gs_oListToLoad.insert(CUUID(fn_uiReadHexa8(pch + 9), fn_uiReadHexa8(pch + 21)));
            }
        }
        else
            b_Answer = false;
    }
    return b_Answer;
}

SndBool SND_CALL SND_fn_bUnloadBank(char *pIdStr)
{
    SndBool b_Answer = false;

    if (CBankDescCont::mfn_roGetInstance().mfn_bRemoveBankDesc(pIdStr))
        b_Answer = true;

    g_oIdObjLoader.fv_FlushCache();
    g_oIdObjLoader.f_vClearIndex();
    SND_fn_vClearLastTheme();
    return b_Answer;
}

void SND_CALL SND_fn_vFinishLoad(char *pIdStr)
{
    CBankDesc *po_BankDesc = CBankDescCont::mfn_roGetInstance().mfn_poAddBankDesc(pIdStr);

    if (po_BankDesc)
    {
        if (gs_bLoadWholeBanks)
        {
            tdoNameSet::iterator it;

            for (it = gs_oBankNames.begin(); it != gs_oBankNames.end(); it++)
            {
                if (g_oIdObjLoader.f_bLoadBank((*it).c_str()) == true)
                {
                    CIdObjIndex::iterator o_It;

                    for (o_It = g_oIdObjLoader.m_oIndex.begin(); o_It != g_oIdObjLoader.m_oIndex.end(); o_It++)
                        if (!strcmp((*o_It).second.f_czGetClassName(), "CEventResData"))
                            po_BankDesc->mfn_poAddCResData((*o_It).first);
                    g_oIdObjLoader.fv_FlushCache();
                    g_oIdObjLoader.f_vClearIndex();
                }
            }
            gs_oBankNames.clear();
        }
        else
        {
            tdoIdSet::iterator it;

            for (it = gs_oListToLoad.begin(); it != gs_oListToLoad.end(); it++)
                po_BankDesc->mfn_poAddCResData(*it);
            gs_oListToLoad.clear();
        }
    }
}

SND_tdstBlockEvent *SND_CALL SND_fn_pstGetBlockEventFromId(unsigned int u32_EvtId)
{
    return (SND_tdstBlockEvent *)CIdObjPtrMgr::fs_roGetInst().f_poGetIdObj(CUUID(1, u32_EvtId));
}
