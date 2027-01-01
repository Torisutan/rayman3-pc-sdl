#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "AI.h"
#include "GAM.h"
#include "GLD.h"
#include "GLI.h"
#include "IPT.h"
#include "TMP.h"
#include "TXT.h"
#include "ago.h"
#include "GLI/Specif/mater_st.h"
#include "GAM/SnapShot.h"
#include "GLI/Area2D.h"


#define M2D_C_ulTextColor     0xFFF5E9CF
#define M2D_C_ulSelectedColor 0xFFFFDA00
#define M2D_C_ulGrayedColor   0xFF003264
#define M2D_C_ulInfoColor     0xFF7A7777
#define M2D_C_ulTitleColor    0xFFF8E0AC
#define M2D_C_ulButtonColor   0xFFED9E4F

GAM_tdstMenuControl             g_aMenuControl[eMenuControl_Number];
int                             g_IsWaitingForControl;
IPT_tdxHandleToEntryElement g_hWaitingKeyEntry;
IPT_tdxHandleToEntryElement g_hWaitingPadEntry;
unsigned int                    g_NbWaitingDots;
unsigned int                    g_LastWaitingDotTime;
float g_OffsetStepForScroll = 1.5f;
int g_CurrentSelectedTextSize = 250;
int g_IsIncreaseSelectedTextSize = 1;
int g_IsUpdateSelectedTextSize = 1;
float g_CurrentSelectedSpriteScale = 1.0f;
float g_YTitle = -20.0f;
float g_XTextLeft = 39.0f;
float g_XText = 75.0f;
float g_YButtonText = 95.0f;
int g_aNbCageByLevel[] = { 0, 10, 9, 9, 12, 0, 3, 7, 10 };
int g_AreYouSureValue = 1;
char*                           g_szUnnamedKey = "???";
char*                           g_szWaitingDots = "...";
char                            g_szArrowUp[] = "\\f1:u";
char                            g_szArrowDown[] = "\\f1:d";
char                            g_szArrowRight[] = "\\f1:r";
char                            g_szArrowLeft[] = "\\f1:l";
unsigned char g_aNbGradOn[3] = { 2, 5, 3 };
char g_aNumLesson[11][4] = { "134", "219", "502", "312", "100", "273", "321", "408", "069", "503", "169" };
float g_StepShake = 5.0f;
signed char g_SignStepShake = 1;
float g_XCenterStamp = 50.0f;
float g_YCenterStamp = 50.0f;
float g_ScaleStamp = 6.0f;
unsigned int g_aMaxHappyScoreByLevel[9] = { 20820, 44500, 25900, 58000, 55500, 26888, 26700, 43700, 48000 };

int g_NumFirstCharForScroll = 0;
float g_OffsetXForScroll = 0.0f;
int g_IsIncreaseSelectedSpriteScale = 0;
float g_AngleGear1 = 0.0f;
float g_AngleGear2 = 0.0f;
char* g_szAreYouSureQuestion = NULL;
char* g_szHelp = NULL;
char g_CurrentSaveName[8] = "";
char g_CurrentNameForSavePage[10] = { 0 };
int g_CurrentColForSelection = 0;
int g_CurrentLineForSelection = 0;
int g_CurrentSelectedCharNumber = 0;
unsigned char                   g_NbArcadeOpen = 0;
unsigned char g_NbCinematicOpen = 0;
int g_bAlbumIsWorking = 0;
int g_bAlbumLoadInProgress = 0;
int g_bAlbumInitialized = 0;
int g_NumScrollText = 0;
int g_NumStepAnimeStamp = 0;

int g_bAlbumMustBeReloaded;
struct tdst_Album_ g_stAlbum;
char g_szHallOfFameKeyString[20];
unsigned int g_aForKeyAlgo[4];
struct _tdstBinarizedDataForMenu g_aBinDataForMenu[eMenuText_Number];
int g_StartMenuPage;
struct tdstMenu2DPages_ aMenu2DPages[35];

void fn_vGetTextSizeInPercent(char* szText, float* p_fWidth, float* p_fHeight)
{
    TXT_fn_fComputePixelLengthOfString(szText, p_fWidth, p_fHeight);
    *p_fWidth = 100.0f * (*p_fWidth / (float)GLI_fn_ulGet2DWidth(g_p_stVpt->dwWidth));
    *p_fHeight = 100.0f * (*p_fHeight / (float)g_p_stVpt->dwHeight);
}

/* the menu's picture, and black beside it where the screen is wider */
static void fn_vDrawMenuPicture(void)
{
    float fLeft = (float)GLI_fn_lGet2DLeft(g_p_stVpt->dwWidth);

    GLI_g_bPictureIn2DArea = TRUE;
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 0.0f, 0.0f, 100.0f, 100.0f, 0.0f, 1.0f, 0.0f, 1.0f, g_hBGMaterialForMenu2D);
    GLI_g_bPictureIn2DArea = FALSE;
    if (fLeft > 0.0f)
    {
        GLI_vDraw2DRectangleWithColor(0.0f, fLeft, 0.0f, (float)g_p_stVpt->dwHeight, NULL, 0xFF000000);
        GLI_vDraw2DRectangleWithColor((float)g_p_stVpt->dwWidth - fLeft, (float)g_p_stVpt->dwWidth, 0.0f, (float)g_p_stVpt->dwHeight, NULL, 0xFF000000);
    }
}

void fn_vDrawBackground(void)
{
    GLI_Material_fn_lSetTextureOp(g_hBGMaterialForMenu2D, 0, GLI_C_ucOperatorOpaque);
    GLI_vSetGlobalAlpha(255.0f);
    fn_vDrawMenuPicture();
}

void fn_vDrawForeground(void)
{
    GLI_Material_fn_lSetTextureOp(g_hBGMaterialForMenu2D, 0, GLI_C_ucOperatorTransparent);
    GLI_vSetGlobalAlpha(255.0f);
    fn_vDrawMenuPicture();
}

void fn_vDrawRectangleWithPercent(float fLeft, float fRight, float fTop, float fBottom, unsigned int ulColor)
{
    GLI_vSetGlobalAlpha((float)(ulColor >> 24));
    GLI_vDraw2DRectangleWithColor(fLeft * (float)GLI_fn_ulGet2DWidth(g_p_stVpt->dwWidth) * (1.0f / 100.0f) + (float)GLI_fn_lGet2DLeft(g_p_stVpt->dwWidth),
        fRight * (float)GLI_fn_ulGet2DWidth(g_p_stVpt->dwWidth) * (1.0f / 100.0f) + (float)GLI_fn_lGet2DLeft(g_p_stVpt->dwWidth),
        fTop * (float)g_p_stVpt->dwHeight * (1.0f / 100.0f), fBottom * (float)g_p_stVpt->dwHeight * (1.0f / 100.0f), g_hSelectedFrameMaterialForMenu2D, ulColor);
    GLI_vSetGlobalAlpha(255.0f);
}

void fn_vDrawTextWithShadow(float X, float Y, char* szText, unsigned int ulColor)
{
    TXT_vAfficheSimpleWithShadow(g_p_stVpt, szText, X, Y, 0.0f, ulColor);
}

void fn_vDisplayScrollTextMenu2D(float X, float Y, float fWidthMax, char* szText, unsigned int ulColor)
{
    char szFirst[32];
    float fWidth, fHeight;
    char* p_szCurrent;
    unsigned int i;

    TXT_vAfficheSimpleWithColor(g_p_stVpt, szText + g_NumFirstCharForScroll, X - g_OffsetXForScroll, Y, 0.0f, ulColor);
    g_OffsetXForScroll += g_OffsetStepForScroll;
    if (g_OffsetXForScroll > 20.0f)
    {
        i = 0;
        p_szCurrent = szText + g_NumFirstCharForScroll;
        while (p_szCurrent[i] == '\\')
        {
            if (p_szCurrent[++i] == 'f')
            {
                i++;
                while (p_szCurrent[i] != ':')
                    i++;
                i++;
            }
            else if (p_szCurrent[i] == 'c')
            {
                i++;
                while (p_szCurrent[i] != ':')
                    i++;
                i++;
                while (p_szCurrent[i] != ':')
                    i++;
                i++;
                while (p_szCurrent[i] != ':')
                    i++;
                i++;
            }
        }
        i++;
        strncpy(szFirst, p_szCurrent, i);
        szFirst[i] = '\0';
        fn_vGetTextSizeInPercent(szFirst, &fWidth, &fHeight);
        g_NumFirstCharForScroll += i;
        g_OffsetXForScroll -= fWidth * 10.0f;
        if (g_NumFirstCharForScroll > (int)strlen(szText))
        {
            g_NumFirstCharForScroll = 0;
            g_OffsetXForScroll = -fWidthMax;
        }
    }
}

void fn_vUpdateSelectedTextSize(void)
{
    if (g_IsUpdateSelectedTextSize && g_CurrentActionMenu2D != eActionAreYouSure && g_CurrentActionMenu2D != eActionHelp)
    {
        if (g_IsIncreaseSelectedTextSize)
        {
            g_CurrentSelectedTextSize += 5;
            if (g_CurrentSelectedTextSize > 290)
                g_IsIncreaseSelectedTextSize = 0;
        }
        else
        {
            g_CurrentSelectedTextSize -= 5;
            if (g_CurrentSelectedTextSize < 210)
                g_IsIncreaseSelectedTextSize = 1;
        }
    }
}

