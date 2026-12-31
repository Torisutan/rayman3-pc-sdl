#ifndef __SPO_HIECONST_H__
#define __SPO_HIECONST_H__

#define HIE_C_Flag_ExcluLight					0x00020000
#define HIE_C_Flag_ModuleTransparency			0x00010000
#define HIE_C_Flag_ulCheckChildren				0x00000200
#define HIE_C_Flag_ulFixClipping				0x00040000	/* superimposed, with a clipping of its own */
#define HIE_C_Flag_ulHidden						0x00000002
#define HIE_C_Flag_ulNoShadowOnMe			    0x00000080
#define HIE_C_Flag_ulNoTransformationMatrix		0x00000004
#define HIE_C_Flag_ulNotHitByRayTrace			0x00000040
#define HIE_C_Flag_ulNotPickable				0x00000001
#define HIE_C_Flag_ulOutLine					0x00080000
#define HIE_C_Flag_ulRenderOnNearPlane			0x00000400
#define HIE_C_Flag_ulRecomputeNormals			0x00200000
#define HIE_C_Flag_ulSuperimposed				0x00000020
#define HIE_C_Flag_ulTypeOfBoundingVolume		0x00000010
#define HIE_C_Flag_ulZoomInsteadOfScale			0x00000008
#define HIE_C_MaxNumberOfSPOInTheFix  32
#define HIE_C_ulActor					0x00000002
#define HIE_C_ulEDT_Geometric			0x00000400
#define HIE_C_ulIPO						0x00000020
#define HIE_C_ulIPO_Mirror				0x00000040
#define HIE_C_ulMirror					0x00000200
#define HIE_C_ulNoAction				0x00000100
#define HIE_C_ulPO						0x00000008
#define HIE_C_ulPO_Mirror				0x00000010
#define HIE_C_ulSector					0x00000004
#define HIE_C_ulSpecialEffect 0x00000080
#define HIE_C_ulModifier				0x00080000	/* its object is drawn by a modifier of AGO */
#define HIE_C_ulSuperObject				0x00000001

/* lIL_Status: the light an actor carries itself */
enum HIE_tdeInternalLight_ {
	HIE_C_lInternalLightOff = 0,
	HIE_C_lInternalLightOn = 1,
	HIE_C_lInternalLightAlone = 2,		/* the lights of the sector do not count */
	HIE_C_lInternalLightBlinks = 4		/* the actor is drawn every second picture */
};

/* xShadowQuality of an actor */
#define SHW_C_xProjectedShadow	2
#define SHW_C_xShadowVolume		3

#endif
