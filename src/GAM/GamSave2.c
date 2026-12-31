#include <stdio.h>
#include <sys/stat.h>
#include <stdlib.h>
#include "GAM.h"
#include "MMG.h"

#include "FIL.h"
#include "FIL/Specif/PC_File.h"
#include "DPT/DPT.h"
#include "AI/AIGame/Specif/AITools.h"
#include "FIL/Specif/path.h"

unsigned char g_ucSAV2ModuleId = 0xFF;
unsigned long SAV2_g_ulKey;
ACP_tdxBool SAV2_g_bKeyIsInFile;
char* SAV2_g_p_cBuffer;
unsigned long SAV2_g_ulBufferSize;
unsigned long SAV2_g_ulBufferPos;


void SAV2_fn_vActualizeMenuOptionsBeforeSave(void);

char SAV2_g_szSaveAfterTransition[256] = "";
struct tdstEnvValue_ g_aEnvValue[C_NbEnv];
unsigned char SAV2_ExitCode = 0;
FIL_tdxHandleToFileNameList SAV2_g_hExistSaveOnDisk = NULL;
unsigned int g_UserWarnedAboutAutoSave = 0;
struct tdstBlockInfoPriv_* g_a_p_stMmgModuleBlocksInfo[255];
unsigned char SAV2_g_ulSizeByType[7];
char SAV2_g_LevelNameAfterReinitToSave[20];
struct SAV2_tdstList_ SAV2_g_stList;

void SAV2_fn_vFirstInit(void)
{
    if (g_ucSAV2ModuleId == 0xff)
        g_ucSAV2ModuleId = Erm_fn_ucInitErrMsg();
    Mmg_fn_v_InitMmg(g_ucSAV2ModuleId, 1, 100000);
    Mmg_fn_vInitSpecificBlock(0, g_ucSAV2ModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucSAV2ModuleId], 0x20000, 100000, 4, 12);
    LST2_M_DynamicInitAnchor(&SAV2_g_stList.SAV2_ListAnchor);
    SAV2_g_ulSizeByType[1] = 1;
    SAV2_g_ulSizeByType[2] = 2;
    SAV2_g_ulSizeByType[3] = 4;
    SAV2_g_ulSizeByType[4] = 4;
    SAV2_g_ulSizeByType[5] = 4;
    SAV2_g_ulSizeByType[6] = 4;
}

void SAV2_fn_vLastDesInit(void)
{
    Mmg_fn_vDeleteBlock(0, g_ucSAV2ModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucSAV2ModuleId]);
}

void* SAV2_fn_p_vMalloc(unsigned int ulSize)
{
    void* p_vPtr;

    Mmg_fn_v_SetModeAlloc(g_ucSAV2ModuleId, 0, 0);
    p_vPtr = fn_p_vGenAlloc(ulSize, 0);
    if (p_vPtr != NULL)
        memset(p_vPtr, 0, ulSize);
    return p_vPtr;
}

void SAV2_fn_vFree(void *p_vData)
{
    if (p_vData != NULL)
    {
        Mmg_fn_v_SetModeAlloc(g_ucSAV2ModuleId, 0, 0);
        fn_vGenFree(p_vData, 0);
    }
}

void SAV2_fn_vFindGoodTypeAndOptionsFromString(char* p_szElementOptions, enum SAV2_tdeDataType_* p_ucType, ACP_tdxBool * p_bStatic, ACP_tdxBool * p_bSave)
{
    *p_ucType = SAV2_eU8;
    *p_bStatic = 0;
    *p_bSave = 0;

    if ((strchr(p_szElementOptions, 'S') != NULL) || (strchr(p_szElementOptions, 's') != NULL))
        *p_bStatic = 1;
    else if ((strchr(p_szElementOptions, 'D') != NULL) || (strchr(p_szElementOptions, 'd') != NULL))
        *p_bStatic = 0;

    if ((strchr(p_szElementOptions, 'O') != NULL) || (strchr(p_szElementOptions, 'o') != NULL))
        *p_bSave = 1;
    else if ((strchr(p_szElementOptions, 'N') != NULL) || (strchr(p_szElementOptions, 'n') != NULL))
        *p_bSave = 0;

    if ((strchr(p_szElementOptions, 'C') != NULL) || (strchr(p_szElementOptions, 'c') != NULL))
        *p_ucType = SAV2_eU8;
    else if ((strchr(p_szElementOptions, 'W') != NULL) || (strchr(p_szElementOptions, 'w') != NULL))
        *p_ucType = SAV2_eU16;
    else if ((strchr(p_szElementOptions, 'L') != NULL) || (strchr(p_szElementOptions, 'l') != NULL))
        *p_ucType = SAV2_eU32;
    else if ((strchr(p_szElementOptions, 'F') != NULL) || (strchr(p_szElementOptions, 'f') != NULL))
        *p_ucType = SAV2_eFloat;
    else if ((strchr(p_szElementOptions, 'V') != NULL) || (strchr(p_szElementOptions, 'v') != NULL))
        *p_ucType = SAV2_eVector;
    else if ((strchr(p_szElementOptions, 'T') != NULL) || (strchr(p_szElementOptions, 't') != NULL))
        *p_ucType = SAV2_eString;
}

void SAV2_fn_vSetDataInformation(struct SAV2_tdstElement_ *p_stElement, ACP_tdxBool bStatic, ACP_tdxBool bSave, unsigned char ucType)
{
    p_stElement->ucDataInformation = (unsigned char)((bStatic * SAV2_C_ucStatic) | (bSave * (SAV2_C_ucStatic | SAV2_C_ucForSave)) | ucType);
}

ACP_tdxBool SAV2_fn_bIsForSave(struct SAV2_tdstElement_ *p_stElement)
{
    return (unsigned char)(p_stElement->ucDataInformation & SAV2_C_ucForSave);
}

enum SAV2_tdeDataType_ SAV2_fn_eGiveElementTypeFromAIType(enum tdeVariableType_ _eIAType)
{
    enum SAV2_tdeDataType_ eDataType = 0;

    if ((_eIAType == E_vt_Boolean) || (_eIAType == E_vt__128To127) || (_eIAType == E_vt_0To255))
        eDataType = SAV2_eU8;
    else if ((_eIAType == E_vt__32768To32767) || (_eIAType == E_vt_0To65535))
        eDataType = SAV2_eU16;
    else if ((_eIAType == E_vt_Integer) || (_eIAType == E_vt_PositiveInteger))
        eDataType = SAV2_eU32;
    else if (_eIAType == E_vt_Float)
        eDataType = SAV2_eFloat;
    else if (_eIAType == E_vt_Vector)
        eDataType = SAV2_eVector;
    else if ((_eIAType == E_vt_String) || (_eIAType == E_vt_Text))
        eDataType = SAV2_eString;