void fn_vDrawSelectedText(float X, float Y, char* szText)
{
    char szMsg[100];
    float fWidth, fHeight;

    fn_vGetTextSizeInPercent(szText, &fWidth, &fHeight);
    if (strstr(szText, "\\l") != NULL)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, (float)(0.1 * X) - fWidth - 2.0f, (float)(0.1 * Y) - 7.0f, (float)(0.1 * X) + fWidth + 1.0f, (float)(0.1 * Y) + fHeight, 0.3f, 0.64f, 0.42f, 0.56f, g_hFixMaterialForMenu2D);
    else
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, (float)(0.1 * X) - fWidth - 2.0f, (float)(0.1 * Y) - 7.0f, (float)(0.1 * X) + fWidth + 1.0f, (float)(0.1 * Y) + fHeight, 0.3f, 0.64f, 0.42f, 0.56f, g_hFixMaterialForMenu2D);

    sprintf(szMsg, "\\jc\\z%d:%s", g_CurrentSelectedTextSize, szText + (szText[0] == '\\' && szText[1] == 'j' ? 3 : 0));
    fn_vDrawTextWithShadow(X, Y, szMsg, M2D_C_ulSelectedColor);
}

void fn_vReinitSpriteScale(void)
{
    g_CurrentSelectedSpriteScale = 1.0f;
}

void fn_vDraw2DSelectedSpriteWithPercentAndUVs(struct GLD_tdstViewportAttributes_* p_stVpt, MTH_tdxReal xXMin, MTH_tdxReal xYMin, MTH_tdxReal xXMax, MTH_tdxReal xYMax, MTH_tdxReal xUMin, MTH_tdxReal xUMax, MTH_tdxReal xVMin, MTH_tdxReal xVMax, ACP_tdxHandleOfMaterial hMaterial)
{
    float H;
    float W1;
    float H1;
    float W;

    W = xXMax - xXMin;
    H = xYMax - xYMin;
    W1 = W * g_CurrentSelectedSpriteScale;
    H1 = H * g_CurrentSelectedSpriteScale;
    xXMin = xXMin + (W - W1) / 2.0f;
    xYMin = xYMin + (H - H1) / 2.0f;
    GLI_vDraw2DSpriteWithPercentAndUVs(p_stVpt, xXMin, xYMin, xXMin + W1, xYMin + H1, xUMin, xUMax, xVMin, xVMax, hMaterial);

    if (g_IsIncreaseSelectedSpriteScale)
    {
        g_CurrentSelectedSpriteScale += 0.02f;
        if (g_CurrentSelectedSpriteScale >= 1.0f)
            g_IsIncreaseSelectedSpriteScale = 0;
    }
    else
    {
        g_CurrentSelectedSpriteScale -= 0.02f;
        if (g_CurrentSelectedSpriteScale <= 0.7f)
            g_IsIncreaseSelectedSpriteScale = 1;
    }
}

void fn_vAnimeBeginPage(void)
{
    if (g_YTitle < 12.0f)
        g_YTitle += 4.0f;

    if (g_GotoRight)
    {
        if (g_XText < g_XTextLeft)
            g_XText += 4.0f;
        if (g_XText > g_XTextLeft)
            g_XText = g_XTextLeft;
    }
    else
    {
        if (g_XText > g_XTextLeft)
            g_XText -= 4.0f;
        if (g_XText < g_XTextLeft)
            g_XText = g_XTextLeft;
    }

    if (g_YButtonText > 80.0f)
        g_YButtonText -= 4.0f;

    if (g_YTitle >= 12.0f && ((g_XText >= g_XTextLeft && g_GotoRight) || (g_XText <= g_XTextLeft && !g_GotoRight)) && g_YButtonText <= 80.0f)
    {
        g_XText = g_XTextLeft;
        if (aMenu2DPages[g_CurrentMenu2DPage].eTypePage == eLevelTypePage)
        {
            g_CurrentActionMenu2D = eActionAnimeStamp;
            fn_vInitAnimeStamp();
        }
        else
            g_CurrentActionMenu2D = eActionNothing;
    }

    g_AngleGear1 += 0.3f;
    g_AngleGear2 -= 0.4f;
}

void fn_vAnimeEndPage(void)
{
    if (g_YTitle >= -20.0f)
        g_YTitle -= 4.0f;

    if (g_GotoRight)
    {
        if (g_XText <= 75.0f)
            g_XText += 4.0f;
    }
    else
    {
        if (g_XText >= 0.0f)
            g_XText -= 4.0f;
    }

    if (g_YButtonText <= 95.0f)
        g_YButtonText += 4.0f;

    if (g_YTitle < -20.0f && (g_XText > 75.0f || g_XText < 0.0f))
    {
        g_CurrentSelection = 0;
        g_CurrentActionMenu2D = eActionBeginOfPage;
        g_CurrentMenu2DPage = g_NextPage;
        g_YTitle = -20.0f;
        if (g_GotoRight)
            g_XText = 0.0f;
        else
            g_XText = 75.0f;

        switch (aMenu2DPages[g_CurrentMenu2DPage].eTypePage)
        {
            case eSaveFileTypePage:
                g_XTextLeft = 18.0f;
                break;
            case eControlOptionTypePage:
            case eAudioOptionTypePage:
                g_XTextLeft = 27.0f;
                break;
            default:
                g_XTextLeft = 39.0f;
                break;
        }
    }

    g_AngleGear1 -= 0.3f;
    g_AngleGear2 += 0.4f;
}

void fn_vDrawLevelPage(void)
{
    char szTmp[100];

    if (g_CurrentMenu2DPage == g_MaxIndCurrentEnv - 1 && !g_EndOfGameIsDone)
    {
        if (g_RevisitMode)
        {
            sprintf(szTmp, "%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Continue].hText));
            fn_vDrawSelectedText(280.0f, 10.0f * g_YButtonText + 20.0f, szTmp);
        }
    }
    else
    {
        sprintf(szTmp, "%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Revisit].hText));
        fn_vDrawSelectedText(280.0f, 10.0f * g_YButtonText + 20.0f, szTmp);
    }

    sprintf(szTmp, "\\jc\\z250:%s\\l\\l%s %u/%d\\l\\l%s\\l%u", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_NumberOfCages].hText),
        FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Hash].hText), fn_ulR3GetEnvNbCage(g_CurrentMenu2DPage + 1), g_aNbCageByLevel[g_CurrentMenu2DPage],
        FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_LevelScore].hText), fn_ulR3GetEnvScore(g_CurrentMenu2DPage + 1));
    fn_vDrawTextWithShadow(10.0f * g_XText, 450.0f, szTmp, M2D_C_ulTextColor);
}

void fn_vDrawTitleFrame(MTH_tdxReal xX1, MTH_tdxReal xY1, MTH_tdxReal xX2, MTH_tdxReal xY2)
{
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX1, xY1, xX1 + 3.0f, xY1 + 3.0f, 0.54f, 0.625f, 0.02f, 0.11f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX1 + 3.0f, xY1, xX2 - 3.0f, xY1 + 3.0f, 0.625f, 0.88f, 0.02f, 0.11f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX2 - 3.0f, xY1, xX2, xY1 + 3.0f, 0.88f, 0.968f, 0.02f, 0.11f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX1, xY1 + 3.0f, xX1 + 3.0f, xY2 - 3.0f, 0.54f, 0.625f, 0.11f, 0.28f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX1, xY2 - 3.0f, xX1 + 3.0f, xY2, 0.54f, 0.625f, 0.28f, 0.367f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX1 + 3.0f, xY2 - 3.0f, xX2 - 3.0f, xY2, 0.63f, 0.88f, 0.28f, 0.367f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX2 - 3.0f, xY2 - 3.0f, xX2, xY2, 0.88f, 0.968f, 0.28f, 0.367f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX2 - 3.0f, xY1 + 3.0f, xX2, xY2 - 3.0f, 0.88f, 0.968f, 0.11f, 0.28f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, xX1 + 3.0f, xY1 + 3.0f, xX2 - 3.0f, xY2 - 3.0f, 0.625f, 0.88f, 0.11f, 0.28f, g_hFixMaterialForMenu2D);
}

void SetAreYouSureValue(int Val)
{
    g_AreYouSureValue = Val;
}

int fn_GetAreYouSureValue(void)
{
    return g_AreYouSureValue;
}

void fn_vChangeAreYouSureValue(void)
{
    g_AreYouSureValue = 1 - g_AreYouSureValue;
}

