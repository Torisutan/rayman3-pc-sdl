#include "GAM.h"

#include "SVG.h"
#include "DPT.h"

#include "INO.h"
#include "GLI/Specif/PC_Device.h"

extern long GAM_g_lSoundOnHD;
extern long GAM_g_lComplete;
void FUN_00401100();
void GLI_PC_fn_vParseTexturesMemIni(char *p_szTexturesMem);

#pragma optimize("", on)

char *GAM_fn_szGetCDVolumeName(void);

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
char *GAM_g_a_szVideosOnCD1[] =
{
    "ubi.bik", "trailer.bik", NULL
};
char *GAM_g_a_szVideosOnCD2[] =
{
    "intro.bik", "menu10.bik", "swamp51.bik", "balloon.bik", "bulb.bik", "harry.bik", "james.bik",
    "toilet.bik", NULL
};
char *GAM_g_a_szVideosOnCD3[] =
{
    "fact22.bik", "kna60.bik", "menu20.bik", "menu30.bik", "mount4x.bik", "outro.bik",
    "brkplier.bik", "crzplier.bik", "hammer.bik", "satyr.bik", NULL
};
unsigned char GAM_g_ucTexturesBPP = 32;
long GAM_g_lModemQuality = -1;
long GAM_g_lUDPPort = -2;
long GAM_g_bCompleteInstall;
unsigned char DAT_007d9df0;
char GAM_g_szCDDrive[4];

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
    if (!FUN_00485bd0())
    {
        Erm_fn_iMessageBox("Graphics Dll not found, run install", "Setup problem", MB_TOPMOST | MB_ICONHAND);
        exit(-1);
    }
    fn_vSetDefaultGameDataPath();
}

void GAM_fn_vReadUbiIniString(char *szSection, char *szKey, long lSize, char *szValue)
{
    char szIniFile[260];

    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    GetPrivateProfileStringA(szSection, szKey, szValue, szValue, lSize, szIniFile);
}

void GAM_fn_vWriteStringInUbiIniFile(char *szSection, char *szKey, char *szValue)
{
    char szIniFile[260];

    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    WritePrivateProfileStringA(szSection, szKey, szValue, szIniFile);
}

int GAM_fn_iGetCDOfLevel(char *szLevelName)
{
    char *szCDLevelName;
    int i;

    i = 0;
    while (GAM_g_a_szLevelsOnCD1[i])
    {
        szCDLevelName = GAM_g_a_szLevelsOnCD1[i++];
        if (strcmp(_strlwr(szCDLevelName), _strlwr(szLevelName)) == 0)
            return 0;
    }
    i = 0;
    while (GAM_g_a_szLevelsOnCD2[i])
    {
        szCDLevelName = GAM_g_a_szLevelsOnCD2[i++];
        if (strcmp(_strlwr(szCDLevelName), _strlwr(szLevelName)) == 0)
            return 1;
    }
    i = 0;
    while (GAM_g_a_szLevelsOnCD3[i])
    {
        szCDLevelName = GAM_g_a_szLevelsOnCD3[i++];
        if (strcmp(_strlwr(szCDLevelName), _strlwr(szLevelName)) == 0)
            return 2;
    }
    return 3;
}

int GAM_fn_iGetCDOfCurrentLevel(void)
{
    if (strlen(g_stEngineStructure.szNextLevelName))
        return GAM_fn_iGetCDOfLevel(g_stEngineStructure.szNextLevelName);
    if (strlen(g_stEngineStructure.szLevelName))
        return GAM_fn_iGetCDOfLevel(g_stEngineStructure.szLevelName);
    return 0;
}

int GAM_fn_iGetCDOfVideo(char *szVideoName)
{
    char *szCDVideoName;
    int i;

    if (GAM_g_bCompleteInstall)
        return 0;
    i = 0;
    while (GAM_g_a_szVideosOnCD1[i])
    {
        szCDVideoName = GAM_g_a_szVideosOnCD1[i++];
        if (strcmp(_strlwr(szCDVideoName), _strlwr(szVideoName)) == 0)
            return 0;
    }
    i = 0;
    while (GAM_g_a_szVideosOnCD2[i])
    {
        szCDVideoName = GAM_g_a_szVideosOnCD2[i++];
        if (strcmp(_strlwr(szCDVideoName), _strlwr(szVideoName)) == 0)
            return 1;
    }
    i = 0;
    while (GAM_g_a_szVideosOnCD3[i])
    {
        szCDVideoName = GAM_g_a_szVideosOnCD3[i++];
        if (strcmp(_strlwr(szCDVideoName), _strlwr(szVideoName)) == 0)
            return 2;
    }
    return 3;
}