    return eDataType;
}

ACP_tdxBool SAV2_fn_bIsGoodType(enum SAV2_tdeDataType_ eType, enum tdeVariableType_ _eIAType)
{
    ACP_tdxBool bOk = 0;

    if (eType == SAV2_fn_eGiveElementTypeFromAIType(_eIAType))
        bOk = 1;
    return bOk;
}

struct SAV2_tdstElement_ *SAV2_fn_p_stCreateElement(char *p_szElementName, ACP_tdxBool bStatic, ACP_tdxBool bSave, unsigned char ucType)
{
    struct SAV2_tdstElement_ *p_stElement;

    p_stElement = (struct SAV2_tdstElement_ *)SAV2_fn_p_vMalloc(sizeof(struct SAV2_tdstElement_));
    p_stElement->p_szElementName = (long)SAV2_fn_p_vMalloc(strlen(p_szElementName) + 1);
    strcpy((char *)p_stElement->p_szElementName, p_szElementName);
    p_stElement->uData.p_vArray = 0;
    SAV2_fn_vSetDataInformation(p_stElement, bStatic, bSave, ucType);
    return p_stElement;
}

void SAV2_fn_vFreeAnElement(struct SAV2_tdstElement_* p_stElement)
{
    unsigned int i;

    LST2_M_DynamicIsolate(p_stElement);
    if (p_stElement->ucNumberOfData != 1)
    {
        if ((p_stElement->ucDataInformation & SAV2_C_ucTypeMask) == SAV2_eVector)
        {
            for (i = 0; i < p_stElement->ucNumberOfData; i++)
                SAV2_fn_vFree(((void**)p_stElement->uData.p_vArray)[i]);
        }
        else if ((p_stElement->ucDataInformation & SAV2_C_ucTypeMask) == SAV2_eString)
        {
            for (i = 0; i < p_stElement->ucNumberOfData; i++)
                SAV2_fn_vFree(((void**)p_stElement->uData.p_vArray)[i]);
        }
        SAV2_fn_vFree((void*)p_stElement->uData.p_vArray);
    }
    else if ((p_stElement->ucDataInformation & SAV2_C_ucTypeMask) == SAV2_eVector)
        SAV2_fn_vFree(p_stElement->uData.p_stVector);
    else if ((p_stElement->ucDataInformation & SAV2_C_ucTypeMask) == SAV2_eString)
        SAV2_fn_vFree((void*)p_stElement->uData.p_szString);
    SAV2_fn_vFree((void*)p_stElement->p_szElementName);
    SAV2_fn_vFree(p_stElement);
}

struct SAV2_tdstElement_* SAV2_fn_p_stFindElementByName(char* p_szElementName)
{
    struct SAV2_tdstElement_* p_stElement;

    for (p_stElement = SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn; p_stElement != NULL; p_stElement = p_stElement->hNextBrotherDyn)
    {
        if (_stricmp((char*)p_stElement->p_szElementName, p_szElementName) == 0)
            return p_stElement;
    }

    return NULL;
}

ACP_tdxBool SAV2_fn_bIsExist(char* p_szElementName)
{
    return (SAV2_fn_p_stFindElementByName(p_szElementName) != NULL) ? 1 : 0;
}

void SAV2_fn_vDeclareAField(char* p_szElementName, int ucType, unsigned int ulNumberOfElement, ACP_tdxBool bStatic, ACP_tdxBool bSave)
{
    struct SAV2_tdstElement_* p_stElement;

    p_stElement = SAV2_fn_p_stFindElementByName(p_szElementName);
    if (p_stElement != NULL)
        SAV2_fn_vFreeAnElement(p_stElement);

    p_stElement = SAV2_fn_p_stCreateElement(p_szElementName, bStatic, bSave, ucType);
    p_stElement->ucNumberOfData = (unsigned char)ulNumberOfElement;
    if (ulNumberOfElement != 1)
        p_stElement->uData.p_vArray = (long)SAV2_fn_p_vMalloc(SAV2_g_ulSizeByType[ucType] * ulNumberOfElement);

    LST2_M_DynamicAddTail(&SAV2_g_stList.SAV2_ListAnchor, p_stElement);
}

void SAV2_fn_vDeleteAField(char* p_szElementName)
{
    struct SAV2_tdstElement_* p_stElement;
    p_stElement = SAV2_fn_p_stFindElementByName(p_szElementName);
    if (p_stElement != NULL)
        SAV2_fn_vFreeAnElement(p_stElement);
}

void SAV2_fn_vDeleteAllPipeline(void)
{
    struct SAV2_tdstElement_* p_stNextElement;
    struct SAV2_tdstElement_* p_stElement;

    p_stElement = SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn;
    p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL;
    while (p_stElement != NULL)
    {
        SAV2_fn_vDeletePipelineElement((char*)p_stElement->p_szElementName);
        p_stElement = p_stNextElement;
        p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL;
    }
}

void SAV2_fn_vDeletePipelineElement(char* p_szElementName)
{
    struct SAV2_tdstElement_* p_stElement;
    p_stElement = SAV2_fn_p_stFindElementByName(p_szElementName);
    if ((p_stElement != NULL) && ((p_stElement->ucDataInformation & SAV2_C_ucStatic) == 0))
        SAV2_fn_vFreeAnElement(p_stElement);
}

void SAV2_fn_vDeleteAllElementsForSave(void)
{
    struct SAV2_tdstElement_* p_stNextElement;
    struct SAV2_tdstElement_* p_stElement;

    p_stElement = SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn;
    p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL;
    while (p_stElement != NULL)
    {
        if (SAV2_fn_bIsForSave(p_stElement))
            SAV2_fn_vFreeAnElement(p_stElement);
        else
            printf("\nVar name: %s", (char*)p_stElement->p_szElementName);
        p_stElement = p_stNextElement;
        p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL;
    }
}

void SAV2_fn_vDeleteAllList(void)
{
    struct SAV2_tdstElement_* p_stNextElement;
    struct SAV2_tdstElement_* p_stElement;

    memset(&SAV2_g_stList.stListHeader, 0, sizeof(struct SAV2_tdstHeader_));
    p_stElement = SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn;
    p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL;
    while (p_stElement != NULL)
    {
        SAV2_fn_vFreeAnElement(p_stElement);
        p_stElement = p_stNextElement;
        p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL;
    }
}