void fn_vDrawAreYouSurePage(void)
{
    char szMsg[50];
    float fL, fH;
    float fY_YesNo;

    fn_vGetTextSizeInPercent(g_szAreYouSureQuestion, &fL, &fH);
    fL = fL / 2.0f + 5.0f;
    fn_vDrawRectangleWithPercent(40.0f - fL, 40.0f + fL, 30.0f, 50.0f + fH, 0xBB000000);
    fY_YesNo = 10.0f * (50.0f + fH - 5.0f);
    fn_vDrawTextWithShadow(400.0f, 400.0f, g_szAreYouSureQuestion, M2D_C_ulTextColor);

    if (g_AreYouSureValue)
    {
        sprintf(szMsg, "%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Yes].hText));
        fn_vDrawSelectedText(350.0f, fY_YesNo, szMsg);
        sprintf(szMsg, "\\jc%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_No].hText));
        fn_vDrawTextWithShadow(450.0f, fY_YesNo, szMsg, M2D_C_ulTextColor);
    }
    else
    {
        sprintf(szMsg, "\\jc%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Yes].hText));
        fn_vDrawTextWithShadow(350.0f, fY_YesNo, szMsg, M2D_C_ulTextColor);
        sprintf(szMsg, "%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_No].hText));
        fn_vDrawSelectedText(450.0f, fY_YesNo, szMsg);
    }
}

void fn_vDrawHelpPage(void)
{
    char szMsg[50];
    float fL, fH;
    float fY_Ok;

    fn_vGetTextSizeInPercent(g_szHelp, &fL, &fH);
    fL = fL / 2.0f + 5.0f;
    fn_vDrawRectangleWithPercent(40.0f - fL, 40.0f + fL, 30.0f, 50.0f + fH, 0xBB000000);
    fY_Ok = 10.0f * (50.0f + fH - 5.0f);
    fn_vDrawTextWithShadow(400.0f, 400.0f, g_szHelp, M2D_C_ulTextColor);
    sprintf(szMsg, "%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Ok].hText));
    fn_vDrawSelectedText(400.0f, fY_Ok, szMsg);
}

void fn_vDrawPalAndProgressiveYesNoPage(void)
{
    char szTmp[512];

    sprintf(szTmp, "\\jc\\z200:%s", aMenu2DPages[g_CurrentMenu2DPage].aText[0]);
    fn_vDrawTextWithShadow(10.0f * g_XText, 400.0f, szTmp, M2D_C_ulTextColor);
    fn_vDrawCenteredYesNo(10.0f * g_XText, 510.0f, g_CurrentSelection - 1);
}

void fn_vDrawPalAndProgressivePage(void)
{
    char szTmp[512];

    sprintf(szTmp, "\\jc\\z200:%s", aMenu2DPages[g_CurrentMenu2DPage].aText[0]);
    fn_vDrawTextWithShadow(10.0f * g_XText, 400.0f, szTmp, M2D_C_ulTextColor);
}

void fn_vDrawCenterScreenPage(void)
{
    char szTmp[512];

    sprintf(szTmp, "\\jc\\z200:%s", aMenu2DPages[g_CurrentMenu2DPage].aText[0]);
    fn_vDrawTextWithShadow(10.0f * g_XText, 400.0f, szTmp, M2D_C_ulTextColor);
}

void fn_vDrawClassicPage(void)
{
    float Y;
    unsigned int i;
    char szTmp[50];

    Y = 300.0f;
    if (strlen(aMenu2DPages[g_CurrentMenu2DPage].Title) != 0)
        Y = 400.0f;

    for (i = 0; i < aMenu2DPages[g_CurrentMenu2DPage].NbSelection; i++)
    {
        if (i == g_CurrentSelection)
        {
            sprintf(szTmp, "%s", aMenu2DPages[g_CurrentMenu2DPage].aText[i]);
            fn_vDrawSelectedText(10.0f * g_XText, Y, szTmp);
        }
        else if (aMenu2DPages[g_CurrentMenu2DPage].abGrayed[i])
        {
            sprintf(szTmp, "\\jc\\z250:%s", aMenu2DPages[g_CurrentMenu2DPage].aText[i]);
            fn_vDrawTextWithShadow(10.0f * g_XText, Y, szTmp, M2D_C_ulGrayedColor);
        }
        else
        {
            sprintf(szTmp, "\\jc\\z250:%s", aMenu2DPages[g_CurrentMenu2DPage].aText[i]);
            fn_vDrawTextWithShadow(10.0f * g_XText, Y, szTmp, M2D_C_ulTextColor);
        }

        if (strstr(aMenu2DPages[g_CurrentMenu2DPage].aText[i], "\\l") != NULL)
            Y += 140.0f;
        else
            Y += 110.0f;
    }
}

void fn_vDrawOnOff(float X, float Y, int State)
{
    float fWidth, fHeight;

    if (State)
    {
        fn_vDrawTextWithShadow(X, Y, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_On].hText), M2D_C_ulSelectedColor);
        fn_vGetTextSizeInPercent(FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_On].hText), &fWidth, &fHeight);
        X += fWidth * 10.0f;
        fn_vDrawTextWithShadow(X, Y, " - ", M2D_C_ulTextColor);
        fn_vGetTextSizeInPercent(" - ", &fWidth, &fHeight);
        X += fWidth * 10.0f;
        fn_vDrawTextWithShadow(X, Y, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Off].hText), M2D_C_ulGrayedColor);
    }
    else
    {
        fn_vDrawTextWithShadow(X, Y, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_On].hText), M2D_C_ulGrayedColor);
        fn_vGetTextSizeInPercent(FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_On].hText), &fWidth, &fHeight);
        X += fWidth * 10.0f;
        fn_vDrawTextWithShadow(X, Y, " - ", M2D_C_ulTextColor);
        fn_vGetTextSizeInPercent(" - ", &fWidth, &fHeight);
        X += fWidth * 10.0f;
        fn_vDrawTextWithShadow(X, Y, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Off].hText), M2D_C_ulSelectedColor);
    }
}

void fn_vDrawCenteredYesNo(float X, float Y, int State)
{
    float fL, fH;
    float fW, fW2;

    fn_vGetTextSizeInPercent(FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Yes].hText), &fW, &fH);
    fn_vGetTextSizeInPercent(FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_No].hText), &fW2, &fH);
    fW += fW2;
    fn_vGetTextSizeInPercent("-", &fW2, &fH);
    fW += fW2;
    fW += 6.0f;
    X -= 5.0f * fW;

    if (!State)
    {
        fn_vDrawTextWithShadow(X, Y, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Yes].hText), M2D_C_ulSelectedColor);
        fn_vGetTextSizeInPercent(FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Yes].hText), &fL, &fH);
        X += 10.0f * fL;
        X += 3.0f;
        fn_vDrawTextWithShadow(X, Y, "-", M2D_C_ulTextColor);
        fn_vGetTextSizeInPercent("-", &fL, &fH);
        X += 10.0f * fL;
        X += 3.0f;
        fn_vDrawTextWithShadow(X, Y, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_No].hText), M2D_C_ulGrayedColor);
    }
    else
    {
        fn_vDrawTextWithShadow(X, Y, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Yes].hText), M2D_C_ulGrayedColor);
        fn_vGetTextSizeInPercent(FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Yes].hText), &fL, &fH);
        X += 10.0f * fL;
        X += 3.0f;
        fn_vDrawTextWithShadow(X, Y, "-", M2D_C_ulTextColor);
        fn_vGetTextSizeInPercent("-", &fL, &fH);
        X += 10.0f * fL;
        X += 3.0f;
        fn_vDrawTextWithShadow(X, Y, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_No].hText), M2D_C_ulSelectedColor);
    }
}

void fn_vDrawControlOptionPage(void)
{
    float Y = 400.0f;
    unsigned int i;

    fn_vDrawClassicPage();
    for (i = 0; i < aMenu2DPages[g_CurrentMenu2DPage].NbSelection; i++)
    {
        fn_vDrawOnOff(10.0f * g_XText + 230.0f, Y, aMenu2DPages[g_CurrentMenu2DPage].aValue[i]);
        if (strstr(aMenu2DPages[g_CurrentMenu2DPage].aText[i], "\\l") != NULL)
            Y += 140.0f;
        else
            Y += 110.0f;
    }
}

void fn_vDrawVideoOptionPage(void)
{
    char szMsg[50];
    unsigned int i;
    int g_XTextOld;

    g_XTextOld = 0;
    for (i = 0; i < aMenu2DPages[g_CurrentMenu2DPage].NbSelection; i++)
    {
        if (i == 1)
        {
            g_XTextOld = g_XText;
            g_XText -= 12.0f;
        }
        if (i == g_CurrentSelection)
        {
            sprintf(szMsg, "%s", aMenu2DPages[g_CurrentMenu2DPage].aText[i]);
            fn_vDrawSelectedText(10.0f * g_XText, 400 + 110 * i, szMsg);
        }
        else
        {
            sprintf(szMsg, "\\jc\\z250:%s", aMenu2DPages[g_CurrentMenu2DPage].aText[i]);
            fn_vDrawTextWithShadow(10.0f * g_XText, 400 + 110 * i, szMsg, M2D_C_ulTextColor);
        }
        if (i == 1)
        {
            fn_vDrawOnOff(10.0f * g_XText + 250.0f, 400 + 110 * i, aMenu2DPages[g_CurrentMenu2DPage].aValue[i]);
            g_XText = g_XTextOld;
        }
    }
}

void fn_vDrawScrollArrows(void)
{
    if (aMenu2DPages[g_CurrentMenu2DPage].NbEntry >= aMenu2DPages[g_CurrentMenu2DPage].NbSelection)
    {
        if (aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry != 0)
            GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 37.0f, 26.0f, 42.0f, 30.0f, 0.31f, 0.41f, 0.12f, 0.19f, g_hFixMaterialForMenu2D);
        if (aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry + aMenu2DPages[g_CurrentMenu2DPage].NbSelection < aMenu2DPages[g_CurrentMenu2DPage].NbEntry)
            GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 37.0f, 79.0f, 42.0f, 83.0f, 0.3f, 0.41f, 0.007f, 0.086f, g_hFixMaterialForMenu2D);
    }
}

