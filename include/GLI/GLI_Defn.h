#ifndef __GLI_GLI_DEFN_H__
#define __GLI_GLI_DEFN_H__

struct ISI_tdstColor_ {
    short xRed;
    short xGreen;
    short xBlue;
    short xAlpha;
};

void GLI_xClearViewingList(void);

#define C_lMaxLightInViewport   50
#define GLI_C_lAllIsEnable 0xFFFFFFFF
#define GLI_C_lDrawNothing							0x200000
#define GLI_C_lHasDynShadow							0x4000		/* material: its elements get a shadow volume */
#define GLI_C_lHasNoMirror							0x10000000	/* sector: no mirror in it to look for */
#define GLI_C_lHasNotSinusEffect					0x80000000
#define GLI_C_lIsDynShadowSensitive					0x200
#define GLI_C_lIsNotChromed							0x400000
#define GLI_C_lIsNotDrawingInMirror					0x2000000
#define GLI_C_lIsNotDrawingSuperObjectBoundingVolume 2048
#define GLI_C_lIsNotForceDefaultMaterial			256
#define GLI_C_lIsNotGrided							8
#define GLI_C_lIsNotLightAlphaSensitive				0x4000000
#define GLI_C_lIsNotVisibleInRealWorld				0x800000
#define GLI_C_lIsNotVisibleInSymetricWorld			0x1000000
#define GLI_C_lIsNotWired							4
#define GLI_C_lIsTestingBackface					1024
#define GLI_C_lIsUseStaticLights					32768
#define GLI_C_lIsWriteZBuffer						0x8000000
#define GLI_C_lNotForceZSorting						262144
#define GLI_C_lNotHideWhatIsUnderWater				0x100000
#define GLI_C_lNotInvertBackfaces					524288

/* lClippingModeMask */
#define GLI_C_lIsSorted								0x8000	/* transparent: drawn after the others, from back to front */

#define ISI_tdxColorCompFac 256.f
#define ISI_tdxColorCompMax 32767
#define ISI_tdxColorCompMin -32768

#endif