void SAV2_fn_vSetAValueAtIndex(char* p_szElementName, unsigned int ulElementNumber, void* p_stParam)
{
    char* p_szString;
    struct tdstGetSetParam_* p_stParamAI = (struct tdstGetSetParam_*)p_stParam;
    struct SAV2_tdstElement_* p_stElement;

    p_stElement = SAV2_fn_p_stFindElementByName(p_szElementName);
    if (p_stElement == NULL)
        return;

    if (SAV2_fn_bIsGoodType((enum SAV2_tdeDataType_)(p_stElement->ucDataInformation & SAV2_C_ucTypeMask), p_stParamAI->eType))
    {
        if (ulElementNumber < p_stElement->ucNumberOfData)
        {
            if (p_stElement->ucNumberOfData == 1)
            {
                switch (p_stElement->ucDataInformation & SAV2_C_ucTypeMask)
                {
                case SAV2_eU8:
                    p_stElement->uData.u8Data = p_stParamAI->uDummy.uParam.ucValue;
                    break;
                case SAV2_eU16:
                    p_stElement->uData.u16Data = p_stParamAI->uDummy.uParam.uwValue;
                    break;
                case SAV2_eU32:
                    p_stElement->uData.u32Data = p_stParamAI->uDummy.uParam.ulValue;
                    break;
                case SAV2_eFloat:
                    p_stElement->uData.fFloat = p_stParamAI->uDummy.uParam.xValue;
                    break;
                case SAV2_eVector:
                    if (p_stElement->uData.p_stVector != NULL) SAV2_fn_vFree(p_stElement->uData.p_stVector);
                    p_stElement->uData.p_stVector = (struct MTH3D_tdstVector_*)SAV2_fn_p_vMalloc(sizeof(struct MTH3D_tdstVector_));
                    *p_stElement->uData.p_stVector = *(struct MTH3D_tdstVector_*)&p_stParamAI->uDummy.uParam;
                    break;
                case SAV2_eString:
                    p_szString = fn_szGetStringFromTextOrStringParam(p_stParamAI);
                    if (p_stElement->uData.p_szString != 0)
                        SAV2_fn_vFree((void*)p_stElement->uData.p_szString);
                    p_stElement->uData.p_szString = (int)SAV2_fn_p_vMalloc(strlen(p_szString) + 1);
                    strcpy((char*)p_stElement->uData.p_szString, p_szString);

                    if (strstr(p_szElementName, "sg_names") || strstr(p_szElementName, "currentgamename"))
                    {
                        if (strchr((char*)p_stElement->uData.p_szString, '\\') != NULL)
                            *strchr((char*)p_stElement->uData.p_szString, '\\') = 0;
                    }
                    break;
                }
            }
            else
            {
                switch (p_stElement->ucDataInformation & SAV2_C_ucTypeMask)
                {
                case SAV2_eU8:
                    ((unsigned char*)p_stElement->uData.p_vArray)[ulElementNumber] = p_stParamAI->uDummy.uParam.ucValue;
                    break;
                case SAV2_eU16:
                    ((unsigned short*)p_stElement->uData.p_vArray)[ulElementNumber] = p_stParamAI->uDummy.uParam.uwValue;
                    break;
                case SAV2_eU32:
                    ((unsigned int*)p_stElement->uData.p_vArray)[ulElementNumber] = p_stParamAI->uDummy.uParam.ulValue;
                    break;
                case SAV2_eFloat:
                    ((float*)p_stElement->uData.p_vArray)[ulElementNumber] = p_stParamAI->uDummy.uParam.xValue;
                    break;
                case SAV2_eVector:
                    if (((struct MTH3D_tdstVector_**)p_stElement->uData.p_vArray)[ulElementNumber] != NULL) SAV2_fn_vFree(((struct MTH3D_tdstVector_**)p_stElement->uData.p_vArray)[ulElementNumber]);
                    ((struct MTH3D_tdstVector_**)p_stElement->uData.p_vArray)[ulElementNumber] = (struct MTH3D_tdstVector_*)SAV2_fn_p_vMalloc(sizeof(struct MTH3D_tdstVector_));
                    *((struct MTH3D_tdstVector_**)p_stElement->uData.p_vArray)[ulElementNumber] = *(struct MTH3D_tdstVector_*)&p_stParamAI->uDummy.uParam;
                    break;
                case SAV2_eString:
                    p_szString = fn_szGetStringFromTextOrStringParam(p_stParamAI);
                    if (((char**)p_stElement->uData.p_vArray)[ulElementNumber] != NULL)
                        SAV2_fn_vFree(((char**)p_stElement->uData.p_vArray)[ulElementNumber]);
                    ((char**)p_stElement->uData.p_vArray)[ulElementNumber] = (char*)SAV2_fn_p_vMalloc(strlen(p_szString) + 1);
                    strcpy(((char**)p_stElement->uData.p_vArray)[ulElementNumber], p_szString);

                    if (strstr(p_szElementName, "sg_names") || strstr(p_szElementName, "currentgamename"))
                    {
                        if (strchr(((char**)p_stElement->uData.p_vArray)[ulElementNumber], '\\') != NULL)
                            *strchr(((char**)p_stElement->uData.p_vArray)[ulElementNumber], '\\') = 0;
                    }
                    break;
                }
            }
        }
    }
}