void fn_vInitMenuControls(void)
{
    strcpy(g_aMenuControl[eMenuControl_Menu].szPadAction, "Pad_Start");
    strcpy(g_aMenuControl[eMenuControl_Menu].szTitle, "Menu");
    g_aMenuControl[eMenuControl_Menu].lType = eMenuControlPad;

    strcpy(g_aMenuControl[eMenuControl_Jump].szKeyAction, "Key_Sauter");
    strcpy(g_aMenuControl[eMenuControl_Jump].szPadAction, "Pad_Sauter");
    g_aMenuControl[eMenuControl_Jump].lType = eMenuControlKeyAndPad;
    strcpy(g_aMenuControl[eMenuControl_Jump].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Jump].hText));

    strcpy(g_aMenuControl[eMenuControl_Roll].szKeyAction, "Key_Baisser");
    strcpy(g_aMenuControl[eMenuControl_Roll].szPadAction, "Pad_Baisser");
    g_aMenuControl[eMenuControl_Roll].lType = eMenuControlKeyAndPad;
    strcpy(g_aMenuControl[eMenuControl_Roll].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Roll].hText));

    strcpy(g_aMenuControl[eMenuControl_Strafe].szKeyAction, "Key_Strafe");
    strcpy(g_aMenuControl[eMenuControl_Strafe].szPadAction, "Pad_Strafe");
    g_aMenuControl[eMenuControl_Strafe].lType = eMenuControlKeyAndPad;
    strcpy(g_aMenuControl[eMenuControl_Strafe].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Strafe].hText));

    strcpy(g_aMenuControl[eMenuControl_Fire].szKeyAction, "Key_Tirer");
    strcpy(g_aMenuControl[eMenuControl_Fire].szPadAction, "Pad_Tirer");
    g_aMenuControl[eMenuControl_Fire].lType = eMenuControlKeyAndPad;
    strcpy(g_aMenuControl[eMenuControl_Fire].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Fire].hText));

    strcpy(g_aMenuControl[eMenuControl_Look].szKeyAction, "Key_Camera_Look");
    strcpy(g_aMenuControl[eMenuControl_Look].szPadAction, "Pad_Camera_Look");
    g_aMenuControl[eMenuControl_Look].lType = eMenuControlKeyAndPad;
    strcpy(g_aMenuControl[eMenuControl_Look].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_LookMode].hText));

    strcpy(g_aMenuControl[eMenuControl_Grimace].szKeyAction, "Key_Affiche_Jauge");
    strcpy(g_aMenuControl[eMenuControl_Grimace].szPadAction, "Pad_Affiche_Jauge");
    g_aMenuControl[eMenuControl_Grimace].lType = eMenuControlKeyAndPad;
    strcpy(g_aMenuControl[eMenuControl_Grimace].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Grimace].hText));

    strcpy(g_aMenuControl[eMenuControl_Screenshot].szKeyAction, "Key_Help");
    strcpy(g_aMenuControl[eMenuControl_Screenshot].szPadAction, "Pad_Help");
    g_aMenuControl[eMenuControl_Screenshot].lType = eMenuControlKeyAndPad;
    strcpy(g_aMenuControl[eMenuControl_Screenshot].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Screenshot].hText));

    strcpy(g_aMenuControl[eMenuControl_Walk].szKeyAction, "Key_Walk");
    g_aMenuControl[eMenuControl_Walk].lType = eMenuControlKey;
    strcpy(g_aMenuControl[eMenuControl_Walk].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Walk].hText));

    strcpy(g_aMenuControl[eMenuControl_Up].szKeyAction, "Action_Clavier_Haut");
    g_aMenuControl[eMenuControl_Up].lType = eMenuControlKey;
    strcpy(g_aMenuControl[eMenuControl_Up].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Up].hText));

    strcpy(g_aMenuControl[eMenuControl_Down].szKeyAction, "Action_Clavier_Bas");
    g_aMenuControl[eMenuControl_Down].lType = eMenuControlKey;
    strcpy(g_aMenuControl[eMenuControl_Down].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Down].hText));

    strcpy(g_aMenuControl[eMenuControl_Right].szKeyAction, "Action_Clavier_Droite");
    g_aMenuControl[eMenuControl_Right].lType = eMenuControlKey;
    strcpy(g_aMenuControl[eMenuControl_Right].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Right].hText));

    strcpy(g_aMenuControl[eMenuControl_Left].szKeyAction, "Action_Clavier_Gauche");
    g_aMenuControl[eMenuControl_Left].lType = eMenuControlKey;
    strcpy(g_aMenuControl[eMenuControl_Left].szTitle, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Left].hText));
}

short fn_wGetKeyOfControl(int lControl)
{
    if (g_aMenuControl[lControl].lType != eMenuControlPad)
        return IPT_fn_wGetKeyOrPadAction(IPT_fn_hGetEntryActionHandleForOptions(g_aMenuControl[lControl].szKeyAction));
    return 0;
}

void fn_vSetKeyOfControl(int lControl, short wValue)
{
    if (g_aMenuControl[lControl].lType != eMenuControlPad)
        IPT_fn_vSetKeyOrPadAction(IPT_fn_hGetEntryActionHandleForOptions(g_aMenuControl[lControl].szKeyAction), wValue);
}

short fn_wGetPadActionOfControl(int lControl)
{
    if (g_aMenuControl[lControl].lType != eMenuControlKey)
        return IPT_fn_wGetKeyOrPadAction(IPT_fn_hGetEntryActionHandleForOptions(g_aMenuControl[lControl].szPadAction));
    return 0;
}

void fn_vSetPadActionOfControl(int lControl, short wValue)
{
    if (g_aMenuControl[lControl].lType != eMenuControlKey)
        IPT_fn_vSetKeyOrPadAction(IPT_fn_hGetEntryActionHandleForOptions(g_aMenuControl[lControl].szPadAction), wValue);
}

void fn_vResetMenuControls(void)
{
    int i;

    for (i = 0; i < eMenuControl_Number; i++)
    {
        if (g_aMenuControl[i].lType != eMenuControlPad)
            IPT_fn_vResetIPTValueToDefault(IPT_fn_hGetEntryActionHandleForOptions(g_aMenuControl[i].szKeyAction));
        if (g_aMenuControl[i].lType != eMenuControlKey)
            IPT_fn_vResetIPTValueToDefault(IPT_fn_hGetEntryActionHandleForOptions(g_aMenuControl[i].szPadAction));
    }
}

