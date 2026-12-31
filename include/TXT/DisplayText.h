#ifndef __TXT_DISPLAYTEXT_H__
#define __TXT_DISPLAYTEXT_H__

#include "HDL.h"
#include "acp_base.h"
#include "MTH/MTH_Real.h"
#include "GEO/color.h"

struct GLD_tdstViewportAttributes_;
struct GLI_tdstTexture_;
struct MTH3D_tdstVector_;

struct _tdstBitmapFont {
    struct GLI_tdstTexture_* p_TextureData;
};

struct _tdstDefCharacter {
    unsigned short uwX;
    unsigned short uwY;
    unsigned short uwH;
    unsigned short uwW;
    unsigned short uwXBlackBox;
    short wYBaseLine;
    unsigned char ucRefToFontBitmap;
    unsigned char ucDef;
};

struct tdstKerningPair {
    short wFirst;
    short wSecond;
    short wKernAmount;
};

struct _tdstFont {
    struct _tdstDefCharacter TabOfCharacter[256];
    struct tdstKerningPair TabOfKerningPairsNotNull[200];
    unsigned short uwNbKerning;
};

/* bOther of a text */
#define TXT_C_ucFadesIn         0x01
#define TXT_C_ucFadesOut        0x02
#define TXT_C_ucHasFrame        0x08
#define TXT_C_ucKeepsFrameSize  0x40    /* the frame ignores the shape of the viewport */
#define TXT_C_ucTrembles        0x80    /* every letter at a random place */

/* ID of JFFTXT_vExtendText: what a script changes */
enum TXT_tdeExtendText_ {
    TXT_eExtendTransparency = 0,
    TXT_eExtendFadeIn = 2,
    TXT_eExtendFadeOut = 3,
    TXT_eExtendSize = 4,
    TXT_eExtendEffect = 5,          /* without effect on the PC */
    TXT_eExtendFrame = 6,
    TXT_eExtendForcedColor = 7,     /* without effect on the PC */
    TXT_eExtendTremble = 8
};

/* where the position of a line is: \jl, \jr, \jc */
enum TXT_tdeAlign_ {
    TXT_eAlignLeft = 1,
    TXT_eAlignRight = 2,
    TXT_eAlignCenter = 3
};

struct _JFFTXT_ {
    unsigned char* pString;
    float a3_Pos[3];
    MTH_tdxReal xTempSize;
    unsigned int ulColor;
    unsigned char ucTransparency;
    ACP_tdxBool bFrozenDisplay;
    ACP_tdxBool bOther;   /* TXT_C_ucFadesIn ... */
    unsigned char DestinationViewport;
    unsigned char ucDrawThisStringDuringPauseGame;
    unsigned char ucDrawThisStringDuringPauseInventory;
    unsigned char ucDrawThisStringDuringSaveGame;
};

extern signed char g_bCanResize2DSpriteWithPercentAccordingToViewportRatio;
extern ACP_tdxHandleOfMaterial g_hMaterialForText;
extern unsigned char g_NbFont;
extern struct _tdstBitmapFont g_TabBitmapFont[50];
extern unsigned char g_ucNbFontBitmap;
extern unsigned int TXT_g_ulDefaultColor;
extern float TXT_Time;
extern float TXT_g_CurrentHeightRatio;
extern float TXT_g_CurrentWidthRatio;
extern unsigned char TXT_g_EndCode[2];
extern int TXT_g_GettingExtents;
extern float TXT_g_StringExtents[4];
extern int TXT_g_WeirdThing;
extern signed char g_GLI_bForceAAAColor;
#define TXT_C_ucNbMaxFonts 10
extern struct _tdstFont g_ListOfFonts[TXT_C_ucNbMaxFonts];
extern float g_fCurrentSizeFontH;
extern float g_fCurrentSizeFontW;
extern float g_fInterLetterRatio;
extern float g_fLetterHeightMax;
extern float g_fOOTexHeight;
extern float g_fOOTexWidth;
extern struct GLI_tdstTexture_ *g_p_TextData;
extern struct GEO_tdstColor_ g_stColor;
extern unsigned char g_szTmpStringToDisplay[300];
extern unsigned char g_ucCurrentNumFont;
extern unsigned char g_ucCurrentNumTextureFont;
extern unsigned char g_ucPreviousChar;

