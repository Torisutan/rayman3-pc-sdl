#include <stdio.h>
#include "ERM.h"
#include "GAM.h"
#include "GAM/specif/PC/LoadGame.h"

#include "DPT.h"

#include "INO.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/material.h"
#include "GLI/texture.h"
#include "RM3/gameitf.h"
#include "FIL.h"




char *GAM_g_a_szLevelsOnCD1[] =
{
    "MenuMap", "toudi_00", "snipe_00", "raz_map", "crush", "sentinel", "ballmap", "commando",
    "ship_map", "BonusTXT", "menumap", "ten_map", NULL
};
char *GAM_g_a_szLevelsOnCD2[] =
{
    "intro_10", "intro_15", "intro_17", "intro_20", "menu_00", "sk8_00", "wood_11", "wood_10",
    "wood_19", "wood_50", "menu_10", "sk8_10", "swamp_60", "swamp_82", "swamp_81", "swamp_83",
    "swamp_50", "swamp_51", "moor_00", "moor_30", "moor_60", "moor_19", "menu_20", NULL
};
char *GAM_g_a_szLevelsOnCD3[] =
{
    "sk8_20", "knaar_10", "knaar_20", "knaar_30", "knaar_45", "knaar_60", "knaar_69", "knaar_70",
    "menu_30", "flash_20", "flash_30", "flash_10", "sea_10", "mount_50", "mount_4x", "fact_40",
    "fact_50", "fact_55", "fact_34", "fact_22", "tower_10", "tower_20", "tower_30", "tower_40",
    "lept_15", "staff", "endgame", NULL
};

void GAM_fn_vTreatExeParameters(void)
{
    g_cIsLevelOk = 0;
    if (strstr(GAM_PC_fn_szGetCmdLine(), "-level:"))
    {
        char szLevelName[40] = " ";

        sscanf(strstr(GAM_PC_fn_szGetCmdLine(), "-level:") + strlen("-level:"), "%s", szLevelName);
        fn_vSetFirstLevelName(szLevelName);
        g_cIsLevelOk = 1;
    }
    fn_vSetDefaultGameDataPath();
}

void GAM_fn_vReadUbiIniString(char *szSection, char *szKey, long lSize, char *szValue)
{

    FIL_fn_ulGetProfileString(szSection, szKey, szValue, szValue, lSize, DPT_fn_szGetUbiIniFile());
}

void GAM_fn_vWriteStringInUbiIniFile(char *szSection, char *szKey, char *szValue)
{

    FIL_fn_bWriteProfileString(szSection, szKey, szValue, DPT_fn_szGetUbiIniFile());
}

int GAM_fn_iGetCDOfLevel(char *szLevelName)
{
    char *szCDLevelName;
    int i;

    i = 0;
    while (GAM_g_a_szLevelsOnCD1[i])
    {
        szCDLevelName = GAM_g_a_szLevelsOnCD1[i++];
        if (_stricmp(szCDLevelName, szLevelName) == 0)
            return GAM_C_iFirstCD;
    }
    i = 0;
    while (GAM_g_a_szLevelsOnCD2[i])
    {
        szCDLevelName = GAM_g_a_szLevelsOnCD2[i++];
        if (_stricmp(szCDLevelName, szLevelName) == 0)
            return GAM_C_iSecondCD;
    }
    i = 0;
    while (GAM_g_a_szLevelsOnCD3[i])
    {
        szCDLevelName = GAM_g_a_szLevelsOnCD3[i++];
        if (_stricmp(szCDLevelName, szLevelName) == 0)
            return GAM_C_iThirdCD;
    }
    return GAM_C_iNoCD;
}

int GAM_fn_iGetCDOfCurrentLevel(void)
{
    if (strlen(g_stEngineStructure.szNextLevelName))
        return GAM_fn_iGetCDOfLevel(g_stEngineStructure.szNextLevelName);
    if (strlen(g_stEngineStructure.szLevelName))
        return GAM_fn_iGetCDOfLevel(g_stEngineStructure.szLevelName);
    return GAM_C_iFirstCD;
}

/* the textures are in two files, by the CD the level came on */
char *GAM_fn_szGetTexturesFile(void)
{
    static char szTexturesFile[256];

    switch (GAM_fn_iGetCDOfCurrentLevel())
    {
    case GAM_C_iFirstCD:
    case GAM_C_iThirdCD:
        strcpy(szTexturesFile, "Tex32_2.cnt");
        break;
    case GAM_C_iSecondCD:
        strcpy(szTexturesFile, "Tex32_1.cnt");
        break;
    }
    return szTexturesFile;
}

char *GAM_fn_szGetTexturesPath(void)
{
    static char szTexturesPath[256];

    sprintf(szTexturesPath, "%sbin\\%s", g_stDataPath.szGameData, GAM_fn_szGetTexturesFile());
    return szTexturesPath;
}

char *GAM_fn_szGetVignettesFile(void)
{
    static char szVignettesFile[256];
    char szSection[256];

    strcpy(szSection, "Rayman3");
    FIL_fn_ulGetProfileString(szSection, "VignettesFile", "", szVignettesFile, 255, DPT_fn_szGetUbiIniFile());
    return szVignettesFile;
}

void GAM_fn_vReadUbiIniFileForGame(void)
{
    char szSection[256];
    char szValue[256];

    strcpy(szSection, "Rayman3");
    FIL_fn_ulGetProfileString(szSection, "GLI_Mode", "1 - 640 x 480 x 16", szValue, 255, DPT_fn_szGetUbiIniFile());
    GLI_vParseDisplayMode(szValue);
    GLI_vSetAdapter(FIL_fn_lGetProfileInt(szSection, "Adapter", 0, DPT_fn_szGetUbiIniFile()));
    FIL_fn_ulGetProfileString(szSection, "Identifier", "", szValue, 255, DPT_fn_szGetUbiIniFile());
    GLI_vParseDeviceIdentifier(szValue);
    GLI_vSetTexturesCompressed(FIL_fn_lGetProfileInt(szSection, "TexturesCompressed", 0, DPT_fn_szGetUbiIniFile()));
    GLI_vSetTnL(FIL_fn_lGetProfileInt(szSection, "TnL", 0, DPT_fn_szGetUbiIniFile()));
    GLI_vSetTrilinear(FIL_fn_lGetProfileInt(szSection, "TriLinear", 0, DPT_fn_szGetUbiIniFile()));
    FIL_fn_ulGetProfileString(szSection, "TexturesMem", "Agp", szValue, 255, DPT_fn_szGetUbiIniFile());
    GLI_PC_fn_vParseTexturesMemIni(szValue);
    IPT_g_lCameraHorizontalAxis = FIL_fn_lGetProfileInt(szSection, "Camera_HorizontalAxis", 2, DPT_fn_szGetUbiIniFile());
    IPT_g_lCameraVerticalAxis = FIL_fn_lGetProfileInt(szSection, "Camera_VerticalAxis", 5, DPT_fn_szGetUbiIniFile());
    FIL_fn_ulGetProfileString(szSection, "StartDirectory", "Gamedata", szValue, 255, DPT_fn_szGetUbiIniFile());   /* FIX(BUGS.md#11) */
    fn_vSetGameDataPath(szValue);
    FIL_fn_ulGetProfileString(szSection, "SingleProcessor", "No", szValue, 255, DPT_fn_szGetUbiIniFile());   /* FIX(BUGS.md#11) */
    if (_stricmp(szValue, "Yes") == 0)
        SetProcessAffinityMask(GetCurrentProcess(), 1);
}

