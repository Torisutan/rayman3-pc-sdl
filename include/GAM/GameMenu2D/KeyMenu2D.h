#ifndef __GAM_GAMEMENU2D_KEYMENU2D_H__
#define __GAM_GAMEMENU2D_KEYMENU2D_H__

/* the key is written with 32 letters: five bits each */
#define M2D_C_lKeyLetterBits 5
#define M2D_C_ucKeyLetterMask 0x1F
#define M2D_C_ulKeyIdMask 0xFFFFF
#define M2D_C_lKeyPlatformBits 25
#define M2D_C_ulKeyPlatformMask 0x1FFFFFF

extern unsigned int g_aSoundEventID[11];
extern unsigned int g_uiInitialised;

int fn_iAppendKey(unsigned char* _LastKey, int _LastKeyLength, unsigned char* _NewValues, int _NewValuesLength);
void fn_vEncodeKey(unsigned char* _Key, unsigned int _Score, unsigned int _Cages, unsigned int _Id);
void fn_vEncrypt(unsigned char* _LastKey, int length);
void fn_vInitSoundInGameMenu2D(unsigned int uiPause);
void fn_vXorEncrypt(unsigned char* _LastKey, int length, int direction);

#endif
