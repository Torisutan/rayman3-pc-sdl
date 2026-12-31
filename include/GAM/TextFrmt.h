#ifndef __GAM_TEXTFRMT_H__
#define __GAM_TEXTFRMT_H__

#include <string.h>
#include <stddef.h>

#include "SCT/Sector.h"

struct HIE_tdstSuperObject_;
struct tdstObjectsTablesList_;

struct stInfoTextAffiche_ {
    int bFirstInit;
    unsigned int ulCurrentDelay;
    unsigned int ulTimer;
    unsigned int ulEvent;
    short wCurrentLetterInString;
};

struct stTfmtLineResults_ {
    short wStartChar;
    short wEndChar;
    struct MTH3D_tdstVector_ stLineOrigin;
};

struct stTfmtStatus_ {
    MTH_tdxReal xScreenWidth;
    MTH_tdxReal xBaseCharX;
    MTH_tdxReal xBaseCharZ;
    MTH_tdxReal xBaseToAddX;
    MTH_tdxReal xRandomPosRadius;
    MTH_tdxReal xCharWidth;
    MTH_tdxReal xLineHeight;
    MTH_tdxReal xCharZoom;
    MTH_tdxReal xCurCharZoom;
    MTH_tdxReal xCurCharWidth;
    struct tdstObjectsTablesList_* hSourceObjectTable;
    signed char cJustificationMode;
};

extern struct stInfoTextAffiche_ g_stInfoTextAffiche[30];
extern struct HIE_tdstSuperObject_ *gp_SuperObjPersoGenerated[30];
extern int OffsetObjectTable;
extern float TFMT_ga_fLetterScale[50];
extern float TFMT_ga_fLetterSpacing[256];
extern unsigned int TFMT_ga_ulNbScale;
extern int g_bFreeTextAfficheBlocs[30];

void TEXT_vComputeLengthOgString(char* p_szString, struct stTfmtStatus_* p_stStatus);
long TFMT_lProcessFormater(struct stTfmtStatus_ *p_stStatus, char *szString, ACP_tdxBool *p_bLineBreak, ACP_tdxBool *p_bStartLine);
char* TFMT_pszReadNextChar(struct stTfmtStatus_* _p_stStatus, struct HIE_tdstSuperObject_* _hSuperObjPerso, char* _pszCurrentChar, unsigned char* _p_ucReturnedChar, ACP_tdxBool * _p_bLineBreak);
char* TFMT_pszReadNextChar2(struct stTfmtStatus_* _p_stStatus, struct HIE_tdstSuperObject_* _hSuperObjPerso, char* _pszCurrentChar, unsigned char* _p_ucReturnedChar, ACP_tdxBool * _p_bLineBreak, int bDisplayFullString, short* wCurrentChar, unsigned int* ulEvent, unsigned long ** ulDelay, short* wCurrentChar4Channels, unsigned short* p_uwIndexOfChar);
void TFMT_ucClearNumberOfCurrentTextAffiche(struct HIE_tdstSuperObject_* p_SuperObjPersoTreated);
unsigned char TFMT_ucNumberOfCurrentTextAffiche(struct HIE_tdstSuperObject_* p_SuperObjPersoTreated);
unsigned char TFMT_ucSetNumber4CurrentTextAffiche(void);
unsigned short TFMT_uwGetNbCharsFillingALine(struct stTfmtStatus_* p_stStatus, struct HIE_tdstSuperObject_* hSuperObjPerso, char* pszText, MTH_tdxReal * p_xActualWidth);
void TFMT_vChangeLetter(struct HIE_tdstSuperObject_* hSuperObjPerso, unsigned char ucPosLetter, unsigned char ucLetter);
void TFMT_vInitTextAfficheStructure(void);
void TFMT_vSetDefaultValuesCharacter(MTH_tdxReal _xCharWidth, MTH_tdxReal _xLineHeight, MTH_tdxReal _xCharZoom);
void TFMT_vUpdateScaleTable(char* szText);
void TFMT_vUpdateSpacingTable(char* szText);
short TFMT_wPositionModulesAccordingToText(struct stTfmtStatus_* _p_stStatus, struct HIE_tdstSuperObject_* _hSuperObjPerso, char* _pszText, int _lStart, int _lEnd, MTH_tdxReal _xScreenWidth, struct stTfmtLineResults_* _d_stLineResults, short _wNbLines);
unsigned int TFMT_wPositionModulesAccordingToText2(struct stTfmtStatus_* _p_stStatus, struct HIE_tdstSuperObject_* _hSuperObjPerso, char* _pszText, int _lStart, int _lEnd, ACP_tdxBool * bFirstTimeZ, short* pwCurrentChar, unsigned long * ulDelay);
void fn_vImplementChannelUpdate(struct HIE_tdstSuperObject_* _hSuperObjPerso, short _wCurrentChar4Channels, short _wSourceObject, MTH_tdxReal _xBaseCharX, MTH_tdxReal _xBaseCharZ, MTH_tdxReal _xCurCharWidth, MTH_tdxReal _xRandomPosRadius, MTH_tdxReal _xCurCharZoom);

void fn_vImplementFirstTimeChannelCreation(struct tdst3dData_* h_Current3dData, unsigned short uwNbChannels);
#define TFMT_MAX_WIDTHTABLEELMENT 256

__inline struct HIE_tdstSuperObject_* fn_hGetChannelSuperObject(struct tdst3dData_* h_3dData, unsigned short uwChannel)
{
    struct tdstAChannel_* a_hArrayOfChannels = h_3dData->hArrayOfChannels;
    return a_hArrayOfChannels ? a_hArrayOfChannels[uwChannel].hSupObject : NULL;
}

struct tdstDefaultValuesForCharacter_ {
    MTH_tdxReal m_xCharWidth;
    MTH_tdxReal m_xLineHeight;
    MTH_tdxReal m_xCharZoom;
};

#endif