void SAV2_fn_xGetAValueAtIndex(char* p_szElementName, unsigned int ulElementNumber, void* p_stParam)
{
    char* p_szString;
    struct tdstGetSetParam_* p_stParamAI = (struct tdstGetSetParam_*)p_stParam;
    struct SAV2_tdstElement_* p_stElement;

    p_stElement = SAV2_fn_p_stFindElementByName(p_szElementName);
    if (p_stElement == NULL || ulElementNumber >= p_stElement->ucNumberOfData)
        return;

    if (p_stElement->ucNumberOfData == 1)
    {
        switch (p_stElement->ucDataInformation & SAV2_C_ucTypeMask)
        {
        case SAV2_eU8:
            p_stParamAI->uDummy.uParam.lValue = p_stElement->uData.u8Data;   /* FIX(BUGS.md#7) */
            p_stParamAI->eType = E_vt_0To255;
            return;
        case SAV2_eU16:
            p_stParamAI->uDummy.uParam.lValue = p_stElement->uData.u16Data;   /* FIX(BUGS.md#7) */
            p_stParamAI->eType = E_vt_0To65535;
            return;
        case SAV2_eU32:
            p_stParamAI->uDummy.uParam.ulValue = p_stElement->uData.u32Data;
            p_stParamAI->eType = E_vt_Integer;
            return;
        case SAV2_eFloat:
            p_stParamAI->uDummy.uParam.xValue = p_stElement->uData.fFloat;
            p_stParamAI->eType = E_vt_Float;
            return;
        case SAV2_eVector:
            p_stParamAI->uDummy.uParam.vValue = *p_stElement->uData.p_stVector;
            p_stParamAI->eType = E_vt_Vector;
            return;
        case SAV2_eString:
            if (p_stParamAI->eType == E_vt_Text && p_stElement->uData.p_szString != 0)
            {
                p_szString = fn_szGetStringFromTextOrStringParam(p_stParamAI);
                strcpy(p_szString, (char*)p_stElement->uData.p_szString);
            }
            return;
        }
    }
    else
    {
        switch (p_stElement->ucDataInformation & SAV2_C_ucTypeMask)
        {
        case SAV2_eU8:
            p_stParamAI->uDummy.uParam.lValue = ((unsigned char*)p_stElement->uData.p_vArray)[ulElementNumber];   /* FIX(BUGS.md#7) */
            p_stParamAI->eType = E_vt_0To255;
            return;
        case SAV2_eU16:
            p_stParamAI->uDummy.uParam.lValue = ((unsigned short*)p_stElement->uData.p_vArray)[ulElementNumber];   /* FIX(BUGS.md#7) */
            p_stParamAI->eType = E_vt_0To65535;
            return;
        case SAV2_eU32:
            p_stParamAI->uDummy.uParam.ulValue = ((unsigned int*)p_stElement->uData.p_vArray)[ulElementNumber];
            p_stParamAI->eType = E_vt_Integer;
            return;
        case SAV2_eFloat:
            p_stParamAI->uDummy.uParam.xValue = ((float*)p_stElement->uData.p_vArray)[ulElementNumber];
            p_stParamAI->eType = E_vt_Float;
            return;
        case SAV2_eVector:
            p_stParamAI->uDummy.uParam.vValue = *((struct MTH3D_tdstVector_**)p_stElement->uData.p_vArray)[ulElementNumber];
            p_stParamAI->eType = E_vt_Vector;
            return;
        case SAV2_eString:
            if (p_stParamAI->eType == E_vt_Text && ((char**)p_stElement->uData.p_vArray)[ulElementNumber] != NULL)
            {
                p_szString = fn_szGetStringFromTextOrStringParam(p_stParamAI);
                strcpy(p_szString, ((char**)p_stElement->uData.p_vArray)[ulElementNumber]);
            }
            return;
        }
    }
}

void SAV2_fn_vSetASingleValue(char* p_szElementName, void* p_stParam)
{
    SAV2_fn_vSetAValueAtIndex(p_szElementName, 0, p_stParam);
}

void SAV2_fn_xGetASingleValue(char* p_szElementName, void* p_stParam)
{
    SAV2_fn_xGetAValueAtIndex(p_szElementName, 0, p_stParam);
}

void SAV2_fn_vSetValueInPipeline(char* p_szElementName, void* p_stParam)
{
    SAV2_fn_vDeclareAField(p_szElementName, (unsigned char)SAV2_fn_eGiveElementTypeFromAIType(((struct tdstGetSetParam_*)p_stParam)->eType), 1, 1, 0);
    SAV2_fn_vSetASingleValue(p_szElementName, p_stParam);
}

void SAV2_fn_vSetValueForSave(char* p_szElementName, void* p_stParam)
{

    SAV2_fn_vDeclareAField(p_szElementName, (unsigned char)SAV2_fn_eGiveElementTypeFromAIType(((struct tdstGetSetParam_*)p_stParam)->eType), 1, 1, 1);
    SAV2_fn_vSetASingleValue(p_szElementName, p_stParam);
}

void SAV2_fn_vWriteCrypted(void* p_vData, unsigned long ulSize, unsigned long ulCount, FILE* hFile)
{
    long i = ulSize * ulCount;
    unsigned long ulKey;
    char c;

    if (!SAV2_g_bKeyIsInFile)
    {
        ulKey = SAV2_g_ulKey ^ SAV2_C_ulKeyMask;
        fwrite(&ulKey, 4, 1, hFile);
        SAV2_g_bKeyIsInFile = 1;
    }
    while (--i >= 0)
    {
        SAV2_g_ulKey = (SAV2_g_ulKey << 29) | (SAV2_g_ulKey >> 3);
        c = ((char*)p_vData)[i] ^ (char)SAV2_g_ulKey;
        fwrite(&c, 1, 1, hFile);
    }
}

unsigned long SAV2_fn_ulReadCrypted(void* p_vData, unsigned long ulSize, unsigned long ulCount, FILE* hFile)
{
    long i = ulSize * ulCount;
    unsigned long ulRead = 0;

    if (!SAV2_g_bKeyIsInFile)
    {
        fread(&SAV2_g_ulKey, 4, 1, hFile);
        SAV2_g_ulKey ^= SAV2_C_ulKeyMask;
        SAV2_g_bKeyIsInFile = 1;
    }
    while (--i >= 0)
    {
        SAV2_g_ulKey = (SAV2_g_ulKey << 29) | (SAV2_g_ulKey >> 3);
        ulRead = fread((char*)p_vData + i, 1, 1, hFile);
        ((char*)p_vData)[i] ^= (char)SAV2_g_ulKey;
    }
    return ulRead;
}

void SAV2_fn_vGrowBuffer(unsigned long ulSize)
{
    if (SAV2_g_ulBufferSize < ulSize)
    {
        while (SAV2_g_ulBufferSize < ulSize)
            SAV2_g_ulBufferSize += SAV2_C_ulSizeOfBlock;
        SAV2_g_p_cBuffer = realloc(SAV2_g_p_cBuffer, SAV2_g_ulBufferSize);
    }
}

