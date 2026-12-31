#ifndef __GLI_SPECIF_MATER_ST_H__
#define __GLI_SPECIF_MATER_ST_H__

#include "MTH/MTH_Real.h"
#include "GEO/color.h"

struct GLI_tdstTexture_;

struct GLI_tdstAnimatedTextureNode_ {
    struct GLI_tdstTexture_* p_stTexture;
    MTH_tdxReal xDisplayTime;
    struct GLI_tdstAnimatedTextureNode_* p_stNextDisplayNode;
};

/* c_Operator: how a layer goes over what is there */
enum GLI_tdeOperator_ {
    GLI_C_ucOperatorMultiply = 0,
    GLI_C_ucOperatorAdd = 1,
    GLI_C_ucOperatorOpaque = 2,
    GLI_C_ucOperatorTransparent = 3,
    GLI_C_ucOperatorMultiply2X = 5,
    GLI_C_ucOperatorChromaKey = 8,
    GLI_C_ucOperatorNotDrawn = 9,       /* a mask for reflections or heat */
    GLI_C_ucOperatorWaterCircles = 10,
    GLI_C_ucOperatorAddLit = 11,        /* the color of the vertices counts */
    GLI_C_ucOperatorNone = 255
};

/* c_ColorOperator */
#define GLI_C_ucColorOperatorLit 2      /* texture times color of the vertices */

/* c_UVSource: a set of UVs of the element, or: */
#define GLI_C_ucUVSourceEnvironment 4   /* the normals make them */

/* c_Flags */
#define GLI_C_ucLayerScrollsU   0x02
#define GLI_C_ucLayerScrollsV   0x04
#define GLI_C_ucLayerRotates    0x08
#define GLI_C_ucLayerIsMoved    0x10    /* it stands still, but not where the UVs say */
#define GLI_C_ucLayerKeepsVertices 0x20 /* first layer: the element stays as it is when the object is deformed */
#define GLI_C_ucLayerIsFollowed 0x40    /* by another one */

/* ulMultiTextureType */
#define GLI_C_ulMultiTextureTypeNotDrawn 2  /* the element gets no buffers and is left out */

/* ulMultiTextureFunction of an element: layers that are drawn at once */
#define GLI_C_ulMultiTextureNone     0
#define GLI_C_ulMultiTextureBlend    3
#define GLI_C_ulMultiTextureAdd      4
#define GLI_C_ulMultiTextureMultiply 5
#define GLI_C_ulMultiTextureLightMap 6  /* one layer and the light map */
#define GLI_C_ulMultiTextureLit      7  /* one layer, twice as bright */

/* ulTextureProperties */
#define GLI_C_ulTextureTileU       0x1
#define GLI_C_ulTextureTileV       0x2
#define GLI_C_ulTextureAdd         0x20
#define GLI_C_ulTextureChromaKey   0x40
#define GLI_C_ulTextureMultiply    0x80
#define GLI_C_ulTextureMultiply2X  0x100
/* the texture's name asks for an effect */
#define GLI_C_ulTextureWaterEffect 0x200
#define GLI_C_ulTextureWaterFx     0x1000
#define GLI_C_ulTextureGrassFx     0x2000
#define GLI_C_ulTextureFireFx      0x4000

struct GLI_tdstMultiMaterial_ {
    struct GLI_tdstTexture_* pst_Texture;
    unsigned char c_Operator;
    unsigned char c_ColorOperator;
    unsigned char c_UVSource;
    unsigned char c_Flags;
    unsigned long ulTextureProperties;
    float a2_fStaticTrans[2];
    float a2_fSpeedTrans[2];
    float a2_fSpeedRot[2];
    float a2_fSpeedRot2[2];
    float a2_fDynamicTrans[2];
    float a2_fDynamicRot[2];
    float fScaleU;
    float fScaleV;
    unsigned long ulSetMaterialFunction;
};

struct GLI_tdstMaterial_ {
    unsigned long ulMaterialType;
    struct GEO_tdstColor_ stAmbient;
    struct GEO_tdstColor_ stDiffuse;
    struct GEO_tdstColor_ stSpecular;
    struct GEO_tdstColor_ stColor;
    unsigned long dwActualRefreshNumber;
    struct GLI_tdstAnimatedTextureNode_* p_stFistAnimatedTExtureNode;
    struct GLI_tdstAnimatedTextureNode_* p_stActualAnimatedTExtureNode;
    unsigned short uwNumberOfDisplayNode;
    MTH_tdxReal xActualDisplayTimeSinceStartOfLastTexture;
    unsigned short uwUnknown_58;
    unsigned short uwFlags;
    unsigned long ulCoefChangeCounter;
    unsigned long ulMultiTextureType;
    unsigned long ulNbTextureStages;
    struct GLI_tdstMultiMaterial_ a_stMultiMaterial[4];
};

#endif