void fn_vChangeWaitForControl(void)
{
    int lControl;

    g_IsWaitingForControl = 1 - g_IsWaitingForControl;
    if (g_IsWaitingForControl)
    {
        lControl = aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry + g_CurrentSelection;
        if (g_aMenuControl[lControl].lType == eMenuControlKey)
        {
            g_hWaitingKeyEntry = IPT_fn_hGetEntryActionHandleForOptions(g_aMenuControl[lControl].szKeyAction);
            g_hWaitingPadEntry = NULL;
        }
        else if (g_aMenuControl[lControl].lType == eMenuControlPad)
        {
            g_hWaitingKeyEntry = NULL;
            g_hWaitingPadEntry = IPT_fn_hGetEntryActionHandleForOptions(g_aMenuControl[lControl].szPadAction);
        }
        else if (g_aMenuControl[lControl].lType == eMenuControlKeyAndPad)
        {
            g_hWaitingKeyEntry = IPT_fn_hGetEntryActionHandleForOptions(g_aMenuControl[lControl].szKeyAction);
            g_hWaitingPadEntry = IPT_fn_hGetEntryActionHandleForOptions(g_aMenuControl[lControl].szPadAction);
        }
    }
    else
    {
        g_hWaitingKeyEntry = NULL;
        g_hWaitingPadEntry = NULL;
        IPT_fn_vReadInput(++g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
        IPT_fn_vReadInput(++g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
    }
}

char* fn_szGetNameOfEntry(IPT_tdxHandleToEntryElement hEntryElement)
{
    char* p_szName = IPT_fn_szGetStringOf(hEntryElement);

    if (p_szName == NULL)
        return g_szUnnamedKey;
    if (_stricmp(p_szName, "Up") == 0)
        return g_szArrowUp;
    if (_stricmp(p_szName, "Down") == 0)
        return g_szArrowDown;
    if (_stricmp(p_szName, "Left") == 0)
        return g_szArrowLeft;
    if (_stricmp(p_szName, "Right") == 0)
        return g_szArrowRight;
    return p_szName;
}

void fn_vGetTextOfControl(char* p_szText, int lControl)
{
    switch (g_aMenuControl[lControl].lType)
    {
    case eMenuControlKey:
        sprintf(p_szText, "\\jc%s : %s", g_aMenuControl[lControl].szTitle, fn_szGetNameOfEntry(IPT_fn_hGetEntryActionHandleForOptions(g_aMenuControl[lControl].szKeyAction)));
        break;
    case eMenuControlPad:
        sprintf(p_szText, "\\jc%s : %s", g_aMenuControl[lControl].szTitle, fn_szGetNameOfEntry(IPT_fn_hGetEntryActionHandleForOptions(g_aMenuControl[lControl].szPadAction)));
        break;
    case eMenuControlKeyAndPad:
        sprintf(p_szText, "\\jc%s : %s / %s", g_aMenuControl[lControl].szTitle, fn_szGetNameOfEntry(IPT_fn_hGetEntryActionHandleForOptions(g_aMenuControl[lControl].szKeyAction)), fn_szGetNameOfEntry(IPT_fn_hGetEntryActionHandleForOptions(g_aMenuControl[lControl].szPadAction)));
        break;
    }
}

void fn_vGetTextOfWaitingControl(char* p_szText, int lControl)
{
    char szDots[12];

    strncpy(szDots, g_szWaitingDots, g_NbWaitingDots);
    szDots[g_NbWaitingDots] = 0;
    if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - g_LastWaitingDotTime > 500)
    {
        if (g_NbWaitingDots == strlen(g_szWaitingDots))
            g_NbWaitingDots = 0;
        else
            g_NbWaitingDots++;
        g_LastWaitingDotTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    }
    sprintf(p_szText, "\\jc%s : %s", g_aMenuControl[lControl].szTitle, szDots);
}

void fn_vDrawKeyConfigPage(void)
{
    char szMsg[100];
    unsigned int i, j;

    i = 0;
    for (j = aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry; j < aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry + aMenu2DPages[g_CurrentMenu2DPage].NbSelection; i++, j++)
    {
        if (i == g_CurrentSelection)
        {
            if (g_IsWaitingForControl)
                fn_vGetTextOfWaitingControl(szMsg, j);
            else
                fn_vGetTextOfControl(szMsg, j);
            fn_vDrawSelectedText(10.0f * g_XText, 380 + 100 * i, szMsg);
        }
        else
        {
            fn_vGetTextOfControl(szMsg, j);
            fn_vDrawTextWithShadow(10.0f * g_XText, 380 + 100 * i, szMsg, M2D_C_ulTextColor);
        }
    }
    fn_vDrawScrollArrows();
}

void fn_vDrawGraduation(MTH_tdxReal xX, MTH_tdxReal yY, unsigned char NbGradOn)
{
    unsigned char i;

    for (i = 0; i < 10; i++)
    {
        float fLeft = xX + 2.0f * (float)i;

        if (i >= NbGradOn)
            fn_vDrawRectangleWithPercent(fLeft, fLeft + 1.5f, yY, yY + 4.0f, 0xFF9597B0);
        else
            fn_vDrawRectangleWithPercent(fLeft, fLeft + 1.5f, yY, yY + 4.0f, M2D_C_ulSelectedColor);
    }
}

void fn_vDrawAudioOptionPage(void)
{
    fn_vDrawClassicPage();
    GLI_vSetGlobalAlpha(255.0f);
    fn_vDrawGraduation(g_XText + 13.0f, 36.0f, g_aNbGradOn[eVolumeMusic]);
    fn_vDrawGraduation(g_XText + 13.0f, 47.0f, g_aNbGradOn[eVolumeSound]);
    fn_vDrawGraduation(g_XText + 13.0f, 58.0f, g_aNbGradOn[eVolumeVoice]);
}

void fn_vIncreaseGrad(void)
{
    if (g_aNbGradOn[g_CurrentSelection] < 10) {
        g_aNbGradOn[g_CurrentSelection]++;
    }
    if (aMenu2DPages[g_CurrentMenu2DPage].eTypePage == eAudioOptionTypePage) {
        fn_vUpdateVolumeLineGameMenu2D(g_CurrentSelection, g_aNbGradOn[g_CurrentSelection], 10);
    }
}

void fn_vDecreaseGrad(void)
{
    if (g_aNbGradOn[g_CurrentSelection] > 0) {
        g_aNbGradOn[g_CurrentSelection]--;
        if (aMenu2DPages[g_CurrentMenu2DPage].eTypePage == eAudioOptionTypePage) {
            fn_vUpdateVolumeLineGameMenu2D(g_CurrentSelection, g_aNbGradOn[g_CurrentSelection], 10);
        }
    }
}

void fn_vChangeCurrentSelectedChar(void)
{
    char* szTmp;
    unsigned int N;

    szTmp = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Characters].hText);

    N = g_CurrentColForSelection + g_CurrentLineForSelection * g_NbColForSelection; if (N >= strlen(szTmp))
    {
        g_CurrentColForSelection = (int)strlen(szTmp) - g_CurrentLineForSelection * g_NbColForSelection - 1;
    }

    N = g_CurrentColForSelection + g_CurrentLineForSelection * g_NbColForSelection;

    if (N == strlen(szTmp) - 1)
    {
        if (g_CurrentSelectedCharNumber > 0 && (g_CurrentSelectedCharNumber != g_NbCharForSaveName - 1 || g_CurrentNameForSavePage[g_CurrentSelectedCharNumber] == 0))
        {
            g_CurrentSelectedCharNumber--;
        }
        g_CurrentNameForSavePage[g_CurrentSelectedCharNumber] = 0;
    }
    else
    {
        g_CurrentNameForSavePage[g_CurrentSelectedCharNumber] = szTmp[N];

        if (g_CurrentSelectedCharNumber < g_NbCharForSaveName - 1)
            g_CurrentSelectedCharNumber++;
        else
            g_CurrentLineForSelection = g_NbLineForSelection - 1;
    }
}

void fn_vDrawSavePage(void)
{
    char szChar[50];
    int l;
    int i;
    char* szTmp;
    unsigned int j;
    int c;
    int N;
    float fL;
    float fH;

    szTmp = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Characters].hText);
    N = strlen(szTmp);
    i = 0;
    l = 0;

    fn_vDrawTitleFrame(g_XText - 5.0f, 16.0f, g_XText + 50.0f, 28.0f);

    sprintf(szChar, "\\z300:%s  ", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Name].hText));
    fn_vDrawTextWithShadow(10.0f * g_XText, 250.0f, szChar, M2D_C_ulTextColor);
    fn_vGetTextSizeInPercent(szChar, &fL, &fH);
    fL *= 10.0f;

    for (j = 0; j < strlen(g_CurrentNameForSavePage); j++)
    {
        if ((int)j == g_NbCharForSaveName - 1)
        {
            sprintf(szChar, "%c", g_CurrentNameForSavePage[j]);
            fn_vDrawSelectedText(10.0f * g_XText + 49.0f * j + fL, 250.0f, szChar);
        }
        else
        {
            sprintf(szChar, "\\jc\\z300:%c", g_CurrentNameForSavePage[j]);
            fn_vDrawTextWithShadow(10.0f * g_XText + 49.0f * j + fL, 250.0f, szChar, M2D_C_ulTextColor);
        }
    }

    for (j = strlen(g_CurrentNameForSavePage); j < g_NbCharForSaveName; j++)
    {
        if (j == strlen(g_CurrentNameForSavePage))
        {
            sprintf(szChar, "-");
            fn_vDrawSelectedText(10.0f * g_XText + 49.0f * j + fL, 250.0f, szChar);
        }
        else
        {
            sprintf(szChar, "\\jc\\z300:-");
            fn_vDrawTextWithShadow(10.0f * g_XText + 49.0f * j + fL, 250.0f, szChar, M2D_C_ulTextColor);
        }
    }

    if (g_CurrentLineForSelection < g_NbLineForSelection - 1)
    {
        if (g_CurrentColForSelection + g_CurrentLineForSelection * g_NbColForSelection >= N)
            g_CurrentColForSelection = N - g_CurrentLineForSelection * g_NbColForSelection - 1;
    }

    while (i < N)
    {
        for (c = 0; c < g_NbColForSelection; c++)
        {
            if (c == g_CurrentColForSelection && l == g_CurrentLineForSelection)
            {
                sprintf(szChar, "%c", szTmp[i++]);
                fn_vDrawSelectedText(10.0f * (g_XText + 4.9f * c), (float)((8 * l + 40) * 10), szChar);
            }
            else
            {
                sprintf(szChar, "\\jc\\z300:%c", szTmp[i++]);
                fn_vDrawTextWithShadow(10.0f * (g_XText + 4.9f * c), (float)((8 * l + 40) * 10), szChar, M2D_C_ulTextColor);
            }
        }
        l++;
    }

    if (g_CurrentLineForSelection < g_NbLineForSelection - 1)
    {
        sprintf(szChar, "\\jc\\z300:%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Ok].hText));
        fn_vDrawTextWithShadow(390.0f, (float)((8 * l + 43) * 10), szChar, M2D_C_ulTextColor);
    }
    else
    {
        sprintf(szChar, "%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Ok].hText));
        fn_vDrawSelectedText(390.0f, (float)((8 * l + 43) * 10), szChar);
    }
}

void fn_vDrawLoadPage(void)
{
    char szMsg[50];
    unsigned int i, j;

    i = 0;
    for (j = aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry; j < aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry + aMenu2DPages[g_CurrentMenu2DPage].NbSelection; i++, j++)
    {
        if (i == g_CurrentSelection)
            fn_vDrawRectangleWithPercent(g_XText - 25.0f, g_XText + 23.0f, 31 + 18 * i, 42 + 18 * i, 0x8000AA88);
        sprintf(szMsg, "\\jc%s - %s", g_aFileEntryArray[j].Name, g_aFileEntryArray[j].DateTime);
        fn_vDrawTextWithShadow(10.0f * g_XText, 360 + 180 * i, szMsg, M2D_C_ulTextColor);
        sprintf(szMsg, "\\jc%s : %u - %s : %u", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Score].hText), g_aFileEntryArray[j].ulScore,
            FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Cages].hText), g_aFileEntryArray[j].ulNbCage);
        fn_vDrawTextWithShadow(10.0f * g_XText, 410 + 180 * i, szMsg, M2D_C_ulTextColor);
    }
    fn_vDrawScrollArrows();
}

void fn_vDrawArcadePage(void)
{
    char szMsg[50];
    unsigned int j;
    unsigned int i;

    i = 0;
    for (j = aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry; j < aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry + aMenu2DPages[g_CurrentMenu2DPage].NbSelection; i++, j++)
    {
        if (j < g_NbArcadeOpen)
        {
            if (i == g_CurrentSelection)
                fn_vDrawSelectedText(10.0f * g_XText, 380 + 100 * i, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[g_FirstArcadeNameText + j].hText));
            else
            {
                sprintf(szMsg, "\\jc%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[g_FirstArcadeNameText + j].hText));
                fn_vDrawTextWithShadow(10.0f * g_XText, 380 + 100 * i, szMsg, M2D_C_ulTextColor);
            }
        }
        else
        {
            if (i == g_CurrentSelection)
                fn_vDrawSelectedText(10.0f * g_XText, 380 + 100 * i, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_NotAvailable].hText));
            else
            {
                sprintf(szMsg, "\\jc%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_NotAvailable].hText));
                fn_vDrawTextWithShadow(10.0f * g_XText, 380 + 100 * i, szMsg, M2D_C_ulTextColor);
            }
        }
    }
    fn_vDrawScrollArrows();
}

