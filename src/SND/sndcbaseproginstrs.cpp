#include "SND/sndproginstrs.hpp"
#include "SND/sndresdata.hpp"

using namespace usnd;

void usnd::CBaseProgInstrs::fs_vErrorFn(CProgExecContext &ro_Context)
{
    ro_Context.m_uiCodePos = ro_Context.m_uiCodeSize + 2;
}

void usnd::CBaseProgInstrs::fs_vError(CProgExecContext &ro_Context, const char *cz_Message)
{
}

void usnd::CBaseProgInstrs::fs_vWarning(CProgExecContext &ro_Context, const char *cz_Message)
{
}

void usnd::CBaseProgInstrs::fs_vReadInt(CProgExecContext &ro_Context, int &ri_Value)
{
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandInt:
        ri_Value = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandLocal:
    case eOperandLocalConst:
        ri_Value = *(int *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandProgGlobal:
    case eOperandProgGlobalConst:
        ri_Value = *(int *)&ro_Context.m_p_ucGlobals[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandParam:
        ri_Value = *(int *)&ro_Context.m_p_ucParams[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandOutParam:
    case eOperandOutParamConst:
    {
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bool bOk = false;

        switch (((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_eType)
        {
        case eOutParamPointer:
        {
            int oValue = *(int *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            ri_Value = oValue;
            bOk = true;
            break;
        }
        case eOutParamVar:
        {
            TTypedVar<int> *poVar = (TTypedVar<int> *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eInt)
            {
                int oValue = poVar->f_oGetValue();
                ri_Value = oValue;
                bOk = true;
            }
            break;
        }
        }
        if (!bOk)
        {
            ri_Value = 0;
        }
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case eOperandGlobalVar:
    case eOperandGlobalVarConst:
    {
        bool bOk = false;
        CVarAccess *poAccess = ro_Context.m_poGlobVarAcc;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            TTypedVar<int> *poVar = (TTypedVar<int> *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eInt)
            {
                int oValue = poVar->f_oGetValue();
                ri_Value = oValue;
                bOk = true;
            }
        }
        if (!bOk)
        {
            ri_Value = 0;
        }
        return;
    }
    case eOperandOwnerVar:
    case eOperandOwnerVarConst:
    {
        bool bOk = false;
        CVarAccess *poAccess = ro_Context.m_poOwnerVarAcc;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            TTypedVar<int> *poVar = (TTypedVar<int> *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eInt)
            {
                int oValue = poVar->f_oGetValue();
                ri_Value = oValue;
                bOk = true;
            }
        }
        if (!bOk)
        {
            ri_Value = 0;
        }
        return;
    }
    default:
    {
        ro_Context.m_uiCodePos += 6;
        ri_Value = 0;
    }
        return;
    }
}

void usnd::CBaseProgInstrs::fs_vReadFloat(CProgExecContext &ro_Context, float &rf_Value)
{
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandFloat:
    {
        float fValue = *(float *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        rf_Value = fValue;
    }
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandLocal:
    case eOperandLocalConst:
    {
        float fValue = *(float *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];

        rf_Value = fValue;
    }
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandProgGlobal:
    case eOperandProgGlobalConst:
    {
        float fValue = *(float *)&ro_Context.m_p_ucGlobals[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];

        rf_Value = fValue;
    }
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandParam:
    {
        float fValue = *(float *)&ro_Context.m_p_ucParams[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];

        rf_Value = fValue;
    }
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandOutParam:
    case eOperandOutParamConst:
    {
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bool bOk = false;

        switch (((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_eType)
        {
        case eOutParamPointer:
        {
            float oValue = *(float *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            rf_Value = oValue;
            bOk = true;
            break;
        }
        case eOutParamVar:
        {
            TTypedVar<float> *poVar = (TTypedVar<float> *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eFloat)
            {
                rf_Value = poVar->f_oGetValue();
                bOk = true;
            }
            break;
        }
        }
        if (!bOk)
        {
            rf_Value = 0.0f;
        }
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case eOperandGlobalVar:
    case eOperandGlobalVarConst:
    {
        bool bOk = false;
        CVarAccess *poAccess = ro_Context.m_poGlobVarAcc;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            TTypedVar<float> *poVar = (TTypedVar<float> *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eFloat)
            {
                rf_Value = poVar->f_oGetValue();
                bOk = true;
            }
        }
        if (!bOk)
        {
            rf_Value = 0.0f;
        }
        return;
    }
    case eOperandOwnerVar:
    case eOperandOwnerVarConst:
    {
        bool bOk = false;
        CVarAccess *poAccess = ro_Context.m_poOwnerVarAcc;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            TTypedVar<float> *poVar = (TTypedVar<float> *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eFloat)
            {
                rf_Value = poVar->f_oGetValue();
                bOk = true;
            }
        }
        if (!bOk)
        {
            rf_Value = 0.0f;
        }
        return;
    }
    default:
    {
        ro_Context.m_uiCodePos += 6;
        rf_Value = 0.0f;
    }
        return;
    }
}

void usnd::CBaseProgInstrs::fs_vReadString(CProgExecContext &ro_Context, const char *&rcz_Value)
{
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandString:
        rcz_Value = ro_Context.m_czStrings + *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandLocal:
    case eOperandLocalConst:
    {
        sstring *poString = *(SND_M_ProgRef(sstring) *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];

        if (!poString)
            rcz_Value = "";
        else
            rcz_Value = poString->c_str();
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case eOperandProgGlobal:
    case eOperandProgGlobalConst:
    {
        sstring *poString = *(SND_M_ProgRef(sstring) *)&ro_Context.m_p_ucGlobals[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];

        if (!poString)
            rcz_Value = "";
        else
            rcz_Value = poString->c_str();
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case eOperandParam:
        rcz_Value = (*(SND_M_ProgRef(sstring) *)&ro_Context.m_p_ucParams[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]])->c_str();
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandOutParam:
    case eOperandOutParamConst:
    {
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bool bOk = false;

        switch (((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_eType)
        {
        case eOutParamPointer:
            rcz_Value = (*(SND_M_ProgRef(sstring) *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue)->c_str();
            bOk = true;
            break;
        case eOutParamVar:
        {
            TTypedVar<sstring> *poVar = (TTypedVar<sstring> *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eString)
            {
                rcz_Value = poVar->f_oGetValue().c_str();
                bOk = true;
            }
            break;
        }
        }
        if (!bOk)
        {
            rcz_Value = "";
        }
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case eOperandGlobalVar:
    case eOperandGlobalVarConst:
    {
        bool bOk = false;
        CVarAccess *poAccess = ro_Context.m_poGlobVarAcc;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            TTypedVar<sstring> *poVar = (TTypedVar<sstring> *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eString)
            {
                rcz_Value = poVar->f_oGetValue().c_str();
                bOk = true;
            }
        }
        if (!bOk)
        {
            rcz_Value = "";
        }
        return;
    }
    case eOperandOwnerVar:
    case eOperandOwnerVarConst:
    {
        bool bOk = false;
        CVarAccess *poAccess = ro_Context.m_poOwnerVarAcc;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            TTypedVar<sstring> *poVar = (TTypedVar<sstring> *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eString)
            {
                rcz_Value = poVar->f_oGetValue().c_str();
                bOk = true;
            }
        }
        if (!bOk)
        {
            rcz_Value = "";
        }
        return;
    }
    default:
    {
        ro_Context.m_uiCodePos += 6;
        rcz_Value = "";
    }
        return;
    }
}

void usnd::CBaseProgInstrs::fs_vWriteString(CProgExecContext &ro_Context, unsigned char *&rp_ucBase, unsigned int &rui_Offset)
{
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandLocal:
        rui_Offset = ro_Context.m_uiStackPos - *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        rp_ucBase = ro_Context.m_p_ucStack;
        ro_Context.m_uiCodePos += 6;
        break;
    case eOperandProgGlobal:
        rui_Offset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        rp_ucBase = ro_Context.m_p_ucGlobals;
        ro_Context.m_uiCodePos += 6;
        break;
    default:
    {
        ro_Context.m_uiCodePos += 6;
        rp_ucBase = 0;
    }
        break;
    }
}

void usnd::CBaseProgInstrs::fs_vReadObj(CProgExecContext &ro_Context, CResObj *&rpo_Value)
{
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandLocal:
    case eOperandLocalConst:
        rpo_Value = *(SND_M_ProgRef(CResObj) *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandProgGlobal:
    case eOperandProgGlobalConst:
        rpo_Value = *(SND_M_ProgRef(CResObj) *)&ro_Context.m_p_ucGlobals[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandParam:
        rpo_Value = *(SND_M_ProgRef(CResObj) *)&ro_Context.m_p_ucParams[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandOutParam:
    case eOperandOutParamConst:
    {
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bool bNull = true;

        switch (((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_eType)
        {
        case eOutParamPointer:
            rpo_Value = *(SND_M_ProgRef(CResObj) *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;
            bNull = rpo_Value == 0;
            break;
        case eOutParamVar:
            rpo_Value = ((CObjectVar *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue)->f_poGetValue();
            bNull = false;
            break;
        }
        if (bNull)
            rpo_Value = 0;
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case eOperandGlobalVar:
    case eOperandGlobalVarConst:
    {
        CVarAccess *poAccess = ro_Context.m_poGlobVarAcc;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bool bOk = false;

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            CObjectVar *poVar = (CObjectVar *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->m_poType->f_eGetType() == 3)
            {
                rpo_Value = poVar->f_poGetValue();
                bOk = true;
            }
        }
        if (!bOk)
            rpo_Value = 0;
        return;
    }
    case eOperandOwnerVar:
    case eOperandOwnerVarConst:
    {
        CVarAccess *poAccess = ro_Context.m_poOwnerVarAcc;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bool bOk = false;

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            CObjectVar *poVar = (CObjectVar *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->m_poType->f_eGetType() == 3)
            {
                rpo_Value = poVar->f_poGetValue();
                bOk = true;
            }
        }
        if (!bOk)
            rpo_Value = 0;
        return;
    }
    default:
    {
        ro_Context.m_uiCodePos += 6;
        rpo_Value = 0;
    }
        return;
    }
}

void usnd::CBaseProgInstrs::fs_vReadChar(CProgExecContext &ro_Context, unsigned char &ruc_Value)
{
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandChar:
        ruc_Value = *(unsigned char *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        ro_Context.m_uiCodePos += 3;
        return;
    case eOperandLocal:
    case eOperandLocalConst:
        ruc_Value = *(unsigned char *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandProgGlobal:
    case eOperandProgGlobalConst:
        ruc_Value = *(unsigned char *)&ro_Context.m_p_ucGlobals[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandParam:
        ruc_Value = *(unsigned char *)&ro_Context.m_p_ucParams[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandOutParam:
    case eOperandOutParamConst:
    {
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bool bOk = false;

        switch (((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_eType)
        {
        case eOutParamPointer:
        {
            unsigned char *p_ucValue = (unsigned char *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;
            ruc_Value = *p_ucValue;
            bOk = true;
            break;
        }
        case eOutParamVar:
        {
            TTypedVar<char> *poVar = (TTypedVar<char> *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eChar)
            {
                ruc_Value = poVar->f_oGetValue();
                bOk = true;
            }
            break;
        }
        }
        if (!bOk)
        {
            ruc_Value = ' ';
        }
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case eOperandGlobalVar:
    case eOperandGlobalVarConst:
    {
        bool bOk = false;
        CVarAccess *poAccess = ro_Context.m_poGlobVarAcc;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            TTypedVar<char> *poVar = (TTypedVar<char> *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eChar)
            {
                ruc_Value = poVar->f_oGetValue();
                bOk = true;
            }
        }
        if (!bOk)
        {
            ruc_Value = ' ';
        }
        return;
    }
    case eOperandOwnerVar:
    case eOperandOwnerVarConst:
    {
        bool bOk = false;
        CVarAccess *poAccess = ro_Context.m_poOwnerVarAcc;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            TTypedVar<char> *poVar = (TTypedVar<char> *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eChar)
            {
                ruc_Value = poVar->f_oGetValue();
                bOk = true;
            }
        }
        if (!bOk)
        {
            ruc_Value = ' ';
        }
        return;
    }
    default:
    {
        ro_Context.m_uiCodePos += 6;
        ruc_Value = ' ';
    }
        return;
    }
}

void usnd::CBaseProgInstrs::fs_vReadBool(CProgExecContext &ro_Context, bool &rb_Value)
{
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandBool:
        rb_Value = *(unsigned char *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2] != 0;
        ro_Context.m_uiCodePos += 3;
        return;
    case eOperandLocal:
    case eOperandLocalConst:
        rb_Value = *(unsigned char *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]] != 0;
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandProgGlobal:
    case eOperandProgGlobalConst:
        rb_Value = *(unsigned char *)&ro_Context.m_p_ucGlobals[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]] != 0;
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandParam:
        rb_Value = *(unsigned char *)&ro_Context.m_p_ucParams[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]] != 0;
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandOutParam:
    case eOperandOutParamConst:
    {
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bool bOk = false;

        switch (((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_eType)
        {
        case eOutParamPointer:
        {
            unsigned char *p_ucValue = (unsigned char *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;
            rb_Value = *p_ucValue != 0;
            bOk = true;
            break;
        }
        case eOutParamVar:
        {
            TTypedVar<bool> *poVar = (TTypedVar<bool> *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eBool)
            {
                bool oValue = poVar->f_oGetValue();
                rb_Value = oValue;
                bOk = true;
            }
            break;
        }
        }
        if (!bOk)
        {
            rb_Value = false;
        }
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case eOperandGlobalVar:
    case eOperandGlobalVarConst:
    {
        bool bOk = false;
        CVarAccess *poAccess = ro_Context.m_poGlobVarAcc;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            TTypedVar<bool> *poVar = (TTypedVar<bool> *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eBool)
            {
                bool oValue = poVar->f_oGetValue();
                rb_Value = oValue;
                bOk = true;
            }
        }
        if (!bOk)
        {
            rb_Value = false;
        }
        return;
    }
    case eOperandOwnerVar:
    case eOperandOwnerVarConst:
    {
        bool bOk = false;
        CVarAccess *poAccess = ro_Context.m_poOwnerVarAcc;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            TTypedVar<bool> *poVar = (TTypedVar<bool> *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eBool)
            {
                bool oValue = poVar->f_oGetValue();
                rb_Value = oValue;
                bOk = true;
            }
        }
        if (!bOk)
        {
            rb_Value = false;
        }
        return;
    }
    default:
    {
        ro_Context.m_uiCodePos += 6;
        rb_Value = false;
    }
        return;
    }
}

void usnd::CBaseProgInstrs::fs_vReadEnum(CProgExecContext &ro_Context, unsigned short &ruw_Value)
{
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandEnum:
        ruw_Value = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        ro_Context.m_uiCodePos += 4;
        return;
    case eOperandLocal:
    case eOperandLocalConst:
        ruw_Value = *(unsigned short *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandProgGlobal:
    case eOperandProgGlobalConst:
        ruw_Value = *(unsigned short *)&ro_Context.m_p_ucGlobals[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandParam:
        ruw_Value = *(unsigned short *)&ro_Context.m_p_ucParams[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandOutParam:
    case eOperandOutParamConst:
    {
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bool bOk = false;

        switch (((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_eType)
        {
        case eOutParamPointer:
        {
            unsigned short oValue = *(unsigned short *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            ruw_Value = oValue;
            bOk = true;
            break;
        }
        }
        if (!bOk)
        {
            ruw_Value = 0;
        }
        ro_Context.m_uiCodePos += 6;
        return;
    }
    default:
    {
        ro_Context.m_uiCodePos += 6;
        ruw_Value = 0;
    }
        return;
    }
}

void usnd::CBaseProgInstrs::fs_vReadStringRef(CProgExecContext &ro_Context, sstring *&rpo_Value)
{
    switch (*(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos])
    {
    case eOperandLocal:
    case eOperandLocalConst:
        rpo_Value = *(SND_M_ProgRef(sstring) *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        break;
    case eOperandProgGlobal:
    case eOperandProgGlobalConst:
        rpo_Value = *(SND_M_ProgRef(sstring) *)&ro_Context.m_p_ucGlobals[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        break;
    case eOperandParam:
        rpo_Value = *(SND_M_ProgRef(sstring) *)&ro_Context.m_p_ucParams[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        break;
    default:
        ro_Context.m_uiCodePos += 6;
        rpo_Value = 0;
        break;
    }
}

void usnd::CBaseProgInstrs::fs_vReadResId(CProgExecContext &ro_Context, CUUID &ro_Value)
{
    switch (*(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos])
    {
    case eOperandResId:
        ro_Value.m_uiHighWord = fn_oReadValue<unsigned int>(ro_Context.m_p_ucCode, ro_Context.m_uiCodePos + 2);
        ro_Value.m_uiLowWord = fn_oReadValue<unsigned int>(ro_Context.m_p_ucCode, ro_Context.m_uiCodePos + 6);
        ro_Context.m_uiCodePos += 10;
        return;
    case eOperandLocal:
    case eOperandLocalConst:
    {
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Value.m_uiHighWord = fn_oReadValue<unsigned int>(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos - iOffset);
        ro_Value.m_uiLowWord = fn_oReadValue<unsigned int>(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos - iOffset + 4);
        ro_Context.m_uiCodePos += 2;
        return;
    }
    case eOperandProgGlobal:
    case eOperandProgGlobalConst:
    {
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Value.m_uiHighWord = fn_oReadValue<unsigned int>(ro_Context.m_p_ucGlobals, iOffset);
        ro_Value.m_uiLowWord = fn_oReadValue<unsigned int>(ro_Context.m_p_ucGlobals, iOffset + 4);
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case eOperandParam:
    {
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Value.m_uiHighWord = fn_oReadValue<unsigned int>(ro_Context.m_p_ucParams, iOffset);
        ro_Value.m_uiLowWord = fn_oReadValue<unsigned int>(ro_Context.m_p_ucParams, iOffset + 4);
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case eOperandOutParam:
    case eOperandOutParamConst:
    {
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bool bOk = false;

        switch (((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_eType)
        {
        case eOutParamPointer:

            ro_Value.m_uiHighWord = **(SND_M_ProgRef(unsigned int) *)&ro_Context.m_p_ucParams[iOffset + 4];
            ro_Value.m_uiLowWord = **(SND_M_ProgRef(unsigned int) *)&ro_Context.m_p_ucParams[iOffset + 8];
            bOk = true;
            break;
        case eOutParamVar:
        {
            CResIdVar *poVar = (CResIdVar *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eResIdVar)
            {
                ro_Value = poVar->f_roGetValue();
                bOk = true;
            }
            break;
        }
        }
        if (!bOk)
            ro_Value = CUUID::ms_NULL;
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case eOperandGlobalVar:
    case eOperandGlobalVarConst:
    {
        CVarAccess *poAccess = ro_Context.m_poGlobVarAcc;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bool bOk = false;

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            CResIdVar  *poVar = (CResIdVar *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eResIdVar)
            {
                ro_Value = poVar->f_roGetValue();
                bOk = true;
            }
        }
        if (!bOk)
            ro_Value = CUUID::ms_NULL;
        return;
    }
    case eOperandOwnerVar:
    case eOperandOwnerVarConst:
    {
        CVarAccess *poAccess = ro_Context.m_poOwnerVarAcc;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bool bOk = false;

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            CResIdVar  *poVar = (CResIdVar *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eResIdVar)
            {
                ro_Value = poVar->f_roGetValue();
                bOk = true;
            }
        }
        if (!bOk)
            ro_Value = CUUID::ms_NULL;
        return;
    }
    default:
        ro_Context.m_uiCodePos += 6;
        ro_Value = CUUID::ms_NULL;
        return;
    }
}
