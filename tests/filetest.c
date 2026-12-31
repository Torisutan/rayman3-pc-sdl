/* filetest.c : paths as the game writes them, on the disk of this system, below the folder given (tools/filetest.py) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "FIL.h"
#include "HMU.h"
#include "LST.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/path.h"

static int gs_iWrong;

void *HMU_fn_p_vMalloc(unsigned int ulSize, ACP_tdxBool bTempMalloc)
{
    return malloc(ulSize);
}

static void fn_vCheck(const char *szWhat, int bOk)
{
    if (!bOk)
    {
        gs_iWrong++;
        printf("WRONG: %s\n", szWhat);
    }
}

static void fn_vWrite(const char *szPath)
{
    FILE *p_stFile = FIL_fn_p_stOpen(szPath, "wb");

    fn_vCheck(szPath, p_stFile != NULL);
    if (p_stFile != NULL)
    {
        fputs("text", p_stFile);
        fclose(p_stFile);
    }
}

static int fn_bCanBeRead(const char *szPath)
{
    char szText[8] = "";
    FILE *p_stFile = FIL_fn_p_stOpen(szPath, "rb");

    if (p_stFile == NULL)
        return 0;
    fgets(szText, sizeof(szText), p_stFile);
    fclose(p_stFile);
    return !strcmp(szText, "text");
}

/* the names found, each with a "," behind it */
static const char *fn_szSearch(const char *szPattern, unsigned long ulAttrib)
{
    static char szNames[1024];
    struct FIL_tdstFileNameList_ stList;
    FIL_tdxHandleToFileNameListElement hElement;
    long i;

    szNames[0] = 0;
    LST2_M_DynamicInitAnchor(&stList.hFileNameListAnchor);
    FIL_fn_vSearchInFile(&stList, szPattern, ulAttrib);
    LST2_M_DynamicForEachElementOf(&stList.hFileNameListAnchor, hElement, i)
    {
        strcat(szNames, hElement->szFileName);
        strcat(szNames, ",");
    }
    return szNames;
}

static void fn_vCheckSearch(const char *szPattern, unsigned long ulAttrib, const char *szWanted)
{
    const char *szFound = fn_szSearch(szPattern, ulAttrib);

    if (strcmp(szFound, szWanted))
    {
        gs_iWrong++;
        printf("WRONG: %s finds %s and not %s\n", szPattern, szFound, szWanted);
    }
}

int main(int argc, char *argv[])
{
    char szHere[1024], szPath[1200];
    size_t i;

    fn_vCheck("a new folder with one above it", FIL_fn_bMakeFolder(argv[1]));
    fn_vCheck("go there", FIL_fn_bSetCurrentFolder(argv[1]));
    fn_vCheck("where", FIL_fn_bGetCurrentFolder(szHere, sizeof(szHere)) && szHere[strlen(szHere) - 1] != '/' && szHere[strlen(szHere) - 1] != '\\');

    fn_vCheck("folders with both separators", FIL_fn_bMakeFolder("Gamedatabin\\World/Levels"));
    fn_vCheck("a folder again, other letters", FIL_fn_bMakeFolder("GAMEDATAbin\\world"));
    fn_vCheckSearch("*", FIL_C_ulAttribDirectory, "Gamedatabin,");
    fn_vWrite("GameDataBin\\WORLD\\levels\\Fix.Lvl");
    fn_vCheck("other letters", fn_bCanBeRead("gamedatabin/world\\LEVELS\\fix.lvl"));
    fn_vCheck("the letters of the disk", fn_bCanBeRead("Gamedatabin\\World\\Levels\\Fix.Lvl"));
    fn_vCheck("two separators, a dot", fn_bCanBeRead(".\\Gamedatabin\\\\World\\.\\levels\\fix.lvl"));
    fn_vCheck("the folder above", fn_bCanBeRead("gamedatabin\\world\\..\\WORLD\\levels\\fix.lvl"));
    sprintf(szPath, "%s\\gamedatabin\\world\\levels\\FIX.LVL", szHere);
    fn_vCheck("the whole path", fn_bCanBeRead(szPath));
    for (i = 0; szHere[i] != 0; i++)
        if (szPath[i] >= 'A' && szPath[i] <= 'Z')
            szPath[i] += 'a' - 'A';
    fn_vCheck("the whole path in small letters", fn_bCanBeRead(szPath));
    fn_vCheck("not there", !fn_bCanBeRead("Gamedatabin\\World\\Levels\\Fix.Lv") && !FIL_fn_bDoesPathExist("Gamedatabin\\Wor"));
    fn_vCheck("nothing on the way", FIL_fn_p_stOpen("None\\at\\all.txt", "wb") == NULL && !FIL_fn_bDoesPathExist("None"));

    FIL_fn_bMakeFolder("Save\\Folder.sav");
    fn_vWrite("Save\\b.sav");
    fn_vWrite("Save\\_.sav");
    fn_vWrite("Save\\A.SAV");
    fn_vWrite("Save\\C.sav");
    fn_vWrite("Save\\C1.sav");
    fn_vWrite("Save\\c.txt");
    fn_vWrite("Save\\none");
    fn_vWrite("save\\B.SAV");           /* the same as b.sav */
    fn_vCheckSearch("save\\*.sav", FIL_C_ulAttribArchive, "A.SAV,b.sav,C.sav,C1.sav,_.sav,");
    fn_vCheckSearch("Save\\*.sav", FIL_C_ulAttribDirectory, "Folder.sav,");
    fn_vCheckSearch("Save/*.*", FIL_C_ulAttribArchive, "A.SAV,b.sav,C.sav,c.txt,C1.sav,none,_.sav,");
    fn_vCheckSearch("Save/*", FIL_C_ulAttribDirectory | FIL_C_ulAttribArchive, "A.SAV,b.sav,C.sav,c.txt,C1.sav,Folder.sav,none,_.sav,");
    fn_vCheckSearch("Nowhere\\*.sav", FIL_C_ulAttribArchive, "");
    fn_vCheck("remove", FIL_fn_bRemoveFile("SAVE\\B.sav") && !FIL_fn_bDoesPathExist("Save\\b.sav") && !FIL_fn_bRemoveFile("Save\\b.sav"));

    printf("%d wrong\n", gs_iWrong);
    return gs_iWrong != 0;
}
