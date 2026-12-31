#include <stdio.h>
#include "ERM.h"
#include "INO.h"
#include "INO/Keyboard.h"
#include "IPT.h"
#include "GLI/Specif/PC_Device.h"
#include "TXT/DisplayText.h"

/* size of the button's text, it swells and shrinks around the normal one */
#define C_iNormalTextSize 204
#define C_iTextSizeRange  40
#define C_iTextSizeStep   5
#define C_ulTextColor     0xFFFFFFFF

char Erm_g_szQuitText[64];
char Erm_g_szQuitButton[64];
static int gs_iButtonSize = C_iNormalTextSize;
static ACP_tdxBool gs_bButtonGrows = TRUE;

static void fs_vPulseButton(void)
{
    if (gs_bButtonGrows)
    {
        gs_iButtonSize += C_iTextSizeStep;
        if (gs_iButtonSize > C_iNormalTextSize + C_iTextSizeRange)
            gs_bButtonGrows = FALSE;
    }
    else
    {
        gs_iButtonSize -= C_iTextSizeStep;
        if (gs_iButtonSize < C_iNormalTextSize - C_iTextSizeRange)
            gs_bButtonGrows = TRUE;
    }
}

/* Drawn by the game as soon as it has its font. One that can be cancelled shows a single picture and returns: the caller
   tries again and calls it as long as it has to. */
int Erm_fn_iMessageBox(char *_szText, char *_szTitle, unsigned int _uiStyle)
{
    char szButton[100];

    GLI_vClearDevice(TRUE, TRUE, 0);
    if (!TXT_bAfficheMessage(_szText, 100.0f, 200.0f, 0.0f, C_ulTextColor))
        return Erm_fn_iShowBox(_szText, _szTitle, _uiStyle);
    if ((_uiStyle & Erm_C_uiMessageButtons) != Erm_C_uiMessageRetryCancel)
        return Erm_C_iMessageOk;
    TXT_bAfficheMessage(Erm_g_szQuitText, 100.0f, 280.0f, 0.0f, C_ulTextColor);
    fs_vPulseButton();
    sprintf(szButton, "\\jc\\z%d:%s", gs_iButtonSize, Erm_g_szQuitButton);
    TXT_bAfficheMessage(szButton, 180.0f, 360.0f, 0.0f, C_ulTextColor);
    GLI_DRV_vFlipDeviceWithSyncro();
    IPT_fn_vReadInput(0);
    return INO_fn_bIsKeyDown(DIK_ESCAPE) ? Erm_C_iMessageCancel : Erm_C_iMessageOk;
}