void GAM_fn_vAskForCDOfVideo(char *szVideoName)
{
    char szIniFile[260];
    char szLanguage[256];
    char szTitle[256];
    char szMessage[256];
    char *szVolumeName;

    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    GetPrivateProfileStringA("Rayman3", "Language", "English", szLanguage, 255, szIniFile);
    switch (GAM_fn_iGetCDOfVideo(szVideoName))
    {
    case 1:
        szVolumeName = GAM_fn_szGetCDVolumeName();
        if (_stricmp(szLanguage, "French") == 0)
        {
            sprintf(szMessage, "Veuillez insérer le CD 2 dans votre lecteur CD-ROM.");
            sprintf(szTitle, "Impossible de trouver le CD de %s", "Rayman III");
        }
        else if (_stricmp(szLanguage, "Spanish") == 0)
        {
            sprintf(szMessage, "Introduce el CD 2 de Rayman 3 en la unidad de CD-ROM.");
            sprintf(szTitle, "CD de %s no válido", "Rayman III");
        }
        else if (_stricmp(szLanguage, "Italian") == 0)
        {
            sprintf(szMessage, "Inserisci il CD 2 di Rayman 3 nel lettore CD-ROM.");
            sprintf(szTitle, "Impossibile trovare il CD di %s", "Rayman III");
        }
        else if (_stricmp(szLanguage, "German") == 0)
        {
            sprintf(szMessage, "Bitte legen Sie CD 2 von Rayman 3 in Ihr CD-ROM Laufwerk ein.");
            sprintf(szTitle, "Die %s CD-ROM kann nicht gelesen werden", "Rayman III");
        }
        else
        {
            sprintf(szMessage, "Please insert the CD 2 in the CD-ROM drive.");
            sprintf(szTitle, "%s CD not found", "Rayman III");
        }
        while (_stricmp(szVolumeName, "R3_CD2") != 0)
        {
            if (Erm_fn_iMessageBox(szMessage, szTitle, MB_TOPMOST | MB_ICONEXCLAMATION | MB_RETRYCANCEL) == IDCANCEL)
                exit(-1);
            szVolumeName = GAM_fn_szGetCDVolumeName();
        }
        break;
    case 2:
        szVolumeName = GAM_fn_szGetCDVolumeName();
        if (_stricmp(szLanguage, "French") == 0)
        {
            sprintf(szMessage, "Veuillez insérer le CD 3 dans votre lecteur CD-ROM.");
            sprintf(szTitle, "Impossible de trouver le CD de %s", "Rayman III");
        }
        else if (_stricmp(szLanguage, "Spanish") == 0)
        {
            sprintf(szMessage, "Introduce el CD 3 de Rayman 3 en la unidad de CD-ROM.");
            sprintf(szTitle, "CD de %s no válido", "Rayman III");
        }
        else if (_stricmp(szLanguage, "Italian") == 0)
        {
            sprintf(szMessage, "Inserisci il CD 3 di Rayman 3 nel lettore CD-ROM.");
            sprintf(szTitle, "Impossibile trovare il CD di %s", "Rayman III");
        }
        else if (_stricmp(szLanguage, "German") == 0)
        {
            sprintf(szMessage, "Bitte legen Sie CD 3 von Rayman 3 in Ihr CD-ROM Laufwerk ein.");
            sprintf(szTitle, "Die %s CD-ROM kann nicht gelesen werden", "Rayman III");
        }
        else
        {
            sprintf(szMessage, "Please insert the CD 3 in the CD-ROM drive.");
            sprintf(szTitle, "%s CD not found", "Rayman III");
        }
        while (_stricmp(szVolumeName, "R3_CD3") != 0)
        {
            if (Erm_fn_iMessageBox(szMessage, szTitle, MB_TOPMOST | MB_ICONEXCLAMATION | MB_RETRYCANCEL) == IDCANCEL)
                exit(-1);
            szVolumeName = GAM_fn_szGetCDVolumeName();
        }
        break;
    }
}