void SAV2_fn_vLoadBuffer(FILE* hFile)
{
    long lPos = 0;
    unsigned char ucCount;

    SAV2_g_bKeyIsInFile = 0;
    SAV2_g_p_cBuffer = malloc(SAV2_C_ulSizeOfBlock);
    SAV2_g_ulBufferSize = SAV2_C_ulSizeOfBlock;
    SAV2_g_ulBufferPos = 0;
    while (SAV2_fn_ulReadCrypted(&ucCount, 1, 1, hFile) == 1)
    {
        SAV2_fn_vGrowBuffer(lPos + SAV2_C_ucMaxRun);   /* FIX(BUGS.md#60) */
        if (ucCount & SAV2_C_ucRunOfData)
        {
            ucCount &= SAV2_C_ucMaxRun;
            SAV2_fn_ulReadCrypted(SAV2_g_p_cBuffer + lPos, ucCount, 1, hFile);
        }
        else
            memset(SAV2_g_p_cBuffer + lPos, 0, ucCount);
        lPos += ucCount;
    }
}

void SAV2_fn_vInitBufferForSave(void)
{
    SAV2_g_ulKey = rand() | 0x80018001;
    SAV2_g_bKeyIsInFile = 0;
    SAV2_g_p_cBuffer = malloc(SAV2_C_ulSizeOfBlock);
    SAV2_g_ulBufferSize = SAV2_C_ulSizeOfBlock;
    SAV2_g_ulBufferPos = 0;
}

void SAV2_fn_vFreeBuffer(void)
{
    if (SAV2_g_p_cBuffer)
    {
        free(SAV2_g_p_cBuffer);
        SAV2_g_p_cBuffer = NULL;
        SAV2_g_ulBufferSize = 0;
        SAV2_g_ulBufferPos = 0;
    }
}

void SAV2_fn_vSaveBuffer(FILE* hFile)
{
    unsigned long ulPos;
    unsigned char ucCount;

    if (SAV2_g_p_cBuffer)
    {
        ulPos = 0;   /* FIX(BUGS.md#63) */
        while (ulPos < SAV2_g_ulBufferPos)
        {
            do
            {
                ucCount = 0;
                while (ulPos + ucCount < SAV2_g_ulBufferPos && SAV2_g_p_cBuffer[ulPos + ucCount] == 0 && ucCount < SAV2_C_ucMaxRun)
                    ucCount++;
                SAV2_fn_vWriteCrypted(&ucCount, 1, 1, hFile);
                ulPos += ucCount;
            } while (ucCount == SAV2_C_ucMaxRun);
            do
            {
                ucCount = 0;
                while (ulPos + ucCount < SAV2_g_ulBufferPos && SAV2_g_p_cBuffer[ulPos + ucCount] != 0 && ucCount < SAV2_C_ucMaxRun)
                    ucCount++;
                ucCount |= SAV2_C_ucRunOfData;
                SAV2_fn_vWriteCrypted(&ucCount, 1, 1, hFile);
                ucCount &= SAV2_C_ucMaxRun;
                SAV2_fn_vWriteCrypted(SAV2_g_p_cBuffer + ulPos, ucCount, 1, hFile);
                ulPos += ucCount;
            } while (ucCount == SAV2_C_ucMaxRun);
        }
        free(SAV2_g_p_cBuffer);
        SAV2_g_p_cBuffer = NULL;
        SAV2_g_ulBufferSize = 0;
        SAV2_g_ulBufferPos = 0;
    }
}

void SAV2_fn_vWriteInBuffer(void* p_vData, unsigned long ulSize, unsigned long ulCount, FILE* hFile)
{
    SAV2_fn_vGrowBuffer(SAV2_g_ulBufferPos + ulSize * ulCount);
    memcpy(SAV2_g_p_cBuffer + SAV2_g_ulBufferPos, p_vData, ulSize * ulCount);
    SAV2_g_ulBufferPos += ulSize * ulCount;
}

void SAV2_fn_vReadFromBuffer(void* p_vData, unsigned long ulSize, unsigned long ulCount, FILE* hFile)
{
    unsigned long ulLength = ulSize * ulCount;

    memcpy(p_vData, SAV2_g_p_cBuffer + SAV2_g_ulBufferPos, ulLength);
    SAV2_g_ulBufferPos += ulLength;
}

