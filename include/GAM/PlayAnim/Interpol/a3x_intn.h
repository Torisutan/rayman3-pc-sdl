#ifndef __GAM_PLAYANIM_INTERPOL_A3X_INTN_H__
#define __GAM_PLAYANIM_INTERPOL_A3X_INTN_H__

#include "acp_base.h"
#include "MTH/MTH3d.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstMatrix_;
struct MTH3D_tdstVector_;
struct tdstAChannel_;
struct tdstAnim3d_;
struct tdstChannel_;
struct tdstCouple_;
struct tdstFrame3d_;
struct tdstKeyFrame_;
struct tdstNTTO_;
struct tdstOnlyFrame_;
struct tdstPLA_DeformationLink_;

struct tdstA3dGENERAL_ForTransitions_ {
    unsigned short uwPrevious;
    unsigned short uwNext;
    unsigned short uwPreviousFrame;
    unsigned short uwNextFrame;
    unsigned short uwNumberOfMorphData;
    unsigned short uwNoSpeed;
    MTH_tdxReal xNLParameter;
};

extern ACP_tdxBool g_bNoSpeedForIntermAnim;
extern float ax_AcosTab[8192];
extern short ax_SinTab[8192];
extern struct MTH3D_tdstVector_ g_stTempoVector;
extern int* gp_FramesKFIndex;
extern unsigned short* gp_FramesNumOfNTTO;
extern struct MTH3D_tdstVector_* gp_a3_xVectors;
extern short (*gp_a4_xQuaternions)[4];
extern struct tdstChannel_* gp_stChannels;
extern struct tdstPLA_DeformationLink_* gp_stDeformations;
extern struct tdstCouple_* gp_stHierarchies;
extern struct tdstKeyFrame_* gp_stKeyFrames;
extern struct tdstNTTO_* gp_stNTTO;
extern struct tdstOnlyFrame_* gp_stOnlyFrames;

int fn_bTestSamePosition(struct tdstAnim3d_* p_stPreviousAnim, struct tdstAnim3d_* p_stNextAnim, unsigned short uwPreviousFrame, unsigned short uwNextFrame);
struct tdstAnim3d_* fn_p_stCreateIntermediateAnimation(struct tdstAnim3d_* p_stPreviousAnim, struct tdstAnim3d_* p_stNextAnim, unsigned short uwPreviousFrame, unsigned short uwNextFrame, unsigned int ulNumberOfFramesForIntermAnim, MTH_tdxReal xNLParameter);
struct MTH3D_tdstMatrix_* fn_p_stGetAngularSpeedMatrix(struct tdstAnim3d_* _p_stAnim3d, unsigned short _uwFrame, struct MTH3D_tdstMatrix_* p_stMatrix);
struct tdstCouple_* fn_p_stGetHierarchy(struct tdstAnim3d_* _p_stAnim3d, unsigned short _uwFrame, unsigned int* p_ulNewNbCouples);
struct MTH3D_tdstVector_* fn_p_stGetLinearSpeedVector(struct tdstAnim3d_* _p_stAnim3d, unsigned short _uwFrame);
struct MTH3D_tdstVector_* fn_p_stGetLinearSpeedVectorForInterAnim(struct tdstAnim3d_* _p_stAnim3d, unsigned short _uwFrame);
unsigned short fn_uwGetFrameInNextAnimForIntermAnim(struct tdstAnim3d_* p_stTempoAnim);
void fn_vComputeFinalFrameMatrix(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstAnim3d_* _p_stAnim3d, MTH_tdxReal _xFrame);
void fn_vComputeFinalFrameMatrixForInterAnim(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstAnim3d_* _p_stAnim3d, MTH_tdxReal _xFrame);
void fn_vDeleteIntermediateAnimation(struct tdstAnim3d_* p_stTempoAnim);
void fn_vUpdateFrame(void* _p_stSuperObject, struct tdstFrame3d_* _p_stFrame, struct tdstAnim3d_* _p_stAnim3d, unsigned short _uwFrame);
void fn_vUpdateFrameForInterAnim(void* _p_stSuperObject, struct tdstFrame3d_* _p_stFrame, struct tdstAnim3d_* _p_stAnim3d, unsigned short _uwFrame);
void fn_vUpdateFrameForSubAnim(void* _p_stSuperObject, struct tdstFrame3d_* _p_stFrame, struct tdstAnim3d_* _p_stAnim3d, unsigned short _uwFrame, unsigned char _ucAnimLevel);
/* bMergeWithMainAnim: a sub animation comes in over four frames and goes out over four */
#define PLA_C_ucMergeAtStart 0x01
#define PLA_C_ucMergeAtEnd   0x02

void fn_vUpdateFrameMatrix(void* _p_stSuperObject, struct tdstFrame3d_* _p_stFrame, struct tdstAnim3d_* _p_stAnim3d, MTH_tdxReal _xFrame, unsigned char ucForceUpdate, struct tdstAChannel_* d_stChannelArray);
void fn_vUpdateFrameMatrixForInterAnim(void* _p_stSuperObject, struct tdstFrame3d_* _p_stFrame, struct tdstAnim3d_* _p_stAnim3d, MTH_tdxReal _xFrame, unsigned char ucForceUpdate, struct tdstAChannel_* d_stChannelArray);
void fn_vUpdateFrameMatrixForSubAnim(void* _p_stSuperObject, struct tdstFrame3d_* _p_stFrame, struct tdstAnim3d_* _p_stAnim3d, MTH_tdxReal _xFrame, struct tdstAChannel_* d_stChannelArray, unsigned char _ucAnimLevel, ACP_tdxBool bMergeWithMainAnim);
void fn_v_InitSinTab(void);
void fn_v_MergePositions(struct tdstChannel_* p_stChannel, struct tdstAChannel_* p_stCurrentChannel, ACP_tdxBool bHierarchized);
ACP_tdxBool PLA_bCheckDistForInterpol(struct HIE_tdstSuperObject_* p_stActorSO);

#endif