char *GAM_fn_szGetTexturesFile(void)
{
    static char szTexturesFile[256];
    char szIniFile[260];
    char szSection[256];
    char szQuality[256];
    char *szVolumeName;

    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    strcpy(szSection, "Rayman3");
    GetPrivateProfileStringA(szSection, "TexturesQuality", "", szQuality, 255, szIniFile);
    if (strlen(szQuality))
        atoi(szQuality);
    GAM_g_ucTexturesBPP = 32;
    switch (GAM_fn_iGetCDOfCurrentLevel())
    {
    case 0:
        szVolumeName = GAM_fn_szGetCDVolumeName();
        if (strcmp(szVolumeName, "R3_CD2") == 0)
        {
            if (GAM_g_ucTexturesBPP == 16)
                sprintf(szTexturesFile, "Tex16_1.cnt");
            else
                sprintf(szTexturesFile, "Tex32_1.cnt");
        }
        else
        {
            if (GAM_g_ucTexturesBPP == 16)
                sprintf(szTexturesFile, "Tex16_2.cnt");
            else
                sprintf(szTexturesFile, "Tex32_2.cnt");
        }
        break;
    case 1:
        if (GAM_g_ucTexturesBPP == 16)
            sprintf(szTexturesFile, "Tex16_1.cnt");
        else
            sprintf(szTexturesFile, "Tex32_1.cnt");
        break;
    case 2:
        if (GAM_g_ucTexturesBPP == 16)
            sprintf(szTexturesFile, "Tex16_2.cnt");
        else
            sprintf(szTexturesFile, "Tex32_2.cnt");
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
    char szIniFile[260];
    char szSection[256];

    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    strcpy(szSection, "Rayman3");
    GetPrivateProfileStringA(szSection, "VignettesFile", "", szVignettesFile, 255, szIniFile);
    return szVignettesFile;
}

long GAM_fn_lGetModemQuality(void)
{
    char szIniFile[260];

    if (GAM_g_lModemQuality == -1)
    {
        GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
        strcat(szIniFile, "/UbiSoft/Ubi.ini");
        GAM_g_lModemQuality = GetPrivateProfileIntA("Rayman3", "ModemQuality", 1, szIniFile);
    }
    return GAM_g_lModemQuality;
}

long GAM_fn_lGetUDPPort(void)
{
    char szIniFile[260];

    if (GAM_g_lUDPPort == -2)
    {
        GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
        strcat(szIniFile, "/UbiSoft/Ubi.ini");
        GAM_g_lUDPPort = GetPrivateProfileIntA("Rayman3", "UDPPort", -1, szIniFile);
    }
    return GAM_g_lUDPPort;
}

void GAM_fn_vReadUbiIniFileForGame(void)
{
    char szSection[256];
    char szIniFile[260];
    char szValue[256];
    long lDynamicShadows;

    strcpy(szSection, "Rayman3");
    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    GetPrivateProfileStringA(szSection, "GLI_Mode", "1 - 640 x 480 x 16", szValue, 255, szIniFile);
    GLI_vParseDisplayMode(szValue);
    GLI_vSetAdapter(GetPrivateProfileIntA(szSection, "Adapter", 0, szIniFile));
    GetPrivateProfileStringA(szSection, "Identifier", "", szValue, 255, szIniFile);
    GLI_vParseDeviceIdentifier(szValue);
    GLI_vSetTexturesCompressed(GetPrivateProfileIntA(szSection, "TexturesCompressed", 0, szIniFile));
    GLI_vSetTnL(GetPrivateProfileIntA(szSection, "TnL", 0, szIniFile));
    GLI_vSetTrilinear(GetPrivateProfileIntA(szSection, "TriLinear", 0, szIniFile));
    lDynamicShadows = GetPrivateProfileIntA(szSection, "DynamicShadows", 0, szIniFile);
    FUN_00401100(lDynamicShadows, GetPrivateProfileIntA(szSection, "StaticShadows", 0, szIniFile));
    FUN_00401100(GetPrivateProfileIntA(szSection, "Outline", 0, szIniFile));
    GetPrivateProfileStringA(szSection, "TexturesMem", "Agp", szValue, 255, szIniFile);
    GLI_PC_fn_vParseTexturesMemIni(szValue);
    GetPrivateProfileStringA(szSection, "SoundOnHD", "0", szValue, 255, szIniFile);   /* FIX(BUGS.md#11) */
    sscanf(szValue, "%d", &GAM_g_lSoundOnHD);
    GetPrivateProfileStringA(szSection, "Complete", "1", szValue, 255, szIniFile);   /* FIX(BUGS.md#11) */
    sscanf(szValue, "%d", &GAM_g_lComplete);
    DAT_007d9df0 = 0;
    IPT_g_lCameraHorizontalAxis = GetPrivateProfileIntA(szSection, "Camera_HorizontalAxis", 2, szIniFile);
    IPT_g_lCameraVerticalAxis = GetPrivateProfileIntA(szSection, "Camera_VerticalAxis", 5, szIniFile);
    GetPrivateProfileStringA(szSection, "StartDirectory", "Gamedata", szValue, 255, szIniFile);   /* FIX(BUGS.md#11) */
    fn_vSetGameDataPath(szValue);
    GetPrivateProfileStringA(szSection, "SingleProcessor", "No", szValue, 255, szIniFile);   /* FIX(BUGS.md#11) */
    if (_stricmp(szValue, "Yes") == 0)
        SetProcessAffinityMask(GetCurrentProcess(), 1);
    GAM_fn_lGetModemQuality();
    GAM_fn_lGetUDPPort();
}

#pragma optimize("", off)
char *GAM_fn_szGetCDVolumeName(void)
{
    static char szVolumeName[128];

    strcpy(szVolumeName, "");
    GetVolumeInformationA(GAM_g_szCDDrive, szVolumeName, 128, NULL, NULL, NULL, NULL, 0);
    return szVolumeName;
}

extern char g_szCDRomPath[];
extern char GAM_g_szCDDrive[];
#pragma optimize("", off)
void GAM_fn_vFindCD(void)
{
    DWORD dwDrives;
    char szLanguage[256];
    char szIniFile[260];
    char szWindowTitle[260];
    BOOL bFound;
    char szErrorText[260];
    int i;

    dwDrives = GetLogicalDrives();
    strcpy(GAM_g_szCDDrive, "A:\\");
    bFound = FALSE;
    g_szCDRomPath[0] = 0;
    while (!bFound)
    {
        for (i = 0; i < 32; i++)
        {
            if (dwDrives & (1 << i))
            {
                GAM_g_szCDDrive[0] = (char)(i + 'A');
                if (GetDriveTypeA(GAM_g_szCDDrive) == DRIVE_CDROM)
                {
                    char *szVolumeName = GAM_fn_szGetCDVolumeName();

                    if (!stricmp(szVolumeName, "R3_CD2") || !stricmp(szVolumeName, "R3_CD3"))
                    {
                        sprintf(g_szCDRomPath, "%c:%s", i + 'A', "\\program files\\Ubi Soft\\Rayman3");
                        bFound = TRUE;
                        break;
                    }
                }
            }
        }
        if (bFound)
            break;
        GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
        strcat(szIniFile, "/UbiSoft/Ubi.ini");
        GetPrivateProfileStringA("Rayman3", "Language", "English", szLanguage, 255, szIniFile);
        if (!stricmp(szLanguage, "French"))
        {
            sprintf(szErrorText, "Veuillez insérer le CD 2 ou le CD 3 dans votre lecteur CD-ROM.");
            sprintf(szWindowTitle, "Impossible de trouver le CD de %s", "Rayman III");
        }
        else if (!stricmp(szLanguage, "Spanish"))
        {
            sprintf(szErrorText, "Introduce el CD 2 o CD 3 de Rayman 3 en la unidad de CD-ROM.");
            sprintf(szWindowTitle, "CD de %s no válido", "Rayman III");
        }
        else if (!stricmp(szLanguage, "Italian"))
        {
            sprintf(szErrorText, "Inserisci il CD 2 o CD 3 di Rayman 3 nel lettore CD-ROM.");
            sprintf(szWindowTitle, "Impossibile trovare il CD di %s", "Rayman III");
        }
        else if (!stricmp(szLanguage, "German"))
        {
            sprintf(szErrorText, "Bitte legen Sie CD 2 oder CD 3 von Rayman 3 in Ihr CD-ROM Laufwerk ein..");
            sprintf(szWindowTitle, "Die %s CD-ROM kann nicht gelesen werden", "Rayman III");
        }
        else
        {
            sprintf(szErrorText, "Please insert the CD 2 or the CD 3 in the CD-ROM drive.");
            sprintf(szWindowTitle, "%s CD not found", "Rayman III");
        }
        if (Erm_fn_iMessageBox(szErrorText, szWindowTitle, MB_RETRYCANCEL) == IDCANCEL)
            exit(-1);
    }
}
#pragma optimize("", on)
