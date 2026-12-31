#include "SND/sndcbankdesc.hpp"

using namespace usnd;

CIdObjLoader usnd::g_oIdObjLoader;

CIdObj *CBankDesc::mfn_poAddCResData(const CUUID &ro_cuuid)
{
    CIdObj *po_Answer;

    if (!mfn_bIsKnown(ro_cuuid))
        insert(ro_cuuid);

    po_Answer = CIdObjPtrMgr::fs_roGetInst().f_poGetIdObj(ro_cuuid);
    if (po_Answer)
        return po_Answer;

    po_Answer = g_oIdObjLoader.f_poLoadIdObj(ro_cuuid);
    if (po_Answer)
    {
        CUUID aId[20];
        int   nb;
        int   nbLoaded;

        /* FIX(BUGS.md#102): what no bank has stays pending for ever */
        do
        {
            nbLoaded = 0;
            nb = CIdObjPtrMgr::fs_roGetInst().f_uiGetPendingReferences(aId, 20);
            if (nb > 20)
                nb = 20;
            g_oIdObjLoader.f_vPreloadObjects(aId, nb);
            for (int i = 0; i < nb; i++)
            {
                CIdObj *po_Obj = CIdObjPtrMgr::fs_roGetInst().f_poGetIdObj(ro_cuuid);

                if (CIdObjPtrMgr::fs_roGetInst().f_poGetIdObj(aId[i]))
                    nbLoaded++;
                if (po_Obj && find(aId[i]) == end() && po_Obj->fv_roGetClassInfo().f_bIsKindOf("CResData"))
                    insert(aId[i]);
            }
        }
        while (nbLoaded != 0);
    }
    return po_Answer;
}

CBankDesc::~CBankDesc()
{
    iterator it;

    for (it = begin(); it != end(); it++)
    {
        CIdObj *po_Obj = CIdObjPtrMgr::fs_roGetInst().f_poGetIdObj(*it);

        if (po_Obj)
            delete po_Obj;
    }
}