void GLI_vEnd2DSpritesWithUVs(void);
void ComputePixelWidthAndHeightOfString(unsigned char* szText, float* W, float* H);
void GLI_vDraw2DSpriteWithUVWithOptimization(struct GLD_tdstViewportAttributes_* p_stVpt, MTH_tdxReal xXMin, MTH_tdxReal xXMax, MTH_tdxReal xYMin, MTH_tdxReal xYMax, MTH_tdxReal xUMin, MTH_tdxReal xUMax, MTH_tdxReal xVMin, MTH_tdxReal xVMax, ACP_tdxHandleOfMaterial hMaterial);
void GLI_xSetMaterialTextureForTXT(int hMaterial, int p_stTexture);
void MJ_JFFTXT_vAddText(int ViewportNumber, int StringNumber, struct MTH3D_tdstVector_* p_stPosition, unsigned char* pszString, unsigned char ucParameter);
void MJ_JFFTXT_vAddText3D(int ViewportNumber, int StringNumber, struct MTH3D_tdstVector_* p_stPosition, MTH_tdxReal xSize, unsigned char* pszString, unsigned char ucParameter, struct MTH3D_tdstVector_* p_stOffset);
long __cdecl TEX_fn_lGetTextureCaps(struct GLI_tdstTexture_ *p_stTexture);
long __cdecl TEX_fn_lGetTextureRealHeight(struct GLI_tdstTexture_ *p_stTexture);
long __cdecl TEX_fn_lGetTextureRealWidth(struct GLI_tdstTexture_ *p_stTexture);
void __cdecl TEX_fn_vSetTextureCaps(struct GLI_tdstTexture_ *p_stTexture, long _lTextureCaps);
void TXT_ChangeDefaultColor(MTH_tdxReal xR, MTH_tdxReal xG, MTH_tdxReal xB);
void TXT_GetBoundingBox(int Index, int* x1, int* y1f, int* x2, int* y2);
void TXT_GetBoundingBox2(struct GLD_tdstViewportAttributes_* p_stVpt, unsigned char* String, int* x1, int* y1f, int* x2, int* y2, int XPosText, int YPosText);
void TXT_PauseInvIWantToDrawThisStringNumber(int _iStringNumber);
void TXT_fn_fComputePixelLengthOfString(char* _szText, float* W, float* H);
float TXT_fn_fGetCharPixelHeight(unsigned char cChar, unsigned char ucFont, float fSizeH);
float TXT_fn_fGetCharPixelWidth(unsigned char cChar, unsigned char ucFont, float fSizeW);
void TXT_vAffiche(struct GLD_tdstViewportAttributes_* p_stVpt, float fFrameLenght);
void TXT_vAfficheSimple(struct GLD_tdstViewportAttributes_* stVpt, char* String, MTH_tdxReal x, MTH_tdxReal y, MTH_tdxReal z);
void TXT_vAfficheSimpleWithColor(struct GLD_tdstViewportAttributes_* stVpt, char* String, MTH_tdxReal x, MTH_tdxReal y, MTH_tdxReal z, unsigned int ulTextColor);
void TXT_vAfficheSimpleWithShadow(struct GLD_tdstViewportAttributes_* stVpt, char* String, MTH_tdxReal x, MTH_tdxReal y, MTH_tdxReal z, unsigned int ulTextColor);
void TXT_vAfficheSpecial(char* String, float* a3_Pos);
void TXT_vAfficheSpecialWithTransparency(char* String, float* a3_Pos, float f0_255Transparency);
void TXT_vDoFadeIn(int StringNumber);
void TXT_vDoFadeOut(int StringNumber);
void TXT_vDrawAStringOnLine(float fX, float fY, unsigned char* szText, struct _JFFTXT_* p);
void TXT_vDrawString(struct GLD_tdstViewportAttributes_* p_stVpt, struct _JFFTXT_* p);
void TXT_vInit(void);
void TXT_vRedrawStringByNumber(int Num);
void TXT_vReinitStates(void);
void TXT_vSetColor(int StringNumber, unsigned int ulRed, unsigned int ulGreen, unsigned int ulBlue);
void TXT_vSetFrameMode(int StringNumber, ACP_tdxBool bOnOff);
void TXT_vSetTransparence(int StringNumber, unsigned int ulTransparence);
float atoff(const char* _szString);
float fn_fDrawAChar(float fX, float fY, unsigned char cChar);
void fn_vInitFont(void);

int TXT_bAfficheMessage(char* String, MTH_tdxReal x, MTH_tdxReal y, MTH_tdxReal z, unsigned int ulTextColor);

#endif
