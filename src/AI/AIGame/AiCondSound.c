#include "AI.h"
#include "GAM.h"
#include "SCT.h"
#include "SND.h"

struct tdstNodeInterpret_* fn_p_stIsInStereoMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int * p_lValue)
{
    (void)p_SuperObjPerso;
    *p_lValue = SND_fn_bGetStereoSound();
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stIsTypePlaying(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int * p_lValue)
{
    enum tdeCondId_ eCondId;
    int s32_TypeId;
    (void)p_SuperObjPerso;
    s32_TypeId = 0;
    eCondId = M_eCondIdInterpret(p_stTree - 1);
    switch (eCondId) {
    case eCond_SND_IsMusicPlaying:
        s32_TypeId = g_lSoundObjectTypeMusic;
        break;
    case eCond_SND_IsVoicePlaying:
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    default:
        break;
    }
    *p_lValue = SND_fn_bIsTypePlayingSound(s32_TypeId);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stIsEventValid(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int * p_lValue)
{
    struct tdstGetSetParam_ st_Param;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    *p_lValue = M_GetSetParam_xWideValue(&st_Param) ? 1 : 0;
    return p_stTree;
}