void fn_vDrawCinematicPage(void)
{
    int l;
    int c;
    int j;
    int bSelected;

    j = 0;
    for (l = 0; l < g_NbLineForSelection; l++)
    {
        for (c = 0; c < g_NbColForSelection; c++)
        {
            bSelected = (c == g_CurrentColForSelection && l == g_CurrentLineForSelection);
            if (j < g_NbCinematicOpen)
            {
                if (bSelected)
                    fn_vDraw2DSelectedSpriteWithPercentAndUVs(g_p_stVpt, 22.0f + 11.0f * c, 28.0f + 17.0f * l, 10.0f * (c + 1) + c + 22.0f, 16.0f * (l + 1) + l + 28.0f - 1.5f,
                        0.33f * c, 0.33f * (c + 1.0f), 0.33f * l, 0.33f * (l + 1.0f), g_hFixMaterialForSelectedFilms);
                else
                    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 22.0f + 11.0f * c, 28.0f + 17.0f * l, 10.0f * (c + 1) + c + 22.0f, 16.0f * (l + 1) + l + 28.0f - 1.5f,
                        0.33f * c, 0.33f * (c + 1.0f), 0.33f * l, 0.33f * (l + 1.0f), g_hFixMaterialForSelectedFilms);
            }
            else
            {
                if (bSelected)
                    fn_vDraw2DSelectedSpriteWithPercentAndUVs(g_p_stVpt, 22.0f + 11.0f * c, 28.0f + 17.0f * l, 10.0f * (c + 1) + c + 22.0f, 16.0f * (l + 1) + l + 28.0f - 1.5f,
                        0.5f, 1.0f, 0.0f, 0.5f, g_hFixMaterialForArcadeAndFilms);
                else
                    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 22.0f + 11.0f * c, 28.0f + 17.0f * l, 10.0f * (c + 1) + c + 22.0f, 16.0f * (l + 1) + l + 28.0f - 1.5,
                        0.5f, 1.0f, 0.0f, 0.5f, g_hFixMaterialForArcadeAndFilms);
            }
            j++;
        }
    }

    if (g_CurrentColForSelection + g_NbColForSelection * g_CurrentLineForSelection < g_NbCinematicOpen)
        fn_vDrawTextWithShadow(120.0f, 825.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[g_FirstCineNameText + g_CurrentColForSelection + g_NbColForSelection * g_CurrentLineForSelection].hText), M2D_C_ulTextColor);
    else
        fn_vDrawTextWithShadow(120.0f, 825.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_NotAvailable].hText), M2D_C_ulTextColor);
}

void fn_vDrawXTraPage(void)
{
    unsigned int i;
    unsigned int j;
    unsigned int N;
    char szMsg[50];

    N = g_NbArcadeOpen;
    i = 0;
    if (N > 9)
        N = 9;
    for (j = aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry; j < aMenu2DPages[g_CurrentMenu2DPage].CurrentFirstEntry + aMenu2DPages[g_CurrentMenu2DPage].NbSelection; i++, j++)
    {
        if (j < N)
        {
            if (i == g_CurrentSelection)
            {
                sprintf(szMsg, "%s%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Lesson].hText), g_aNumLesson[j]);
                fn_vDrawSelectedText(10.0f * g_XText, 380 + 100 * i, szMsg);
            }
            else
            {
                sprintf(szMsg, "\\jc%s%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Lesson].hText), g_aNumLesson[j]);
                fn_vDrawTextWithShadow(10.0f * g_XText, 380 + 100 * i, szMsg, M2D_C_ulTextColor);
            }
        }
        else
        {
            if (i == g_CurrentSelection)
                fn_vDrawSelectedText(10.0f * g_XText, 380 + 100 * i, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_NotAvailable].hText));
            else
            {
                sprintf(szMsg, "\\jc%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_NotAvailable].hText));
                fn_vDrawTextWithShadow(10.0f * g_XText, 380 + 100 * i, szMsg, M2D_C_ulTextColor);
            }
        }
    }
    fn_vDrawScrollArrows();
}

void fn_vDrawHallOfFamePage(void)
{
    char szMsg[20];
    unsigned int i;

    fn_vEncodeKey((unsigned char*)g_szHallOfFameKeyString, fn_ulR3GetEnvScore(0), fn_ulR3GetEnvNbCage(0), g_aForKeyAlgo[3]);
    for (i = 0; i < strlen(g_szHallOfFameKeyString); i++)
    {
        if (g_szHallOfFameKeyString[i] == '-')
            g_szHallOfFameKeyString[i] = '|';
    }
    sprintf(szMsg, "\\jc%s", g_szHallOfFameKeyString);
    fn_vDrawTextWithShadow(400.0f, 400.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_LumsRaceKey].hText), M2D_C_ulTextColor);
    fn_vDrawRectangleWithPercent(25.0f, 55.0f, 60.0f, 66.0f, 0xBB000000);
    fn_vDrawTextWithShadow(400.0f, 650.0f, szMsg, M2D_C_ulTextColor);
}

void fn_vDrawRecapPage(void)
{
    unsigned int i;
    char szTmp[2048];

    fn_vEncodeKey((unsigned char*)g_szHallOfFameKeyString, fn_ulR3GetEnvScore(0), fn_ulR3GetEnvNbCage(0), g_aForKeyAlgo[3]);
    for (i = 0; i < strlen(g_szHallOfFameKeyString); i++)
    {
        if (g_szHallOfFameKeyString[i] == '-')
            g_szHallOfFameKeyString[i] = '|';
    }
    sprintf(szTmp, "\\jc%s\\l\\l%s\\l\\l%s", FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_WellPlayed].hText), g_szHallOfFameKeyString, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_ImproveScore].hText));
    fn_vDrawTextWithShadow(500.0f, 120.0f, szTmp, M2D_C_ulTextColor);
}

void fn_vDrawAlbumArrows(void)
{
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 65.0f, 29.0f, 68.0f, 34.0f, 0.89f, 0.97f, 0.75f, 0.85f, g_hFixMaterialForMenu2D);
    GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 12.0f, 29.0f, 15.0f, 34.0f, 0.89f, 0.97f, 0.875f, 0.98f, g_hFixMaterialForMenu2D);
}

void fn_vPreviousSnapShot(void)
{
    ACP_tdxHandleOfMaterial hMaterial;

    if (g_stAlbum.bMoveForward == 0 && g_stAlbum.bMoveBackward == 0)
    {
        if (fn_lGetPreviousSnapShot(g_stAlbum.szFileName, 0) == -1)
            return;
        hMaterial = g_hFixMaterialForAlbum[1];
        g_hFixMaterialForAlbum[1] = g_hFixMaterialForAlbum[0];
        g_hFixMaterialForAlbum[0] = hMaterial;
        GLI_bLoadSnapShotTexture(g_stAlbum.szFileName, &g_hFixMaterialForAlbum[0]);
        g_stAlbum.fPicturePercentage = 0.0f;
    }
    else
    {
        g_stAlbum.lSnapID--;
        if (g_stAlbum.lSnapID != 0)
            return;
        fn_lGetPreviousSnapShot(g_stAlbum.szFileName, 0);
        g_stAlbum.bMoveForward = 0;
    }
    g_stAlbum.bMoveBackward = 1;
    g_stAlbum.lSnapID--;
}

void fn_vNextSnapShot(void)
{
    if (g_stAlbum.bMoveForward == 0 && g_stAlbum.bMoveBackward == 0)
    {
        if (fn_lGetNextSnapShot(g_stAlbum.szFileName, 0) == -1)
            return;
        GLI_bLoadSnapShotTexture(g_stAlbum.szFileName, &g_hFixMaterialForAlbum[1]);
    }
    else
    {
        g_stAlbum.lSnapID++;
        if (g_stAlbum.lSnapID != 0)
            return;
        fn_lGetNextSnapShot(g_stAlbum.szFileName, 0);
        g_stAlbum.bMoveBackward = 0;
    }
    g_stAlbum.bMoveForward = 1;
    g_stAlbum.lSnapID++;
}