ACP_tdxBool SAV2_fn_bSaveAllOnDisk(char* p_szSaveName)
{
    char szPath[260];
    struct SAV2_tdstElement_* p_stElement;
    unsigned char ucTempU8;
    unsigned char ucElementNumber;
    FILE* hFile;

    if (strlen(p_szSaveName) == 0)
        strcpy(p_szSaveName, "ODI");

    sprintf(szPath, "%s\\%s.sav", fn_szGetSaveGamePathOfUbiIni(), p_szSaveName);
    SAV2_fn_vInitBufferForSave();
    if (strlen(p_szSaveName) < 10)
    {
        DPT_fn_bCreateFolder(fn_szGetSaveGamePathOfUbiIni());
        hFile = FIL_fn_p_stOpen(szPath, "wb");
        if (hFile != NULL)
        {
            SAV2_fn_vActualizeMenuOptionsBeforeSave();
            SAV2_g_stList.stListHeader.ulWarnedUserAboutAutoSave = g_UserWarnedAboutAutoSave;
            memcpy(SAV2_g_stList.stListHeader.aEnvValue, g_aEnvValue, sizeof(g_aEnvValue));
            strcpy(SAV2_g_stList.stListHeader.szLevelName, SAV2_g_LevelNameToSave);
            strcpy(SAV2_g_stList.stListHeader.szLevelNameAfterRevisit, SAV2_g_LevelNameAfterReinitToSave);
            for (ucTempU8 = 0; ucTempU8 < 4; ucTempU8++)
                SAV2_g_stList.stListHeader.aForKeyAlgo[ucTempU8] = g_aForKeyAlgo[ucTempU8];
            SAV2_g_stList.stListHeader.EndOfGameIsDone = g_EndOfGameIsDone;
            SAV2_g_stList.stListHeader.MaxIndCurrentEnv = g_MaxIndCurrentEnv;
            SAV2_g_stList.stListHeader.RevisitEnvironment = g_RevisitIndCurrentEnv;
            SAV2_g_stList.stListHeader.RevisitOriginEnvironment = g_RevisitIndEnvironementFromWhereWeCome;
            SAV2_g_stList.stListHeader.RevisitMode = g_RevisitMode;
            SAV2_g_stList.stListHeader.RevisitEnvScore = g_RevisitEnvScoreAtBeginingOfLevel;
            SAV2_g_stList.stListHeader.RevisitGlobalScore = g_RevisitGlobalScoreAtBeginingOfLevel;
            SAV2_fn_vWriteInBuffer(&SAV2_g_stList.stListHeader, sizeof(struct SAV2_tdstHeader_), 1, hFile);
            SAV2_fn_vWriteInBuffer(&g_stGameOptions, sizeof(struct tdstGameOptions_), 1, hFile);

            for (p_stElement = SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn; p_stElement != NULL; p_stElement = p_stElement->hNextBrotherDyn)
            {
                if (p_stElement->ucDataInformation & SAV2_C_ucForSave)
                {
                    ucElementNumber = (unsigned char)(strlen((char*)p_stElement->p_szElementName) + 1);
                    SAV2_fn_vWriteInBuffer(&ucElementNumber, 1, 1, hFile);
                    SAV2_fn_vWriteInBuffer((char*)p_stElement->p_szElementName, ucElementNumber, 1, hFile);
                    SAV2_fn_vWriteInBuffer(&p_stElement->ucDataInformation, 1, 1, hFile);
                    SAV2_fn_vWriteInBuffer(&p_stElement->ucNumberOfData, 1, 1, hFile);
                    if (p_stElement->ucNumberOfData == 1)
                    {
                        switch (p_stElement->ucDataInformation & SAV2_C_ucTypeMask)
                        {
                        case SAV2_eU8:
                            SAV2_fn_vWriteInBuffer(&p_stElement->uData.u8Data, 1, 1, hFile);
                            break;
                        case SAV2_eU16:
                            SAV2_fn_vWriteInBuffer(&p_stElement->uData.u16Data, 2, 1, hFile);
                            break;
                        case SAV2_eU32:
                            SAV2_fn_vWriteInBuffer(&p_stElement->uData.u32Data, 4, 1, hFile);
                            break;
                        case SAV2_eFloat:
                            SAV2_fn_vWriteInBuffer(&p_stElement->uData.fFloat, 4, 1, hFile);
                            break;
                        case SAV2_eVector:
                            SAV2_fn_vWriteInBuffer(p_stElement->uData.p_stVector, sizeof(struct MTH3D_tdstVector_), 1, hFile);
                            break;
                        case SAV2_eString:
                            ucElementNumber = (unsigned char)(strlen((char*)p_stElement->uData.p_szString) + 1);
                            SAV2_fn_vWriteInBuffer(&ucElementNumber, 1, 1, hFile);
                            SAV2_fn_vWriteInBuffer((char*)p_stElement->uData.p_szString, ucElementNumber, 1, hFile);
                            break;
                        }
                    }
                    else
                    {
                        switch (p_stElement->ucDataInformation & SAV2_C_ucTypeMask)
                        {
                        case SAV2_eU8:
                            SAV2_fn_vWriteInBuffer((void*)p_stElement->uData.p_vArray, 1, p_stElement->ucNumberOfData, hFile);
                            break;
                        case SAV2_eU16:
                            SAV2_fn_vWriteInBuffer((void*)p_stElement->uData.p_vArray, 2, p_stElement->ucNumberOfData, hFile);
                            break;
                        case SAV2_eU32:
                            SAV2_fn_vWriteInBuffer((void*)p_stElement->uData.p_vArray, 4, p_stElement->ucNumberOfData, hFile);
                            break;
                        case SAV2_eFloat:
                            SAV2_fn_vWriteInBuffer((void*)p_stElement->uData.p_vArray, 4, p_stElement->ucNumberOfData, hFile);
                            break;
                        case SAV2_eVector:
                            for (ucTempU8 = 0; ucTempU8 < p_stElement->ucNumberOfData; ucTempU8++)
                            {
                                /* FIX(BUGS.md#61): the file has each vector as often as there are vectors */
                                for (ucElementNumber = 0; ucElementNumber < p_stElement->ucNumberOfData; ucElementNumber++)
                                    SAV2_fn_vWriteInBuffer(((struct MTH3D_tdstVector_**)p_stElement->uData.p_vArray)[ucTempU8], sizeof(struct MTH3D_tdstVector_), 1, hFile);
                            }
                            break;
                        case SAV2_eString:
                            for (ucTempU8 = 0; ucTempU8 < p_stElement->ucNumberOfData; ucTempU8++)
                            {
                                ucElementNumber = (unsigned char)(strlen(((char**)p_stElement->uData.p_vArray)[ucTempU8]) + 1);
                                SAV2_fn_vWriteInBuffer(&ucElementNumber, 1, 1, hFile);
                                SAV2_fn_vWriteInBuffer(((char**)p_stElement->uData.p_vArray)[ucTempU8], ucElementNumber, 1, hFile);
                            }
                            break;
                        }
                    }
                }
            }

            ucElementNumber = 0;
            SAV2_fn_vWriteInBuffer(&ucElementNumber, 1, 1, hFile);
            SAV2_fn_vSaveBuffer(hFile);
            fclose(hFile);
            SAV2_ExitCode = 1;
            return 1;
        }
    }

    SAV2_ExitCode = 0;
    return 0;
}

ACP_tdxBool SAV2_fn_bReadHeaderFromDisk(char* p_szSaveName, struct SAV2_tdstHeader_* p_stHeader, struct stat* p_stStat)
{
    char szPath[260];
    FILE* hFile;
    int iHandle;

    sprintf(szPath, "%s\\%s.sav", fn_szGetSaveGamePathOfUbiIni(), p_szSaveName);
    hFile = FIL_fn_p_stOpen(szPath, "rb");
    if (hFile != NULL)
    {
        SAV2_fn_vLoadBuffer(hFile);
        SAV2_fn_vReadFromBuffer(p_stHeader, sizeof(*p_stHeader), 1, hFile);
        if (p_stStat)
        {
            iHandle = fileno(hFile);
            fstat(iHandle, p_stStat);
        }
        SAV2_fn_vFreeBuffer();
        fclose(hFile);
        return 1;
    }

    return 0;
}

