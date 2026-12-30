#ifndef __GAM_STRUCTUR_SPECIF_ELEM_3D_H__
#define __GAM_STRUCTUR_SPECIF_ELEM_3D_H__

#define C_uwNoElement 0x7FFF        /* wElement of a channel that shows nothing */

/* eTypeOfElement */
enum tdeTypeOfElement_ {
    TE_GraphicObject = 0,
    TE_SubAnimation = 1,
    TE_EmptyObject = 2,
    TE_Event = 3,
    TE_Light = 4,
    TE_Fake = 5,
    TE_Camera = 6           /* its matrix is the one of the fixed camera */
};

struct tdstElement3d_ {
    unsigned short wElement : 15;
    unsigned short bf1ActiveStatus : 1;
    unsigned char ucChannelNumber;
    unsigned char eTypeOfElement;
    unsigned char ucTransparency;
    unsigned char ucAnimLevel;
};

#endif