void fn_vDrawAlbumPage(void)
{
    ACP_tdxHandleOfMaterial hMaterial;
    float fNext;

    fn_vDrawAlbumArrows();
    if (g_bAlbumMustBeReloaded)
    {
        g_stAlbum.fPicturePercentage = 1.0f;
        g_stAlbum.bMoveForward = 0;
        g_stAlbum.bMoveBackward = 0;
        g_stAlbum.lSnapID = 0;
        g_bAlbumMustBeReloaded = 0;
        if (fn_lGetPreviousSnapShot(g_stAlbum.szFileName, 1) != -1)
            GLI_bLoadSnapShotTexture(g_stAlbum.szFileName, &g_hFixMaterialForAlbum[0]);
        else
            g_hFixMaterialForAlbum[0] = NULL;
    }

    if (g_stAlbum.bMoveForward)
    {
        g_stAlbum.fPicturePercentage -= 2.0f * g_fTimeDifference;
        if (g_stAlbum.fPicturePercentage <= 0.0f)
        {
            g_stAlbum.bMoveForward = 0;
            hMaterial = g_hFixMaterialForAlbum[1];
            g_hFixMaterialForAlbum[1] = g_hFixMaterialForAlbum[0];
            g_hFixMaterialForAlbum[0] = hMaterial;
            g_stAlbum.fPicturePercentage = 1.0f;
            g_stAlbum.lSnapID--;
            if (g_stAlbum.lSnapID > 0)
            {
                fn_vNextSnapShot();
                g_stAlbum.lSnapID--;
            }
        }
    }

    if (g_stAlbum.bMoveBackward)
    {
        g_stAlbum.fPicturePercentage += 2.0f * g_fTimeDifference;
        if (g_stAlbum.fPicturePercentage >= 1.0f)
        {
            g_stAlbum.bMoveBackward = 0;
            g_stAlbum.fPicturePercentage = 1.0f;
            g_stAlbum.lSnapID++;
            if (g_stAlbum.lSnapID < 0)
            {
                fn_vPreviousSnapShot();
                g_stAlbum.lSnapID++;
            }
        }
    }

    fNext = 1.0f - g_stAlbum.fPicturePercentage;
    if (g_hFixMaterialForAlbum[0] != NULL && g_stAlbum.fPicturePercentage != 0.0f)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 17.3f, 30.4f, 44.7f * g_stAlbum.fPicturePercentage + 17.3f, 75.1f, fNext, 1.0f, 5.0f / 6.0f, 1.0f / 6.0f, g_hFixMaterialForAlbum[0]);
    if (g_hFixMaterialForAlbum[1] != NULL && g_stAlbum.fPicturePercentage != 1.0f)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 44.7f * g_stAlbum.fPicturePercentage + 17.3f, 30.4f, 62.0f, 75.1f, 0.0f, fNext, 5.0f / 6.0f, 1.0f / 6.0f, g_hFixMaterialForAlbum[1]);
}

void fn_vFreeAlbumMaterials(void)
{
    if (g_hFixMaterialForAlbum[0] != NULL)
    {
        GLI_vDeleteMaterialAndTexture(g_hFixMaterialForAlbum[0]);
        g_hFixMaterialForAlbum[0] = NULL;
    }
    if (g_hFixMaterialForAlbum[1] != NULL)
    {
        GLI_vDeleteMaterialAndTexture(g_hFixMaterialForAlbum[1]);
        g_hFixMaterialForAlbum[1] = NULL;
    }
}

void fn_vDrawScrollText(void)
{
    fn_vDisplayScrollTextMenu2D(744.0f, 159.0f, 180.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[g_NumScrollText + eMenuText_Scroll1].hText), 0xFF000000);
}

void fn_vDrawButtonTexts(void)
{
    if (g_CurrentIndSubMenu > -1)
        fn_vDrawTextWithShadow(830.0f, 658.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Back].hText), M2D_C_ulButtonColor);
    else if (g_CurrentMenu2DPage != g_StartMenuPage && g_2DMenuID != eMenu2DStart && !g_ExitForbidden)
        fn_vDrawTextWithShadow(830.0f, 634.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_ReturnToGame].hText), M2D_C_ulButtonColor);
    if (!g_NoValidate)
        fn_vDrawTextWithShadow(830.0f, 737.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Validate].hText), M2D_C_ulButtonColor);
    if (g_2DMenuID != eMenu2DStart)
    {
        if (!g_NoBonusShortcut)
            fn_vDrawTextWithShadow(830.0f, 818.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Bonus].hText), M2D_C_ulButtonColor);
        if (!g_NoGameShortcut)
            fn_vDrawTextWithShadow(830.0f, 899.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Game].hText), M2D_C_ulButtonColor);
    }
}

void fn_vDrawGlobalInfo(void)
{
    char szTmp1[50];
    char* szGlobalScore;
    unsigned int ulScore;
    unsigned int ulValue;
    unsigned int ulNbCage;
    float XChar;

    szGlobalScore = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_TotalScore].hText);
    XChar = 755.0f;
    fn_vDrawTextWithShadow(750.0f, 220.0f, szGlobalScore, M2D_C_ulInfoColor);

    ulScore = fn_ulR3GetEnvScore(0);

    ulValue = ulScore / 100000;
    sprintf(szTmp1, "\\jc\\z%d:%u", 250, ulValue);
    fn_vDrawTextWithShadow(XChar, 334.0f, szTmp1, M2D_C_ulInfoColor);
    XChar += 29.0f;

    ulScore -= ulValue * 100000;
    ulValue = ulScore / 10000;
    sprintf(szTmp1, "\\jc\\z%d:%u", 250, ulValue);
    fn_vDrawTextWithShadow(XChar, 334.0f, szTmp1, M2D_C_ulInfoColor);
    XChar += 29.0f;

    ulScore -= ulValue * 10000;
    ulValue = ulScore / 1000;
    sprintf(szTmp1, "\\jc\\z%d:%u", 250, ulValue);
    fn_vDrawTextWithShadow(XChar, 334.0f, szTmp1, M2D_C_ulInfoColor);
    XChar += 29.0f;

    ulScore -= ulValue * 1000;
    ulValue = ulScore / 100;
    sprintf(szTmp1, "\\jc\\z%d:%u", 250, ulValue);
    fn_vDrawTextWithShadow(XChar, 334.0f, szTmp1, M2D_C_ulInfoColor);
    XChar += 29.0f;

    ulScore -= ulValue * 100;
    ulValue = ulScore / 10;
    sprintf(szTmp1, "\\jc\\z%d:%u", 250, ulValue);
    fn_vDrawTextWithShadow(XChar, 334.0f, szTmp1, M2D_C_ulInfoColor);
    XChar += 29.0f;

    ulScore -= ulValue * 10;
    sprintf(szTmp1, "\\jc\\z%d:%u", 250, ulScore);
    fn_vDrawTextWithShadow(XChar, 334.0f, szTmp1, M2D_C_ulInfoColor);

    ulNbCage = fn_ulR3GetEnvNbCage(0);
    fn_vDrawTextWithShadow(782.0f, 420.0f, FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[eMenuText_Hash].hText), M2D_C_ulInfoColor);

    ulValue = ulNbCage / 10;
    sprintf(szTmp1, "\\jc\\z%d:%u", 250, ulValue);
    fn_vDrawTextWithShadow(861.0f, 422.0f, szTmp1, M2D_C_ulInfoColor);

    ulNbCage -= ulValue * 10;
    sprintf(szTmp1, "\\jc\\z%d:%u", 250, ulNbCage);
    fn_vDrawTextWithShadow(890.0f, 422.0f, szTmp1, M2D_C_ulInfoColor);

    fn_vDrawButtonTexts();
}

void DrawCurrentPage(void)
{
    switch (aMenu2DPages[g_CurrentMenu2DPage].eTypePage)
    {
    case eLevelTypePage:
        fn_vDrawLevelPage();
        break;
    case eKeyConfigTypePage:
        fn_vDrawKeyConfigPage();
        break;
    case eAudioOptionTypePage:
        fn_vDrawAudioOptionPage();
        break;
    case eLoadFileTypePage:
        fn_vDrawLoadPage();
        break;
    case eSaveFileTypePage:
        fn_vDrawSavePage();
        break;
    case eArcadeTypePage:
        fn_vDrawArcadePage();
        break;
    case eXTraTypePage:
        fn_vDrawXTraPage();
        break;
    case eCinematicTypePage:
        fn_vDrawCinematicPage();
        break;
    case eAlbumTypePage:
        fn_vDrawAlbumPage();
        break;
    case eHallOfFameTypePage:
        fn_vDrawHallOfFamePage();
        break;
    case eControlOptionTypePage:
        fn_vDrawControlOptionPage();
        break;
    case eVideoOptionTypePage:
        fn_vDrawVideoOptionPage();
        break;
    case eCenterScreenTypePage:
        fn_vDrawCenterScreenPage();
        break;
    case ePal60_1_TypePage:
    case ePal60_2_TypePage:
    case eProgressive_1_TypePage:
    case eProgressive_2_TypePage:
        fn_vDrawPalAndProgressivePage();
        break;
    case ePal60_3_TypePage:
    case eProgressive_3_TypePage:
        fn_vDrawPalAndProgressiveYesNoPage();
        break;
    case eEndOfGamePage:
        fn_vDrawRecapPage();
        break;
    default:
        fn_vDrawClassicPage();
        break;
    }
}