ACP_tdxBool SAV2_fn_bReadAllFromDisk(char* p_szSaveName)
{
    char szPath[260];
    char szElementName[256];
    unsigned char ucElementNumber;
    unsigned char ucDataInformation;
    unsigned char ucTempU8;
    struct SAV2_tdstElement_* p_stElement;
    FILE* hFile;

    ucElementNumber = 0;
    ucDataInformation = 0;
    ucTempU8 = 0;
    sprintf(szPath, "%s\\%s.sav", fn_szGetSaveGamePathOfUbiIni(), p_szSaveName);
    hFile = FIL_fn_p_stOpen(szPath, "rb");
    if (hFile != NULL)
    {
        SAV2_fn_vLoadBuffer(hFile);
        SAV2_fn_vDeleteAllElementsForSave();
        SAV2_fn_vReadFromBuffer(&SAV2_g_stList.stListHeader, sizeof(struct SAV2_tdstHeader_), 1, hFile);
        g_UserWarnedAboutAutoSave = SAV2_g_stList.stListHeader.ulWarnedUserAboutAutoSave;
        SAV2_fn_vReadFromBuffer(&g_stGameOptions, sizeof(struct tdstGameOptions_), 1, hFile);
        SAV2_fn_vReadFromBuffer(&ucElementNumber, 1, 1, hFile);
        SAV2_fn_vActualizeMenuOptionsAfterLoad();
        while (ucElementNumber != 0)
        {
            SAV2_fn_vReadFromBuffer(szElementName, ucElementNumber, 1, hFile);
            SAV2_fn_vReadFromBuffer(&ucDataInformation, 1, 1, hFile);
            SAV2_fn_vReadFromBuffer(&ucTempU8, 1, 1, hFile);
            SAV2_fn_vDeclareAField(szElementName, ucDataInformation & SAV2_C_ucTypeMask, ucTempU8, 1, 1);
            p_stElement = SAV2_fn_p_stFindElementByName(szElementName);
            if (p_stElement->ucNumberOfData == 1)
            {
                switch (p_stElement->ucDataInformation & SAV2_C_ucTypeMask)
                {
                case SAV2_eU8:
                    SAV2_fn_vReadFromBuffer(&p_stElement->uData.u8Data, 1, 1, hFile);
                    break;
                case SAV2_eU16:
                    SAV2_fn_vReadFromBuffer(&p_stElement->uData.u16Data, 2, 1, hFile);
                    break;
                case SAV2_eU32:
                    SAV2_fn_vReadFromBuffer(&p_stElement->uData.u32Data, 4, 1, hFile);
                    break;
                case SAV2_eFloat:
                    SAV2_fn_vReadFromBuffer(&p_stElement->uData.fFloat, 4, 1, hFile);
                    break;
                case SAV2_eVector:
                    p_stElement->uData.p_stVector = (struct MTH3D_tdstVector_*)SAV2_fn_p_vMalloc(sizeof(struct MTH3D_tdstVector_));
                    SAV2_fn_vReadFromBuffer(p_stElement->uData.p_stVector, sizeof(struct MTH3D_tdstVector_), 1, hFile);
                    break;
                case SAV2_eString:
                    SAV2_fn_vReadFromBuffer(&ucElementNumber, 1, 1, hFile);
                    p_stElement->uData.p_szString = (int)SAV2_fn_p_vMalloc(ucElementNumber);
                    SAV2_fn_vReadFromBuffer((char*)p_stElement->uData.p_szString, ucElementNumber, 1, hFile);
                    break;
                }
            }
            else
            {
                switch (p_stElement->ucDataInformation & SAV2_C_ucTypeMask)
                {
                case SAV2_eU8:
                    SAV2_fn_vReadFromBuffer((void*)p_stElement->uData.p_vArray, 1, p_stElement->ucNumberOfData, hFile);
                    break;
                case SAV2_eU16:
                    SAV2_fn_vReadFromBuffer((void*)p_stElement->uData.p_vArray, 2, p_stElement->ucNumberOfData, hFile);
                    break;
                case SAV2_eU32:
                    SAV2_fn_vReadFromBuffer((void*)p_stElement->uData.p_vArray, 4, p_stElement->ucNumberOfData, hFile);
                    break;
                case SAV2_eFloat:
                    SAV2_fn_vReadFromBuffer((void*)p_stElement->uData.p_vArray, 4, p_stElement->ucNumberOfData, hFile);
                    break;
                case SAV2_eVector:
                    for (ucTempU8 = 0; ucTempU8 < p_stElement->ucNumberOfData; ucTempU8++)
                    {
                        ((struct MTH3D_tdstVector_**)p_stElement->uData.p_vArray)[ucTempU8] = (struct MTH3D_tdstVector_*)SAV2_fn_p_vMalloc(sizeof(struct MTH3D_tdstVector_));
                        /* FIX(BUGS.md#61): the first one is the vector, the others are skipped */
                        SAV2_fn_vReadFromBuffer(((struct MTH3D_tdstVector_**)p_stElement->uData.p_vArray)[ucTempU8], sizeof(struct MTH3D_tdstVector_), 1, hFile);
                        SAV2_g_ulBufferPos += sizeof(struct MTH3D_tdstVector_) * (p_stElement->ucNumberOfData - 1);
                    }
                    break;
                case SAV2_eString:
                    for (ucTempU8 = 0; ucTempU8 < p_stElement->ucNumberOfData; ucTempU8++)
                    {
                        SAV2_fn_vReadFromBuffer(&ucElementNumber, 1, 1, hFile);
                        ((char**)p_stElement->uData.p_vArray)[ucTempU8] = (char*)SAV2_fn_p_vMalloc(ucElementNumber);
                        SAV2_fn_vReadFromBuffer(((char**)p_stElement->uData.p_vArray)[ucTempU8], ucElementNumber, 1, hFile);
                    }
                    break;
                }
            }

            SAV2_fn_vReadFromBuffer(&ucElementNumber, 1, 1, hFile);
        }
        SAV2_fn_vFreeBuffer();
        fclose(hFile);
        SAV2_ExitCode = 1;
        return 1;
    }

    SAV2_ExitCode = 0;
    return 0;
}

ACP_tdxBool SAV2_fn_bRemoveSaveFromDisk(char* p_szSaveName)
{
    char szPath[260];

    sprintf(szPath, "%s\\%s.sav", fn_szGetSaveGamePathOfUbiIni(), p_szSaveName);
    if (FIL_fn_bRemoveFile(szPath))
    {
        SAV2_ExitCode = 1;
        return 1;
    }

    SAV2_ExitCode = 0;
    return 0;
}

void SAV2_fn_vFreeListOfExistingSaves(void)
{
    if (SAV2_g_hExistSaveOnDisk != NULL)
        FIL_fn_vDestroySearchedFile(SAV2_g_hExistSaveOnDisk);
    SAV2_g_hExistSaveOnDisk = NULL;
}

ACP_tdxBool SAV2_fn_bActualizeExistingSave(void)
{
    char szPath[260];
    FIL_tdxHandleToFileNameListElement hElement;
    int i;

    if (SAV2_g_hExistSaveOnDisk != NULL)
        FIL_fn_vDestroySearchedFile(SAV2_g_hExistSaveOnDisk);

    sprintf(szPath, "%s\\*.sav", fn_szGetSaveGamePathOfUbiIni());
    SAV2_g_hExistSaveOnDisk = FIL_fn_hSearchFile(szPath, FIL_C_ulAttribArchive);
    LST2_M_DynamicForEachElementOf(&SAV2_g_hExistSaveOnDisk->hFileNameListAnchor, hElement, i)
    {
        *strrchr(hElement->szFileName, '.') = 0;
    }

    return 1;
}

unsigned char SAV2_fn_ucGetNumberOfExistingSave(void)
{
    if (SAV2_g_hExistSaveOnDisk)
    {
        return FIL_fn_ulGetNumberOfFiles(SAV2_g_hExistSaveOnDisk);
    }
    return 0;
}

char* SAV2_fn_p_szGetSaveNameOfSaveNumber(unsigned char ucNumber)
{
    FIL_tdxHandleToFileNameListElement hElement;
    unsigned int i;

    if (ucNumber < SAV2_fn_ucGetNumberOfExistingSave())
    {
        LST2_M_DynamicGetElementNumber(&SAV2_g_hExistSaveOnDisk->hFileNameListAnchor, hElement, ucNumber, i);
        return hElement->szFileName;
    }

    return NULL;
}

int SAV2_LastError(void)
{
    return SAV2_ExitCode == 0;
}

void SAV2_fn_vActualizeMenuOptionsBeforeSave(void)
{
    struct SAV2_MenuOptionHeader_* p;
    int i;

    p = &SAV2_g_stList.stListHeader.stMenuOptions;
    for (i = 0; i < SAV2_C_NbControls; i++)
    {
        p->a13_wKeyOfControl[i] = fn_wGetKeyOfControl(i);
        p->a13_wPadActionOfControl[i] = fn_wGetPadActionOfControl(i);
    }
    p->fCenteringX = 0;
    p->fCenteringY = 0;
    p->bWideScreen = 0;
    p->bVibration = MENU_g_bVibration;
    p->bInversionHor = MENU_g_bInversionHor;
    p->bInversionVert = MENU_g_bInversionVert;
}

void SAV2_fn_vUpdateVibrations(void)
{
    unsigned int ulCurrentTime;

    ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    if (MENU_g_bVibration)
        IPT_fn_vResumeAllConstantFFBEffectForAllDevices(ulCurrentTime);
    else
        IPT_fn_vPauseAllConstantFFBEffectForAllDevices(ulCurrentTime);
}

void SAV2_fn_vActualizeMenuOptionsAfterLoad(void)
{
    struct SAV2_MenuOptionHeader_* p;
    int i;

    p = &SAV2_g_stList.stListHeader.stMenuOptions;
    for (i = 0; i < SAV2_C_NbControls; i++)
    {
        fn_vSetKeyOfControl(i, p->a13_wKeyOfControl[i]);
        fn_vSetPadActionOfControl(i, p->a13_wPadActionOfControl[i]);
    }
    p->fCenteringX = 0;
    p->fCenteringY = 0;
    p->bWideScreen = 0;
    MENU_g_bVibration = p->bVibration;
    MENU_g_bInversionHor = p->bInversionHor;
    MENU_g_bInversionVert = p->bInversionVert;
    GAM_fn_vSetVolumeMenu(g_stGameOptions.s32VolumeMenu);
    GAM_fn_vSetVolumeSound(g_stGameOptions.s32VolumeSound);
    GAM_fn_vSetVolumeVoice(g_stGameOptions.s32VolumeVoice);
    GAM_fn_vSetVolumeMusic(g_stGameOptions.s32VolumeMusic);
    GAM_fn_vSetVolumeAmbiance(g_stGameOptions.s32VolumeAmbiance);
    fn_vUpdatePlayerGameName();
    memcpy(g_aEnvValue, SAV2_g_stList.stListHeader.aEnvValue, sizeof(g_aEnvValue));
    fn_vR3StoreInitScore();
    g_aForKeyAlgo[0] = SAV2_g_stList.stListHeader.aForKeyAlgo[0];
    g_aForKeyAlgo[1] = SAV2_g_stList.stListHeader.aForKeyAlgo[1];
    g_aForKeyAlgo[2] = SAV2_g_stList.stListHeader.aForKeyAlgo[2];
    g_aForKeyAlgo[3] = SAV2_g_stList.stListHeader.aForKeyAlgo[3];
    g_EndOfGameIsDone = SAV2_g_stList.stListHeader.EndOfGameIsDone;
    g_MaxIndCurrentEnv = SAV2_g_stList.stListHeader.MaxIndCurrentEnv;
    g_RevisitIndCurrentEnv = SAV2_g_stList.stListHeader.RevisitEnvironment;
    g_RevisitIndEnvironementFromWhereWeCome = SAV2_g_stList.stListHeader.RevisitOriginEnvironment;
    g_RevisitMode = SAV2_g_stList.stListHeader.RevisitMode;
    g_RevisitEnvScoreAtBeginingOfLevel = SAV2_g_stList.stListHeader.RevisitEnvScore;
    g_RevisitGlobalScoreAtBeginingOfLevel = SAV2_g_stList.stListHeader.RevisitGlobalScore;
    g_RevisitCurrentEnvScore = g_RevisitEnvScoreAtBeginingOfLevel;
    g_RevisitCurrentGlobalScore = g_RevisitGlobalScoreAtBeginingOfLevel;
    g_IndCurrentEnv = g_RevisitIndCurrentEnv;
    strcpy(SAV2_g_LevelNameAfterReinitToSave, SAV2_g_stList.stListHeader.szLevelNameAfterRevisit);
    SAV2_fn_vUpdateVibrations();
}

void SAV2_fn_vSaveAfterTransition(char *p_szName)
{
    strcpy(SAV2_g_szSaveAfterTransition, p_szName);
}

void fn_vInitLoadingLevelProperties(void)
{
    GAM_g_a_stLoadingLevel_Properties[0].uwMaskValue = GAM_C_uwLevelSinglePlayer;
    strcpy(GAM_g_a_stLoadingLevel_Properties[0].szScriptTag, "S");
    GAM_g_a_stLoadingLevel_Properties[1].uwMaskValue = GAM_C_uwLevelMultiPlayer;
    strcpy(GAM_g_a_stLoadingLevel_Properties[1].szScriptTag, "M");
}