void DrawTitle(void)
{
    int x1;
    int y1f;
    int x2;
    int y2;
    int _x1;
    int _y1;
    int _x2;
    int _y2;
    int D;
    int D1;
    int D2;
    char szTitle2[50];
    char szTitle1[50];
    char* szTmp;

    if (strlen(aMenu2DPages[g_CurrentMenu2DPage].Title) != 0)
    {
        szTmp = strstr(aMenu2DPages[g_CurrentMenu2DPage].Title, "\\l");
        if (szTmp != NULL)
        {
            strncpy(szTitle1, aMenu2DPages[g_CurrentMenu2DPage].Title, szTmp - aMenu2DPages[g_CurrentMenu2DPage].Title);
            szTitle1[szTmp - aMenu2DPages[g_CurrentMenu2DPage].Title] = 0;
            sprintf(szTitle2, "\\jc\\z300:%s", szTitle1);
            sprintf(szTitle1, "\\jc\\z300:%s", szTmp + 2);

            TXT_GetBoundingBox2(g_p_stVpt, (unsigned char*)szTitle2, &x1, &y1f, &x2, &y2, 35, (int)(g_YTitle + 10.0f));
            TXT_GetBoundingBox2(g_p_stVpt, (unsigned char*)szTitle1, &_x1, &_y1, &_x2, &_y2, 40, (int)(g_YTitle + 16.0f));

            D1 = x2 - x1;
            D2 = _x2 - _x1;
            if (D1 > D2)
                D = (D1 + 13) / 2;
            else
                D = (D2 + 13) / 2;
            if (x1 > _x1)
                x1 = _x1;

            fn_vDrawTitleFrame(35 - D, g_YTitle, D + 43, _y2 + 4);

            szTitle2[2] = 'l';
            szTitle1[2] = 'l';
            fn_vDrawTextWithShadow((float)(10 * (39 - D)), 10.0f * g_YTitle + 100.0f, szTitle2, M2D_C_ulTitleColor);
            fn_vDrawTextWithShadow((float)(10 * (49 - D)), 10.0f * g_YTitle + 160.0f, szTitle1, M2D_C_ulTitleColor);
        }
        else
        {
            sprintf(szTitle1, "\\z300:%s", aMenu2DPages[g_CurrentMenu2DPage].Title);

            TXT_GetBoundingBox2(g_p_stVpt, (unsigned char*)szTitle1, &x1, &y1f, &x2, &y2, 37, (int)(g_YTitle + 10.0f));
            D = (x2 - x1 + 13) / 2;

            fn_vDrawTitleFrame(35 - D, g_YTitle, D + 43, y2 + 4);
            fn_vDrawTextWithShadow((float)(10 * (39 - D)), 10.0f * g_YTitle + 100.0f, szTitle1, M2D_C_ulTitleColor);
        }

        if (aMenu2DPages[g_CurrentMenu2DPage].hMaterial)
            GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, D + 29, g_YTitle, D + 39, g_YTitle + 13.0f, 0.0f, 1.0f, 0.0f, 1.0f, aMenu2DPages[g_CurrentMenu2DPage].hMaterial);
    }
}

void fn_vDrawGears(void)
{
    if (g_hFixMaterialForMenu2D)
    {
        GLI_vDraw2DSpriteAndRotateWithPercentAndUVs(g_p_stVpt, 48.5f, 84.0f, 63.0f, 103.5f, 0.5f, 0.83f, 0.63f, 0.98f, g_AngleGear1, g_hFixMaterialForMenu2D);
        GLI_vDraw2DSpriteAndRotateWithPercentAndUVs(g_p_stVpt, 37.9f, 84.6f, 49.4f, 98.4f, 0.22f, 0.49f, 0.75f, 0.99f, g_AngleGear2, g_hFixMaterialForMenu2D);
        GLI_vDraw2DSpriteAndRotateWithPercentAndUVs(g_p_stVpt, 24.41f, 94.33f, 35.91f, 108.13f, 0.22f, 0.49f, 0.75f, 0.99f, g_AngleGear2, g_hFixMaterialForMenu2D);
    }
}

void fn_vDrawArrows(void)
{
    if (g_NotLeft)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 6.64f, 46.09f, 13.47f, 53.51f, 0.83f, 0.98f, 0.43f, 0.53f, g_hFixMaterialForMenu2D);
    if (g_NotRight)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 65.0f, 49.7f, 72.85f, 58.2f, 0.68f, 0.8f, 0.44f, 0.54f, g_hFixMaterialForMenu2D);
}

void fn_vDrawButtons(void)
{
    if (g_CurrentMenu2DPage == g_StartMenuPage || (g_ExitForbidden && g_CurrentIndSubMenu == -1))
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 73.63f, 61.71f, 81.0f, 66.6f, 0.867f, 0.976f, 0.586f, 0.687f, g_hFixMaterialForMenu2D);
    if (g_NoValidate)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 73.04f, 69.92f, 82.0f, 74.6f, 0.867f, 0.976f, 0.586f, 0.687f, g_hFixMaterialForMenu2D);
    if (g_NoBonusShortcut)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 73.82f, 78.12f, 77.34f, 82.81f, 0.867f, 0.976f, 0.586f, 0.687f, g_hFixMaterialForMenu2D);
    if (g_NoGameShortcut)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 73.43f, 85.93f, 76.95f, 90.62f, 0.867f, 0.976f, 0.586f, 0.687f, g_hFixMaterialForMenu2D);
}

void fn_vInitShakeCamera(void)
{
    g_CurrentActionMenu2D = eActionShakeCamera;
    g_StepShake = 5.0f;
}

void fn_vShakeCamera(void)
{
    g_p_stVpt->iOffsetPosX = (int)(g_SignStepShake * g_StepShake);
    g_p_stVpt->iOffsetPosY = (int)(g_SignStepShake * g_StepShake);
    if (g_StepShake < 0.5f)
    {
        g_p_stVpt->iOffsetPosX = 0;
        g_p_stVpt->iOffsetPosY = 0;
        g_CurrentActionMenu2D = eActionNothing;
    }
    g_StepShake -= g_StepShake / 2.0f;
    g_SignStepShake -= 2 * g_SignStepShake;
}

void fn_vInitAnimeStamp(void)
{
    g_NumStepAnimeStamp = 0;
    g_XCenterStamp = 50.0f;
    g_YCenterStamp = 50.0f;
    g_ScaleStamp = 6.0f;
}

void fn_vAnimeStamp(void)
{
    if (g_NumStepAnimeStamp < 5.0f)
    {
        g_NumStepAnimeStamp++;
        g_XCenterStamp += 0.6f;
        g_YCenterStamp += 4.6f;
        g_ScaleStamp -= 1.0f;
    }
    else
    {
        fn_vInitShakeCamera();
        fn_vPlaySoundInGameMenu2D(eSoundMenu2DStamp);
    }
}

void fn_vDrawStamp(void)
{
    if (g_hFixMaterialForMenu2D)
    {
        if (fn_ulR3GetEnvScore(g_CurrentMenu2DPage + 1) > g_aMaxHappyScoreByLevel[g_CurrentMenu2DPage])
            GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, g_XCenterStamp - 6.0f * g_ScaleStamp, g_YCenterStamp - 6.0f * g_ScaleStamp, g_XCenterStamp + 6.0f * g_ScaleStamp, g_YCenterStamp + 6.0f * g_ScaleStamp, 0.0f, 0.28f, 0.28f, 0.56f, g_hFixMaterialForMenu2D);
        else
            GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, g_XCenterStamp - 6.0f * g_ScaleStamp, g_YCenterStamp - 6.0f * g_ScaleStamp, g_XCenterStamp + 6.0f * g_ScaleStamp, g_YCenterStamp + 6.0f * g_ScaleStamp, 0.0f, 0.28f, 0.0f, 0.28f, g_hFixMaterialForMenu2D);
    }
}

void fn_vDrawQuitPage(void)
{
    if (g_hFixMaterialForMenu2D)
        GLI_vDraw2DSpriteWithPercentAndUVs(g_p_stVpt, 8.0f, 20.0f, 60.0f, 60.0f, 0.0f, 1.0f, 0.05f, 0.625f, g_hFixMaterialForMenu2D);
    fn_vDrawTextWithShadow(400.0f, 380.0f, "\\jcDo you really want", M2D_C_ulTextColor);
    fn_vDrawTextWithShadow(400.0f, 460.0f, "\\jcto quit", M2D_C_ulTextColor);
    if (aMenu2DPages[g_CurrentMenu2DPage].eTypePage == eSaveFileTypePage)
        fn_vDrawTextWithShadow(400.0f, 540.0f, "\\jcand load a new game ?", M2D_C_ulTextColor);
    else if (aMenu2DPages[g_CurrentMenu2DPage].eTypePage == eLevelTypePage)
        fn_vDrawTextWithShadow(400.0f, 540.0f, "\\jcand revisit ?", M2D_C_ulTextColor);
}

void fn_vDisplayInGameMenu2D(struct GLD_tdstViewportAttributes_* p_stVpt)
{
    g_p_stVpt = p_stVpt;
    fn_vUpdateSelectedTextSize();
    fn_vManageMenu2D();

    if (aMenu2DPages[g_CurrentMenu2DPage].eTypePage != eEndOfGamePage)
    {
        fn_vDrawBackground();
        switch (g_CurrentActionMenu2D)
        {
            case eActionBeginOfPage:
                fn_vAnimeBeginPage();
                break;
            case eActionEndOfPage:
                fn_vAnimeEndPage();
                break;
            case eActionAnimeStamp:
                fn_vAnimeStamp();
                break;
            case eActionShakeCamera:
                fn_vShakeCamera();
                break;
            case eActionNothing:
                break;
        }
    }
    else
    {
        g_CurrentActionMenu2D = eActionNothing;
        GLI_vSetGlobalAlpha(255.0f);
        GLI_vDraw2DRectangleWithColor(0.0f, (float)g_p_stVpt->dwWidth, 0.0f, (float)g_p_stVpt->dwHeight, NULL, 0xFF000000);
    }

    DrawCurrentPage();

    if (aMenu2DPages[g_CurrentMenu2DPage].eTypePage != eEndOfGamePage)
    {
        if (g_CurrentActionMenu2D == eActionAreYouSure)
            fn_vDrawAreYouSurePage();
        if (g_CurrentActionMenu2D == eActionHelp)
            fn_vDrawHelpPage();
        if ((g_CurrentActionMenu2D == eActionNothing || g_CurrentActionMenu2D == eActionShakeCamera) && aMenu2DPages[g_CurrentMenu2DPage].eTypePage == eLevelTypePage)
            fn_vDrawStamp();
        DrawTitle();
        fn_vDrawScrollText();
        fn_vDrawForeground();
        if (g_CurrentActionMenu2D == eActionAnimeStamp)
            fn_vDrawStamp();
        fn_vDrawArrows();
        fn_vDrawButtons();
        fn_vDrawGlobalInfo();
        fn_vDrawGears();
    }

    if (g_CurrentActionMenu2D == eActionValidateSelection)
        fn_vDrawQuitPage();
}
